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
// All the areas around (2026-12-30, the "Draw the areas around Link" option): every area whose square touches the current one's, and
// that area's own land, stay loaded, in the view or not (on the 3DS's map a small area has up to 8 round it, a large one 12),
// so that nothing has to be read when one comes into view or Link crosses into it. What the view does not reach is hidden
// from the game's renderer (ActorModel::setVisible), which then spends nothing on it. Each area's heap has the size its land
// needs, so that all of them fit in the block; with the option off, those the view reaches, as before.
// Over an area's edge its land here stays drawn with the game's own for kOverlap frames, a hair behind it. The game itself keeps
// a simple model of each area beside (fld_*_low), which it shows as soon as that area is neither the current one nor the
// one just left: it lay over the land here for a picture, and the fence south of the castle, the flowers and a corner of the
// river were gone. So those stay hidden where the land here is loaded (OtherAreaHook).
// What the cut at a square's edge would take but the area beside does not have stays whole: water and its bed (WaterNeeded) and
// trees (CrownNeeded). It was the simple models that filled those places.
// The game's own models win where both draw the same (pica_vk.c: a draw whose vertices are in the block is pushed back a hair
// in depth).
// The plants, rocks, pots, stakes and single trees of those areas (2026-12-30): seen across an edge only once Link was over it,
// they came up all at once. They are made here as their actors make them (the "Mass" actors: a model for each, at the places the
// area's stage file lists), but for the actor, and since 2026-12-31 those of a kind near each other are one model (Group), each
// leaning back from the camera about its own foot as the game's would (Lean). Those in the view are shown, while the area's own are not there: it is not
// the current area, nor the one just left, whose own stay until the game takes them away (its freeOldStage). What comes and goes
// with a flag of the game's is left out, as are people and enemies.
// What is in the view (2026-12-31): the camera's own view (Look) against what stands in each area, by columns of 8 units with
// their heights, and against each plant. By the rectangle on the ground the view covers, as before, 13 areas were drawn at Lorule
// Castle's south gate for the 9 in the picture. PWR_ALBW_NEIGHBOUR_SEEN=0: so again; PWR_ALBW_NEIGHBOUR_TURNS=n: what costs what (Frame).
// PWR_ALBW_NEIGHBOUR_THINGS=0: without the plants and rocks; PWR_ALBW_NEIGHBOUR_WALLS=0: no walls under the cut edges; PWR_ALBW_NEIGHBOUR_WOODS=0: without the forest;
// PWR_ALBW_NEIGHBOUR_ANIMS=0: their water and lights stand still; PWR_ALBW_NEIGHBOUR_BARE=0: cut at the edge also where the area beside has no land; PWR_ALBW_NEIGHBOURS=0: off; PWR_ALBW_NEIGHBOUR_LOG=1: what is wanted and loaded, each change (2: and what is shown and hidden).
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
#include <tuple>
#include <type_traits>
#include <vector>
#include "cpu.h"
#include "release.h"
#include "albw/presentation.h"
#include "living.h"
extern "C" {
#include "../third_party/albw-native/bch.h"
uint8_t* albw_romfs_file(const char* path, size_t* size);   // layered_fs.cpp (malloc'd)
uint32_t k_region_state(uint32_t addr);
void k_add_region(uint32_t base, uint32_t size, uint32_t perm, uint32_t state);
int k_region_list(uint32_t* base, uint32_t* size, uint32_t* state, int max);
unsigned albw_state_loads(void);   // state.c
void k_frame_thread_note(void);    // kernel.c
void albw_coop_frame(CPU* c);   // coop.cpp
bool albw_seamless_before(int* course, int* scene);   // seamless.cpp: the area left, while its things are still there
bool albw_seamless_plants_wait(void);                 // ... whether the plants of the area Link came into are still to be made
float pica_fade(void);             // pica.c: how far the game has faded the top screen to black
int albw_camera_view(float m[12], float* cot);   // screen.cpp: the world camera's axes and place, as last culled with, and the cotangent of half its height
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
constexpr GameAddr kMapMgr{0x0070C8E0u};           // *: MapMgr
constexpr GameAddr kAddAnim{0x004AD670u};          // MapMgr::addAnim(mgr, animation): its place in the list of those running
constexpr GameAddr kBindAnim{0x0013388Cu};         // AnimData::bind(animation, model): whether it moves any of the model's materials
constexpr GameAddr kApplyAnim{0x006901E4u};        // MapAnim::apply(running animation, model)
constexpr GameAddr kSlitMeshes{0x004D18B4u};       // switchSlitMeshes(model): the cracks in its walls shown or not, by kSlitsOn
constexpr GameAddr kSlitsOn{0x00709C38u};          // u8: whether Link can go into cracks yet
constexpr uint32_t kSharedRes = 0x7728, kAnimCount = 0x7730, kAnimMax = 0x7734, kAnimList = 0x7738, kAnimSize = 0x1C;   // MapMgr: the course's shared animations' file; those running
constexpr uint32_t kResAnims = 0xD4;               // ModelResource: how many animations, most, their list
constexpr GameAddr kLightMgr{0x0070BB18u};         // *: LightMgr
constexpr GameAddr kLandLights{0x00522DDCu};       // LightMgr::getSlot3Index(): the lights of the land where Link is
constexpr GameAddr kSetLights{0x004CE804u};        // ActorModel::setLightSet(model, which, 0, 0); +0x15C: the ones it has
constexpr GameAddr kSetVisible{0x004CF478u};       // ActorModel::setVisible(model, on)
constexpr GameAddr kSwitch{0x004EF7ECu};           // StageMgr::switchToPreloaded: over an edge, the area beside becomes the current one
constexpr GameAddr kOtherArea{0x005821DCu};        // MapMgr::isOtherFieldArea(mgr, area): whether a simple model of it is shown (MapField, the "_low" ones)
constexpr GameAddr kFreeOld{0x004EF004u};          // StageMgr::freeOldStage: the area left goes, with all its actors
constexpr GameAddr kActorMgr{0x00706E20u};         // *: ActorMgr: +0x3DBDC the profile an actor is being made from, +0x3DBE0 its id
constexpr GameAddr kProfiles{0x00727C28u};         // the actors' profiles, by actor id: +0x18 ActorShapeTable
constexpr GameAddr kHasShadow{0x0054DD54u}, kGetShadow{0x0054DD3Cu};   // ActorShapeTable::hasShadow, getShadow(table, i): +2 valid, +3 of the ground's kind
constexpr GameAddr kSetMesh{0x004CEA18u};          // ActorModel::setMeshVisible(model, on, mesh)
constexpr GameAddr kSetPriority{0x004CF230u};      // ActorModel::setPriority
constexpr GameAddr kMakeTilt{0x0051E5F8u};        // WorldRenderer::makeTiltMatrix(renderer, out, facing, s0, s1): how a model leans back from the camera
constexpr GameAddr kFreeSize{0x00580270u};         // ExpHeap::getFreeSize(heap)
constexpr GameAddr kCullingMgr{0x0070B928u};       // *: CullingMgr: the models whose parts are culled one by one, 48 at most
const GameAddr kCalls[] = {kMainLoop, kExpHeapCreate, kSetCurrentHeap, kNew, kNewBchResource, kBchSetUp, kModelResource, kModelCreate, kWorldMatrix, kSetVisible};
enum : uint32_t {
    SmCourse = 0x18, SmScene = 0x1C, SmPending = 0x48, SmPreload = 0x68,
    MLocal = 0x80, MFlags = 0x164, MFlagMapField = 0x90000, MFlagDirty = 0x40000000,
    MTilt = 0x134,   // (how far it leans back from the camera, and how much less facing away)
    RData = 0x14, RSize = 0x18, RBufSize = 0x1C, RFlags = 0x20,
};

// ---- the block: a header (magic, the slots), strings and arguments, then the slots' heaps ----
constexpr uint32_t kBlock = 0x18800000u, kBlockSize = 0x03800000u;   // (VA; the linear range ends at 0x1C000000)
constexpr uint32_t kMagic = 0x3254424Eu;                               // "NBT2": this layout
constexpr uint32_t kMagicOld = 0x5254424Eu, kMagicWait = 0x5754424Eu;   // "NBTR": the one before (MoveOver), "NBTW": its memory not used yet
constexpr int kSlots = 24, kInView = 8;                                // (kInView: at most, without the areas around)
constexpr uint32_t kScratch = kBlock + 0x1000u, kHeaps = kBlock + 0x10000u, kHeapsEnd = kBlock + kBlockSize;
constexpr unsigned kOverlap = 12;                                      // (frames of the game: .2 s)
// (in the block, little-endian as the game's.) place, size: its heap's part of the block. hidden: not drawn by the game.
// things: its plants' record (ThingsRec); own: the game's own plants of that area are there
struct SlotRec { int32_t area = -1; uint32_t place = 0, size = 0, heap = 0, res = 0, model = 0, freed_frame = 0, hidden = 0, things = 0, own = 0, shared = 0, anims = 0, slits = 0, spare[3] = {}; };
// ... in the slot's heap: how many groups of plants, how many plants, how many of the groups are made, kThingsNow, how far they
// lean (Lean::angle, front's x and z); then each group's resource, its model there, the model and whether it shows. (Before
// 2026-12-31 every plant had a model: files, plants, made, 0; the files' resources and models; then a plant's model and whether
// it shows: a state from then has those, RemakeOne)
constexpr uint32_t kThingsNow = 0x31505247u, kGroupHead = 32, kGroupSize = 16;   // "GRP1"
constexpr uint32_t kMaxFiles = 12, kThingHead = 16 + 8 * kMaxFiles;
uint32_t SlotAddr(int i) { return kBlock + 0x40u + static_cast<uint32_t>(i) * sizeof(SlotRec); }
SlotRec ReadSlot(int i) { SlotRec s; std::memcpy(static_cast<void*>(&s), g_mem + SlotAddr(i), sizeof s); return s; }
void WriteSlot(int i, const SlotRec& s) { std::memcpy(g_mem + SlotAddr(i), &s, sizeof s); }

// ---- the areas ----
struct Area { int course, scene; float x, z, hx, hz; std::string model, archive; int wood = -1; };   // (wood: kWoods' place, scene -1)
std::mutex areas_lock;
std::vector<Area> areas;                 // (areas_lock; as it is once read: areas_state 2)
// The plants and rocks of each area (course, scene), as its stage file lists them (ReadAreas; as they are once read)
struct Kind { int id, actor; const char* file; bool common; int hide; int priority; };   // (id: in the stage file; hide: a mesh not seen till it is cut or struck, -1; priority 0: as it is)
constexpr Kind kKinds[] = {
    {51, 316, "GrassLight", true, 0, 0x24},       {117, 317, "GrassDark", true, 0, 0x24},        {118, 319, "LawnLight", false, 0, 0},
    {119, 320, "LawnDark", false, 0, 0},          {69, 323, "RockSLight", true, -1, 0},          {248, 325, "RockSDark", true, -1, 0},
    {86, 324, "RockLLight", true, -1, 0},         {249, 326, "RockLDark", true, -1, 0},          {89, 327, "PotLight", true, -1, 0},
    {106, 331, "HammerStopLight", false, -1, 0x24}, {107, 332, "HammerStopDark", false, 1, 0x24}, {110, 333, "TreeLight", false, -1, 0x24},
    {111, 334, "TreeDark", false, -1, 0x24},      {251, 338, "TreeLight_Yellow", false, -1, 0x24}, {545, 339, "TreeDark_Yellow", false, -1, 0x24},
    {546, 340, "TreeDark_Red", false, -1, 0x24},
};
struct Thing { uint8_t kind, look; float x, y, z, ax, ay; };   // (look: grass has two; ax, ay: turned, in radians)
std::map<std::pair<int, int>, std::vector<Thing>> things;
// Those drawn as one model: those of one kind and look in each 16 x 16 units of an area. Each with a model of its own they were
// nearly all the areas around cost: at Lorule Castle's south gate 33 of them made 104 of a step's 621 draws, a tenth of the
// game's work on its models and 0.8 ms of the command lists (2026-12-31). The pots alone (their places are packed) (ReadAreas)
struct Group { int key; std::vector<int> of; };   // (key: kind * 2 + look; of: places in things)
std::map<std::pair<int, int>, std::vector<Group>> groups;
constexpr int kPot = 8;
// How far each kind reaches: the middle of its model's height and the way from there to its furthest corner (its file read: ReadTerrain)
std::atomic<float> kind_up[std::size(kKinds)], kind_reach[std::size(kKinds)];
// All that is in an area's land model, on the map: x, y, z from, x, y, z to (ReadAreas, in areas' order; as it is once read)
using Box = std::array<float, 6>;
std::vector<Box> boxes;
std::map<std::pair<int, int>, Box> land_boxes;
// ... and by columns of 8 units: a chasm in a corner (Lorule's go down to -59) is no reason to draw the whole area. With all of it first
constexpr float kColumn = 8.f;
std::vector<std::vector<Box>> columns;
std::map<std::pair<int, int>, std::map<std::pair<int, int>, std::pair<float, float>>> land_columns;
// The water of each area (course, scene), its triangles in the world (ReadAreas; as they are once read)
using Tri = std::array<float, 9>;
std::map<std::pair<int, int>, std::vector<Tri>> waters;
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
bool WaterNeeded(const std::vector<Area>& all, const Area& a, const Tri& t, bool bed) {
    constexpr float kDeep = 6.f;
    const auto own = waters.find({a.course, a.scene});
    if (own == waters.end() || own->second.empty()) return false;
    float size = 0.f;
    for (int c = 0; c < 3; c++) size = std::max({size, std::fabs(t[3 * c] - t[(3 * c + 3) % 9]), std::fabs(t[3 * c + 2] - t[(3 * c + 5) % 9])});
    const int n = std::clamp(static_cast<int>(size * 2.f), 3, 24);
    int past = 0, bare = 0;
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
            if (on >= 0 && !wet) bare++;
        }
    return past && bare * 2 > past;
}

