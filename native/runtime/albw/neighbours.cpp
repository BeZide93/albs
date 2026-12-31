// aLinkBetweenScreens: the terrain of the overworld areas around the current one, while the view shows past it.
//
// The game keeps one overworld area loaded (two while the screen scrolls to the next), and on the 3DS nothing else is
// ever seen. With a view wider than the 3DS's (16:9, 21:9) or the camera pulled back (DISPLAY's Camera zoom) the view
// reaches past the area's edge, where nothing is loaded: the sky's blue. albw-native (spacestate1/albw-native, MIT:
// native/NEIGHBOUR_TERRAIN.md, native/runtime/neighbour_terrain.c) draws the terrain model of each area around Link
// there, made as the game makes its own (actor MapField) but alone: no actor, collision, objects or people. Done here
// the same way, with its USA addresses (this port's game), calling the game's own functions from a hook:
//   - the areas: each overworld course's areas (World/Byaml/<course>_course.byaml SET[]: name, place), the terrain model
//     each holds (Archive/<area>.szs, World/MapActor/<model>.bch, not a "_low" copy of another's) and the model's place in
//     the area (World/Byaml/<area>_stage.byaml), read from the game's files at the first need (a worker thread) and
//     kept for the session (albw-native writes the same table from the ROM ahead of time: here it is never stored);
//   - per area ("slot"): a sead ExpHeap in a block of the game's linear memory this file keeps for itself (the top of
//     the linear range, far above what the game's 64 MB reach), the BCH bytes in it, the "bch" resource factory's
//     resource made from them and set up as the area loader sets up every BCH, the model by name, ModelFactory::create
//     with MapField's argument, the model placed at the area's centre; removed with the model's and the resource's
//     destructors (that heap current) and the block given back;
//   - once a frame, at the start of the game's frame (the framework's frame function its main loop 0x49AD58 calls each frame, on the game's main thread): the areas
//     wanted are those of the current course whose square reaches into the view around Link, nearest first, at most 8;
//     one is loaded a frame; all go at once when the course changes or, with a scene change pending, once the game's fade
//     has hidden them, before it takes its area down. The slots are kept in the block (so a save state brings back the slots its models are in).
// The forest round the Lost Woods (2026-12-19, #33): the Lost Woods' own land is bare along its south and east sides, where a
// 3DS never sees it, lower than the areas beside it and with its paths open; and west and north of that forest the world
// ends. There the forest goes on: more land of the same kind ("woods" below), each made from the bytes of the area with
// the same trees, its ground made one plate and its trees the one tree out of the middle of that forest, again and again
// on the pattern its trees stand in. Not while Link is in the Lost Woods, whose own land it covers.
// All the areas around (2026-12-30, the "Areas around Link" option): every area whose square touches the current one's, and
// that area's own land, stay loaded, in the view or not (on the 3DS's map a small area has up to 8 round it, a large one 12),
// so that nothing has to be read when one comes into view or Link crosses into it. What the view does not reach is hidden
// from the game's renderer (ActorModel::setVisible), which then spends nothing on it. Each area's heap has the size its land
// needs, so that all of them fit in the block; with the option off, those the view reaches, as before.
// Over an area's edge its land here stays drawn with the game's own for kOverlap frames (a hair behind it: further back the
// game's ground covered what it lacked): a model of the game's lacks parts
// in its first pictures (what it draws of a mesh comes from the culling of the frames before), and the fence south of the
// castle, the flowers and a corner of the river were gone for two of them, as long as the frame that makes the area takes.
// The game's own models win where both draw (pica_vk.c: a draw whose vertices are in the block is pushed back in depth),
// so the neighbours only fill what would be the sky.
// PWR_ALBW_NEIGHBOUR_WOODS=0: without the forest; PWR_ALBW_NEIGHBOURS=0: off; PWR_ALBW_NEIGHBOUR_LOG=1: what is wanted and loaded, each change (2: and what is shown and hidden).
#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <condition_variable>
#include <cstring>
#include <deque>
#include <map>
#include <set>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#include "cpu.h"
#include "release.h"
#include "albw/presentation.h"
extern "C" {
#include "../third_party/albw-native/bch.h"
uint8_t* albw_romfs_file(const char* path, size_t* size);   // layered_fs.cpp (malloc'd)
uint32_t k_region_state(uint32_t addr);
void k_add_region(uint32_t base, uint32_t size, uint32_t perm, uint32_t state);
int k_region_list(uint32_t* base, uint32_t* size, uint32_t* state, int max);
unsigned albw_state_loads(void);   // state.c
void k_frame_thread_note(void);    // kernel.c
void albw_coop_frame(CPU* c);   // coop.cpp
float pica_fade(void);             // pica.c: how far the game has faded the top screen to black
unsigned albw_world_camera(float out[6]);   // screen.cpp: the world camera's place and the way back from what it looks at
}

namespace P = ALBW::Presentation;

namespace {

// ---- the game (the North American game's addresses, albw-native's; the running release's: release.h) ----
constexpr GameAddr kMainLoop{0x0049AD58u};         // sead's framework main loop: each frame its virtual +0x64 (the frame)
constexpr GameAddr kSceneMgr{0x00709DF8u};         // *: +0x18 s8 course, +0x1C s32 scene, +0x48 s8 scene change pending (-1 none)
constexpr GameAddr kHeapMgr{0x00715210u};          // *: sead::HeapMgr
constexpr GameAddr kPlayerData{0x0070FB60u};       // *: +0x1C Vec3* Link's place
constexpr GameAddr kSafeStringVt{0x006F5988u};     // sead::SafeString's vtable (a string object: vtable, chars)
constexpr GameAddr kExpHeapCreate{0x0010CC7Cu};    // ExpHeap::create(addr, size, SafeString* name, lock)
constexpr GameAddr kSetCurrentHeap{0x0010983Cu};   // HeapMgr::setCurrentHeap_(mgr, heap) -> the one before
constexpr GameAddr kNew{0x0010CF28u};              // operator new(size, heap, align)
constexpr GameAddr kNewBchResource{0x006893ECu};   // the "bch" factory's newResource(factory, heap, align)
constexpr GameAddr kBchSetUp{0x0023387Cu};         // the set-up the area loader gives every BCH (res, heap)
constexpr GameAddr kModelResource{0x00533400u};    // the model resource by name (res, SafeString*)
constexpr GameAddr kModelCreate{0x002C2D00u};      // ModelFactory::create(arg)
constexpr GameAddr kWorldMatrix{0x004CEAF0u};      // a model's world matrix from +0x80
constexpr GameAddr kLightMgr{0x0070BB18u};         // *: LightMgr
constexpr GameAddr kLandLights{0x00522DDCu};       // LightMgr::getSlot3Index(): the lights of the land where Link is
constexpr GameAddr kSetLights{0x004CE804u};        // ActorModel::setLightSet(model, which, 0, 0); +0x15C: the ones it has
constexpr GameAddr kSetVisible{0x004CF478u};       // ActorModel::setVisible(model, on)
constexpr GameAddr kSwitch{0x004EF7ECu};           // StageMgr::switchToPreloaded: over an edge, the area beside becomes the current one
constexpr GameAddr kOtherArea{0x005821DCu};        // MapMgr::isOtherFieldArea(mgr, area): whether a simple model of it is shown (MapField, the "_low" ones)
constexpr GameAddr kFreeSize{0x00580270u};         // ExpHeap::getFreeSize(heap)
constexpr GameAddr kCullingMgr{0x0070B928u};       // *: CullingMgr: the models whose parts are culled one by one, 48 at most
const GameAddr kCalls[] = {kMainLoop, kExpHeapCreate, kSetCurrentHeap, kNew, kNewBchResource, kBchSetUp, kModelResource, kModelCreate, kWorldMatrix, kSetVisible};
enum : uint32_t {
    SmCourse = 0x18, SmScene = 0x1C, SmPending = 0x48, SmPreload = 0x68,
    MLocal = 0x80, MFlags = 0x164, MFlagMapField = 0x90000, MFlagDirty = 0x40000000,
    RData = 0x14, RSize = 0x18, RBufSize = 0x1C, RFlags = 0x20,
};

// ---- the block: a header (magic, the slots), strings and arguments, then the slots' heaps ----
constexpr uint32_t kBlock = 0x18800000u, kBlockSize = 0x03800000u;   // (VA; the linear range ends at 0x1C000000)
constexpr uint32_t kMagic = 0x3254424Eu;                               // "NBT2": this layout
constexpr uint32_t kMagicOld = 0x5254424Eu, kMagicWait = 0x5754424Eu;   // "NBTR": the one before (MoveOver), "NBTW": its memory not used yet
constexpr int kSlots = 24, kInView = 8;                                // (kInView: at most, without the areas around)
constexpr uint32_t kScratch = kBlock + 0x1000u, kHeaps = kBlock + 0x10000u, kHeapsEnd = kBlock + kBlockSize;
constexpr unsigned kOverlap = 12;                                      // (frames of the game: .2 s)
// (in the block, little-endian as the game's.) place, size: its heap's part of the block. trees: where its trees have their
// points (from, to): their draws are not held back behind the game's (albw_neighbour_draw). hidden: not drawn by the game. close: the current area's,
// drawn where the game's own land is, but for a hair. water_near: its water (two meshes at most: from, to) stands for the current area's
struct SlotRec { int32_t area = -1; uint32_t place = 0, size = 0, heap = 0, res = 0, model = 0, freed_frame = 0, trees = 0, trees_end = 0, hidden = 0, close = 0, water_near = 0, water[4] = {}; };
uint32_t SlotAddr(int i) { return kBlock + 0x40u + static_cast<uint32_t>(i) * sizeof(SlotRec); }
SlotRec ReadSlot(int i) { SlotRec s; std::memcpy(static_cast<void*>(&s), g_mem + SlotAddr(i), sizeof s); return s; }
void WriteSlot(int i, const SlotRec& s) { std::memcpy(g_mem + SlotAddr(i), &s, sizeof s); }

// ---- the areas ----
struct Area { int course, scene; float x, z, hx, hz; std::string model, archive; int wood = -1; };   // (wood: kWoods' place, scene -1)
std::mutex areas_lock;
std::vector<Area> areas;                 // (areas_lock; as it is once read: areas_state 2)
// The water of each area (course, scene), its triangles in the world, and the areas its water reaches into that have none of
// their own there (ReadAreas; as they are once read)
using Tri = std::array<float, 9>;
std::map<std::pair<int, int>, std::vector<Tri>> waters;
std::map<std::pair<int, int>, std::set<int>> water_over;
std::set<std::pair<int, int>> on_map;    // (areas_lock) course and scene of every area in its course's layout (its SET)
std::atomic<int> areas_state{0};         // 0 not asked, 1 being read, 2 read
int dbg = -1;

// The woods: the square the trees' middles are in; the ground's height; a tree's place (every other row, 3 further, half a
// step on); a clearing across it (the path out of the Lost Woods' east side). The trees of the areas there stand so
struct Wood { int course; float x0, z0, x1, z1, y, tx, tz, gap0, gap1; };
constexpr Wood kWoods[] = {
    {0, -128.f, -81.5f, -96.f, -62.f, 3.f, -126.46f, -63.5f, 0.f, 0.f},      // the Lost Woods' south side, north of FieldLight8
    {0, -96.f, -81.5f, -64.f, -62.f, 3.f, -126.46f, -63.5f, 0.f, 0.f},       // ... and of FieldLight9
    {0, -80.f, -98.f, -62.5f, -81.f, 6.f, -62.96f, -85.f, 0.f, 0.f},         // its east side, west of FieldLight6
    {0, -80.f, -128.f, -62.5f, -98.f, 6.f, -62.96f, -122.5f, -121.5f, -116.f},   // ... and of FieldLight2
    {0, -80.f, -146.f, -49.5f, -128.f, 6.f, -62.96f, -128.5f, 0.f, 0.f},     // past the world's edge: north of FieldLight2
    {0, -160.f, -64.f, -126.f, -32.f, 3.f, -126.46f, -63.5f, 0.f, 0.f},     // west of FieldLight8
    {0, -160.f, -81.5f, -126.f, -64.f, 3.f, -126.46f, -63.5f, 0.f, 0.f},    // ... and north of that
    {1, -160.f, -64.f, -126.f, -32.f, 3.f, -126.46f, -63.5f, 0.f, 0.f},     // Lorule: west of FieldDark8, whose last ones lack their west side
    {1, -160.f, -81.5f, -126.f, -64.f, 3.f, -126.46f, -63.5f, 0.f, 0.f},
};
constexpr const char* kWoodFrom[2] = {"FieldLight8", "FieldDark8"};          // the area they are made from
constexpr float kWoodTreeX = -2.46f, kWoodTreeZ = -9.5f, kWoodGround = 3.f;  // its tree with others all round, its ground

int LogLevel() { const char* e = std::getenv("PWR_ALBW_NEIGHBOUR_LOG"); return e ? std::max(std::atoi(e), 1) : 0; }
uint32_t U32(const uint8_t* p) { uint32_t v; std::memcpy(&v, p, 4); return v; }
uint32_t BE32(const uint8_t* p) { return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3]; }