uint32_t UfFind(std::vector<uint32_t>& p, uint32_t x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
constexpr float kPieceMax = 8.f;
// a mesh's pieces: which each point is of (UfFind), and at that one's place in box the piece's ground: x from, to, z from, to
void JoinPieces(const BchMesh* m, const std::vector<float>& vx, const std::vector<float>& vy, const std::vector<float>& vz, std::vector<uint32_t>& par, std::vector<float>& box) {
    const uint32_t nv = m->vertex_count;
    par.resize(nv);
    box.resize(static_cast<size_t>(nv) * 4);
    for (uint32_t i = 0; i < nv; i++) par[i] = i;
    const auto index = [&](const BchSubMesh* sm, uint32_t e) {
        const uint32_t v = sm->index_16bit ? static_cast<uint32_t>(sm->indices[2 * e] | sm->indices[2 * e + 1] << 8) : sm->indices[e];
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
}
// Where an area has no land in its own square, near its edge: behind a cliff, mostly. The area beside often goes on there, and
// the game shows that (its simple models are not cut): cut at the edge, there was sky. Rectangles on the map (2026-12-30)
struct Bare { float x0, x1, z0, z1; };
std::map<std::pair<int, int>, std::vector<Bare>> bares;
// Behind Death Mountain lie clouds over a plane ("m_sp_vr", see-through clouds "m_sp_vr_cloud"). Its area 5 has the clouds but no
// plane: area 4's reaches under them, and cut at the edge it left the sky's blue there (2026-12-31). 1: clouds, 2: the plane
std::map<std::pair<int, int>, int> behind;
int Behind(const BchModel* md, const BchMesh* m) {
    const std::string name = m->material < md->material_count && md->materials[m->material].name ? md->materials[m->material].name : "";
    return name == "m_sp_vr" ? 2 : name.find("sp_vr") != std::string::npos ? 1 : 0;
}
bool IsLand(const BchModel* md, const BchMesh* m) {   // (not the trees, the shadows, or what is seen behind Death Mountain)
    const std::string name = m->material < md->material_count && md->materials[m->material].name ? md->materials[m->material].name : "";
    return name.find("Tree") == std::string::npos && name.find("shadow") == std::string::npos && name.find("sp_vr") == std::string::npos;
}
void ReadBare(const std::vector<uint8_t>& raw, const Area& a) {
    constexpr float kCell = .5f, kDeepest = 17.f;
    const int nx = static_cast<int>(2 * a.hx / kCell), nz = static_cast<int>(2 * a.hz / kCell);
    std::vector<uint8_t> land(static_cast<size_t>(nx) * static_cast<size_t>(nz));
    BchFile bf;
    std::memset(&bf, 0, sizeof bf);
    if (bch_load(&bf, raw.data(), raw.size()) != 0) { bch_free(&bf); return; }
    for (int mi = 0; mi < bf.model_count; mi++) {
        const BchModel* md = &bf.models[mi];
        std::vector<float> bones(static_cast<size_t>(md->bone_count + 1) * 12), vx, vy, vz;
        bch_bone_world(md, reinterpret_cast<float(*)[12]>(bones.data()));
        for (int k = 0; k < md->mesh_count; k++) {
            const BchMesh* m = &md->meshes[k];
            const BchAttrib* pa = bch_mesh_attr(m, BCH_ATTR_POSITION);
            if (const int what = Behind(md, m)) behind[{a.course, a.scene}] |= what;
            if (!pa || !m->vertex_count) continue;
            MeshPoints(md, m, pa, bones, vx, vy, vz);
            Box& box = land_boxes.try_emplace({a.course, a.scene}, Box{1e9f, 1e9f, 1e9f, -1e9f, -1e9f, -1e9f}).first->second;
            for (uint32_t v = 0; v < m->vertex_count; v++) {
                const float at[3] = {vx[v] + a.x, vy[v], vz[v] + a.z};
                for (int q = 0; q < 3; q++) { box[q] = std::min(box[q], at[q]); box[q + 3] = std::max(box[q + 3], at[q]); }
            }
            auto& cols = land_columns[{a.course, a.scene}];
            for (int si = 0; si < m->submesh_count; si++) {
                const BchSubMesh* sm = &m->submeshes[si];
                const uint32_t step = sm->primitive == 0 ? 3 : 1;   // (a strip or a fan: any three in a row, and a fan's first with them)
                for (uint32_t t = 0; t + 2 < sm->index_count; t += step) {
                    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
                    for (int c = 0; c < (sm->primitive == 2 ? 4 : 3); c++) {
                        const uint32_t e = c == 3 ? 0 : t + static_cast<uint32_t>(c), v0 = sm->index_16bit ? static_cast<uint32_t>(sm->indices[2 * e] | sm->indices[2 * e + 1] << 8) : sm->indices[e];
                        const uint32_t v = v0 < m->vertex_count ? v0 : 0u;
                        const float at[3] = {vx[v] + a.x, vy[v], vz[v] + a.z};
                        for (int q = 0; q < 3; q++) { lo[q] = std::min(lo[q], at[q]); hi[q] = std::max(hi[q], at[q]); }
                    }
                    const auto cell = [](float v) { return static_cast<int>(std::floor(v / kColumn)); };
                    for (int i = cell(lo[0]); i <= cell(hi[0]); i++)
                        for (int j = cell(lo[2]); j <= cell(hi[2]); j++) {
                            auto& y = cols.try_emplace({i, j}, std::pair<float, float>{1e9f, -1e9f}).first->second;
                            y.first = std::min(y.first, lo[1]); y.second = std::max(y.second, hi[1]);
                        }
                }
            }
            if (!IsLand(md, m)) continue;
            for (int si = 0; si < m->submesh_count; si++) {
                const BchSubMesh* sm = &m->submeshes[si];
                if (sm->primitive != 0) continue;
                for (uint32_t t = 0; t + 2 < sm->index_count; t += 3) {
                    float x[3], z[3];
                    for (uint32_t c = 0; c < 3; c++) {
                        const uint32_t e = t + c, v0 = sm->index_16bit ? static_cast<uint32_t>(sm->indices[2 * e] | sm->indices[2 * e + 1] << 8) : sm->indices[e];
                        const uint32_t v = v0 < m->vertex_count ? v0 : 0u;
                        x[c] = (vx[v] + a.hx) / kCell - .5f; z[c] = (vz[v] + a.hz) / kCell - .5f;   // (whole numbers: the cells' middles)
                    }
                    const float d = (z[1] - z[2]) * (x[0] - x[2]) + (x[2] - x[1]) * (z[0] - z[2]);
                    if (std::fabs(d) < 1e-5f) continue;
                    const auto from = [](const float* v) { return std::max(0, static_cast<int>(std::ceil(std::min({v[0], v[1], v[2]}) - .05f))); };
                    const auto to = [](const float* v, int n) { return std::min(n - 1, static_cast<int>(std::floor(std::max({v[0], v[1], v[2]}) + .05f))); };
                    for (int j = from(z), j1 = to(z, nz); j <= j1; j++)
                        for (int i = from(x), i1 = to(x, nx); i <= i1; i++) {
                            const float px = static_cast<float>(i) - x[2], pz = static_cast<float>(j) - z[2];
                            const float u = ((z[1] - z[2]) * px + (x[2] - x[1]) * pz) / d, w = ((z[2] - z[0]) * px + (x[0] - x[2]) * pz) / d;
                            if (u >= -.02f && w >= -.02f && u + w <= 1.02f) land[static_cast<size_t>(j) * static_cast<size_t>(nx) + static_cast<size_t>(i)] = 1;
                        }
                }
            }
        }
    }
    bch_free(&bf);
    std::vector<Bare>& out = bares[{a.course, a.scene}];
    std::map<std::pair<int, int>, size_t> open;   // (runs of the row before, by where they begin and end: one that goes on makes its rectangle longer)
    for (int j = 0; j < nz; j++) {
        std::map<std::pair<int, int>, size_t> next;
        const float z0 = a.z - a.hz + static_cast<float>(j) * kCell, dz = std::min(z0 - (a.z - a.hz), a.z + a.hz - z0);
        for (int i = 0; i < nx;) {
            const auto bare = [&](int q) {
                const float dx = std::min(static_cast<float>(q), static_cast<float>(nx - 1 - q)) * kCell;
                return !land[static_cast<size_t>(j) * static_cast<size_t>(nx) + static_cast<size_t>(q)] && std::min(dx, dz) < kDeepest;
            };
            if (!bare(i)) { i++; continue; }
            int e = i;
            while (e < nx && bare(e)) e++;
            if (const auto it = open.find({i, e}); it != open.end()) { out[it->second].z1 += kCell; next[{i, e}] = it->second; }
            else { out.push_back({a.x - a.hx + static_cast<float>(i) * kCell, a.x - a.hx + static_cast<float>(e) * kCell, z0, z0 + kCell}); next[{i, e}] = out.size() - 1; }
            i = e;
        }
        open.swap(next);
    }
}
bool IsGround(const BchModel* md, const BchMesh* m) {   // (not the see-through edges laid over it)
    const std::string name = m->material < md->material_count && md->materials[m->material].name ? md->materials[m->material].name : "";
    return (name.find("cliff") != std::string::npos || name.find("ground") != std::string::npos || name.find("grass") != std::string::npos) &&
           name.find("alp") == std::string::npos && name.find("edge") == std::string::npos;
}
bool IsTrees(const BchModel* md, const BchMesh* m) {
    const char* name = m->material < md->material_count ? md->materials[m->material].name : nullptr;
    return name && (!std::strcmp(name, "m_o_TreeLight") || !std::strcmp(name, "m_u_TreeDark"));
}
// The trees at the edges (2026-12-30): one over an edge is in both areas' land as a rule, and is kept in the one its middle is in.
// But FieldDark27 has only the near half of the row between it and FieldDark18, which has it whole: with Link in FieldDark27 those
// pumpkins lay cut through. So the pieces each area has (the ground each is over: x from, to, z from, to, on the world map), and one
// the other area lacks stays (CutToSquare). All four sides count: a pumpkin's stem has the middle of its whole. As they are once read (ReadAreas).
std::map<std::pair<int, int>, std::vector<std::array<float, 4>>> crowns;
void ReadCrowns(const std::vector<uint8_t>& raw, const Area& a) {
    BchFile bf;
    std::memset(&bf, 0, sizeof bf);
    std::vector<std::array<float, 4>>& out = crowns[{a.course, a.scene}];
    if (bch_load(&bf, raw.data(), raw.size()) == 0)
        for (int mi = 0; mi < bf.model_count; mi++) {
            const BchModel* md = &bf.models[mi];
            std::vector<float> bones(static_cast<size_t>(md->bone_count + 1) * 12), vx, vy, vz, box;
            std::vector<uint32_t> par;
            bch_bone_world(md, reinterpret_cast<float(*)[12]>(bones.data()));
            for (int k = 0; k < md->mesh_count; k++) {
                const BchMesh* m = &md->meshes[k];
                const BchAttrib* pa = bch_mesh_attr(m, BCH_ATTR_POSITION);
                if (!pa || !m->vertex_count || !IsTrees(md, m)) continue;
                MeshPoints(md, m, pa, bones, vx, vy, vz);
                JoinPieces(m, vx, vy, vz, par, box);
                for (uint32_t i = 0; i < m->vertex_count; i++)
                    if (const float* b = &box[4 * static_cast<size_t>(i)]; UfFind(par, i) == i && b[1] - b[0] <= kPieceMax && b[3] - b[2] <= kPieceMax)
                        out.push_back({b[0] + a.x, b[1] + a.x, b[2] + a.z, b[3] + a.z});
            }
        }
    bch_free(&bf);
}
// a piece over the edge of an area's square, its middle past it: whether the area there lacks it
bool CrownNeeded(const std::vector<Area>& all, const Area& a, const float* b) {
    if (b[1] < -a.hx + .1f || b[0] > a.hx - .1f || b[3] < -a.hz + .1f || b[2] > a.hz - .1f) return false;
    const float x = (b[0] + b[1]) / 2 + a.x, z = (b[2] + b[3]) / 2 + a.z;
    for (const Area& o : all) {
        if (o.wood >= 0 || o.course != a.course || o.scene == a.scene || std::fabs(x - o.x) > o.hx || std::fabs(z - o.z) > o.hz) continue;
        const auto c = crowns.find({o.course, o.scene});
        if (c != crowns.end()) for (const auto& p : c->second)
            if (std::fabs(p[0] - b[0] - a.x) < .3f && std::fabs(p[1] - b[1] - a.x) < .3f && std::fabs(p[2] - b[2] - a.z) < .3f && std::fabs(p[3] - b[3] - a.z) < .3f) return false;
    }
    return true;
}
// the plants an area's stage file lists: System entries of type 9, each taken by one of the "Mass" actors in Objs (LNK: which)
void ReadThings(const Byaml& stage, std::vector<Thing>& out, float x, float y, float z) {
    int t; uint32_t v;
    const auto numbers = [&](uint32_t dict, const char* key) {
        int nt; uint32_t nv;
        std::vector<float> f;
        if (stage.Get(dict, key, nt, nv) && nt == 0xC0) for (const auto& [it, iv] : stage.Items(nv)) f.push_back(Byaml::Num(it, iv));
        return f;
    };
    const auto number = [&](uint32_t dict, const char* key) { int nt; uint32_t nv; return stage.Get(dict, key, nt, nv) ? static_cast<int>(Byaml::Num(nt, nv)) : -1; };
    const auto flags = [&](uint32_t dict) {   // (the first two are kinds of flag, the others their numbers: 0 none)
        const std::vector<float> f = numbers(dict, "FLG"), a = numbers(dict, "ARG");
        return (f.size() > 3 && (f[2] != 0.f || f[3] != 0.f)) || (a.size() > 7 && (a[6] != 0.f || a[7] != 0.f));
    };
    std::set<int> taken;   // (the plants of actors that are always there)
    if (stage.Get(stage.Root(), "Objs", t, v) && t == 0xC0)
        for (const auto& [it, iv] : stage.Items(v)) {
            if (it != 0xC1) continue;
            const int id = number(iv, "ID");
            if (std::none_of(std::begin(kKinds), std::end(kKinds), [&](const Kind& k) { return k.id == id; }) || flags(iv)) continue;
            int lt; uint32_t lv;
            if (stage.Get(iv, "LNK", lt, lv) && lt == 0xC0)
                for (const auto& [jt, jv] : stage.Items(lv)) if (jt == 0xC0) if (const auto l = stage.Items(jv); !l.empty()) taken.insert(static_cast<int>(Byaml::Num(l[0].first, l[0].second)));
        }
    if (stage.Get(stage.Root(), "System", t, v) && t == 0xC0)
        for (const auto& [it, iv] : stage.Items(v)) {
            if (it != 0xC1 || number(iv, "TYP") != 9 || flags(iv) || !taken.count(number(iv, "UNQ"))) continue;
            const int id = number(iv, "ID");
            const std::vector<float> s = numbers(iv, "SRT"), a = numbers(iv, "ARG");
            if (s.size() < 9) continue;
            constexpr float kRad = 3.14159265f / 180.f;
            for (size_t k = 0; k < std::size(kKinds); k++)
                if (kKinds[k].id == id) out.push_back({static_cast<uint8_t>(k), static_cast<uint8_t>(k < 2 && a.size() > 1 && a[1] == 1.f), x + s[6], y + s[7], z + s[8], s[3] * kRad, s[4] * kRad});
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
                ReadThings(stage, things[{c.number, number - 1}], Byaml::Num(pos[0].first, pos[0].second), Byaml::Num(pos[1].first, pos[1].second), Byaml::Num(pos[2].first, pos[2].second));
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
            const std::vector<uint8_t> raw(arc.begin() + land->second.first, arc.begin() + land->second.second);
            ReadWater(raw, a);
            ReadCrowns(raw, a);
            ReadBare(raw, a);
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
    for (const Area& a : keep) {   // (the forest: its trees are of kWoodFrom's height, and reach a little over its square)
        Box b = {a.x - a.hx - 6.f, -1e3f, a.z - a.hz - 6.f, a.x + a.hx + 6.f, 1e3f, a.z + a.hz + 6.f};
        for (const Area& f : keep) if (f.wood < 0 && f.course == a.course && f.archive == (a.wood < 0 ? a.archive : std::string(kWoodFrom[a.course])))
            if (const auto it = land_boxes.find({f.course, f.scene}); it != land_boxes.end()) { if (a.wood < 0) b = it->second; else { b[1] = it->second[1]; b[4] = it->second[4]; } }
        boxes.push_back(b);
        columns.emplace_back();
        if (const auto it = land_columns.find({a.course, a.scene}); a.wood < 0 && it != land_columns.end())
            for (const auto& [at, y] : it->second) columns.back().push_back({static_cast<float>(at.first) * kColumn, y.first, static_cast<float>(at.second) * kColumn, static_cast<float>(at.first + 1) * kColumn, y.second, static_cast<float>(at.second + 1) * kColumn});
    }
    for (const Area& a : keep) {
        if (a.wood >= 0) continue;
        constexpr float cell = 16.f;   // (a quarter of a small area: whole ones drew a third more points than the view has, smaller ones no fewer)
        std::map<std::pair<int, int>, std::vector<int>> by;
        const std::vector<Thing>& all = things[{a.course, a.scene}];
        for (int i = 0; i < static_cast<int>(all.size()); i++)
            by[{all[i].kind * 2 + all[i].look, all[i].kind == kPot ? i : static_cast<int>((all[i].x - a.x + a.hx) / cell) + 16 * static_cast<int>((all[i].z - a.z + a.hz) / cell)}].push_back(i);
        for (auto& [at, of] : by) groups[{a.course, a.scene}].push_back({at.first, std::move(of)});
    }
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
    if (s.things) {   // (its plants, then their files)
        const bool now = rd32(s.things + 12) == kThingsNow;
        const uint32_t files = now ? rd32(s.things) : std::min(rd32(s.things), kMaxFiles), made = rd32(s.things + 8);
        for (uint32_t k = 0; k < made; k++) if (const uint32_t m = rd32(s.things + (now ? kGroupHead + kGroupSize * k + 8 : kThingHead + 8 * k))) VCall(at, m, 0);
        for (uint32_t k = 0; k < files; k++) if (const uint32_t r = rd32(s.things + (now ? kGroupHead + kGroupSize * k : 16 + 8 * k))) VCall(at, r, 0x0C);
    }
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
    const uint32_t parts = mgr + 0x10, most = std::min(rd32(parts + 0x84), 1024u), n = std::min(rd32(parts + 0x80), most), entries = rd32(parts + 0x88);   // (most: 48; more with the living areas)
    if (entries < 0x00100000u || !k_region_state(entries)) return 48;
    int used = 0;
    for (uint32_t i = 0; i < n; i++) used += rd8(entries + i * 0x70 + 0x6C) != 0;
    return static_cast<int>(most) - used;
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
// Where the file names a list of points (index: of triangles) at "off": the words with its place, by the table that says which words are places
struct Ref { size_t entry, word, count; };   // (the table's entry, the word, and for triangles the word with how many corners)
std::vector<Ref> FindRefs(const std::vector<uint8_t>& raw, uint32_t off, bool index, uint32_t corners) {
    const bool v21 = raw[4] >= 0x21;
    const auto h = [&](size_t at) { return U32(&raw[8 + at]); };
    const uint32_t src[8] = {h(0), h(4), h(8), h(8), h(12), h(12), h(12), h(12)}, data = h(12), ext = v21 ? h(16) : data;
    const uint32_t table = v21 ? h(20) : h(16), size = v21 ? h(44) : h(36);
    std::vector<Ref> out;
    for (size_t o = table; o + 4 <= std::min<size_t>(raw.size(), static_cast<size_t>(table) + size); o += 4) {
        const uint32_t v = U32(&raw[o]), kind = v >> 25 & 15;
        if (index ? kind != 7 && kind != 8 && kind != 12 && kind != 13 : kind != 6 && kind != 11) continue;
        const size_t word = static_cast<size_t>(src[v >> 29]) + (static_cast<size_t>(v & 0x1FFFFFFu) << 2);
        if (word + 16 > raw.size() || U32(&raw[word]) + (kind > 8 ? ext : data) != off) continue;
        size_t count = 0;
        if (index) {   // (after it, in a list of parts; two words on, as the processor of commands has it: 0x227, 0x228)
            count = (U32(&raw[word + 4]) & 0xFFFFu) == 0x227u ? word + 8 : word + 4;
            if (U32(&raw[count]) != corners) return {};
        }
        out.push_back({o, word, count});
    }
    return out;
}
void Repoint(std::vector<uint8_t>& raw, const std::vector<Ref>& refs, uint32_t off, uint32_t corners, bool wide) {
    const uint32_t data = U32(&raw[8 + 12]), ext = raw[4] >= 0x21 ? U32(&raw[8 + 16]) : data;
    for (const Ref& r : refs) {
        uint32_t v = U32(&raw[r.entry]), kind = v >> 25 & 15;
        const uint32_t place = off - (kind > 8 ? ext : data);
        std::memcpy(&raw[r.word], &place, 4);
        if (!r.count) continue;
        std::memcpy(&raw[r.count], &corners, 4);
        if (wide && (kind == 8 || kind == 13)) { v = (v & ~(15u << 25)) | (kind - 1) << 25; std::memcpy(&raw[r.entry], &v, 4); }
    }
}
uint32_t Append(std::vector<uint8_t>& raw, const std::vector<uint8_t>& bytes) {
    raw.resize((raw.size() + 15) & ~size_t{15});
    const uint32_t at = static_cast<uint32_t>(raw.size());
    raw.insert(raw.end(), bytes.begin(), bytes.end());
    return at;
}
// whether an area lies there that shows its own land (x, z from the area's middle)
bool AreaBeside(const Area& a, float x, float z) {
    for (const Area& b : areas)
        if (b.wood < 0 && b.course == a.course && b.scene != a.scene && std::fabs(x + a.x - b.x) < b.hx && std::fabs(z + a.z - b.z) < b.hz && on_map.count({b.course, b.scene})) return true;
    return false;
}
// The lines land is cut at, and which side of each stays. Areas lie on a grid of 32
struct Side { bool x; float at; bool above; };
int CutToSquare(std::vector<uint8_t>& raw, const Area& a) {
    BchFile bf;
    std::memset(&bf, 0, sizeof bf);
    if (bch_load(&bf, raw.data(), raw.size()) != 0) { std::fprintf(stderr, "albw: neighbours: %s: %s\n", a.model.c_str(), bf.error); bch_free(&bf); return -1; }
    int dropped = 0;
    static const bool keep_water = [] { const char* e = std::getenv("PWR_ALBW_NEIGHBOUR_WATER"); return !e || *e != '0'; }();   // (a test: 0: water cut like the rest)
    static const bool keep_crowns = [] { const char* e = std::getenv("PWR_ALBW_NEIGHBOUR_CROWNS"); return !e || *e != '0'; }();   // (a test: 0: trees at the edges as before)
    static const bool no_walls = [] { const char* e = std::getenv("PWR_ALBW_NEIGHBOUR_WALLS"); return e && *e == '0'; }();   // (a test: 0: none)
    constexpr float kWall = 14.f;
    const float lx = a.hx + .02f, lz = a.hz + .02f;   // (a hair past the edge: no line of sky between two areas)
    // Where the map ends no other area goes on with the land: there it stays as far as it goes, as the game shows it. Cut,
    // the sky showed below the shore of Lake Hylia until Link was in its area (2026-12-30). A place at a corner goes to the
    // area it lies along, if there is one
    const auto open = [&](float x, float z) {   // (the middle of a place of the grid)
        if (AreaBeside(a, x, z)) return false;
        const bool corner = std::fabs(x) > a.hx && std::fabs(z) > a.hz;
        return !corner || !(AreaBeside(a, x + 32.f, z) || AreaBeside(a, x - 32.f, z) || AreaBeside(a, x, z + 32.f) || AreaBeside(a, x, z - 32.f));
    };
    const std::vector<Side> square{{true, -lx, true}, {true, lx, false}, {false, -lz, true}, {false, lz, false}};
    std::vector<std::vector<Side>> open_places;   // (each the lines round it)
    {
        struct Span { float mid; std::vector<Side> by; };
        const auto spans = [](bool x, float h, float l) {
            std::vector<Span> s{{-h - 16.f, {{x, -l, false}}}, {h + 16.f, {{x, l, true}}}};
            if (h > 20.f) { s.push_back({-16.f, {{x, -l, true}, {x, 0.f, false}}}); s.push_back({16.f, {{x, 0.f, true}, {x, l, false}}}); }
            else s.push_back({0.f, {{x, -l, true}, {x, l, false}}});
            return s;
        };
        for (const Span& u : spans(true, a.hx, lx))
            for (const Span& w : spans(false, a.hz, lz)) {
                if ((std::fabs(u.mid) < a.hx && std::fabs(w.mid) < a.hz) || !open(u.mid, w.mid)) continue;
                std::vector<Side> by = u.by;
                by.insert(by.end(), w.by.begin(), w.by.end());
                open_places.push_back(by);
            }
    }
    // ... and the places the areas beside leave bare (from this one's middle)
    static const bool no_bare = [] { const char* e = std::getenv("PWR_ALBW_NEIGHBOUR_BARE"); return e && *e == '0'; }();   // (a test: 0: cut there too)
    std::vector<Bare> bare_places, plane_places, cloud_places;   // (the second: ... without the plane behind Death Mountain; the third: with clouds of its own there, which lie among this one's)
    for (const Area& b : areas) {
        if (no_bare || b.wood >= 0 || b.course != a.course || b.scene == a.scene || !on_map.count({b.course, b.scene})) continue;
        if (const auto it = behind.find({b.course, b.scene}); it != behind.end())
        {   // (and past the map's edge there: the plane lies deep, and is seen further north than the land over it)
            const auto none = [&](float x, float z) {
                return std::none_of(areas.begin(), areas.end(), [&](const Area& o) { return o.wood < 0 && o.course == b.course && std::fabs(x - o.x) < o.hx && std::fabs(z - o.z) < o.hz; });
            };
            const auto far = [&](float x, float z) { return none(b.x + 1.f + x * (b.hx + 8.f), b.z + 1.f + z * (b.hz + 8.f)) ? 96.f : 0.f; };   // (1: not on the line between two)
            cloud_places.push_back({b.x - b.hx - far(-1, 0) - a.x, b.x + b.hx + far(1, 0) - a.x, b.z - b.hz - far(0, -1) - a.z, b.z + b.hz + far(0, 1) - a.z});
            if (it->second == 1) plane_places.push_back(cloud_places.back());
        }
        if (const auto it = bares.find({b.course, b.scene}); it != bares.end())
            for (const Bare& r : it->second)
                if (r.x1 > a.x - a.hx - 20.f && r.x0 < a.x + a.hx + 20.f && r.z1 > a.z - a.hz - 20.f && r.z0 < a.z + a.hz + 20.f)
                    bare_places.push_back({r.x0 - a.x - .02f, r.x1 - a.x + .02f, r.z0 - a.z - .02f, r.z1 - a.z + .02f});
    }
    static const std::vector<Bare> no_places;
    const auto open_at = [&](float x, float z) {   // (any place outside the square)
        const auto mid = [](float v, float h) { return v < -h ? -h - 16.f : v > h ? h + 16.f : h > 20.f ? (v < 0.f ? -16.f : 16.f) : 0.f; };
        return !open_places.empty() && open(mid(x, a.hx), mid(z, a.hz));
    };
    for (int mi = 0; mi < bf.model_count; mi++) {
        const BchModel* md = &bf.models[mi];
        std::vector<float> bones(static_cast<size_t>(md->bone_count + 1) * 12);
        bch_bone_world(md, reinterpret_cast<float(*)[12]>(bones.data()));
        for (int k = 0; k < md->mesh_count; k++) {
            const BchMesh* m = &md->meshes[k];
            const BchAttrib* pa = bch_mesh_attr(m, BCH_ATTR_POSITION);
            const uint32_t nv = m->vertex_count, st = m->stride;
            if (!pa || !nv) continue;
            std::vector<float> vx, vy, vz, box;
            std::vector<uint32_t> par;
            const bool water = IsWater(md, m), trees = keep_crowns && IsTrees(md, m), skinned = MeshPoints(md, m, pa, bones, vx, vy, vz);
            // (every mesh of the overworld's: places as they are, in one list; another kind is not cut in two)
            const bool plain = !skinned && !pa->fixed && pa->type == BCH_TYPE_F32 && pa->components == 3 && pa->scale == 1.f && m->vertices && m->buffer_count == 1;
            const bool land = IsLand(md, m) && !water;
            const std::vector<Bare>& goes_on = land ? bare_places : Behind(md, m) == 2 ? plane_places : Behind(md, m) == 1 ? cloud_places : no_places;
            const bool solid = m->layer == 0 && !IsTrees(md, m);   // (blending is on in every material of the overworld's, the solid ones too)
            JoinPieces(m, vx, vy, vz, par, box);
            std::vector<uint8_t> points;                                   // (its points' bytes, the new ones after them)
            if (m->vertices) points.assign(m->vertices, m->vertices + static_cast<size_t>(nv) * st);
            std::map<std::tuple<uint32_t, uint32_t, bool, float>, uint32_t> between;   // (the point where the line from one to another meets an edge)
            const auto meet = [&](uint32_t p, uint32_t q, const Side& side) {
                if (p > q) std::swap(p, q);
                const auto [it, first] = between.try_emplace({p, q, side.x, side.at}, static_cast<uint32_t>(vx.size()));
                if (!first) return it->second;
                const std::vector<float>& w = side.x ? vx : vz;
                const float edge = side.at, t = (edge - w[p]) / (w[q] - w[p]);
                const size_t to = points.size();
                points.resize(to + st);
                std::memcpy(&points[to], &points[static_cast<size_t>(p) * st], st);
                for (int i = 0; i < m->attr_count; i++) {
                    const BchAttrib& at = m->attrs[i];
                    if (at.fixed) continue;
                    for (uint32_t n = 0; n < at.components; n++) {
                        const uint8_t *f = &points[static_cast<size_t>(p) * st + at.offset], *g = &points[static_cast<size_t>(q) * st + at.offset];
                        uint8_t* o = &points[to + at.offset];
                        const auto mix = [&](auto one) {
                            decltype(one) u, v;
                            std::memcpy(&u, f + n * sizeof one, sizeof one);
                            std::memcpy(&v, g + n * sizeof one, sizeof one);
                            const float r = static_cast<float>(u) + (static_cast<float>(v) - static_cast<float>(u)) * t;
                            one = std::is_same_v<decltype(one), float> ? static_cast<decltype(one)>(r) : static_cast<decltype(one)>(std::lround(r));
                            std::memcpy(o + n * sizeof one, &one, sizeof one);
                        };
                        if (at.type == BCH_TYPE_S8) mix(int8_t{}); else if (at.type == BCH_TYPE_U8) mix(uint8_t{}); else if (at.type == BCH_TYPE_S16) mix(int16_t{}); else mix(float{});
                    }
                }
                vx.push_back(side.x ? edge : vx[p] + (vx[q] - vx[p]) * t);
                vy.push_back(vy[p] + (vy[q] - vy[p]) * t);
                vz.push_back(side.x ? vz[p] + (vz[q] - vz[p]) * t : edge);
                return it->second;
            };
            // Two areas do not always meet at one height: the hill west of the Eastern Palace goes on over the edge, and beside it
            // is flat ground. Cut, the hill was open there, with the sky in it: ground and rock get a wall down from the cut
            const bool wall = IsGround(md, m) && plain && !no_walls;
            const auto below = [&](uint32_t p) {
                const auto [it, first] = between.try_emplace({p, ~0u, false, 0.f}, static_cast<uint32_t>(vx.size()));
                if (!first) return it->second;
                const size_t to = points.size();
                points.resize(to + st);
                std::memcpy(&points[to], &points[static_cast<size_t>(p) * st], st);
                const float y = vy[p] - kWall;
                std::memcpy(&points[to + pa->offset + 4], &y, 4);
                const float x0 = vx[p], z0 = vz[p];
                vx.push_back(x0); vy.push_back(y); vz.push_back(z0);
                return it->second;
            };
            std::vector<std::vector<uint32_t>> parts(static_cast<size_t>(m->submesh_count));   // (each part's triangles as they are to be)
            bool other = false;
            for (int si = 0; si < m->submesh_count; si++) {
                const BchSubMesh* sm = &m->submeshes[si];
                std::vector<uint32_t>& to = parts[static_cast<size_t>(si)];
                const auto index = [&](uint32_t e) {
                    const uint32_t v = sm->index_16bit ? static_cast<uint32_t>(sm->indices[2 * e] | sm->indices[2 * e + 1] << 8) : sm->indices[e];
                    return v < nv ? v : 0u;
                };
                if (sm->primitive != 0) { for (uint32_t e = 0; e < sm->index_count; e++) to.push_back(index(e)); continue; }
                for (uint32_t t = 0; t + 2 < sm->index_count; t += 3) {
                    const uint32_t v[3] = {index(t), index(t + 1), index(t + 2)};
                    const auto keep = [&] { to.insert(to.end(), v, v + 3); };
                    const Tri tri{vx[v[0]] + a.x, vy[v[0]], vz[v[0]] + a.z, vx[v[1]] + a.x, vy[v[1]], vz[v[1]] + a.z, vx[v[2]] + a.x, vy[v[2]], vz[v[2]] + a.z};
                    const float past = std::max({std::fabs(vx[v[0]]) - a.hx, std::fabs(vx[v[1]]) - a.hx, std::fabs(vx[v[2]]) - a.hx,
                                                 std::fabs(vz[v[0]]) - a.hz, std::fabs(vz[v[1]]) - a.hz, std::fabs(vz[v[2]]) - a.hz});
                    if (keep_water && past > .05f && WaterNeeded(areas, a, tri, !water)) { keep(); continue; }   // (water the area beside lacks)
                    const float* b = &box[4 * static_cast<size_t>(UfFind(par, v[0]))];
                    if (b[1] - b[0] <= kPieceMax && b[3] - b[2] <= kPieceMax) {
                        const float cx = (b[0] + b[1]) / 2, cz = (b[2] + b[3]) / 2;
                        if ((std::fabs(cx) <= a.hx && std::fabs(cz) <= a.hz) || open_at(cx, cz)) { keep(); continue; }
                        if (trees && CrownNeeded(areas, a, b)) { keep(); continue; }
                        // (solid ground is cut like the rest: not every area beside has the piece whole. What is seen through,
                        // a shadow, would be twice as dark where both have it)
                        if (!solid || !plain) { other = true; dropped++; continue; }
                    }
                    if (past <= .02f) { keep(); continue; }
                    other = true;
                    if (!plain) {
                        const float tx[3] = {vx[v[0]], vx[v[1]], vx[v[2]]}, tz[3] = {vz[v[0]], vz[v[1]], vz[v[2]]};
                        if (TriOverlaps(tx, tz, a.hx, a.hz)) keep(); else dropped++;
                        continue;
                    }
                    std::vector<uint32_t> shape, next;
                    const auto cut = [&](const std::vector<Side>& by) {   // (what of it lies between these lines: cut at one after the other)
                        shape.assign(v, v + 3);
                        for (const Side& e : by) {
                            const auto in = [&](uint32_t p) { const float w = e.x ? vx[p] : vz[p]; return e.above ? w >= e.at : w <= e.at; };
                            next.clear();
                            for (size_t i = 0; i < shape.size(); i++) {
                                const uint32_t p = shape[i], q = shape[(i + 1) % shape.size()];
                                if (in(p)) next.push_back(p);
                                if (in(p) != in(q)) next.push_back(meet(p, q, e));
                            }
                            shape.swap(next);
                        }
                        for (size_t i = 1; i + 1 < shape.size(); i++) { to.push_back(shape[0]); to.push_back(shape[i]); to.push_back(shape[i + 1]); }
                    };
                    for (const auto& by : open_places) cut(by);
                    if (!goes_on.empty()) {
                        const auto [x0, x1] = std::minmax({vx[v[0]], vx[v[1]], vx[v[2]]});
                        const auto [z0, z1] = std::minmax({vz[v[0]], vz[v[1]], vz[v[2]]});
                        for (const Bare& r : goes_on)
                            if (r.x1 > x0 && r.x0 < x1 && r.z1 > z0 && r.z0 < z1) cut({{true, r.x0, true}, {true, r.x1, false}, {false, r.z0, true}, {false, r.z1, false}});
                    }
                    cut(square);
                    if (shape.size() < 3) dropped++;
                    for (size_t i = 0; wall && shape.size() >= 3 && i < shape.size(); i++) {
                        const uint32_t p = shape[i], q = shape[(i + 1) % shape.size()];
                        const bool at_x = vx[p] == vx[q] && std::fabs(vx[p]) == lx, at_z = vz[p] == vz[q] && std::fabs(vz[p]) == lz;
                        if (!at_x && !at_z) continue;
                        const float mx = (vx[p] + vx[q]) / 2, mz = (vz[p] + vz[q]) / 2;
                        if (open_at(at_x ? mx + (mx > 0.f ? 1.f : -1.f) : mx, at_x ? mz : mz + (mz > 0.f ? 1.f : -1.f))) continue;   // (it goes on there)
                        const uint32_t p1 = below(p), q1 = below(q);
                        for (const uint32_t c : {q, p, p1, q, p1, q1}) to.push_back(c);
                    }
                }
            }
            if (!other || !m->vertices) continue;
            // the points still used, in their order, over the old ones if they are no more, else at the file's end; so with the
            // triangles, but all the parts' together: those next to each other the game draws as one, from the first's place
            std::vector<uint32_t> is(vx.size(), ~0u);
            std::vector<uint8_t> used;
            uint32_t n = 0;
            for (const auto& p : parts) for (const uint32_t v : p) is[v] = 0;
            for (size_t v = 0; v < is.size(); v++) if (is[v] == 0) { is[v] = n++; used.insert(used.end(), &points[v * st], &points[v * st] + st); }
            const uint32_t points_at = static_cast<uint32_t>(m->vertices - bf.data);
            std::vector<Ref> prefs;
            std::vector<std::vector<Ref>> irefs(parts.size());
            bool can = n <= nv || !(prefs = FindRefs(raw, points_at, false, 0)).empty();
            bool fit = true, wide = n > 256;
            for (size_t p = 0; p < parts.size(); p++) {
                const BchSubMesh* sm = &m->submeshes[p];
                fit = fit && parts[p].size() <= sm->index_count && (n <= 256 || sm->index_16bit);
                wide = wide || sm->index_16bit;
            }
            for (size_t p = 0; p < parts.size() && can && !fit; p++)
                can = !(irefs[p] = FindRefs(raw, static_cast<uint32_t>(m->submeshes[p].indices - bf.data), true, m->submeshes[p].index_count)).empty();
            if (!can || n > 0xFFFF) { std::fprintf(stderr, "albw: neighbours: %s: mesh %d is not cut: where its lists are named was not found\n", a.archive.c_str(), k); continue; }
            if (n <= nv) std::copy(used.begin(), used.end(), raw.begin() + points_at);
            else Repoint(raw, prefs, Append(raw, used), 0, false);
            std::vector<uint8_t> list;
            std::vector<uint32_t> from;
            for (size_t p = 0; p < parts.size(); p++) {
                const BchSubMesh* sm = &m->submeshes[p];
                const bool two = fit ? sm->index_16bit != 0 : wide;
                if (fit) list.clear();
                from.push_back(static_cast<uint32_t>(list.size()));
                for (const uint32_t v : parts[p]) { list.push_back(static_cast<uint8_t>(is[v])); if (two) list.push_back(static_cast<uint8_t>(is[v] >> 8)); }
                if (!fit) continue;
                list.resize(static_cast<size_t>(sm->index_count) << (two ? 1 : 0));   // (the rest: point 0 three times, nothing)
                std::copy(list.begin(), list.end(), raw.begin() + (sm->indices - bf.data));
            }
            if (!fit) {
                const uint32_t at = Append(raw, list);
                for (size_t p = 0; p < parts.size(); p++) Repoint(raw, irefs[p], at + from[p], static_cast<uint32_t>(parts[p].size()), wide);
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
// How the game's models lean back from the camera (WorldRenderer::makeTiltMatrix), as it is now: kept by the game's thread
// (LeanNow), for the plants made into one here
struct Lean { float axis[3] = {1, 0, 0}, front[3] = {}; int32_t angle = 0; float rate[std::size(kKinds)][2] = {}; } lean;   // (prep_lock)
std::mutex prep_lock;
struct Prepared { std::vector<uint8_t> bch; int dropped = 0; double ms = 0;
                  std::vector<std::vector<uint8_t>> files; Lean lean; };   // (files: its groups' models, in their order; empty: as the first of the same key has it)
// a plant's model file: in the area's archive, or in the one of what is met everywhere (kept: read once)
std::vector<uint8_t> PlantFile(const Kind& k, const std::vector<uint8_t>& arc, const std::map<uint32_t, std::pair<uint32_t, uint32_t>>& files, uint32_t key) {
    const std::string name = std::string("World/Actor/") + k.file + ".bch";
    if (!k.common) {
        const auto f = files.find(SarcHash(name, key));
        return f == files.end() ? std::vector<uint8_t>{} : std::vector<uint8_t>(arc.begin() + f->second.first, arc.begin() + f->second.second);
    }
    static std::map<std::string, std::vector<uint8_t>> kept;   // (this thread's only)
    if (kept.empty()) {
        const std::vector<uint8_t> szs = RomFile("Archive/ActorCommon.szs"), all = Yaz0(szs.data(), szs.size());
        std::map<uint32_t, std::pair<uint32_t, uint32_t>> in;
        uint32_t key2 = 0;
        if (Sarc(all, in, key2))
            for (const Kind& c : kKinds)
                if (const auto f = c.common ? in.find(SarcHash(std::string("World/Actor/") + c.file + ".bch", key2)) : in.end(); f != in.end())
                    kept[c.file].assign(all.begin() + f->second.first, all.begin() + f->second.second);
        kept[""];
    }
    const auto f = kept.find(k.file);
    return f == kept.end() ? std::vector<uint8_t>{} : f->second;
}
// Grass comes in two looks, the same model with the other one of its two textures (MassGrass puts it there as it draws): here the
// material names that one. In the file its names are a place in its strings each: three textures', then its own
bool OtherLook(std::vector<uint8_t>& raw) {
    BchFile bf;
    std::memset(&bf, 0, sizeof bf);
    bool ok = false;
    if (raw.size() > 16 && bch_load(&bf, raw.data(), raw.size()) == 0 && bf.model_count > 0 && bf.models[0].material_count > 0 && bf.texture_count > 1) {
        const BchMaterial& m = bf.models[0].materials[0];
        const uint32_t strings = U32(&raw[0x0C]);
        const auto place = [&](const char* s) { return static_cast<uint32_t>(reinterpret_cast<const uint8_t*>(s) - bf.data) - strings; };
        const char* const now = m.texture_names[0];
        const char* const other = now && !std::strcmp(now, bf.textures[0].name) ? bf.textures[1].name : bf.textures[0].name;
        size_t at = 0;
        int found = 0;
        if (now && m.name)
            for (size_t i = 0; i + 16 <= raw.size(); i += 4) if (U32(&raw[i]) == place(now) && U32(&raw[i + 12]) == place(m.name)) { at = i; found++; }
        if (found == 1) { const uint32_t v = place(other); std::memcpy(&raw[at], &v, 4); ok = true; }
        else std::fprintf(stderr, "albw: neighbours: %s: its other look not found (%d)\n", m.name ? m.name : "?", found);
    }
    bch_free(&bf);
    return ok;
}
// a plant's model: the middle of its height, and how far its furthest corner is from there
bool PlantSize(const std::vector<uint8_t>& raw, float& up, float& reach) {
    BchFile bf;
    std::memset(&bf, 0, sizeof bf);
    if (bch_load(&bf, raw.data(), raw.size()) != 0) { bch_free(&bf); return false; }
    float lo = 1e9f, hi = -1e9f, wide = 0.f;
    for (int mi = 0; mi < bf.model_count; mi++) {
        const BchModel* md = &bf.models[mi];
        std::vector<float> bones(static_cast<size_t>(md->bone_count + 1) * 12), vx, vy, vz;
        bch_bone_world(md, reinterpret_cast<float(*)[12]>(bones.data()));
        for (int k = 0; k < md->mesh_count; k++) {
            const BchMesh* m = &md->meshes[k];
            const BchAttrib* pa = bch_mesh_attr(m, BCH_ATTR_POSITION);
            if (!pa || !m->vertex_count) continue;
            MeshPoints(md, m, pa, bones, vx, vy, vz);
            for (uint32_t v = 0; v < m->vertex_count; v++) { lo = std::min(lo, vy[v]); hi = std::max(hi, vy[v]); wide = std::max(wide, std::hypot(vx[v], vz[v])); }
        }
    }
    bch_free(&bf);
    if (hi < lo) return false;
    up = (lo + hi) / 2; reach = std::hypot(wide, (hi - lo) / 2);
    return true;
}
using Turn = std::array<float, 12>;   // (three rows of three, and the place)
Turn PlantTurn(const Lean& l, const Thing& g, const Area& a) {
    const float sx = std::sin(g.ax), cx = std::cos(g.ax), sy = std::sin(g.ay), cy = std::cos(g.ay);
    const float r[9] = {cy, sx * sy, cx * sy, 0, cx, -sx, -sy, sx * cy, cx * cy};
    const float back = l.rate[g.kind][0], away = std::max(l.front[0] * r[2] + l.front[1] * r[5] + l.front[2] * r[8], 0.f);
    const double by = back > 0.f ? std::floor(static_cast<double>(static_cast<float>(l.angle) * ((back * l.rate[g.kind][1] - back) * away + back))) : 0.;
    const float w = static_cast<float>(by * 6.283185307179586 / 4294967296.), s = std::sin(w), c = std::cos(w), x = l.axis[0], y = l.axis[1], z = l.axis[2];
    const float t[9] = {c + x * x * (1 - c), x * y * (1 - c) - z * s, x * z * (1 - c) + y * s, y * x * (1 - c) + z * s, c + y * y * (1 - c), y * z * (1 - c) - x * s,
                        z * x * (1 - c) - y * s, z * y * (1 - c) + x * s, c + z * z * (1 - c)};
    Turn m;
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) m[i * 4 + j] = t[i * 3] * r[j] + t[i * 3 + 1] * r[3 + j] + t[i * 3 + 2] * r[6 + j];
    m[3] = g.x - a.x; m[7] = g.y; m[11] = g.z - a.z;
    return m;
}
// a plant's model made into one of many: all its meshes (but the one not seen) once for each place. False: not made as expected
bool MergePlants(std::vector<uint8_t>& raw, int hidden, const std::vector<Turn>& at) {
    BchFile bf;
    std::memset(&bf, 0, sizeof bf);
    const std::vector<uint8_t> one = raw;
    if (bch_load(&bf, one.data(), one.size()) != 0 || bf.model_count != 1) { bch_free(&bf); return false; }
    bool ok = true;
    for (int k = 0; k < bf.models[0].mesh_count && ok; k++) {
        if (k == hidden) continue;
        const BchMesh* m = &bf.models[0].meshes[k];
        const BchAttrib* p = bch_mesh_attr(m, BCH_ATTR_POSITION);
        const uint32_t nv = m->vertex_count, st = m->stride, all = nv * static_cast<uint32_t>(at.size());
        ok = p && !p->fixed && p->type == BCH_TYPE_F32 && p->components == 3 && p->scale == 1.f && m->vertices && m->buffer_count == 1 && m->submesh_count == 1 && all <= 0xFFFF &&
             m->submeshes[0].primitive == 0 && m->submeshes[0].skinning == 0 && !m->position_offset[0] && !m->position_offset[1] && !m->position_offset[2];
        if (!ok) break;
        const BchSubMesh* sm = &m->submeshes[0];
        const std::vector<Ref> prefs = FindRefs(raw, static_cast<uint32_t>(m->vertices - bf.data), false, 0), irefs = FindRefs(raw, static_cast<uint32_t>(sm->indices - bf.data), true, sm->index_count);
        if (prefs.empty() || irefs.empty()) { ok = false; break; }
        std::vector<uint8_t> points(static_cast<size_t>(all) * st), list;
        const bool wide = sm->index_16bit || all > 256;
        for (size_t i = 0; i < at.size(); i++) {
            const Turn& t = at[i];
            uint8_t* const to = &points[i * nv * st];
            std::memcpy(to, m->vertices, static_cast<size_t>(nv) * st);
            for (uint32_t v = 0; v < nv; v++) {
                float q[3], w[3];
                std::memcpy(q, to + v * st + p->offset, 12);
                for (int r = 0; r < 3; r++) w[r] = t[r * 4] * q[0] + t[r * 4 + 1] * q[1] + t[r * 4 + 2] * q[2] + t[r * 4 + 3];
                std::memcpy(to + v * st + p->offset, w, 12);
            }
            for (const int which : {BCH_ATTR_NORMAL, BCH_ATTR_TANGENT}) {
                const BchAttrib* d = bch_mesh_attr(m, which);
                if (!d || d->fixed) continue;
                if (d->type != BCH_TYPE_S8 || d->components != 3) { ok = false; break; }
                for (uint32_t v = 0; v < nv; v++) {
                    int8_t* n = reinterpret_cast<int8_t*>(to + v * st + d->offset);
                    const float q[3] = {static_cast<float>(n[0]), static_cast<float>(n[1]), static_cast<float>(n[2])};
                    for (int r = 0; r < 3; r++) n[r] = static_cast<int8_t>(std::clamp(std::lround(t[r * 4] * q[0] + t[r * 4 + 1] * q[1] + t[r * 4 + 2] * q[2]), -127l, 127l));
                }
            }
            for (uint32_t e = 0; e < sm->index_count; e++) {
                const uint32_t v = (sm->index_16bit ? static_cast<uint32_t>(sm->indices[2 * e] | sm->indices[2 * e + 1] << 8) : sm->indices[e]) + static_cast<uint32_t>(i) * nv;
                list.push_back(static_cast<uint8_t>(v));
                if (wide) list.push_back(static_cast<uint8_t>(v >> 8));
            }
        }
        if (!ok) break;
        Repoint(raw, prefs, Append(raw, points), 0, false);
        Repoint(raw, irefs, Append(raw, list), sm->index_count * static_cast<uint32_t>(at.size()), wide);
    }
    bch_free(&bf);
    return ok;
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
    Lean l;
    { std::lock_guard<std::mutex> g(prep_lock); l = lean; }
    r.lean = l;
    if (const auto t = groups.find({a.course, a.scene}); a.wood < 0 && !r.bch.empty() && t != groups.end())
        for (const Group& of : t->second) {
            const std::vector<Thing>& all = things.at({a.course, a.scene});
            const Thing& g = all[static_cast<size_t>(of.of[0])];
            r.files.emplace_back();
            if (&of != &t->second.front() && g.kind == kPot && (&of)[-1].key == of.key) continue;   // (its file is there)
            std::vector<uint8_t> b = PlantFile(kKinds[g.kind], arc, files, key);
            if (g.look && !OtherLook(b)) b.clear();
            if (!b.empty() && kind_reach[g.kind].load(std::memory_order_relaxed) == 0.f) {
                float up = 0.f, reach = 0.f;
                if (PlantSize(b, up, reach)) { kind_up[g.kind] = up; kind_reach[g.kind] = reach; }
            }
            if (!b.empty() && g.kind != kPot) {
                std::vector<Turn> at;
                for (const int i : of.of) at.push_back(PlantTurn(l, all[static_cast<size_t>(i)], a));
                if (!MergePlants(b, kKinds[g.kind].hide, at)) {
                    std::fprintf(stderr, "albw: neighbours: %s: %s's model is not made as expected: left out\n", a.archive.c_str(), kKinds[g.kind].file);
                    b.clear();
                }
            }
            r.files.back() = std::move(b);
        }
    r.ms = Ms() - t0;
    return r;
}

// what an area's land of n bytes takes: the file, what the game makes of it beside it (its commands, materials and culling)
uint32_t HeapSize(uint32_t n) { return (n + n / 4 + 0x80000u + 0xFFFFu) & ~0xFFFFu; }
uint32_t ThingsSize(const Prepared& p) { uint32_t n = 0; for (const auto& f : p.files) n += 0x3000u + static_cast<uint32_t>(f.size() + f.size() / 4); return n; }

// ---- the plants of an area (kKinds) ----
bool ThingsCan() {
    static const bool can = [] {
        if (const char* e = std::getenv("PWR_ALBW_NEIGHBOUR_THINGS"); e && *e == '0') return false;
        for (const uint32_t pc : {uint32_t(kFreeOld), uint32_t(kHasShadow), uint32_t(kGetShadow), uint32_t(kSetMesh), uint32_t(kSetPriority), uint32_t(kFreeSize)}) if (!pc || !rt_has_code(pc)) return false;
        return kActorMgr && kProfiles;
    }();
    return can;
}
// what the groups' models are made from, ready in the area's heap (the current one), and the record of them: its place, 0 none
uint32_t ThingsLoad(const CPU& at, uint32_t heap, uint32_t scratch, const Area& a, const Prepared& p) {
    const std::vector<Group>& all = groups[{a.course, a.scene}];
    const uint32_t n = static_cast<uint32_t>(all.size()), rec = n && n == p.files.size() ? Call(at, kNew, kGroupHead + kGroupSize * n, heap, 4) : 0;
    if (!rec) return 0;
    std::memset(g_mem + rec, 0, kGroupHead + kGroupSize * n);
    wr32(rec, n);
    wr32(rec + 4, static_cast<uint32_t>(things[{a.course, a.scene}].size()));
    wr32(rec + 12, kThingsNow);
    wr32(rec + 16, static_cast<uint32_t>(p.lean.angle));
    std::memcpy(g_mem + rec + 20, &p.lean.front[0], 4); std::memcpy(g_mem + rec + 24, &p.lean.front[2], 4);
    for (uint32_t k = 0; k < n; k++) {
        const std::vector<uint8_t>& bytes = p.files[k];
        const uint32_t size = static_cast<uint32_t>(bytes.size()), to = rec + kGroupHead + kGroupSize * k;
        if (!size) {   // (a pot after the first: from the same)
            if (k && all[k].key == all[k - 1].key && all[k].key / 2 == kPot) wr32(to + 4, rd32(to - kGroupSize + 4));
            continue;
        }
        if (Call(at, kFreeSize, heap) < size + 0x20000u) { std::fprintf(stderr, "albw: neighbours: %s: no room for %s (%u bytes)\n", a.archive.c_str(), kKinds[all[k].key / 2].file, size); continue; }
        const uint32_t data = Call(at, kNew, size, heap, 0x80), res = data ? Call(at, kNewBchResource, 0, heap, 4) : 0;
        if (!res) continue;
        std::memcpy(g_mem + data, bytes.data(), size);
        wr32(to, res);
        wr32(res + RData, data);
        wr32(res + RSize, size);
        wr32(res + RBufSize, size);
        wr32(res + RFlags, rd32(res + RFlags) & ~1u);
        VCall(at, res, 0x18, data, size, heap);
        Call(at, kBchSetUp, res, heap);
        wr32(to + 4, Call(at, kModelResource, res, PutString(scratch, kKinds[all[k].key / 2].file)));
    }
    return rec;
}
// PWR_ALBW_NEIGHBOUR_LOG=2: the lean worked out here against the game's own, for one plant
void CheckLean(const CPU& at, const Thing& g, const Area& a) {
    const uint32_t renderer = rd32(Rel(0x0070B960u));
    if (!rt_has_code(kMakeTilt) || renderer < 0x00100000u || !k_region_state(renderer)) return;
    Lean l;
    { std::lock_guard<std::mutex> lock(prep_lock); l = lean; }
    const Turn m = PlantTurn(l, g, a);
    const float sx = std::sin(g.ax), cx = std::cos(g.ax), sy = std::sin(g.ay), cy = std::cos(g.ay), r[9] = {cy, sx * sy, cx * sy, 0, cx, -sx, -sy, sx * cy, cx * cy};
    CPU k = at;
    k.r[0] = renderer; k.r[1] = kScratch + 0x800u; k.r[2] = kScratch + 0x840u;
    const float facing[3] = {r[2], r[5], r[8]};
    std::memcpy(g_mem + kScratch + 0x840u, facing, 12);
    std::memcpy(&k.s[0], &l.rate[g.kind][0], 4); std::memcpy(&k.s[1], &l.rate[g.kind][1], 4);
    k.r[13] = (at.r[13] - 0x200u) & ~7u; k.r[14] = EXIT_MAGIC; k.r[15] = static_cast<uint32_t>(kMakeTilt) & ~1u; k.thumb = static_cast<uint32_t>(kMakeTilt) & 1;
    rt_run(&k);
    float t[9], most = 0.f;
    std::memcpy(t, g_mem + kScratch + 0x800u, 36);
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) most = std::max(most, std::fabs(t[i * 3] * r[j] + t[i * 3 + 1] * r[3 + j] + t[i * 3 + 2] * r[6 + j] - m[i * 4 + j]));
    std::fprintf(stderr, "albw: neighbours: %s at %.1f %.1f leans as the game has it to %.6f (rates %.2f %.2f, angle %.2f degrees)\n", kKinds[g.kind].file, g.x, g.z, most, l.rate[g.kind][0], l.rate[g.kind][1], l.angle * 360. / 4294967296.);
}
// the next group's model made, as MassBase::createModels makes a plant's; hidden until ThingsShow. False: none left to make
bool ThingsMake(const CPU& at, int i) {
    const SlotRec s = ReadSlot(i);
    if (!s.things || s.area < 0 || s.area >= static_cast<int>(areas.size()) || rd32(s.things + 12) != kThingsNow) return false;
    const Area& a = areas[s.area];
    const auto all = groups.find({a.course, a.scene});
    const uint32_t made = rd32(s.things + 8);
    if (all == groups.end() || rd32(s.things) != all->second.size() || made >= all->second.size()) return false;
    const Group& of = all->second[made];
    const Thing& g = things[{a.course, a.scene}][static_cast<size_t>(of.of[0])];
    const uint32_t to = s.things + kGroupHead + kGroupSize * made, mres = rd32(to + 4);
    const Kind& kind = kKinds[g.kind];
    const uint32_t actors = rd32(kActorMgr), profile = rd32(kProfiles + 4u * static_cast<uint32_t>(kind.actor));
    uint32_t model = 0;
    if (mres && actors >= 0x00100000u && k_region_state(actors) && profile >= 0x00100000u && k_region_state(profile) && Call(at, kFreeSize, s.heap) > 0x10000u) {
        const uint32_t mgr = rd32(kHeapMgr), prev = Call(at, kSetCurrentHeap, mgr, s.heap);
        // (a model takes how far it leans back from the profile an actor is being made from; no actor: the lights of the place)
        const uint32_t was_profile = rd32(actors + 0x3DBDCu), was_id = rd32(actors + 0x3DBE0u);
        wr32(actors + 0x3DBDCu, profile);
        wr32(actors + 0x3DBE0u, 0);
        uint32_t scratch = kScratch;
        const uint32_t empty = PutString(scratch, ""), arg = (scratch + 15) & ~15u;
        std::memset(g_mem + arg, 0, 64);
        wr32(arg + 0x00, rd32(empty)); wr32(arg + 0x04, rd32(empty + 4));
        wr32(arg + 0x08, rd32(empty)); wr32(arg + 0x0C, rd32(empty + 4));
        wr32(arg + 0x10, mres);
        g_mem[arg + 0x1D] = 1;    // (not in the list the game culls whole models by: 320 at most, and what the view does not reach is hidden here)
        g_mem[arg + 0x38] = 1;
        g_mem[arg + 0x39] = 0xC4;
        model = Call(at, kModelCreate, arg);
        wr32(actors + 0x3DBDCu, was_profile);
        wr32(actors + 0x3DBE0u, was_id);
        if (model) {
            // (its link to profile and actor: with a profile there it is drawn only while that actor lives, ActorMgr::isReady)
            if (const uint32_t link = rd32(model + 0x54); link >= kHeaps && link < kHeapsEnd) wr32(link, 0);
            for (uint32_t k = 0; k < 4; k++) {   // (createActorModel(ActorProfile*, ...): the ones with a shadow are marked)
                if (!(Call(at, kHasShadow, profile + 0x18, k) & 0xFF)) continue;
                const uint32_t shadow = Call(at, kGetShadow, profile + 0x18, k);
                if (shadow >= 0x00100000u && k_region_state(shadow) && rd8(shadow + 2) && rd8(shadow + 3)) { wr32(model + MFlags, rd32(model + MFlags) | 0x100000u); break; }
            }
            Turn m = {1, 0, 0, a.x, 0, 1, 0, 0, 0, 0, 1, a.z};
            if (g.kind == kPot) {
                const float sx = std::sin(g.ax), cx = std::cos(g.ax), sy = std::sin(g.ay), cy = std::cos(g.ay);
                m = {cy, sx * sy, cx * sy, g.x, 0, cx, -sx, g.y, -sy, sx * cy, cx * cy, g.z};
            } else { wr32(model + MTilt, 0); wr32(model + MTilt + 4, 0); }   // (its points lean already: each plant about its own foot)
            std::memcpy(g_mem + model + MLocal, m.data(), sizeof m);
            wr32(model + MFlags, rd32(model + MFlags) | MFlagDirty);
            Call(at, kWorldMatrix, model);
            if (kind.hide >= 0) Call(at, kSetMesh, model, 0, static_cast<uint32_t>(kind.hide));
            if (kind.priority) Call(at, kSetPriority, model, static_cast<uint32_t>(kind.priority + g.look));
            Call(at, kSetVisible, model, 0);
        }
        Call(at, kSetCurrentHeap, mgr, prev);
    }
    if (dbg > 1) {
        std::fprintf(stderr, "albw: neighbours: %s: %zu %s in one, model %08x (its file %08x)\n", a.archive.c_str(), of.of.size(), kind.file, model, mres);
        static std::set<int> checked;
        if (checked.insert(g.kind).second) for (size_t k = 0; k < of.of.size(); k += std::max<size_t>(of.of.size() / 2, 1)) CheckLean(at, things[{a.course, a.scene}][static_cast<size_t>(of.of[k])], a);
    }
    wr32(to + 8, model);
    wr32(s.things + 8, made + 1);
    return true;
}
// What the world camera sees: whether a box on the map, a little larger, reaches into its view. The areas about Link were all
// drawn once their square was somewhere near (half of the view's size again on every side): 13 at Lorule Castle's south gate
// with the areas around, 4 of them in the picture, and each goes through the game's models, its lists and AnimateAsHere
// (2026-12-31; PWR_ALBW_NEIGHBOUR_SEEN=0: as before). By their heights: from Death Mountain what lies below is seen further out
// PWR_ALBW_NEIGHBOUR_TURNS=<frames> (a test of what costs what, within one run): every so many frames the next of: 0 all of it,
// 1 without the plants, 2 without the animations, 3 as without the areas around, 4 as with PWR_ALBW_NEIGHBOUR_SEEN=0
int turn = 0;
struct Look {
    float m[12], tan_x = 0.f, tan_y = 0.f;
    bool known = false;
    void Take() {
        static const bool on = [] { const char* e = std::getenv("PWR_ALBW_NEIGHBOUR_SEEN"); return !(e && *e == '0'); }();
        float cot = 0.f;
        known = on && turn != 4 && albw_camera_view(m, &cot) && cot > 0.f && P::ViewScale() > 0.f && P::ViewScaleV() > 0.f;
        if (!known) return;
        tan_x = 1.05f * P::NativeAspect / (cot * P::ViewScale());
        tan_y = 1.05f / (cot * P::ViewScaleV());
    }
    bool Sees(const Box& b, float more) const {
        if (!known) return true;
        for (int side = 0; side < 5; side++) {
            float far = 0.f, len = 0.f;
            for (int q = 0; q < 3; q++) {
                const float right = m[4 * q], up = m[4 * q + 1], ahead = -m[4 * q + 2], from = m[4 * q + 3];
                const float n = side == 0 ? tan_x * ahead - right : side == 1 ? tan_x * ahead + right : side == 2 ? tan_y * ahead - up : side == 3 ? tan_y * ahead + up : ahead;
                far += std::max(n * (b[q] - from), n * (b[q + 3] - from));
                len += n * n;
            }
            if (far + more * std::sqrt(len) < 0.f) return false;
        }
        return true;
    }
} look;
float view_x = 0, view_z = 0, view_hx = 0, view_hz = 0;   // (no camera known: the ground it shows at Link's height, its middle and half its size: FrameHook)
bool view_now = false;   // ... from a picture of now, not of before a state was loaded
// the groups with a plant in the view shown, the others not (on: any at all). How many are
int ThingsShow(const CPU& at, int i, bool on) {
    const SlotRec s = ReadSlot(i);
    if (!s.things || s.area < 0 || s.area >= static_cast<int>(areas.size()) || rd32(s.things + 12) != kThingsNow) return 0;
    const Area& a = areas[s.area];
    const auto all = groups.find({a.course, a.scene});
    if (all == groups.end() || rd32(s.things) != all->second.size()) return 0;
    const std::vector<Thing>& each = things[{a.course, a.scene}];
    constexpr float kAround = 3.f;
    const auto seen = [&](int t) {
        const Thing& g = each[static_cast<size_t>(t)];
        const float up = g.y + kind_up[g.kind].load(std::memory_order_relaxed), reach = kind_reach[g.kind].load(std::memory_order_relaxed);
        return look.known ? look.Sees({g.x, up, g.z, g.x, up, g.z}, reach > 0.f ? reach + .5f : 5.f)
                          : std::fabs(g.x - view_x) < view_hx + kAround && std::fabs(g.z - view_z) < view_hz + kAround;
    };
    int shown = 0;
    for (uint32_t k = 0, n = std::min<uint32_t>(rd32(s.things + 8), rd32(s.things)); k < n; k++) {
        const uint32_t e = s.things + kGroupHead + kGroupSize * k + 8, model = rd32(e);
        const std::vector<int>& of = all->second[k].of;
        const bool want = on && model && std::any_of(of.begin(), of.end(), seen);
        shown += want;
        if (!model || (rd32(e + 4) != 0) == want) continue;
        Call(at, kSetVisible, model, want);
        wr32(e + 4, want);
    }
    return shown;
}
// how the game's models lean now, for the plants made into one (ReadTerrain, another thread)
unsigned lean_still = 0;   // (frames since it last changed)
// whether an area's plants lean another way than the game's models do now, and have for a second: it was read while the camera
// looked from lower down (a scene)
bool LeansOther(int32_t angle, float x, float z) {
    if (lean_still < 60) return false;   // (only this thread writes lean)
    return std::fabs(static_cast<double>(angle) - lean.angle) * 360. / 4294967296. > 1. || (lean.angle && std::fabs(x - lean.front[0]) + std::fabs(z - lean.front[2]) > .02f);
}
void LeanNow() {
    const uint32_t renderer = rd32(Rel(0x0070B960u));
    if (renderer < 0x00100000u || !k_region_state(renderer)) return;
    static Lean last;
    Lean l;
    std::memcpy(l.axis, g_mem + renderer + 0x2B68u, 12);
    std::memcpy(l.front, g_mem + renderer + 0x2B74u, 12);
    l.angle = static_cast<int32_t>(rd32(renderer + 0x2B80u));
    for (size_t k = 0; k < std::size(kKinds); k++)
        if (const uint32_t profile = rd32(kProfiles + 4u * static_cast<uint32_t>(kKinds[k].actor)); profile >= 0x00100000u && k_region_state(profile)) std::memcpy(l.rate[k], g_mem + profile + 0x2Cu, 8);
    if (!std::memcmp(&l, &last, sizeof l)) { lean_still++; return; }
    lean_still = 0;
    if (dbg > 1 && l.angle != last.angle) std::fprintf(stderr, "albw: neighbours: frame %u: models lean by %.2f degrees\n", frame_no, l.angle * 360. / 4294967296.);
    last = l;
    std::lock_guard<std::mutex> g(prep_lock);
    lean = l;
}

bool SlotLoad(const CPU& at, int i, int ai, const Area& a, const Prepared& p) {
    if (p.bch.empty()) return false;
    const std::vector<uint8_t>& bch = p.bch;
    const uint32_t n = static_cast<uint32_t>(bch.size());
    const int dropped = p.dropped;
    const double t1 = Ms();
    const uint32_t size = HeapSize(n + ThingsSize(p)), place = FindPlace(size);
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
    if (model && !p.files.empty() && ThingsCan()) s.things = ThingsLoad(at, heap, scratch, a, p), WriteSlot(i, s);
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

// The land's water, waterfalls and cracks move by animations all areas of a course share (MapMgr's list: one frame for all), and
// the game's land puts them on its own model each frame (MapField). These models had none: the lake lay still until Link was
// in its area, and its light jumped at the edge; a crack in a wall was in its first frame, hardly to be seen. And in Hyrule
// the cracks are hidden until Link can go into them, here they showed (2026-12-30; PWR_ALBW_NEIGHBOUR_ANIMS=0: as before)
void AnimateAsHere(const CPU& at, int course) {
    static const bool can = [] { const char* e = std::getenv("PWR_ALBW_NEIGHBOUR_ANIMS"); return !(e && *e == '0') && rt_has_code(kAddAnim) && rt_has_code(kBindAnim) && rt_has_code(kApplyAnim) && rt_has_code(kSlitMeshes); }();
    const uint32_t mgr = can && turn != 2 ? rd32(kMapMgr) : 0;
    if (mgr < 0x00100000u || !k_region_state(mgr)) return;
    const uint32_t shared = rd32(mgr + kSharedRes), slits = rd8(kSlitsOn) ? 2u : 1u;
    const double t0 = Ms();
    unsigned put = 0;
    for (int i = 0; i < kSlots; i++) {
        SlotRec s = ReadSlot(i);
        if (s.area < 0 || !s.model || s.hidden) continue;
        if (course == 0 && s.slits != slits) { Call(at, kSlitMeshes, s.model); s.slits = slits; WriteSlot(i, s); }
        if (!shared) continue;
        if (s.shared != shared) {   // (once: which of them this land has a use for)
            s.shared = shared; s.anims = 0;
            const uint32_t n = std::min(rd32(shared + kResAnims), 64u), list = rd32(shared + kResAnims + 8);
            for (uint32_t k = 0; k < n; k++) {
                const uint32_t anim = rd32(list + 4 * k);
                if (!anim || rd8(rd32(anim) + 5) != 1 || !(Call(at, kBindAnim, anim, s.model) & 1u)) continue;   // (1: of materials)
                const uint32_t have = rd32(mgr + kAnimCount), first = rd32(mgr + kAnimList);
                uint32_t at_place = 0;
                while (at_place < have && rd32(first + at_place * kAnimSize) != anim) at_place++;
                if (at_place == have && have >= rd32(mgr + kAnimMax)) continue;   // (the game's list is full: it would write to nowhere)
                if (at_place == have) Call(at, kAddAnim, mgr, anim);
                if (at_place < 32) s.anims |= 1u << at_place;
            }
            WriteSlot(i, s);
            if (dbg > 0) std::fprintf(stderr, "albw: neighbours: %s: shared animations %08x of %u, %u running\n", s.area < static_cast<int>(areas.size()) ? areas[s.area].archive.c_str() : "?", s.anims, n, rd32(mgr + kAnimCount));
        }
        const uint32_t have = rd32(mgr + kAnimCount), first = rd32(mgr + kAnimList);
        for (uint32_t k = 0; k < 32 && k < have; k++) if (s.anims >> k & 1u) { Call(at, kApplyAnim, first + k * kAnimSize, s.model); put++; }
    }
    if (dbg > 1) {   // (what it costs, every 5 s)
        static double sum = 0; static unsigned frames = 0, puts = 0;
        sum += Ms() - t0; puts += put;
        if (++frames == 300) { std::fprintf(stderr, "albw: neighbours: animations: %.1f put on models a frame, %.3f ms\n", puts / 300., sum / 300.); sum = 0; frames = puts = 0; }
    }
}

// a slot's model drawn by the game, or not (a hidden one is off its list: no culling, no commands), and where in depth
void Show(const CPU& at, int i, bool on) {
    SlotRec s = ReadSlot(i);
    if (s.area < 0 || !s.model || (s.hidden == 0) == on) return;
    Call(at, kSetVisible, s.model, on);
    if (dbg > 1) std::fprintf(stderr, "albw: neighbours: frame %u: %s %s\n", frame_no, s.area < static_cast<int>(areas.size()) ? areas[s.area].archive.c_str() : "?", on ? "shown" : "hidden");
    s.hidden = on ? 0 : 1;
    WriteSlot(i, s);
}


int was_course = -1, was_scene = -1;   // the current area at the last frame
unsigned since = 0;                    // ... and since when it is

// whether the game's own plants of an area are there
void Own(int i, bool own) { SlotRec s = ReadSlot(i); if (s.area >= 0 && (s.own != 0) != own) { s.own = own; WriteSlot(i, s); } }
// The game takes the area left away, with its plants: the ones here in their place, in the same frame
void FreeOldHook(CPU* c) {
    const uint32_t sm = c->r[0];
    if (rd32(kBlock) != kMagic || areas_state.load() != 2 || sm < 0x00100000u || !k_region_state(sm)) return;
    const CPU at = *c;
    for (int i = 0; i < kSlots; i++) {
        const SlotRec s = ReadSlot(i);
        if (s.area < 0 || s.area >= static_cast<int>(areas.size()) || !s.own) continue;
        const Area& a = areas[s.area];
        if (a.course == static_cast<int8_t>(g_mem[sm + SmCourse]) && a.scene == static_cast<int32_t>(rd32(sm + SmScene))) continue;
        Own(i, false);
        ThingsShow(at, i, !s.hidden);
    }
}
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
        if (now) Own(i, true), ThingsShow(at, i, false), Show(at, i, true);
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

// An area whose plants are not as they are made now: from a state saved before each kind was one model (2026-12-31), or read while
// the camera looked from lower down (LeansOther). It is read again and then takes its own place, land and plants, in one frame
void RemakeOne(const CPU& at, const std::set<int>& shown, bool around) {
    const auto rdf = [](uint32_t a) { float f; std::memcpy(&f, g_mem + a, 4); return f; };
    for (int i = 0; i < kSlots; i++) {
        const SlotRec s = ReadSlot(i);
        if (s.area < 0 || s.area >= static_cast<int>(areas.size()) || !s.things) continue;
        const bool old = rd32(s.things + 12) != kThingsNow;
        if (!old && !LeansOther(static_cast<int32_t>(rd32(s.things + 16)), rdf(s.things + 20), rdf(s.things + 24))) continue;
        const char* const why = old ? "its plants are an earlier version's" : "its plants lean another way than the game's now";
        int to = -1;
        for (int k = 0; k < kSlots && to < 0; k++) if (const SlotRec f = ReadSlot(k); f.area < 0 && frame_no - f.freed_frame > 3) to = k;
        Prepared p;
        if (to < 0) { SlotFree(at, i, why); return; }   // (no slot free: gone for some frames)
        if (!TakePrepared(s.area, p)) return;           // (asked for: a later frame)
        if (LeansOther(p.lean.angle, p.lean.front[0], p.lean.front[2])) return;
        const int ai = s.area;
        SlotFree(at, i, why);
        if (!SlotLoad(at, to, ai, areas[ai], p)) return;
        while (ThingsMake(at, to)) {}
        if (!shown.count(ai)) Show(at, to, false);
        else ThingsShow(at, to, around && ThingsCan() && !s.own);
        if (s.own) Own(to, true);
        return;
    }
}

int plants_shown = 0;   // (for the times below)
void Frame(CPU* c);
void FrameHook(CPU* c) {
    if (dbg < 2) { Frame(c); return; }
    // what all of this costs the game's thread, and what is drawn for it, every 5 s
    static double sum = 0, most = 0; static unsigned frames = 0, plants = 0, lands = 0;
    const double t0 = Ms();
    Frame(c);
    const double t = Ms() - t0;
    sum += t; most = std::max(most, t); plants += plants_shown;
    if (rd32(kBlock) == kMagic) for (int i = 0; i < kSlots; i++) if (const SlotRec s = ReadSlot(i); s.area >= 0 && !s.hidden) lands++;
    if (++frames < 300) return;
    std::fprintf(stderr, "albw: neighbours: a frame's work here: %.3f ms, at most %.2f; %.1f areas and %.1f plants shown\n", sum / 300., most, lands / 300., plants / 300.);
    sum = most = 0; frames = plants = lands = 0;
}
void Frame(CPU* c) {
    frame_no++;
    plants_shown = 0;
    k_frame_thread_note();   // (kernel.c: the log's late frames)
    albw_coop_frame(c);   // (coop.cpp: the other players' swords and shields go before their area does)
    static const bool off = [] { const char* e = std::getenv("PWR_ALBW_NEIGHBOURS"); return e && *e == '0'; }();
    if (dbg < 0) dbg = LogLevel();
    if (!Ready()) return;
    static unsigned loads = albw_state_loads(), loaded = 0u - 100u;   // (loaded: the frame a state was)
    const bool made = MoveOver(*c);
    if (loads != albw_state_loads()) { loads = albw_state_loads(); loaded = frame_no; view_now = false; if (made) CheckAfterLoad(); }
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
    deep.store(scene == 2 || scene == 3, std::memory_order_relaxed);   // (areas 3 and 4)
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
    if (loaded == frame_no) { cam_seen = albw_world_camera(cam); cam_frame = frame_no - 100u; }   // (the last picture's is of before the state)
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
    LeanNow();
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
    // what is no longer wanted goes: at once with the land only; with the areas around one a frame, once Link is well in the new
    // area (up to seven go at an edge, each with a hundred plants)
    bool freed = false;
    for (int i = 0; i < kSlots; i++) {
        const SlotRec s = ReadSlot(i);
        if (s.area < 0) continue;
        bool keep = s.area < static_cast<int>(areas.size());
        if (keep) { keep = false; for (const auto& w : cand) keep |= w.second == s.area; }
        if (keep) continue;
        if (around && s.area < static_cast<int>(areas.size()) && (fresh || freed)) continue;   // (hidden till then: below)
        SlotFree(at, i, "out of view");
        freed = true;
    }
    view_x = vx; view_z = vz;
    view_now = half_x > 0.f;
    view_hx = half_x > 0.f ? half_x : reach_x; view_hz = half_x > 0.f ? half_z : reach_z;
    look.known = false;
    if (half_x > 0.f) look.Take();   // (the camera of a frame before: how far it goes in one is in the 2)
    static unsigned seen_at[kSlots];
    static const unsigned turns = [] { const char* e = std::getenv("PWR_ALBW_NEIGHBOUR_TURNS"); return e ? static_cast<unsigned>(std::max(std::atoi(e), 0)) : 0u; }();
    if (turns) {
        static unsigned began = 0;
        if (!began) began = frame_no;
        if ((frame_no - began) % turns == 0) { turn = static_cast<int>((frame_no - began) / turns % 5); std::fprintf(stderr, "albw: neighbours: turn %d\n", turn); }
        if (turn == 3) { shown.clear(); for (const auto& w : cand) if (shown.size() < kInView && w.first < 1e6f) shown.insert(w.second); }
    }
    for (int i = 0; i < kSlots; i++) {
        const SlotRec s = ReadSlot(i);
        if (s.area < 0) continue;
        bool on_view = shown.count(s.area) != 0;
        if (on_view && s.area < static_cast<int>(boxes.size())) {
            const std::vector<Box>& parts = columns[s.area];
            if (look.Sees(boxes[s.area], 2.f) && (parts.empty() || std::any_of(parts.begin(), parts.end(), [](const Box& b) { return look.Sees(b, 2.f); }))) seen_at[i] = frame_no;
            on_view = frame_no - seen_at[i] < 30;   // (not on and off again at the view's edge)
        }
        Show(at, i, on_view);
    }
    int plants = 0, before_course = -1, before_scene = -1;
    const bool before = albw_seamless_before(&before_course, &before_scene);
    for (int i = 0; i < kSlots; i++) {
        const SlotRec s = ReadSlot(i);
        if (s.area < 0 || s.area >= static_cast<int>(areas.size()) || !s.things) continue;
        if ((&areas[s.area] == here && !albw_seamless_plants_wait()) || (before && areas[s.area].course == before_course && areas[s.area].scene == before_scene)) Own(i, true);
        {   // (its actors are there though Link isn't: living.cpp)
            static bool lived[kSlots];
            const bool lives = albw_living_here(areas[s.area].course, areas[s.area].scene);
            if (lives || lived[i]) Own(i, lives || &areas[s.area] == here);
            lived[i] = lives;
        }
        plants += ThingsShow(at, i, around && shown.count(s.area) && !ReadSlot(i).own && ThingsCan() && turn != 1 && turn != 3);
    }
    plants_shown = plants;
    if (dbg > 1) { static int told = -1; if (plants != told) { told = plants; std::fprintf(stderr, "albw: neighbours: frame %u: %d plants shown\n", frame_no, plants); } }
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
        else if (!shown.count(w.second)) Show(at, free_i, false);
        break;
    }
    for (const auto& w : cand) { Prepared p; bool loaded = false; for (int i = 0; i < kSlots; i++) loaded |= ReadSlot(i).area == w.second;
        if (!loaded) { std::lock_guard<std::mutex> g2(prep_lock); if (!prepared.count(w.second) && !prep_busy.count(w.second)) { prep_busy.insert(w.second); prep_queue.push_back(w.second); prep_cv.notify_one(); } } }
    RemakeOne(at, shown, around);
    TrimPrepared(cand);
    int left = around && !fresh ? 4 : 0;   // (plants made: a few a frame, of the areas nearest the view first)
    for (const auto& w : cand)
        for (int i = 0; i < kSlots && left; i++) if (ReadSlot(i).area == w.second) while (left && ThingsMake(at, i)) left--;
    LightAsHere(at);
    AnimateAsHere(at, course);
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

// pica.c: a draw whose vertices are in the block (a neighbour's terrain): drawn behind the game's own. 2: an area's land and
// plants, but for a hair where they stand (2026-12-30: all but the trees went well behind the game's ground, for the simple
// models the game had there too. Those are hidden now, and what stands higher is seen, whosever it is: the fence on
// the cliff west of the river was behind that cliff, and water held closer than land came out over the next area's). 1: the forest round the Lost Woods, behind the ground
// it goes on from. 3: Link on Death Mountain, far behind (deep)
extern "C" int albw_neighbour_draw(uint32_t va) {
    if (va < kHeaps || va >= kHeapsEnd) return 0;
    const bool far = deep.load(std::memory_order_relaxed);
    if (rd32(kBlock) == kMagic)
        for (int i = 0; i < kSlots; i++)
            if (const SlotRec s = ReadSlot(i); va >= s.place && va < s.place + s.size) {
                const Area* const a = s.area >= 0 && areas_state.load(std::memory_order_relaxed) == 2 && s.area < static_cast<int>(areas.size()) ? &areas[s.area] : nullptr;
                // the mountain's own areas (3 to 5) stand as high as the one Link is in: behind its clouds they were
                // not seen until he was over the edge (2026-12-31)
                return far && !(a && a->scene >= 2 && a->scene <= 4) ? 3 : a && a->wood < 0 ? 2 : 1;
            }
    return far ? 3 : 1;
}

// seamless.cpp: whether the map is being read just now (the first frames after a start)
bool albw_areas_reading(void) { return areas_state.load() == 1; }
// ... an area of the map: its middle (x, z) and half its size
bool albw_area_square(int course, int scene, float out[4]) {
    if (areas_state.load() != 2) return false;   // (no lock: SwitchHook)
    if (!on_map.count({course, scene})) return false;
    for (const Area& a : areas)
        if (a.wood < 0 && a.course == course && a.scene == scene) { out[0] = a.x; out[1] = a.z; out[2] = a.hx; out[3] = a.hz; return true; }
    return false;
}
// living.cpp: an area's archive, unpacked
std::vector<uint8_t> albw_area_archive(int course, int scene, const char** name) {
    if (areas_state.load() != 2) return {};
    for (const Area& a : areas)
        if (a.wood < 0 && a.course == course && a.scene == scene) {
            if (name) *name = a.archive.c_str();
            const std::vector<uint8_t> szs = RomFile("Archive/" + a.archive + ".szs");
            return Yaz0(szs.data(), szs.size());
        }
    return {};
}
// ... the other areas of its map, the nearest to the picture first, and how far each is from its edge (below 0: in it)
int albw_areas_near(int course, int scene, int* out, float* gap, int most) {
    float q[4];
    if (!albw_area_square(course, scene, q)) return 0;
    const bool seen = view_now && std::fabs(view_x - q[0]) < q[2] + view_hx + 32.f && std::fabs(view_z - q[1]) < q[3] + view_hz + 32.f;   // (else of a place left just now)
    std::vector<std::pair<float, int>> found;
    for (const Area& a : areas) {
        if (a.wood >= 0 || a.course != course || a.scene == scene || !on_map.count({course, a.scene})) continue;
        const float dx = seen ? std::fabs(a.x - view_x) - a.hx - view_hx : std::fabs(a.x - q[0]) - a.hx - q[2], dz = seen ? std::fabs(a.z - view_z) - a.hz - view_hz : std::fabs(a.z - q[1]) - a.hz - q[3];
        found.push_back({std::max(dx, dz), a.scene});
    }
    std::sort(found.begin(), found.end());
    int n = 0;
    for (const auto& f : found) if (n < most) { gap[n] = f.first; out[n++] = f.second; }
    return n;
}
bool albw_areas_unread() { return areas_state.load() != 2; }
bool albw_view_known() { return view_now; }
// ... where the map ends: {x and z of its corner, of the opposite one}
bool albw_map_ends(int course, float out[4]) {
    if (areas_state.load() != 2) return false;
    out[0] = out[1] = 1e9f; out[2] = out[3] = -1e9f;
    for (const Area& a : areas)
        if (a.wood < 0 && a.course == course) { out[0] = std::min(out[0], a.x - a.hx); out[1] = std::min(out[1], a.z - a.hz); out[2] = std::max(out[2], a.x + a.hx); out[3] = std::max(out[3], a.z + a.hz); }
    return out[2] > out[0];
}
// ... how far the ground is seen from below the camera, that much over it: {west, north, east, south}. (The height is the
// caller's: the last picture's camera rises as it is moved off Link, and the two would push each other)
bool albw_ground_seen(float over, float out[4]) {
    float m[12], cot = 0.f;
    if (!albw_camera_view(m, &cot) || cot <= 0.f || P::ViewScale() <= 0.f || P::ViewScaleV() <= 0.f) return false;
    const float tx = P::NativeAspect / (cot * P::ViewScale()), ty = 1.f / (cot * P::ViewScaleV());
    out[0] = out[1] = 1e9f; out[2] = out[3] = -1e9f;
    for (int k = 0; k < 4; k++) {
        float d[3];
        for (int q = 0; q < 3; q++) d[q] = (k & 1 ? tx : -tx) * m[4 * q] + (k & 2 ? ty : -ty) * m[4 * q + 1] - m[4 * q + 2];
        const float t = -over / d[1];
        if (!(t > 0.f && t < 1000.f)) return false;   // (a corner over the horizon)
        out[0] = std::min(out[0], d[0] * t); out[1] = std::min(out[1], d[2] * t); out[2] = std::max(out[2], d[0] * t); out[3] = std::max(out[3], d[2] * t);
    }
    return true;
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
    if (kFreeOld && rt_has_code(kFreeOld)) rt_add_call_hook(kFreeOld, FreeOldHook);
    if (rt_add_call_hook(kMainLoop, MainLoopHook)) std::fprintf(stderr, "albw: neighbours: the terrain around the area drawn where the view reaches past it\n");
}