std::vector<uint8_t> Yaz0(const uint8_t* b, size_t n) {
    std::vector<uint8_t> out;
    if (n < 16 || std::memcmp(b, "Yaz0", 4)) return out;
    const uint32_t size = BE32(b + 4);
    out.reserve(size);
    size_t i = 16;
    while (out.size() < size && i < n) {
        const uint8_t code = b[i++];
        for (int bit = 0; bit < 8 && out.size() < size && i < n; bit++) {
            if (code & (0x80 >> bit)) { out.push_back(b[i++]); continue; }
            if (i + 1 >= n) return {};
            const uint8_t b1 = b[i], b2 = b[i + 1];
            i += 2;
            const size_t dist = (size_t(b1 & 0xF) << 8 | b2) + 1;
            size_t cnt = b1 >> 4;
            if (!cnt) { if (i >= n) return {}; cnt = size_t(b[i++]) + 0x12; } else cnt += 2;
            if (dist > out.size()) return {};
            for (size_t k = 0; k < cnt && out.size() < size; k++) out.push_back(out[out.size() - dist]);
        }
    }
    return out;
}
// a little-endian SARC's files by their names' hashes, and the hash's key
bool Sarc(const std::vector<uint8_t>& d, std::map<uint32_t, std::pair<uint32_t, uint32_t>>& files, uint32_t& key) {
    if (d.size() < 0x20 || std::memcmp(d.data(), "SARC", 4)) return false;
    const uint32_t hdr = d[4] | d[5] << 8, data = U32(&d[0xC]);
    if (hdr + 12 > d.size() || std::memcmp(&d[hdr], "SFAT", 4)) return false;
    const uint32_t count = d[hdr + 6] | d[hdr + 7] << 8;
    key = U32(&d[hdr + 8]);
    for (uint32_t i = 0; i < count && hdr + 12 + 16 * i + 16 <= d.size(); i++) {
        const uint8_t* e = &d[hdr + 12 + 16 * i];
        const uint32_t s = data + U32(e + 8), t = data + U32(e + 12);
        if (s <= t && t <= d.size()) files[U32(e)] = {s, t};
    }
    return true;
}
uint32_t SarcHash(const std::string& name, uint32_t key) { uint32_t h = 0; for (unsigned char c : name) h = h * key + c; return h; }

// a little-endian BYAML (version 1): dictionaries, arrays, strings, numbers
struct Byaml {
    const std::vector<uint8_t>& b;
    std::vector<std::string> keys, strings;
    explicit Byaml(const std::vector<uint8_t>& d) : b(d) {
        if (b.size() < 16) return;
        keys = Table(U32(&b[4]));
        strings = Table(U32(&b[8]));
    }
    std::vector<std::string> Table(uint32_t o) const {
        std::vector<std::string> t;
        if (!o || o + 4 > b.size()) return t;
        const uint32_t n = U32(&b[o]) >> 8;
        for (uint32_t i = 0; i < n && o + 4 + 4 * i + 4 <= b.size(); i++) {
            const uint32_t s = o + U32(&b[o + 4 + 4 * i]);
            std::string v;
            for (uint32_t k = s; k < b.size() && b[k]; k++) v.push_back(static_cast<char>(b[k]));
            t.push_back(v);
        }
        return t;
    }
    uint32_t Root() const { return b.size() >= 16 ? U32(&b[12]) : 0; }
    // a dictionary's value for key: its type and raw value, false when none
    bool Get(uint32_t dict, const char* key, int& type, uint32_t& value) const {
        if (!dict || dict + 4 > b.size() || b[dict] != 0xC1) return false;
        const uint32_t n = U32(&b[dict]) >> 8;
        for (uint32_t i = 0; i < n && dict + 4 + 8 * i + 8 <= b.size(); i++) {
            const uint8_t* e = &b[dict + 4 + 8 * i];
            const uint32_t k = U32(e) & 0xFFFFFF;
            if (k < keys.size() && keys[k] == key) { type = e[3]; value = U32(e + 4); return true; }
        }
        return false;
    }
    // an array's entries (type, raw value)
    std::vector<std::pair<int, uint32_t>> Items(uint32_t arr) const {
        std::vector<std::pair<int, uint32_t>> v;
        if (!arr || arr + 4 > b.size() || b[arr] != 0xC0) return v;
        const uint32_t n = U32(&b[arr]) >> 8, vo = arr + 4 + ((n + 3) & ~3u);
        for (uint32_t i = 0; i < n && vo + 4 * i + 4 <= b.size(); i++) v.push_back({b[arr + 4 + i], U32(&b[vo + 4 * i])});
        return v;
    }
    std::string Str(int type, uint32_t v) const { return type == 0xA0 && v < strings.size() ? strings[v] : std::string(); }
    static float Num(int type, uint32_t v) { float f; std::memcpy(&f, &v, 4); return type == 0xD2 ? f : type == 0xD1 ? static_cast<float>(static_cast<int32_t>(v)) : 0.f; }
};

std::vector<uint8_t> RomFile(const std::string& path) {
    size_t n = 0;
    uint8_t* p = albw_romfs_file(path.c_str(), &n);
    std::vector<uint8_t> v;
    if (p) { v.assign(p, p + n); std::free(p); }
    return v;
}

// ---- water past an area's square: the castle's moat, the river west of it and some waterfalls reach a few units into the
// areas beside, whose own models have only the bed there, or nothing (the game shows its simple model of the area across the
// border there, "fld_o_1B_low"). Cut at the square like the rest, a strip of the river was a dark blue without its surface,
// or bare (2026-12-30). So that water stays whole (CutToSquare) ----
bool IsWater(const BchModel* md, const BchMesh* m) {
    const char* name = m->material < md->material_count ? md->materials[m->material].name : nullptr;
    return name && (!std::strcmp(name, "m_o_water") || !std::strcmp(name, "MtFieldWaterFall"));
}
// a mesh's points in the model's space; whether any of its parts has bones
bool MeshPoints(const BchModel* md, const BchMesh* m, const BchAttrib* pa, const std::vector<float>& bones,
                std::vector<float>& vx, std::vector<float>& vy, std::vector<float>& vz) {
    const uint32_t nv = m->vertex_count;
    vx.resize(nv); vy.resize(nv); vz.resize(nv);
    bool skinned = false;
    for (uint32_t i = 0; i < nv; i++) {
        float p[4];
        bch_vertex_attr(m, pa, i, p);
        vx[i] = p[0] + m->position_offset[0];
        vy[i] = p[1] + m->position_offset[1];
        vz[i] = p[2] + m->position_offset[2];
    }
    for (int si = 0; si < m->submesh_count; si++) {   // rigid sub-meshes: their vertices in their bone's space
        const BchSubMesh* sm = &m->submeshes[si];
        skinned |= sm->skinning != 0;
        if (sm->skinning != 2 || !sm->bone_count || sm->bones[0] >= md->bone_count) continue;
        const float* w = &bones[static_cast<size_t>(sm->bones[0]) * 12];
        for (uint32_t e = 0; e < sm->index_count; e++) {
            const uint32_t v0 = sm->index_16bit ? static_cast<uint32_t>(sm->indices[2 * e] | sm->indices[2 * e + 1] << 8) : sm->indices[e], v = v0 < nv ? v0 : 0u;
            float p[4];
            bch_vertex_attr(m, pa, v, p);
            for (int q = 0; q < 3; q++) p[q] += m->position_offset[q];
            vx[v] = w[0] * p[0] + w[1] * p[1] + w[2] * p[2] + w[3];
            vy[v] = w[4] * p[0] + w[5] * p[1] + w[6] * p[2] + w[7];
            vz[v] = w[8] * p[0] + w[9] * p[1] + w[10] * p[2] + w[11];
        }
    }
    return skinned;
}
void ReadWater(const std::vector<uint8_t>& raw, const Area& a) {
    BchFile bf;
    std::memset(&bf, 0, sizeof bf);
    std::vector<Tri>& out = waters[{a.course, a.scene}];
    if (bch_load(&bf, raw.data(), raw.size()) == 0)
        for (int mi = 0; mi < bf.model_count; mi++) {
            const BchModel* md = &bf.models[mi];
            std::vector<float> bones(static_cast<size_t>(md->bone_count + 1) * 12), vx, vy, vz;
            bch_bone_world(md, reinterpret_cast<float(*)[12]>(bones.data()));
            for (int k = 0; k < md->mesh_count; k++) {
                const BchMesh* m = &md->meshes[k];
                const BchAttrib* pa = bch_mesh_attr(m, BCH_ATTR_POSITION);
                if (!pa || !m->vertex_count || !IsWater(md, m)) continue;
                MeshPoints(md, m, pa, bones, vx, vy, vz);
                for (int si = 0; si < m->submesh_count; si++) {
                    const BchSubMesh* sm = &m->submeshes[si];
                    if (sm->primitive != 0) continue;
                    for (uint32_t t = 0; t + 2 < sm->index_count; t += 3) {
                        Tri q{};
                        for (uint32_t c = 0; c < 3; c++) {
                            const uint32_t e = t + c, v0 = sm->index_16bit ? static_cast<uint32_t>(sm->indices[2 * e] | sm->indices[2 * e + 1] << 8) : sm->indices[e];
                            const uint32_t v = v0 < m->vertex_count ? v0 : 0u;
                            q[3 * c] = vx[v] + a.x; q[3 * c + 1] = vy[v]; q[3 * c + 2] = vz[v] + a.z;
                        }
                        out.push_back(q);
                    }
                }
            }
        }
    bch_free(&bf);
}
// whether one of these triangles is over or under a place, at that height
// (from .35 below it up to above higher; where: its height)
bool WaterAt(const std::vector<Tri>& w, float x, float y, float z, float above = .35f, float* where = nullptr) {
    for (const Tri& t : w) {
        const float d = (t[5] - t[8]) * (t[0] - t[6]) + (t[6] - t[3]) * (t[2] - t[8]);
        if (std::fabs(d) < 1e-6f) continue;
        const float u = ((t[5] - t[8]) * (x - t[6]) + (t[6] - t[3]) * (z - t[8])) / d, v = ((t[8] - t[2]) * (x - t[6]) + (t[0] - t[6]) * (z - t[8])) / d;
        if (u < -.01f || v < -.01f || u + v > 1.01f) continue;
        const float up = u * t[1] + v * t[4] + (1 - u - v) * t[7] - y;
        if (up > -.35f && up < above) { if (where) *where = y + up; return true; }
    }
    return false;
}
// whether most of what this triangle of an area's water (in the world) has past the square is over other areas that have no
// water there; which ones, into over. bed: a triangle of its land, under such water (the water is seen through: without the
// bed the sky's blue was behind it)
bool WaterNeeded(const std::vector<Area>& all, const Area& a, const Tri& t, std::set<int>* over, bool bed = false) {
    constexpr float kDeep = 6.f;
    const auto own = waters.find({a.course, a.scene});
    if (own == waters.end() || own->second.empty()) return false;
    float size = 0.f;
    for (int c = 0; c < 3; c++) size = std::max({size, std::fabs(t[3 * c] - t[(3 * c + 3) % 9]), std::fabs(t[3 * c + 2] - t[(3 * c + 5) % 9])});
    const int n = std::clamp(static_cast<int>(size * 2.f), 3, 24);
    int past = 0, bare = 0;
    std::map<int, int> into;
    for (int i = 0; i < n; i++)
        for (int j = 0; i + j < n; j++) {
            const float u = (i + 1.f / 3) / n, v = (j + 1.f / 3) / n, w = 1.f - u - v;
            const float x = u * t[0] + v * t[3] + w * t[6], z = u * t[2] + v * t[5] + w * t[8];
            float y = u * t[1] + v * t[4] + w * t[7];
            if (std::fabs(x - a.x) <= a.hx + .05f && std::fabs(z - a.z) <= a.hz + .05f) continue;
            past++;
            if (bed && !WaterAt(own->second, x, y, z, kDeep, &y)) continue;
            int on = -1;
            bool wet = false;
            for (const Area& b : all) {
                if (b.wood >= 0 || b.course != a.course || b.scene == a.scene || std::fabs(x - b.x) > b.hx + 4.f || std::fabs(z - b.z) > b.hz + 4.f) continue;
                if (std::fabs(x - b.x) <= b.hx && std::fabs(z - b.z) <= b.hz) on = b.scene;
                const auto it = waters.find({b.course, b.scene});
                wet |= it != waters.end() && on == b.scene && WaterAt(it->second, x, y, z);
            }
            if (on >= 0 && !wet) { bare++; into[on]++; }
        }
    if (!past || bare * 2 <= past) return false;
    if (over) for (const auto& [scene, many] : into) if (many) over->insert(scene);
    return true;
}
void FindWaterOver(const std::vector<Area>& all) {
    for (const Area& a : all) {
        if (a.wood >= 0) continue;
        std::set<int>& over = water_over[{a.course, a.scene}];
        for (const Tri& t : waters[{a.course, a.scene}]) WaterNeeded(all, a, t, &over);
        if (dbg > 0 && !over.empty()) {
            std::fprintf(stderr, "albw: neighbours: %s: its water goes on into scene", a.archive.c_str());
            for (const int s : over) std::fprintf(stderr, " %d", s);
            std::fprintf(stderr, ", which has none there\n");
        }
    }
}

// the areas of both overworlds (worker thread)
void ReadAreas() {
    std::vector<Area> got;
    std::set<std::pair<int, int>> layout;
    struct Spot { int course, scene; float x, z; };
    std::vector<Spot> spots;
    static const struct { const char* course; int number; char letter; } kCourses[] = {{"FieldLight", 0, 'o'}, {"FieldDark", 1, 'u'}};
    for (const auto& c : kCourses) {
        const std::vector<uint8_t> cb = RomFile(std::string("World/Byaml/") + c.course + "_course.byaml");
        if (cb.empty()) { std::fprintf(stderr, "albw: neighbours: no %s_course.byaml\n", c.course); continue; }
        const Byaml course(cb);
        int t; uint32_t v;
        if (!course.Get(course.Root(), "SET", t, v) || t != 0xC0) continue;
        for (const auto& [et, ev] : course.Items(v)) {
            if (et != 0xC1) continue;
            int nt, pt; uint32_t nv, pv;
            if (!course.Get(ev, "NME", nt, nv) || !course.Get(ev, "POS", pt, pv) || pt != 0xC0) continue;
            const std::string name = course.Str(nt, nv);
            if (name.rfind(c.course, 0) != 0) continue;
            const int number = std::atoi(name.c_str() + std::strlen(c.course));
            if (number >= 1) layout.insert({c.number, number - 1});
            const auto pos = course.Items(pv);
            if (number >= 1 && pos.size() >= 3)
                spots.push_back({c.number, number - 1, Byaml::Num(pos[0].first, pos[0].second), Byaml::Num(pos[2].first, pos[2].second)});
            if (number < 1 || pos.size() < 3) continue;
            // the area's own terrain model: a fld_<letter>_XX named in its archive, stored as World/MapActor/<name>.bch
            const std::vector<uint8_t> szs = RomFile("Archive/" + name + ".szs");
            const std::vector<uint8_t> arc = Yaz0(szs.data(), szs.size());
            std::map<uint32_t, std::pair<uint32_t, uint32_t>> files;
            uint32_t key = 0;
            if (!Sarc(arc, files, key)) continue;
            std::vector<std::string> own;
            const std::string pre = std::string("fld_") + c.letter + "_";
            for (size_t i = 0; i + pre.size() + 3 < arc.size(); i++) {
                if (std::memcmp(&arc[i], pre.data(), pre.size())) continue;
                const char* h = reinterpret_cast<const char*>(&arc[i + pre.size()]);
                if (!std::isxdigit(static_cast<unsigned char>(h[0])) || !std::isxdigit(static_cast<unsigned char>(h[1])) || h[2] != 0) continue;
                const std::string m = pre + std::string(h, 2);
                if (files.count(SarcHash("World/MapActor/" + m + ".bch", key)) && std::find(own.begin(), own.end(), m) == own.end()) own.push_back(m);
            }
            if (own.size() != 1) { if (dbg > 0) std::fprintf(stderr, "albw: neighbours: %s: %zu terrain models, left out\n", name.c_str(), own.size()); continue; }
            // its place in the area (the stage file; 0 but for the 4th areas)
            float ox = 0.f, oz = 0.f;
            {
                const std::vector<uint8_t> sb = RomFile("World/Byaml/" + name + "_stage.byaml");
                const Byaml stage(sb);
                int ot; uint32_t ov;
                bool ok = false;
                if (stage.Get(stage.Root(), "Objs", ot, ov) && ot == 0xC0)
                    for (const auto& [it, iv] : stage.Items(ov)) {
                        int mt, st; uint32_t mv, sv;
                        if (it != 0xC1 || !stage.Get(iv, "NME", mt, mv) || stage.Str(mt, mv) != own[0] || !stage.Get(iv, "SRT", st, sv)) continue;
                        const auto srt = stage.Items(sv);
                        if (srt.size() < 9) break;
                        float f[9];
                        for (int k = 0; k < 9; k++) f[k] = Byaml::Num(srt[k].first, srt[k].second);
                        ok = std::fabs(f[0] - 1) < 1e-3f && std::fabs(f[1] - 1) < 1e-3f && std::fabs(f[2] - 1) < 1e-3f &&
                             std::fabs(f[3]) < 1e-3f && std::fabs(f[4]) < 1e-3f && std::fabs(f[5]) < 1e-3f;
                        ox = f[6]; oz = f[8];
                        break;
                    }
                if (!ok) { if (dbg > 0) std::fprintf(stderr, "albw: neighbours: %s: %s not placed plainly, left out\n", name.c_str(), own[0].c_str()); continue; }
            }
            Area a;
            a.course = c.number;
            a.scene = number - 1;
            a.x = Byaml::Num(pos[0].first, pos[0].second) + ox;
            a.z = Byaml::Num(pos[2].first, pos[2].second) + oz;
            const auto half = [](float v) { return static_cast<long>(std::lround(v)) % 32 == 0 ? 32.f : 16.f; };
            a.hx = half(a.x); a.hz = half(a.z);
            a.model = own[0];
            a.archive = name;
            const auto land = files.find(SarcHash("World/MapActor/" + a.model + ".bch", key));
            ReadWater(std::vector<uint8_t>(arc.begin() + land->second.first, arc.begin() + land->second.second), a);
            got.push_back(a);
        }
    }
    // A small area laid inside a large one's square is a field of its own (the Lost Woods' mazes, FieldLight38, inside
    // FieldLight33): the land there is the large one's, and its cliff stood in the middle of the maze (2026-12-22, #40)
    for (const Spot& p : spots) {
        if (std::lround(p.x) % 32 == 0 || std::lround(p.z) % 32 == 0) continue;   // (a large one)
        for (const Area& b : got)
            if (b.course == p.course && b.scene != p.scene && b.hx > 16.f && b.hz > 16.f && std::fabs(p.x - b.x) < b.hx && std::fabs(p.z - b.z) < b.hz)
                layout.erase({p.course, p.scene});
    }
    got.erase(std::remove_if(got.begin(), got.end(), [&](const Area& a) { return !layout.count({a.course, a.scene}); }), got.end());
    // a model two areas of a course name (an alternate version of an area) is left out
    std::vector<Area> keep;
    for (const auto& a : got) {
        int same = 0;
        for (const auto& b : got) same += b.course == a.course && b.model == a.model;
        if (same == 1) keep.push_back(a);
    }
    std::sort(keep.begin(), keep.end(), [](const Area& p, const Area& q) { return p.course != q.course ? p.course < q.course : p.scene < q.scene; });
    std::fprintf(stderr, "albw: neighbours: %zu overworld areas read from the game's files\n", keep.size());
    for (int i = 0; i < static_cast<int>(std::size(kWoods)); i++) {   // (last: a state's slots know the areas by their places here)
        const Wood& w = kWoods[i];
        for (size_t k = 0; k < keep.size(); k++) {
            if (keep[k].wood >= 0 || keep[k].course != w.course || keep[k].archive != kWoodFrom[w.course]) continue;
            Area a = keep[k];
            a.scene = -1; a.wood = i;
            a.x = (w.x0 + w.x1) / 2; a.z = (w.z0 + w.z1) / 2; a.hx = (w.x1 - w.x0) / 2; a.hz = (w.z1 - w.z0) / 2;
            keep.push_back(a);
            break;
        }
    }
    FindWaterOver(keep);
    std::lock_guard<std::mutex> g(areas_lock);
    areas = std::move(keep);
    on_map = std::move(layout);
    areas_state = 2;
}

// ---- calls into the game (from the hook, on the game's thread) ----
uint32_t Call(const CPU& at, uint32_t pc, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0) {
    CPU k = at;
    k.r[0] = a0; k.r[1] = a1; k.r[2] = a2; k.r[3] = a3;
    k.r[13] = (at.r[13] - 0x200u) & ~7u;
    k.r[14] = EXIT_MAGIC;
    k.r[15] = pc & ~1u;
    k.thumb = pc & 1;
    rt_run(&k);
    return k.r[0];
}
uint32_t VCall(const CPU& at, uint32_t obj, uint32_t slot, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0) {
    return Call(at, rd32(rd32(obj) + slot), obj, a1, a2, a3);
}
// a SafeString in the scratch area at `at` for the chars written after it
uint32_t PutString(uint32_t& at, const std::string& s) {
    const uint32_t obj = at, chars = at + 8;
    wr32(obj, kSafeStringVt);
    wr32(obj + 4, chars);
    std::memcpy(g_mem + chars, s.c_str(), s.size() + 1);
    at = (chars + static_cast<uint32_t>(s.size()) + 1 + 7) & ~7u;
    return obj;
}

bool BlockFree() {   // no memory of the game's in the block (checked once: the game's 64 MB keep far below it)
    static int ok = -1;
    if (ok >= 0) return ok != 0;
    uint32_t base[256], size[256], state[256];
    const int n = k_region_list(base, size, state, 256);
    ok = 1;
    for (int i = 0; i < n; i++)
        if (base[i] < kBlock + kBlockSize && base[i] + size[i] > kBlock) {
            std::fprintf(stderr, "albw: neighbours: the game has memory at %08x (%x bytes), where they would go: none\n", base[i], size[i]);
            ok = 0;
        }
    return ok != 0;
}
bool Ready() {
    if (!BlockFree()) return false;
    if (k_region_state(kBlock) == 0) k_add_region(kBlock, kBlockSize, 3, 7);   // (again after a state loaded without it)
    return true;
}

unsigned frame_no = 0;

// a model in the scene's model list (*0x70B960 +0x50: sead list nodes {prev, next}, the model's node at its +0x10)
bool InScene(uint32_t model) {
    const uint32_t scene = rd32(Rel(0x0070B960u));
    if (scene < 0x00100000u || !k_region_state(scene)) return false;
    const uint32_t head = scene + 0x50;
    uint32_t n = rd32(head + 4);
    for (int guard = 0; n && n != head && guard < 100000; guard++) {
        if (n < 0x00100000u || !k_region_state(n)) return false;
        if (n - 0x10 == model) return true;
        n = rd32(n + 4);
    }
    return false;
}
// The block made ready for this layout: true once it is. A state from before it has the areas of its scene in eight heaps of
// 6.5 MB each: they are taken down as that layout has them, and their memory is used again a few frames later (the last
// picture's commands may still read it)
bool MoveOver(const CPU& at) {
    const uint32_t magic = rd32(kBlock);
    if (magic == kMagic) return true;
    if (magic == kMagicOld) {
        int gone = 0;
        for (uint32_t i = 0; i < 8; i++) {
            const uint32_t s = kBlock + 16u + i * 20u, heap = rd32(s + 4), res = rd32(s + 8), model = rd32(s + 12), place = kHeaps + i * 0x680000u;
            if (static_cast<int32_t>(rd32(s)) < 0 || heap < place || heap >= place + 0x680000u || !model || !InScene(model)) continue;
            const uint32_t mgr = rd32(kHeapMgr), prev = Call(at, kSetCurrentHeap, mgr, heap);
            VCall(at, model, 0);
            if (res) VCall(at, res, 0x0C);
            Call(at, kSetCurrentHeap, mgr, prev);
            gone++;
        }
        std::fprintf(stderr, "albw: neighbours: a state from before this version: its %d areas around taken down, to be made again\n", gone);
        wr32(kBlock, kMagicWait);
        wr32(kBlock + 4, 4);
        return false;
    }
    if (magic == kMagicWait && rd32(kBlock + 4) && rd32(kBlock + 4) <= 4) { wr32(kBlock + 4, rd32(kBlock + 4) - 1); return false; }
    wr32(kBlock, kMagic);
    for (int i = 0; i < kSlots; i++) WriteSlot(i, SlotRec{});
    return true;
}
// after a state loaded: the slots whose models its scene does not hold (a state from before they were made, or from
// another build) are forgotten, never destroyed (their memory is not the game's any more)
void CheckAfterLoad() {
    for (int i = 0; i < kSlots; i++) {
        const SlotRec s = ReadSlot(i);
        if (s.area < 0) continue;
        const bool ok = s.place >= kHeaps && s.place + s.size <= kHeapsEnd && s.heap >= s.place && s.heap < s.place + s.size && s.model && InScene(s.model);
        if (!ok) {
            if (dbg > 0) std::fprintf(stderr, "albw: neighbours: slot %d forgotten after a state loaded (its model not in the scene)\n", i);
            WriteSlot(i, SlotRec{});
        }
    }
}

void SlotFree(const CPU& at, int i, const char* why) {
    SlotRec s = ReadSlot(i);
    if (s.area < 0) return;
    const uint32_t mgr = rd32(kHeapMgr);
    const uint32_t prev = s.heap ? Call(at, kSetCurrentHeap, mgr, s.heap) : 0;
    if (s.model) VCall(at, s.model, 0);        // ~Model: out of the scene, the render list, the list draws
    if (s.res) VCall(at, s.res, 0x0C);         // the resource's deleting destructor
    if (s.heap) Call(at, kSetCurrentHeap, mgr, prev);
    if (dbg > 0 && areas_state.load() == 2) {   // (no areas_lock: FrameHook holds it here, and the list stays as it is once read)
        std::fprintf(stderr, "albw: neighbours: %s unloaded (%s)\n", s.area < static_cast<int>(areas.size()) ? areas[s.area].archive.c_str() : "?", why);
    }
    SlotRec gone;   // (its part of the block: free again in a few frames)
    gone.place = s.place; gone.size = s.size; gone.freed_frame = frame_no;
    WriteSlot(i, gone);
}
// the first part of the block that many bytes fit in; 0: none
uint32_t FindPlace(uint32_t size) {
    std::vector<std::pair<uint32_t, uint32_t>> used;
    for (int i = 0; i < kSlots; i++)
        if (const SlotRec s = ReadSlot(i); s.size && (s.area >= 0 || frame_no - s.freed_frame <= 3)) used.push_back({s.place, s.place + s.size});
    std::sort(used.begin(), used.end());
    uint32_t at = kHeaps;
    for (const auto& [from, to] : used) {
        if (from >= at + size) break;
        at = std::max(at, to);
    }
    return at + size <= kHeapsEnd ? at : 0;
}
// How many more models the game can cull part by part (as it does the land): one past its 48 would share the last one's
// place in its table, and either would draw what the other shows
int CullingRoom() {
    const uint32_t mgr = kCullingMgr ? rd32(kCullingMgr) : 0;
    if (mgr < 0x00100000u || !k_region_state(mgr)) return 48;
    const uint32_t parts = mgr + 0x10, n = std::min(rd32(parts + 0x80), 48u), entries = rd32(parts + 0x88);
    if (entries < 0x00100000u || !k_region_state(entries)) return 48;
    int used = 0;
    for (uint32_t i = 0; i < n; i++) used += rd8(entries + i * 0x70 + 0x6C) != 0;
    return 48 - used;
}

// ---- a terrain model cut to its area's square (albw-native's clip_to_square): a model reaches a few units past its
// square (what the game shows while it scrolls to the next area), and drawn there it showed through the game's own
// ground where that writes no depth (the sand below Link's house tinted green by the area south of it, 2026-12-09).
// Per connected piece of a mesh (triangles joined by shared vertices, or touching): a small one (8 units across at most: a tree, a
// rock, a fence) is kept or dropped whole by its middle, so nothing on the edge is sliced; a large one (the ground) per
// triangle, kept when it overlaps the square, then its vertices past the square moved onto the edge. A dropped triangle
// becomes degenerate (its three indices the first vertex). ----
bool TriOverlaps(const float* x, const float* z, float hx, float hz) {
    if (std::max({x[0], x[1], x[2]}) < -hx || std::min({x[0], x[1], x[2]}) > hx ||
        std::max({z[0], z[1], z[2]}) < -hz || std::min({z[0], z[1], z[2]}) > hz) return false;
    for (int i = 0; i < 3; i++) {
        const int j = (i + 1) % 3, k = (i + 2) % 3;
        const float nx = z[j] - z[i], nz = x[i] - x[j];
        const float d = nx * x[i] + nz * z[i], dk = nx * x[k] + nz * z[k], r = std::fabs(nx) * hx + std::fabs(nz) * hz;
        if (dk >= d ? r < d : -r > d) return false;
    }
    return true;
}
uint32_t UfFind(std::vector<uint32_t>& p, uint32_t x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
int CutToSquare(std::vector<uint8_t>& raw, const Area& a) {
    BchFile bf;
    std::memset(&bf, 0, sizeof bf);
    if (bch_load(&bf, raw.data(), raw.size()) != 0) { std::fprintf(stderr, "albw: neighbours: %s: %s\n", a.model.c_str(), bf.error); bch_free(&bf); return -1; }
    int dropped = 0;
    static const bool keep_water = [] { const char* e = std::getenv("PWR_ALBW_NEIGHBOUR_WATER"); return !e || *e != '0'; }();   // (a test: 0: water cut like the rest)
    constexpr float kPieceMax = 8.f;
    for (int mi = 0; mi < bf.model_count; mi++) {
        const BchModel* md = &bf.models[mi];
        std::vector<float> bones(static_cast<size_t>(md->bone_count + 1) * 12);
        bch_bone_world(md, reinterpret_cast<float(*)[12]>(bones.data()));
        for (int k = 0; k < md->mesh_count; k++) {
            const BchMesh* m = &md->meshes[k];
            const BchAttrib* pa = bch_mesh_attr(m, BCH_ATTR_POSITION);
            const uint32_t nv = m->vertex_count;
            if (!pa || !nv) continue;
            std::vector<float> vx, vy, vz, box(static_cast<size_t>(nv) * 4);
            std::vector<uint32_t> par(nv);
            const bool water = IsWater(md, m), skinned = MeshPoints(md, m, pa, bones, vx, vy, vz);
            for (uint32_t i = 0; i < nv; i++) par[i] = i;
            const auto index = [&](const BchSubMesh* sm, uint32_t e) {
                const uint8_t* ix = raw.data() + (sm->indices - bf.data);
                const uint32_t v = sm->index_16bit ? static_cast<uint32_t>(ix[2 * e] | ix[2 * e + 1] << 8) : ix[e];
                return v < nv ? v : 0u;
            };
            for (int si = 0; si < m->submesh_count; si++) {   // the pieces: each triangle's vertices joined
                const BchSubMesh* sm = &m->submeshes[si];
                if (sm->primitive != 0) continue;
                for (uint32_t t = 0; t + 2 < sm->index_count; t += 3) {
                    const uint32_t r0 = UfFind(par, index(sm, t)), r1 = UfFind(par, index(sm, t + 1));
                    par[r1] = r0;
                    par[UfFind(par, index(sm, t + 2))] = r0;
                }
            }
            for (uint32_t i = 0; i < nv; i++) { box[4 * i] = box[4 * i + 2] = 1e30f; box[4 * i + 1] = box[4 * i + 3] = -1e30f; }
            for (uint32_t i = 0; i < nv; i++) {
                float* b = &box[4 * static_cast<size_t>(UfFind(par, i))];
                b[0] = std::min(b[0], vx[i]); b[1] = std::max(b[1], vx[i]);
                b[2] = std::min(b[2], vz[i]); b[3] = std::max(b[3], vz[i]);
            }
            {   // small pieces that touch, joined: a tree's crown is in parts with the same points at their seams and no
                // vertex shared, and each kept or dropped by its own middle, slivers of it lay over the trees at the edge (#9)
                std::map<std::array<int32_t, 3>, uint32_t> at;
                for (uint32_t i = 0; i < nv; i++) {
                    uint32_t a1 = UfFind(par, i);
                    const std::array<int32_t, 3> key{static_cast<int32_t>(std::lround(vx[i] * 64.f)), static_cast<int32_t>(std::lround(vy[i] * 64.f)),
                                                     static_cast<int32_t>(std::lround(vz[i] * 64.f))};
                    const auto [it, first] = at.try_emplace(key, i);
                    if (first) continue;
                    const uint32_t b1 = UfFind(par, it->second);
                    if (a1 == b1) continue;
                    float *ba = &box[4 * static_cast<size_t>(a1)], *bb = &box[4 * static_cast<size_t>(b1)];
                    const float u[4] = {std::min(ba[0], bb[0]), std::max(ba[1], bb[1]), std::min(ba[2], bb[2]), std::max(ba[3], bb[3])};
                    if (u[1] - u[0] > kPieceMax || u[3] - u[2] > kPieceMax) continue;   // (the ground, a row of trees: as they are)
                    par[a1] = b1;
                    std::copy(u, u + 4, bb);
                }
            }
            std::vector<uint8_t> big(nv, 0), whole(nv, 0);   // (whole: water the area beside lacks, left as it is)
            for (int si = 0; si < m->submesh_count; si++) {
                const BchSubMesh* sm = &m->submeshes[si];
                if (sm->primitive != 0) continue;
                uint8_t* ix = raw.data() + (sm->indices - bf.data);
                for (uint32_t t = 0; t + 2 < sm->index_count; t += 3) {
                    const uint32_t v[3] = {index(sm, t), index(sm, t + 1), index(sm, t + 2)};
                    const Tri tri{vx[v[0]] + a.x, vy[v[0]], vz[v[0]] + a.z, vx[v[1]] + a.x, vy[v[1]], vz[v[1]] + a.z, vx[v[2]] + a.x, vy[v[2]], vz[v[2]] + a.z};
                    if (keep_water && std::max({std::fabs(vx[v[0]]) - a.hx, std::fabs(vx[v[1]]) - a.hx, std::fabs(vx[v[2]]) - a.hx,
                                                std::fabs(vz[v[0]]) - a.hz, std::fabs(vz[v[1]]) - a.hz, std::fabs(vz[v[2]]) - a.hz}) > .05f && WaterNeeded(areas, a, tri, nullptr, !water)) {
                        whole[v[0]] = whole[v[1]] = whole[v[2]] = 1;
                        continue;
                    }
                    const float* b = &box[4 * static_cast<size_t>(UfFind(par, v[0]))];
                    float cx, cz;
                    if (b[1] - b[0] <= kPieceMax && b[3] - b[2] <= kPieceMax) { cx = (b[0] + b[1]) / 2; cz = (b[2] + b[3]) / 2; }
                    else {
                        const float tx[3] = {vx[v[0]], vx[v[1]], vx[v[2]]}, tz[3] = {vz[v[0]], vz[v[1]], vz[v[2]]};
                        big[v[0]] = big[v[1]] = big[v[2]] = 1;
                        cx = cz = TriOverlaps(tx, tz, a.hx, a.hz) ? 0.f : 1e30f;
                    }
                    if (cx >= -a.hx && cx <= a.hx && cz >= -a.hz && cz <= a.hz) continue;
                    for (uint32_t c = 1; c < 3; c++) {
                        const uint32_t e = t + c;
                        if (sm->index_16bit) { ix[2 * e] = static_cast<uint8_t>(v[0]); ix[2 * e + 1] = static_cast<uint8_t>(v[0] >> 8); }
                        else ix[e] = static_cast<uint8_t>(v[0]);
                    }
                    dropped++;
                }
            }
            if (!pa->fixed && !skinned && m->vertices && pa->scale != 0) {   // the ground's vertices past the square onto its edge
                uint8_t* vb = raw.data() + (m->vertices - bf.data);
                for (uint32_t i = 0; i < nv; i++) {
                    if (!big[i] || whole[i]) continue;
                    float p[4];
                    bch_vertex_attr(m, pa, i, p);
                    const float lim[3] = {a.hx, 0, a.hz};
                    for (int c = 0; c < 3 && c < pa->components; c += 2) {
                        const float w = p[c] + m->position_offset[c];
                        if (w >= -lim[c] && w <= lim[c]) continue;
                        const float edge = (w > 0 ? lim[c] : -lim[c]) - m->position_offset[c];
                        float r = edge / pa->scale;
                        r = w > 0 ? std::floor(r) : std::ceil(r);
                        uint8_t* q = vb + static_cast<size_t>(i) * m->stride + pa->offset;
                        switch (pa->type) {
                        case BCH_TYPE_S8: reinterpret_cast<int8_t*>(q)[c] = static_cast<int8_t>(r); break;
                        case BCH_TYPE_U8: q[c] = static_cast<uint8_t>(r); break;
                        case BCH_TYPE_S16: { const int16_t v16 = static_cast<int16_t>(r); std::memcpy(q + 2 * c, &v16, 2); break; }
                        default: { const float f = edge / pa->scale; std::memcpy(q + 4 * c, &f, 4); break; }
                        }
                    }
                }
            }
        }
    }
    bch_free(&bf);
    return dropped;
}

// What the game culls a mesh by: boxes (middle, half its size: six floats) one after another, the whole mesh's, then those of
// its halves, their halves and so on down to its parts' (2 x parts - 1 in all). Found by what the points say they are: where
// the first is, and each part's. False when they are not there
struct Boxes { size_t first = 0; std::vector<size_t> part; };
bool FindBoxes(const std::vector<uint8_t>& raw, const BchFile& bf, const BchMesh* m, Boxes& out) {
    using Box = std::array<float, 6>;
    const BchAttrib* pa = bch_mesh_attr(m, BCH_ATTR_POSITION);
    const size_t parts = static_cast<size_t>(m->submesh_count);
    std::vector<Box> want(parts + 1, Box{1e30f, 1e30f, 1e30f, -1e30f, -1e30f, -1e30f});   // (least and most; the last: the whole)
    for (size_t s = 0; s < parts; s++) {
        const uint8_t* ix = raw.data() + (m->submeshes[s].indices - bf.data);
        for (uint32_t e = 0; e < m->submeshes[s].index_count; e++) {
            float p[4];
            bch_vertex_attr(m, pa, m->submeshes[s].index_16bit ? static_cast<uint32_t>(ix[2 * e] | ix[2 * e + 1] << 8) : ix[e], p);
            for (const size_t w : {s, parts})
                for (int c = 0; c < 3; c++) { want[w][c] = std::min(want[w][c], p[c]); want[w][3 + c] = std::max(want[w][3 + c], p[c]); }
        }
    }
    const size_t nodes = 2 * parts - 1;
    const auto is = [&](size_t at, const Box& w) {
        float b[6];
        std::memcpy(b, &raw[at], 24);
        bool ok = true;
        for (int c = 0; c < 3; c++) ok = ok && std::fabs(b[c] - (w[c] + w[3 + c]) / 2) < .01f && std::fabs(b[3 + c] - (w[3 + c] - w[c]) / 2) < .01f;
        return ok;
    };
    for (size_t at = 0; at + nodes * 24 <= raw.size(); at += 4) {
        if (!is(at, want[parts])) continue;
        out.first = at;
        out.part.clear();
        for (size_t k = 0; k < nodes && out.part.size() < parts; k++)   // (the parts' in their order)
            if (is(at + k * 24, want[out.part.size()])) out.part.push_back(at + k * 24);
        if (out.part.size() == parts) return true;
    }
    return false;
}
// A wood out of its area's land: the points and triangles there are written over, as many as fit, the rest shut. The land's
// ground (grass: places, texture places, colors) becomes the square, the color as under trees but in the clearing; the trees'
// mesh, the one with the most points, the one tree on each of its places. The trees made, or -1
int MakeWood(std::vector<uint8_t>& raw, const Area& a) {
    const Wood& w = kWoods[a.wood];
    BchFile bf;
    std::memset(&bf, 0, sizeof bf);
    if (bch_load(&bf, raw.data(), raw.size()) != 0 || bf.model_count < 1) { bch_free(&bf); return -1; }
    const BchModel* md = &bf.models[0];
    const BchMesh *trees = nullptr, *grass = nullptr;
    const auto plain = [](const BchMesh* m, uint32_t stride) {   // (places as three floats, as they are)
        const BchAttrib* p = bch_mesh_attr(m, BCH_ATTR_POSITION);
        bool ok = p && !p->fixed && p->type == BCH_TYPE_F32 && p->components == 3 && p->scale == 1.f && p->offset == 0 && m->stride == stride && m->vertices;
        for (int c = 0; c < 3; c++) ok = ok && m->position_offset[c] == 0.f;
        for (int s = 0; s < m->submesh_count; s++) ok = ok && m->submeshes[s].primitive == 0 && m->submeshes[s].skinning == 0;
        return ok;
    };
    for (int k = 0; k < md->mesh_count; k++) {
        const BchMesh* m = &md->meshes[k];
        if (!trees || m->vertex_count > trees->vertex_count) trees = m;
        const char* name = m->material < md->material_count ? md->materials[m->material].name : nullptr;
        if (name && !std::strcmp(name, "m_o_grassA")) grass = m;
    }
    const BchAttrib* color = grass ? bch_mesh_attr(grass, BCH_ATTR_COLOR) : nullptr;
    const BchAttrib* uv = grass ? bch_mesh_attr(grass, BCH_ATTR_TEXCOORD0) : nullptr;
    const bool known = trees && grass && trees != grass && plain(trees, 32) && plain(grass, 28) && grass->vertex_count >= 12 && color && !color->fixed &&
                       color->type == BCH_TYPE_U8 && uv && !uv->fixed && uv->type == BCH_TYPE_F32 && uv->scale == 1.f;
    if (!known) { std::fprintf(stderr, "albw: neighbours: %s's land is not made as expected: no forest from it\n", a.archive.c_str()); bch_free(&bf); return -1; }
    const auto index = [&](const BchSubMesh* sm, uint32_t e) {
        const uint8_t* ix = raw.data() + (sm->indices - bf.data);
        return sm->index_16bit ? static_cast<uint32_t>(ix[2 * e] | ix[2 * e + 1] << 8) : static_cast<uint32_t>(ix[e]);
    };
    const auto set_index = [&](const BchSubMesh* sm, uint32_t e, uint32_t v) {
        uint8_t* ix = raw.data() + (sm->indices - bf.data);
        if (sm->index_16bit) { ix[2 * e] = static_cast<uint8_t>(v); ix[2 * e + 1] = static_cast<uint8_t>(v >> 8); } else ix[e] = static_cast<uint8_t>(v);
    };
    // the one tree: the pieces (triangles with corners at the same places) about its middle
    const uint32_t nv = trees->vertex_count, st = trees->stride;
    uint8_t* tv = raw.data() + (trees->vertices - bf.data);
    const auto at = [&](uint32_t v) { std::array<float, 3> p; std::memcpy(p.data(), tv + static_cast<size_t>(v) * st, 12); return p; };
    std::vector<uint32_t> par(nv);
    std::map<std::array<int32_t, 3>, uint32_t> places;
    for (uint32_t i = 0; i < nv; i++) {
        const auto p = at(i);
        par[i] = places.try_emplace({static_cast<int32_t>(std::lround(p[0] * 64.f)), static_cast<int32_t>(std::lround(p[1] * 64.f)), static_cast<int32_t>(std::lround(p[2] * 64.f))}, i).first->second;
    }
    uint32_t room = 0;   // (triangles)
    for (int s = 0; s < trees->submesh_count; s++) {
        const BchSubMesh* sm = &trees->submeshes[s];
        room += sm->index_count / 3;
        for (uint32_t e = 0; e + 2 < sm->index_count; e += 3) {
            if (index(sm, e) >= nv || index(sm, e + 1) >= nv || index(sm, e + 2) >= nv) { bch_free(&bf); return -1; }
            const uint32_t r0 = UfFind(par, index(sm, e));
            par[UfFind(par, index(sm, e + 1))] = r0;
            par[UfFind(par, index(sm, e + 2))] = r0;
        }
    }
    std::vector<std::array<float, 4>> box(nv, {1e30f, -1e30f, 1e30f, -1e30f});
    for (uint32_t i = 0; i < nv; i++) {
        const auto p = at(i);
        auto& b = box[UfFind(par, i)];
        b = {std::min(b[0], p[0]), std::max(b[1], p[0]), std::min(b[2], p[2]), std::max(b[3], p[2])};
    }
    const auto of_tree = [&](uint32_t v) {
        const auto& b = box[UfFind(par, v)];
        return std::hypot((b[0] + b[1]) / 2 - kWoodTreeX, (b[2] + b[3]) / 2 - kWoodTreeZ) < 1.75f && b[0] > kWoodTreeX - 2.75f && b[1] < kWoodTreeX + 2.75f &&
               b[2] > kWoodTreeZ - 2.75f && b[3] < kWoodTreeZ + 2.75f;
    };
    std::vector<uint8_t> points;                  // (its points' bytes, and its triangles by them)
    std::vector<uint32_t> tris;
    std::map<uint32_t, uint32_t> mine;
    for (int s = 0; s < trees->submesh_count; s++)
        for (uint32_t e = 0; e < trees->submeshes[s].index_count / 3 * 3; e++) {
            const uint32_t v = index(&trees->submeshes[s], e);
            if (!of_tree(v)) continue;            // (a triangle's corners are of one piece: all three or none)
            const auto [it, first] = mine.try_emplace(v, static_cast<uint32_t>(mine.size()));
            if (first) points.insert(points.end(), tv + static_cast<size_t>(v) * st, tv + static_cast<size_t>(v + 1) * st);
            tris.push_back(it->second);
        }
    const uint32_t np = static_cast<uint32_t>(mine.size()), nt = static_cast<uint32_t>(tris.size()) / 3;
    if (nt < 100 || nt > 400) { std::fprintf(stderr, "albw: neighbours: %s: the tree is not where it was (%u triangles): no forest from it\n", a.archive.c_str(), nt); bch_free(&bf); return -1; }
    // where they stand, those nearest the land Link walks first (there may be more than fit)
    std::vector<std::array<float, 3>> stand;
    for (int j = -60; j <= 60; j++) {
        const float z = w.tz + 3.f * static_cast<float>(j);
        if (z < w.z0 || z >= w.z1 || (z > w.gap0 && z < w.gap1)) continue;
        for (int i = -60; i <= 60; i++) {
            const float x = w.tx + 3.f * static_cast<float>(i) + (j & 1 ? 1.5f : 0.f);
            if (x >= w.x0 && x < w.x1) stand.push_back({std::hypot(std::max(-128.f - x, 0.f), std::max(-128.f - z, 0.f)), x - a.x, z - a.z});
        }
    }
    std::stable_sort(stand.begin(), stand.end(), [](const auto& p, const auto& q) { return p[0] < q[0]; });
    const uint32_t n = std::min<uint32_t>(static_cast<uint32_t>(stand.size()), std::min(nv / np, room / nt));
    std::sort(stand.begin(), stand.begin() + n, [](const auto& p, const auto& q) { return p[2] != q[2] ? p[2] < q[2] : p[1] < q[1]; });   // (by rows: a part's trees side by side)
    Boxes tb, gb;
    if (!FindBoxes(raw, bf, trees, tb) || !FindBoxes(raw, bf, grass, gb)) {
        std::fprintf(stderr, "albw: neighbours: %s: what its land is culled by was not found: no forest from it\n", a.archive.c_str());
        bch_free(&bf);
        return -1;
    }
    const float all[6] = {0.f, kWoodGround + 2.f, 0.f, a.hx + 2.f, 2.1f, a.hz + 2.f};
    for (size_t k = 0; k < tb.part.size() * 2 - 1; k++) std::memcpy(&raw[tb.first + k * 24], all, 24);
    for (size_t k = 0; k < gb.part.size() * 2 - 1; k++) std::memcpy(&raw[gb.first + k * 24], all, 24);
    for (uint32_t k = 0; k < n; k++)
        for (uint32_t i = 0; i < np; i++) {
            uint8_t* q = tv + static_cast<size_t>(k * np + i) * st;
            std::memcpy(q, &points[static_cast<size_t>(i) * st], st);
            float p[3];
            std::memcpy(p, q, 12);
            p[0] += stand[k][1] - kWoodTreeX; p[2] += stand[k][2] - kWoodTreeZ;
            std::memcpy(q, p, 12);
        }
    uint32_t put = 0;
    for (int s = 0; s < trees->submesh_count; s++) {
        const uint32_t from = put / nt;
        for (uint32_t e = 0; e + 2 < trees->submeshes[s].index_count; e += 3, put++)
            for (uint32_t c = 0; c < 3; c++) set_index(&trees->submeshes[s], e + c, put < n * nt ? put / nt * np + tris[put % nt * 3 + c] : 0u);
        float lo[2] = {1e30f, 1e30f}, hi[2] = {-1e30f, -1e30f};   // the part's own box: about its trees (one with none: out of every view)
        for (uint32_t k = from; k < n && k * nt < put; k++)
            for (int c = 0; c < 2; c++) { lo[c] = std::min(lo[c], stand[k][1 + c]); hi[c] = std::max(hi[c], stand[k][1 + c]); }
        const bool any = lo[0] <= hi[0];
        const float own[6] = {any ? (lo[0] + hi[0]) / 2 : 0.f, any ? kWoodGround + 2.f : -1000.f, any ? (lo[1] + hi[1]) / 2 : 0.f,
                              any ? (hi[0] - lo[0]) / 2 + 2.f : 0.f, any ? 2.1f : 0.f, any ? (hi[1] - lo[1]) / 2 + 2.f : 0.f};
        std::memcpy(&raw[tb.part[static_cast<size_t>(s)]], own, 24);
    }
    // the ground: a strip from side to side, its points by twos at these z
    struct Edge { float z; uint8_t light; };
    constexpr uint8_t kUnder = 102;   // (the game's own under its trees)
    std::vector<Edge> edges{{w.z0, kUnder}, {w.z1, kUnder}};
    if (w.gap1 != w.gap0) edges = {{w.z0, kUnder}, {w.gap0 - .5f, kUnder}, {w.gap0 + .5f, 255}, {w.gap1 + .5f, 255}, {w.gap1 + 1.5f, kUnder}, {w.z1, kUnder}};
    uint8_t* gv = raw.data() + (grass->vertices - bf.data);
    for (size_t i = 0; i < edges.size() * 2; i++) {
        const float x = i & 1 ? w.x1 : w.x0, z = edges[i / 2].z;
        const float p[3] = {x - a.x, kWoodGround, z - a.z}, q[2] = {x * .5f, z * -.5f};   // (its texture's places, as the areas have them)
        uint8_t* v = gv + i * grass->stride;
        std::memcpy(v, p, 12);
        std::memcpy(v + uv->offset, q, 8);
        std::memset(v + color->offset, edges[i / 2].light, 3);
        v[color->offset + 3] = 255;
    }
    for (int k = 0; k < md->mesh_count; k++) {
        const BchMesh* m = &md->meshes[k];
        if (m == trees) continue;
        uint32_t quad = 0;
        for (int s = 0; s < m->submesh_count; s++)
            for (uint32_t e = 0; e + 2 < m->submeshes[s].index_count; e += 3, quad++) {
                static constexpr uint8_t kCorners[2][3] = {{0, 2, 3}, {0, 3, 1}};
                const bool on = m == grass && quad < (edges.size() - 1) * 2;
                for (uint32_t c = 0; c < 3; c++) set_index(&m->submeshes[s], e + c, on ? quad / 2 * 2 + kCorners[quad & 1][c] : 0u);
            }
    }
    bch_free(&bf);
    return static_cast<int>(n);
}

double Ms() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
// an area's terrain bytes, cut (a worker thread: Prepare); empty when they cannot be read
struct Prepared { std::vector<uint8_t> bch; int dropped = 0; double ms = 0; uint32_t trees = 0, trees_end = 0, water[4] = {}; };   // (trees, water: where their points are in it)
void FindTrees(Prepared& p) {
    BchFile bf;
    std::memset(&bf, 0, sizeof bf);
    if (bch_load(&bf, p.bch.data(), p.bch.size()) == 0 && bf.model_count > 0)
        for (int k = 0; k < bf.models[0].mesh_count; k++) {
            const BchMesh* m = &bf.models[0].meshes[k];
            const char* name = m->material < bf.models[0].material_count ? bf.models[0].materials[m->material].name : nullptr;
            if (m->vertices && IsWater(&bf.models[0], m)) {
                uint32_t* const w = p.water[1] ? &p.water[2] : &p.water[0];
                w[0] = static_cast<uint32_t>(m->vertices - bf.data);
                w[1] = w[0] + m->vertex_count * m->stride;
            }
            if (!name || !m->vertices || (std::strcmp(name, "m_o_TreeLight") && std::strcmp(name, "m_u_TreeDark"))) continue;
            p.trees = static_cast<uint32_t>(m->vertices - bf.data);
            p.trees_end = p.trees + m->vertex_count * m->stride;
        }
    bch_free(&bf);
}
Prepared ReadTerrain(const Area& a) {
    Prepared r;
    const double t0 = Ms();
    // World/MapActor/<model>.bch from Archive/<area>.szs
    const std::vector<uint8_t> szs = RomFile("Archive/" + a.archive + ".szs");
    const std::vector<uint8_t> arc = Yaz0(szs.data(), szs.size());
    std::map<uint32_t, std::pair<uint32_t, uint32_t>> files;
    uint32_t key = 0;
    if (!Sarc(arc, files, key)) return r;
    const auto f = files.find(SarcHash("World/MapActor/" + a.model + ".bch", key));
    if (f == files.end()) return r;
    r.bch.assign(arc.begin() + f->second.first, arc.begin() + f->second.second);
    static const bool uncut = [] { const char* e = std::getenv("PWR_ALBW_NEIGHBOUR_CUT"); return e && *e == '0'; }();
    if (a.wood >= 0) {
        r.dropped = MakeWood(r.bch, a);
        if (r.dropped < 0) r.bch.clear();
    } else r.dropped = uncut ? 0 : CutToSquare(r.bch, a);
    if (!r.bch.empty()) FindTrees(r);
    r.ms = Ms() - t0;
    return r;
}

// what an area's land of n bytes takes: the file, what the game makes of it beside it (its commands, materials and culling)
uint32_t HeapSize(uint32_t n) { return (n + n / 4 + 0x80000u + 0xFFFFu) & ~0xFFFFu; }

bool SlotLoad(const CPU& at, int i, int ai, const Area& a, const Prepared& p) {
    if (p.bch.empty()) return false;
    const std::vector<uint8_t>& bch = p.bch;
    const uint32_t n = static_cast<uint32_t>(bch.size());
    const int dropped = p.dropped;
    const double t1 = Ms();
    const uint32_t size = HeapSize(n), place = FindPlace(size);
    if (!place) { std::fprintf(stderr, "albw: neighbours: no room for %s's land (%u bytes)\n", a.archive.c_str(), n); return false; }
    uint32_t scratch = kScratch;
    const uint32_t heap = Call(at, kExpHeapCreate, place, size, PutString(scratch, "NeighbourTerrain"), 0);
    if (!heap) return false;
    SlotRec s;
    s.area = ai; s.place = place; s.size = size; s.heap = heap;
    WriteSlot(i, s);
    const uint32_t mgr = rd32(kHeapMgr);
    const uint32_t prev = Call(at, kSetCurrentHeap, mgr, heap);
    const uint32_t data = Call(at, kNew, n, heap, 0x80);
    const uint32_t res = data ? Call(at, kNewBchResource, 0, heap, 4) : 0;
    uint32_t model = 0;
    if (res) {
        std::memcpy(g_mem + data, bch.data(), n);
        s.trees = data + p.trees; s.trees_end = data + p.trees_end;
        for (int k = 0; k < 4; k++) s.water[k] = p.water[k | 1] ? data + p.water[k] : 0;
        s.res = res;
        WriteSlot(i, s);
        wr32(res + RData, data);
        wr32(res + RSize, n);
        wr32(res + RBufSize, n);
        wr32(res + RFlags, rd32(res + RFlags) & ~1u);   // (the heap owns the bytes)
        VCall(at, res, 0x18, data, n, heap);            // doCreate_
        Call(at, kBchSetUp, res, heap);
        const uint32_t mres = Call(at, kModelResource, res, PutString(scratch, a.model));
        if (mres) {   // the ModelCreateArg MapField builds
            const uint32_t arg = (scratch + 15) & ~15u;
            std::memset(g_mem + arg, 0, 64);
            uint32_t es = arg + 64;
            const uint32_t empty = PutString(es, "");
            wr32(arg + 0x00, rd32(empty)); wr32(arg + 0x04, rd32(empty + 4));
            wr32(arg + 0x08, rd32(empty)); wr32(arg + 0x0C, rd32(empty + 4));
            wr32(arg + 0x10, mres);
            wr32(arg + 0x18, 1);
            for (uint32_t h = 0x20; h <= 0x2C; h += 4) wr32(arg + h, heap);
            g_mem[arg + 0x38] = 1;
            g_mem[arg + 0x39] = 0xC4;
            model = Call(at, kModelCreate, arg);
        }
    }
    if (model) {
        s.model = model;
        WriteSlot(i, s);
        wr32(model + MFlags, rd32(model + MFlags) | MFlagMapField);
        const float m[12] = {1, 0, 0, a.x, 0, 1, 0, a.wood >= 0 ? kWoods[a.wood].y - kWoodGround : 0.f, 0, 0, 1, a.z};
        std::memcpy(g_mem + model + MLocal, m, sizeof m);
        wr32(model + MFlags, rd32(model + MFlags) | MFlagDirty);
        Call(at, kWorldMatrix, model);
    }
    Call(at, kSetCurrentHeap, mgr, prev);
    if (!model) {
        std::fprintf(stderr, "albw: neighbours: %s: its %s failed\n", a.archive.c_str(), res ? "model" : "resource");
        SlotFree(at, i, "failed");
        return false;
    }
    if (dbg > 0 && a.wood >= 0) std::fprintf(stderr, "albw: neighbours: forest %d (%d trees) at %.0f %.0f; %.1f ms reading and making it (a worker), %.1f ms the game's set-up\n", a.wood, dropped, a.x, a.z, p.ms, Ms() - t1);
    else if (dbg > 0) std::fprintf(stderr, "albw: neighbours: %s loaded (%s, %u bytes) at %.0f %.0f, %d triangles past its %.0fx%.0f square cut; %.1f ms reading and cutting (a worker), %.1f ms the game's set-up; its heap %u KB, %u of them left\n", a.archive.c_str(), a.model.c_str(), n, a.x, a.z,
                              dropped, 2 * a.hx, 2 * a.hz, p.ms, Ms() - t1, size >> 10, kFreeSize && rt_has_code(kFreeSize) ? Call(at, kFreeSize, heap) >> 10 : 0u);
    return true;
}

void FreeAll(const CPU& at, const char* why) {
    for (int i = 0; i < kSlots; i++) if (ReadSlot(i).area >= 0) SlotFree(at, i, why);
}

std::map<int, unsigned> retry_at;   // an area that failed: not tried again before then

// the areas' bytes read and cut ahead on a worker thread, so the game's thread only makes the model (0.5-3 ms; the
// reading and cutting took 2-8 ms an area there)
std::mutex prep_lock;
std::condition_variable prep_cv;
std::deque<int> prep_queue;            // (prep_lock) areas asked for
std::set<int> prep_busy;               // (prep_lock) asked for or being read
std::map<int, Prepared> prepared;      // (prep_lock) read and cut
bool prep_started = false;
void PrepWorker() {
    for (;;) {
        int ai;
        {
            std::unique_lock<std::mutex> g(prep_lock);
            prep_cv.wait(g, [] { return !prep_queue.empty(); });
            ai = prep_queue.front();
            prep_queue.pop_front();
        }
        Area a;
        { std::lock_guard<std::mutex> g(areas_lock); if (ai < 0 || ai >= static_cast<int>(areas.size())) continue; a = areas[ai]; }
        Prepared p = ReadTerrain(a);
        std::lock_guard<std::mutex> g(prep_lock);
        prepared[ai] = std::move(p);
        prep_busy.erase(ai);
    }
}
// area ai's bytes if read (taken), else asked for (false)
bool TakePrepared(int ai, Prepared& out) {
    std::lock_guard<std::mutex> g(prep_lock);
    if (!prep_started) { prep_started = true; std::thread(PrepWorker).detach(); }
    const auto it = prepared.find(ai);
    if (it != prepared.end()) { out = std::move(it->second); prepared.erase(it); return true; }
    if (!prep_busy.count(ai)) { prep_busy.insert(ai); prep_queue.push_back(ai); prep_cv.notify_one(); }
    return false;
}
// the bytes kept for areas no longer wanted are let go (a few kept: an area left and come back to)
void TrimPrepared(const std::vector<std::pair<float, int>>& wanted) {
    std::lock_guard<std::mutex> g(prep_lock);
    for (auto it = prepared.begin(); it != prepared.end();) {
        bool want = false;
        for (const auto& w : wanted) want |= w.second == it->first;
        it = want || prepared.size() <= 6 ? std::next(it) : prepared.erase(it);
    }
}

// Link is on Death Mountain (areas 3 and 4 of either world): its canyon, some 40 units down, goes on 17 units past the area's
// edge, and the land beside it, at Link's height, is nearer the camera: a flat piece of it lay over the canyon and the
// pipes across it (2026-12-22, #40). All of that land, its trees too, goes behind the canyon there (pica.c)
std::atomic<bool> deep{false};

// The land round the area in the light of the area's own land. The game gives its land a set of lights apart from the one
// for everything else (an actor's light type 1), and these models have no actor to ask: they kept the other set, which
// comes from another side, and lay brighter than the game's own land with a line where the two met.
void LightAsHere(const CPU& at) {
    static const bool can = [] { const char* e = std::getenv("PWR_ALBW_NEIGHBOUR_LIGHT"); return !(e && *e == '0') && rt_has_code(kLandLights) && rt_has_code(kSetLights); }();
    const uint32_t mgr = can && kLightMgr ? rd32(kLightMgr) : 0;
    if (mgr < 0x00100000u || !k_region_state(mgr)) return;
    const uint32_t which = Call(at, kLandLights, mgr) & 0xFFFFu;
    for (int i = 0; i < kSlots; i++)
        if (const SlotRec s = ReadSlot(i); s.area >= 0 && s.model && rd32(s.model + 0x15C) != which) Call(at, kSetLights, s.model, which, 0, 0);
}

// a slot's model drawn by the game, or not (a hidden one is off its list: no culling, no commands), and where in depth
void Show(const CPU& at, int i, bool on, bool close) {
    SlotRec s = ReadSlot(i);
    if (s.area < 0 || !s.model || ((s.hidden == 0) == on && (s.close != 0) == close)) return;
    if ((s.hidden == 0) != on) Call(at, kSetVisible, s.model, on);
    if (dbg > 1) std::fprintf(stderr, "albw: neighbours: frame %u: %s %s%s\n", frame_no, s.area < static_cast<int>(areas.size()) ? areas[s.area].archive.c_str() : "?", on ? "shown" : "hidden", close ? ", as close as the game's" : "");
    s.hidden = on ? 0 : 1;
    s.close = close ? 1 : 0;
    WriteSlot(i, s);
}

// The water an area lends the current one is drawn where it is, not behind the current one's river bed
void WaterNear(int i, int course, int scene) {
    SlotRec s = ReadSlot(i);
    if (s.area < 0 || s.area >= static_cast<int>(areas.size())) return;
    const Area& a = areas[s.area];
    const auto it = a.wood < 0 && a.course == course ? water_over.find({a.course, a.scene}) : water_over.end();
    const uint32_t near = it != water_over.end() && it->second.count(scene);
    if (s.water_near != near) { s.water_near = near; WriteSlot(i, s); }
}

int was_course = -1, was_scene = -1;   // the current area at the last frame
unsigned since = 0;                    // ... and since when it is

// The area beside becomes the current one, near the end of a frame whose picture is still to be recorded (the last one's
// commands are done: the game has just waited for them). The game's own land there has its first picture in this frame
void SwitchHook(CPU* c) {
    const uint32_t sm = c->r[0];
    if (rd32(kBlock) != kMagic || areas_state.load() != 2 || !rd16(sm + SmPreload)) return;
    const CPU at = *c;   // (no areas_lock, here and below: a hook on one of the game's functions, and FrameHook holds it across calls into the game)
    for (int i = 0; i < kSlots; i++) {
        const SlotRec s = ReadSlot(i);
        if (s.area < 0 || s.area >= static_cast<int>(areas.size())) continue;
        const Area& a = areas[s.area];
        const bool now = a.wood < 0 && a.course == static_cast<int8_t>(g_mem[sm + SmCourse]) && a.scene == static_cast<int32_t>(rd32(sm + SmScene));
        if (now) Show(at, i, true, true);
        else if (s.close) Show(at, i, true, false);
        WaterNear(i, static_cast<int8_t>(g_mem[sm + SmCourse]), static_cast<int32_t>(rd32(sm + SmScene)));
    }
}

// The simple models ("fld_o_1B_low") an area has of those beside it, for the 3DS's scroll: the game shows one unless Link is in
// that area or has just left it. They lay over the land drawn here, which goes behind whatever is the game's own: flowers south
// of the castle were not there with Link in the area below unless he had come from it, and the fence, flowers and a corner of the
// river were gone for a picture as he crossed back (measured with and without this, 2026-12-30). None where this file's stands.
// The game's loader asks too, on a thread of its own, with a lock of the game's held that FrameHook may be waiting for: with
// areas_lock taken here both stood still for good. The list of areas stays as it is once read, so nothing is locked.
void OtherAreaHook(CPU* c) {
    if (rd32(kBlock) != kMagic || areas_state.load() != 2) return;
    static const bool keep = std::getenv("PWR_ALBW_NEIGHBOUR_LOW") != nullptr;   // (a test: the simple models stay, as before)
    if (keep) return;
    const uint32_t info = c->r[1];
    if (info < 0x00100000u || !k_region_state(info)) return;
    const uint32_t chars = rd32(info + 8);          // (FieldAreaInfo::mName: part of its model's name)
    if (chars < 0x00100000u || !k_region_state(chars)) return;
    char name[33] = {};
    for (uint32_t k = 0; k < 32 && rd8(chars + k); k++) name[k] = static_cast<char>(rd8(chars + k));
    if (!name[0]) return;
    for (int i = 0; i < kSlots; i++) {
        const SlotRec s = ReadSlot(i);
        if (s.area < 0 || s.area >= static_cast<int>(areas.size()) || !s.model || s.hidden) continue;
        const Area& a = areas[s.area];
        if (a.wood >= 0 || a.course != was_course || a.model.find(name) == std::string::npos) continue;
        c->r[0] = 0;
        c->r[15] = c->r[14];
        return;
    }
}

void FrameHook(CPU* c) {
    frame_no++;
    k_frame_thread_note();   // (kernel.c: the log's late frames)
    albw_coop_frame(c);   // (coop.cpp: the other players' swords and shields go before their area does)
    static const bool off = [] { const char* e = std::getenv("PWR_ALBW_NEIGHBOURS"); return e && *e == '0'; }();
    if (dbg < 0) dbg = LogLevel();
    if (!Ready()) return;
    static unsigned loads = albw_state_loads(), loaded = 0u - 100u;   // (loaded: the frame a state was)
    const bool made = MoveOver(*c);
    if (loads != albw_state_loads()) { loads = albw_state_loads(); loaded = frame_no; if (made) CheckAfterLoad(); }
    if (!made) return;
    if (off) { FreeAll(*c, "off"); return; }   // (what a state still holds goes too)
    const CPU at = *c;
    // how far the view reaches past the 3DS's: the camera pulled back (Camera zoom below 1) and the view wider
    const float zoom = P::world_zoom.load(std::memory_order_relaxed);
    const float out = zoom > .05f && zoom < 1.f ? 1.f / zoom : 1.f;
    // ...and taller: a view narrower than its floor (16:10 with widescreen, 4:3 mode) keeps that width and shows more
    // above and below. Counted by its own aspect alone, a 16:10 view at zoom 1 (narrower than the 3DS's 5:3) took the land
    // away: the sky's blue along the view's top (#9, 2026-12-14, 1920x1200 an eye)
    const float aspect = P::view_aspect.load(std::memory_order_relaxed), floor_aspect = P::ViewFloor();
    const float wide = std::max(1.f, std::max(aspect, floor_aspect) / (400.f / 240.f));
    const float tall = aspect > .1f ? std::max(1.f, floor_aspect / aspect) : 1.f;
    const uint32_t sm = rd32(kSceneMgr), pd = rd32(kPlayerData);
    const bool have = sm >= 0x00100000u && k_region_state(sm) && pd >= 0x00100000u && k_region_state(pd);
    const int course = have ? static_cast<int8_t>(g_mem[sm + SmCourse]) : -1;
    const int pending = have ? static_cast<int8_t>(g_mem[sm + SmPending]) : 0;
    // Octoball Derby's batting (FieldDark38) is a field of its own, not in the world's layout, seen from behind the batter
    // with nothing round it but trees and the sky: Lorule Castle, the area north of the place it copies, stood in the middle
    // of it (2026-12-12, the user's zelda10.png, the 3DS's picture)
    const bool batting = have && course == 1 && static_cast<int32_t>(rd32(sm + SmScene)) == 37;
    const bool on = have && (course == 0 || course == 1) && pending == -1 && (out > 1.01f || wide > 1.01f || tall > 1.01f || P::seamless.load(std::memory_order_relaxed) || P::around.load(std::memory_order_relaxed)) && !batting &&
                    !P::original.load(std::memory_order_relaxed);
    if (dbg > 0 && frame_no % 600 == 1)
        std::fprintf(stderr, "albw: neighbours: frame %u: course %d scene %d pending %d, view %.2f x %.2f wide x %.2f tall, areas %d\n", frame_no, course,
                     have ? static_cast<int32_t>(rd32(sm + SmScene)) : -9, pending, out, wide, tall, areas_state.load());
    // leaving the area (through a door, with Irene, a minigame's): the land stays till the game's fade has hidden it. The game
    // takes the area down some 14 frames after the screen is black; taken away as soon as the change was pending, the land
    // round the area went to the sky's blue for the whole fade, and for a door's opening before it (2026-12-12)
    static unsigned leaving_since = 0;
    const bool leaving = have && (course == 0 || course == 1) && pending != -1 && !batting && !P::original.load(std::memory_order_relaxed);
    if (!leaving) leaving_since = frame_no;
    else if (pica_fade() < .95f && frame_no - leaving_since < 120) return;
    if (!on) { FreeAll(at, "off the overworld, a scene change, Octoball Derby, or the 3DS's view"); return; }
    if (areas_state.load() == 0 && !areas_state.exchange(1)) std::thread(ReadAreas).detach();
    if (areas_state.load() != 2) return;
    const uint32_t ppos = rd32(pd + 0x1C);
    if (ppos < 0x00100000u || !k_region_state(ppos)) return;
    float lx, ly, lz;
    std::memcpy(&lx, g_mem + ppos, 4);
    std::memcpy(&ly, g_mem + ppos + 4, 4);
    std::memcpy(&lz, g_mem + ppos + 8, 4);
    const int scene = static_cast<int32_t>(rd32(sm + SmScene));
    deep.store(scene == 2 || scene == 3, std::memory_order_relaxed);
    std::lock_guard<std::mutex> g(areas_lock);
    // A field of its own, not in its course's layout (FieldLight41-45, FieldDark38 Octoball Derby's batting, FieldDark41-43):
    // Link's place there is no place on the world map, and the land drawn round it was another part of the world's. In
    // the ending's bridge in the sky (FieldLight43) Hyrule's land stood as white heaps over Link along the view's bottom
    // (2026-12-16, the user's state).
    static int off_map_told = -1;
    if (!on_map.count({course, scene})) {
        if (off_map_told != course * 1000 + scene) {
            off_map_told = course * 1000 + scene;
            std::fprintf(stderr, "albw: neighbours: %s%d is a field of its own, not on the world map: no land drawn round it\n",
                         course ? "FieldDark" : "FieldLight", scene + 1);
        }
        FreeAll(at, "a field not on the world map");
        return;
    }
    off_map_told = -1;
    // the ground the camera sees: the middle of its view at Link's height, and half the view's size there (the game's
    // camera: 20 degrees up, 5:3). Not always about Link: the game holds it at the area's edges, and takes it elsewhere
    // in its scenes (Gulley calling Link back to the house, with the sky's blue at the view's left: #9)
    float cam[6], vx = lx, vz = lz, half_x = 0.f, half_z = 0.f;
    static unsigned cam_seen, cam_frame;
    if (const unsigned seen = albw_world_camera(cam); seen != cam_seen) { cam_seen = seen; cam_frame = frame_no; }
    if (cam_seen && frame_no - cam_frame < 10 && cam[4] > .5f && cam[1] > ly) {   // (one that looks down)
        const float d = (cam[1] - ly) / cam[4];
        if (d < 80.f) {
            vx = cam[0] - cam[3] * d;
            vz = cam[2] - cam[5] * d;
            half_z = d * .17633f * out * tall;             // (tan 10 degrees)
            half_x = half_z * (400.f / 240.f) * wide;
        }
    }
    if (half_x == 0.f && frame_no - loaded < 10) { LightAsHere(at); return; }   // (a state loaded, no picture of it yet: its areas stay)
    if (dbg > 0 && frame_no % 60 == 1) {
        std::fprintf(stderr, "albw: neighbours: Link %.1f %.1f %.1f, the view's middle %.1f %.1f, half %.1f x %.1f, scene %d; held:", lx, ly, lz, vx, vz, half_x, half_z, scene);
        for (int i = 0; i < kSlots; i++) if (const SlotRec s = ReadSlot(i); s.area >= 0 && s.area < static_cast<int>(areas.size()))
            std::fprintf(stderr, " %s%s%s(%.0f %.0f, %.0fx%.0f)", s.hidden ? "-" : "", areas[s.area].archive.c_str(), areas[s.area].wood >= 0 ? " wood" : "", areas[s.area].x, areas[s.area].z, 2 * areas[s.area].hx, 2 * areas[s.area].hz);
        std::fprintf(stderr, "; room to cull %d more\n", CullingRoom());
    }
    // since when this area is the current one: its own land here stays drawn with the game's for kOverlap frames
    if (course != was_course || scene != was_scene) { was_course = course; was_scene = scene; since = frame_no; }
    const bool fresh = frame_no - since < kOverlap;
    const Area* here = nullptr;
    for (const Area& a : areas) if (a.wood < 0 && a.course == course && a.scene == scene) here = &a;
    const bool around = here && P::around.load(std::memory_order_relaxed);
    // wanted and shown: this course's other areas whose square reaches into that view or about Link, with the land a little further
    // on (it is there before it shows), those nearest the view's middle first, at most kInView. With the areas around also,
    // hidden till then, those that touch the current one, and its own last
    const float reach_x = 16.f * out * wide * 1.15f, reach_z = 16.f * out * tall * 1.25f;
    constexpr float kAhead = 8.f;
    static const bool woods = [] { const char* e = std::getenv("PWR_ALBW_NEIGHBOUR_WOODS"); return !e || *e != '0'; }();
    std::vector<std::pair<float, int>> cand;
    std::set<int> shown;
    for (int i = 0; i < static_cast<int>(areas.size()); i++) {
        const Area& a = areas[i];
        const bool current = &a == here;
        if (a.course != course || (current && !around && !fresh) || (a.wood >= 0 && (!woods || (course == 0 && scene == 0)))) continue;   // (scene 0: the Lost Woods)
        const float dx = a.x - lx, dz = a.z - lz;
        const float ox = std::max(std::fabs(a.x - vx) - a.hx, 0.f), oz = std::max(std::fabs(a.z - vz) - a.hz, 0.f);   // from the view's middle to its square
        const bool in_view = half_x > 0.f && ox < half_x + kAhead && oz < half_z + kAhead;
        const bool reached = in_view || (std::fabs(dx) < reach_x + a.hx && std::fabs(dz) < reach_z + a.hz);
        const bool beside = around && std::fabs(a.x - here->x) < a.hx + here->hx + .5f && std::fabs(a.z - here->z) < a.hz + here->hz + .5f;
        if (!reached && !beside) continue;
        if (reached && (!current || fresh)) shown.insert(i);
        cand.push_back({ox * ox + oz * oz + (reached ? 0.f : 1e6f) + (current && !fresh ? 1e7f : 0.f), i});
    }
    std::sort(cand.begin(), cand.end());
    if (const size_t most = around ? kSlots : kInView + (fresh ? 1 : 0); cand.size() > most) cand.resize(most);
    // what is no longer wanted goes
    for (int i = 0; i < kSlots; i++) {
        const SlotRec s = ReadSlot(i);
        if (s.area < 0) continue;
        bool keep = s.area < static_cast<int>(areas.size());
        if (keep) { keep = false; for (const auto& w : cand) keep |= w.second == s.area; }
        if (!keep) SlotFree(at, i, "out of view");
    }
    for (int i = 0; i < kSlots; i++) if (const SlotRec s = ReadSlot(i); s.area >= 0) Show(at, i, shown.count(s.area) != 0, here && s.area == here - areas.data()), WaterNear(i, course, scene);
    // the nearest wanted area not loaded, one a frame, into a slot free for 3 frames (the game's last command list may
    // still read the bytes of one freed now). What does not show waits while the game is busy with a new area, and leaves
    // some of the game's room to cull for the game
    for (const auto& w : cand) {
        if (!shown.count(w.second) && (fresh || CullingRoom() < 12)) break;
        if (fresh && !around && &areas[w.second] == here) continue;   // (its land here is only kept)
        bool loaded = false;
        int free_i = -1;
        for (int i = 0; i < kSlots; i++) {
            const SlotRec s = ReadSlot(i);
            if (s.area == w.second) loaded = true;
            if (s.area < 0 && free_i < 0 && frame_no - s.freed_frame > 3) free_i = i;
        }
        if (loaded) continue;
        if (free_i < 0) break;
        if (retry_at.count(w.second) && frame_no < retry_at[w.second]) continue;
        Prepared p;
        if (!TakePrepared(w.second, p)) continue;   // (asked for: a later frame; the next nearest may be ready)
        if (!SlotLoad(at, free_i, w.second, areas[w.second], p)) retry_at[w.second] = frame_no + 600;
        else if (!shown.count(w.second)) Show(at, free_i, false, &areas[w.second] == here);
        break;
    }
    for (const auto& w : cand) { Prepared p; bool loaded = false; for (int i = 0; i < kSlots; i++) loaded |= ReadSlot(i).area == w.second;
        if (!loaded) { std::lock_guard<std::mutex> g2(prep_lock); if (!prepared.count(w.second) && !prep_busy.count(w.second)) { prep_busy.insert(w.second); prep_queue.push_back(w.second); prep_cv.notify_one(); } } }
    TrimPrepared(cand);
    LightAsHere(at);
}

// the main loop, entered once: its frame function (the framework's virtual +0x64) hooked
void MainLoopHook(CPU* c) {
    if (dbg < 0) dbg = LogLevel();
    static bool done = false;
    if (done) return;
    done = true;
    const uint32_t self = c->r[0], vt = self >= 0x00100000u && k_region_state(self) ? rd32(self) : 0;
    const uint32_t fn = vt ? rd32(vt + 0x64) : 0;
    if (!fn || !rt_has_code(fn) || !rt_add_call_hook(fn & ~1u, FrameHook))
        std::fprintf(stderr, "albw: neighbours: the game's frame function was not found (%08x): the view past the area stays as the game has it\n", fn);
    else if (dbg > 0) std::fprintf(stderr, "albw: neighbours: the game's frame: %06X\n", fn);
}

}  // namespace

// pica.c: a draw whose vertices are in the block (a neighbour's terrain): drawn behind the game's own. 2: its trees, drawn
// where they stand: one by the border leans over it, and behind the game's ground it was cut off there (#33); and the
// current area's land, still there for the game's own. 3: Link on Death Mountain, far behind (deep)
extern "C" int albw_neighbour_draw(uint32_t va) {
    if (va < kHeaps || va >= kHeapsEnd) return 0;
    if (deep.load(std::memory_order_relaxed)) return 3;
    if (rd32(kBlock) == kMagic)
        for (int i = 0; i < kSlots; i++)
            if (const SlotRec s = ReadSlot(i); va >= s.place && va < s.place + s.size) return s.close || (va >= s.trees && va < s.trees_end) || (s.water_near && ((va >= s.water[0] && va < s.water[1]) || (va >= s.water[2] && va < s.water[3]))) ? 2 : 1;
    return 1;
}

// seamless.cpp: an area of the map: its middle (x, z) and half its size
bool albw_area_square(int course, int scene, float out[4]) {
    if (areas_state.load() != 2) return false;   // (no lock: SwitchHook)
    if (!on_map.count({course, scene})) return false;
    for (const Area& a : areas)
        if (a.wood < 0 && a.course == course && a.scene == scene) { out[0] = a.x; out[1] = a.z; out[2] = a.hx; out[3] = a.hz; return true; }
    return false;
}
// ... whether another area of the map is at a place
bool albw_area_at(int course, int not_scene, float x, float z) {
    if (areas_state.load() != 2) return false;
    for (const Area& a : areas)
        if (a.wood < 0 && a.course == course && a.scene != not_scene && std::fabs(x - a.x) < a.hx && std::fabs(z - a.z) < a.hz) return true;
    return false;
}
// screen.cpp (at the start): the frame hook, where the game's code is as albw-native knows it
extern "C" void albw_neighbours_install(void) {
    for (const uint32_t pc : kCalls)
        if (!pc || !rt_has_code(pc)) {
            std::fprintf(stderr, "albw: neighbours: the game's code is not where albw-native has it (%06X): the view past the area stays as the game has it\n", pc);
            return;
        }
    if (kSwitch && rt_has_code(kSwitch)) rt_add_call_hook(kSwitch, SwitchHook);
    if (kOtherArea && rt_has_code(kOtherArea)) rt_add_call_hook(kOtherArea, OtherAreaHook);
    if (rt_add_call_hook(kMainLoop, MainLoopHook)) std::fprintf(stderr, "albw: neighbours: the terrain around the area drawn where the view reaches past it\n");
}
