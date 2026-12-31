// The areas around Link's live too (2026-12-31): their enemies, people and things are there and go on, as in the one he is in.
//
// The game has one area at a time, and a second one while it scrolls from one to the next. What it calls the current area is a
// set of values in its managers (the map, its rooms, the actors' lists and heaps, the archive models come from); everything an
// actor does goes by them. So each area here has such a set of its own, a context, and is updated by the game's own functions
// with its set in place: first the area Link is in, as always, then each of the others in turn (Pass). Between those the
// managers hold Link's area, so all the rest of the game sees what it always saw.
//   - An area is loaded by MapMgr::load as any other, from its archive (read on a thread here), without what that does besides
//     (the light, the menus, the sky). Its actors are made a few in a frame.
//   - Its memory is in a block of the port's, two heaps for each: the area's (its archive, map and rooms) and its actors'.
//     Nothing is put in the video memory for it.
//   - The models of enemies and the like, the same in every area's archive, are loaded once for all (SharedModels).
//   - The table of all actors is one; ids in it go on being good everywhere. Looking for an actor by its number in the stage's
//     file or by its kind finds those of the area that asks (Find, Next, Count).
//   - An area that is not Link's gives him nothing to talk to or to go through, and no music, camera or change of place.
// All of it is in the game's memory, so a save state from any moment goes on.
//
// Facts it is built on: decomp/src (Scene/TaskMainGame.cpp StageMgr, ActorMgr; Scene/TaskCourse.cpp MapMgr::load, MapRooms).
// For tests: PWR_ALBW_LIVING=<n> (0 off; at most so many areas), PWR_ALBW_LIVING_LOG=1 to 3, PWR_ALBW_LIVING_STILL=1 (loaded, not updated).
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <thread>
#include <utility>
#include <vector>
extern "C" {
#include "../cpu.h"
#include "../kernel.h"
#include "../runtime.h"
}
#include "../release.h"
#include "albw/presentation.h"
#include "living.h"

extern "C" uint32_t k_region_state(uint32_t addr);
extern "C" void k_add_region(uint32_t base, uint32_t size, uint32_t perm, uint32_t state);

namespace {
// ---- the game (North American addresses; release.h finds the others') ----
constexpr GameAddr kStageMgr{0x00709DF8u}, kMapMgr{0x0070C8E0u}, kActorMgr{0x00706E20u}, kResourceMgr{0x00712538u}, kHeapMgr{0x00715210u},
    kEventMgr{0x0070B728u}, kMenuMgr{0x007142C8u}, kWorldRenderer{0x0070B960u}, kPlayerMgr{0x0070FB60u};
constexpr GameAddr kSafeStringVt{0x006F5988u};
constexpr GameAddr kHeapNum{0x0079E080u}, kHeapList{0x0079E088u};   // sead's heaps that are in no other: how many, their list
constexpr GameAddr kExpHeapAt{0x0010CC7Cu};       // ExpHeap::tryCreate(place, size, name, lock)
constexpr GameAddr kExpHeapIn{0x0010B954u};       // ExpHeap::tryCreate(size, name, parent, direction, lock)
constexpr GameAddr kUnitHeap{0x004A0038u};        // UnitHeap::tryCreate(a unit's size, units, name, alignment, parent, lock)
constexpr GameAddr kHeapDestroy{0x0049CAF8u}, kHeapFreeAll{0x0049CB68u}, kHeapFree{0x00580270u};   // ExpHeap::destroy, freeAll, getFreeSize
constexpr GameAddr kSetCurrentHeap{0x0010983Cu}, kNew{0x0010CF28u};
constexpr GameAddr kArchiveMake{0x0025C060u}, kResourceCreate{0x0048FAF8u};   // ArchiveResource(), DirectResource::create(bytes, size, room, its own, heap)
constexpr GameAddr kMapLoad{0x004ABA98u}, kRoomsUpdate{0x002771F4u}, kActorsCalc{0x004C5100u}, kActorsAsk{0x004C43E0u}, kActorSpawn{0x004C4AF4u},
    kActorsDead{0x004C45C4u};                     // MapMgr::load, MapRooms::update, ActorMgr::calc, requestSpawn, spawn, removeDeadActors
constexpr GameAddr kAfterActors{0x00260E30u};     // ActorCircleMgr::update: what StageMgr::update calls right after the actors
constexpr GameAddr kProfileModels{0x0019B064u}, kProfileUnload{0x0026110Cu}, kModelNum{0x002E01ACu};   // ActorProfile::loadModels, unloadModels; getActorModelNum
constexpr GameAddr kModelLoad{0x00504D48u};       // ModelResourceMgr::load
constexpr GameAddr kResourceLoad{0x001E1EDCu};   // GameResourceMgr::load
constexpr GameAddr kIsMass{0x00547AE8u}, kIsSmall{0x00547904u};   // ActorParam::isMass, usesSmallHeap
constexpr GameAddr kFind{0x0052FBDCu}, kNext{0x0052FCA4u}, kCount{0x0052FD14u};   // ActorTable::findByPlacementId, findNextIf, countIf
constexpr GameAddr kAddReceiver{0x004CD7C8u}, kForceReceiver{0x004CDA94u};        // EventMgr::addReceiver, forceAddReceiver
constexpr GameAddr kPhysical{0x001139F8u};        // nngxGetPhysicalAddr; from +4 on it is a function of its own
constexpr GameAddr kExitStage{0x004EFCE8u};       // StageMgr::exitStage

constexpr uint32_t kCourse = 0x18, kScene = 0x1C, kLocation = 0x18, kLastEntrance = 0x24, kPending = 0x48, kPreload = 0x68, kHeapIndex = 0x6A;   // StageMgr
constexpr uint32_t kRooms = 0x38, kCourseInfo = 0x40, kMassUnits = 0x18, kAsked = 0x28, kAskedMost = 0x2C, kAskedFirst = 0x30, kAskedCount = 0x34, kAskedSize = 0x2C4;
constexpr uint32_t kNewActors = 0x3DB8C, kDeadActors = 0x3DB9C, kActors = 0x3DBAC, kActorsOffset = 0x3DBB8, kTable = 0x3DBBC;                     // ActorMgr
constexpr uint32_t kLevels = 0x10, kLevelSize = 0x328, kLevel = 0x1FA4, kCurrentHeap = 0x1FA8, kArchive = 0x1FE4;                                 // GameResourceMgr
constexpr uint32_t kReceivers = 0x38;                                                                                                          // EventMgr::mReceivers
constexpr uint32_t kFlagKinds = 0x34, kPlacement = 0x58, kActorFlags = 0x2C4, kProfile = 0x2D0, kParity = 0x2D4, kDead = 0x2D7;                    // an actor
constexpr uint32_t kProfileName = 0x10, kProfileId = 0x8, kMassBytes = 0x28, kLinkCount = 0x58;                                            // its profile; ActorParam
constexpr uint32_t kCullingThread = 0x2C1B;

// ---- the block ----
// The game's own memory ends far below; as the graphics card's it is 19800000 to 20000000, beside the video memory's copy
// (gpu.h): a vertex buffer's place in a command counts from 18000000 in 28 bits, so nothing past 28000000 would do
constexpr uint32_t kBlock = LIVING_VA, kBlockSize = LIVING_SIZE;
constexpr uint32_t kMagic = 0x3156494Cu;          // "LIV1": this layout
enum : uint32_t { HMagic = 0, HRoot = 4, HNow = 8, HModels = 0xC, HTableMgr = 0x10, HTableOld = 0x14, HTableMost = 0x18, HAfter = 0x1C };
constexpr uint32_t kStrings = kBlock + 0x100u, kContexts = kBlock + 0x1000u, kContextSize = 0x800u, kRing = kBlock + 0x9000u, kTableAt = kBlock + 0x48000u, kHeapsAt = kBlock + 0x80000u;
constexpr int kMost = 16, kFirst = 2, kRingMost = 357, kTableMost = 1024, kOwnRing = 96;   // (contexts 0 and 1: the game's own two stage heaps')
// a context: 0 none, 1 loaded, its actors still made, 2 all there, 3 taken down, its memory still to be let go
enum : uint32_t { CState = 0, CCourse = 4, CScene = 8, CHeap = 0xC, CActorHeap = 0x10, CWaiting = 0x14, CWaitCount = 0x18, CWaitNext = 0x1C, CGone = 0x20, CFiles = 0x24, CReceivers = 0x28, CSaved = 0x80 };
enum : uint32_t { None = 0, Loading = 1, Living = 2, Going = 3 };

int dbg, most_areas = -1;
bool still;
int now;            // the context being run (0: Link's area, the managers' own)
bool loading;       // MapMgr::load for one of ours
bool alone;         // spawn's models, during that

uint32_t At(int i) { return kContexts + static_cast<uint32_t>(i) * kContextSize; }
bool Mapped(uint32_t a) { return a >= 0x00100000u && k_region_state(a) != 0; }
double Ms() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

uint32_t Call(const CPU& at, uint32_t pc, std::initializer_list<uint32_t> args) {
    CPU k = at;
    k.r[13] = (at.r[13] - 0x200u) & ~7u;
    int n = 0;
    for (const uint32_t a : args) { if (n < 4) k.r[n] = a; else wr32(k.r[13] + 4u * static_cast<uint32_t>(n - 4), a); n++; }
    k.r[14] = EXIT_MAGIC;
    k.r[15] = pc & ~1u;
    k.thumb = pc & 1;
    rt_run(&k);
    return k.r[0];
}
thread_local bool inside;
/// The hooked function itself, from its hook.
uint32_t Own(CPU* c) {
    inside = true;
    CPU k = *c;
    k.r[13] = (c->r[13] - 0x200u) & ~7u;
    for (uint32_t i = 0; i < 8; i++) wr32(k.r[13] + 4 * i, rd32(c->r[13] + 4 * i));   // (what it is given on the stack)
    k.r[14] = EXIT_MAGIC;
    rt_run(&k);
    inside = false;
    return k.r[0];
}
void Return(CPU* c, uint32_t value) { c->r[0] = value; c->r[15] = c->r[14]; }

uint32_t String(int slot, const char* s) {   // a SafeString for a call
    const uint32_t obj = kStrings + static_cast<uint32_t>(slot) * 0x80u;
    wr32(obj, kSafeStringVt);
    wr32(obj + 4, obj + 8);
    std::snprintf(reinterpret_cast<char*>(g_mem + obj + 8), 0x70, "%s", s);
    return obj;
}

// ---- what a context is made of: where the managers have it ----
struct Span { uint32_t at, size; };
int Spans(Span* out) {
    const uint32_t m = rd32(kMapMgr), s = rd32(kStageMgr), a = rd32(kActorMgr), g = rd32(kResourceMgr);
    const uint32_t level = g + kLevels + rd32(g + kLevel) * kLevelSize;
    const Span all[] = {
        {m + 0x10, 0x28}, {m + kRooms, 8}, {m + 0x5B44, 0x30}, {m + 0x76A4, 8}, {m + 0x7704, 8}, {m + 0x7728, 8}, {m + 0x7ABC, 4},   // entrance, rooms, offset, number and name, flags, ...
        {rd32(m + kCourseInfo) + 0x10, 4},                                                                                        // the flags' other half: by the area
        {s + kLocation, 0xC}, {s + kHeapIndex, 2},
        {a + kMassUnits, 0x20}, {a + kNewActors, 0xC}, {a + kDeadActors, 0xC}, {a + kActors, 0xC},                                 // the actors' heaps, those asked for, the lists
        {level, kLevelSize}, {g + kCurrentHeap, 8}, {g + kArchive, 4},
    };
    std::copy(std::begin(all), std::end(all), out);
    return static_cast<int>(std::size(all));
}
constexpr int kSpans = 24;
void Store(int i) {
    Span s[kSpans];
    uint32_t to = At(i) + CSaved;
    for (int k = 0, n = Spans(s); k < n; k++) { std::memcpy(g_mem + to, g_mem + s[k].at, s[k].size); to += (s[k].size + 3) & ~3u; }
}
void Load(int i) {
    Span s[kSpans];
    uint32_t from = At(i) + CSaved;
    for (int k = 0, n = Spans(s); k < n; k++) { std::memcpy(g_mem + s[k].at, g_mem + from, s[k].size); from += (s[k].size + 3) & ~3u; }
}
/// An area's set in the managers' place for as long as this lives. What an actor there may write of where Link comes back to is undone.
struct In {
    int was;
    uint8_t last[0xC];
    explicit In(int i) : was(now) {
        std::memcpy(last, g_mem + rd32(kStageMgr) + kLastEntrance, sizeof last);
        Store(static_cast<int>(rd32(kBlock + HNow)));
        Load(i);
        now = i;
    }
    ~In() {
        Store(now);
        Load(static_cast<int>(rd32(kBlock + HNow)));
        now = was;
        std::memcpy(g_mem + rd32(kStageMgr) + kLastEntrance, last, sizeof last);
    }
};

// ---- the block, and what of the game's is made larger ----
bool Ready(const CPU& at) {
    if (k_region_state(kBlock) == 0) k_add_region(kBlock, kBlockSize, 3, 7);   // (again after a state loaded without it)
    if (rd32(kBlock) != kMagic) {
        std::memset(g_mem + kBlock, 0, kHeapsAt - kBlock);
        const uint32_t root = Call(at, kExpHeapAt, {kHeapsAt, kBlockSize - (kHeapsAt - kBlock), String(0, "LivingAreas"), 1});
        if (!root) return false;
        wr32(kBlock + HRoot, root);
        wr32(kBlock + HNow, rd16(rd32(kStageMgr) + kHeapIndex));
        wr32(kBlock, kMagic);
    }
    // the root where the game looks for the heap something it deletes is in
    const uint32_t root = rd32(kBlock + HRoot), num = rd32(kHeapNum), list = rd32(kHeapList);
    bool there = false;
    for (uint32_t i = 0; i < num; i++) there |= rd32(list + 4 * i) == root;
    if (!there) {
        if (num >= rd32(kHeapNum + 4) || num > 16) { std::fprintf(stderr, "albw: living: the game has no room for another heap (%u)\n", num); return false; }
        wr32(list + 4 * num, root);
        wr32(kHeapNum, num + 1);
    }
    // the table of all actors: 357 places, and past them it writes over the first; its ids have room for 1024
    const uint32_t mgr = rd32(kActorMgr), table = mgr + kTable;
    if (rd32(table + 4) != kTableAt) {
        const uint32_t old = rd32(table + 4), most = rd32(table), end = rd32(table + 0xC);
        if (!Mapped(old) || most > kTableMost || end < old || end > old + 4 * most) return false;
        std::memset(g_mem + kTableAt, 0, 4 * kTableMost);
        std::memcpy(g_mem + kTableAt, g_mem + old, 4 * most);
        wr32(kBlock + HTableMgr, mgr); wr32(kBlock + HTableOld, old); wr32(kBlock + HTableMost, most);
        wr32(table, kTableMost);
        wr32(table + 4, kTableAt);
        wr32(table + 0xC, kTableAt + (end - old));
    }
    return true;
}
/// The game's own table again, once none of ours is in it (the actors left have places that it has).
void TableBack() {
    const uint32_t mgr = rd32(kActorMgr), table = mgr + kTable;
    if (rd32(kBlock) != kMagic || rd32(table + 4) != kTableAt || rd32(kBlock + HTableMgr) != mgr) return;
    const uint32_t old = rd32(kBlock + HTableOld), most = rd32(kBlock + HTableMost), used = (rd32(table + 0xC) - kTableAt) / 4;
    if (used > most) return;
    std::memcpy(g_mem + old, g_mem + kTableAt, 4 * most);
    wr32(table, most);
    wr32(table + 4, old);
    wr32(table + 0xC, old + 4 * used);
    if (rd32(table + 8) >= most) wr32(table + 8, 0);
}

// ---- reading ----
std::mutex read_lock;
std::condition_variable read_cv;
std::deque<std::pair<int, int>> read_queue;
std::set<std::pair<int, int>> read_busy;
std::map<std::pair<int, int>, std::vector<uint8_t>> read_done;
bool read_started;
void Reader() {
    for (;;) {
        std::pair<int, int> of;
        {
            std::unique_lock<std::mutex> g(read_lock);
            read_cv.wait(g, [] { return !read_queue.empty(); });
            of = read_queue.front();
            read_queue.pop_front();
        }
        std::vector<uint8_t> bytes = albw_area_archive(of.first, of.second, nullptr);
        std::lock_guard<std::mutex> g(read_lock);
        read_done[of] = std::move(bytes);
    }
}
/// An area's archive if it is read (kept until Forget), else asked for.
const std::vector<uint8_t>* Archive(int course, int scene) {
    std::lock_guard<std::mutex> g(read_lock);
    if (!read_started) { read_started = true; std::thread(Reader).detach(); }
    const auto it = read_done.find({course, scene});
    if (it != read_done.end()) return &it->second;   // (a map's places stay where they are)
    if (read_busy.insert({course, scene}).second) { read_queue.push_back({course, scene}); read_cv.notify_one(); }
    return nullptr;
}
void Forget(int course, int scene) { std::lock_guard<std::mutex> g(read_lock); read_done.erase({course, scene}); read_busy.erase({course, scene}); }

// ---- an area loaded ----
uint32_t NewHeap(const CPU& at, uint32_t size, const char* name, uint32_t parent) { return Call(at, kExpHeapIn, {size, String(1, name), parent, 1, 0}); }
uint32_t Units(const CPU& at, uint32_t size, uint32_t num, const char* name, uint32_t parent) { return num ? Call(at, kUnitHeap, {size, num, String(1, name), 4, parent, 0}) : 0; }
constexpr uint32_t kUnitRoom = 0x100;

struct Need { uint32_t big = 0, small = 0, mass = 0, bytes = 0; };
void NeedOf(const CPU& at, uint32_t param, Need& n) {
    const uint32_t profile = rd32(param);
    if (Call(at, kIsMass, {param})) { n.mass++; n.bytes += (rd32(profile + kMassBytes) * rd8(param + kLinkCount) << 10) + 0x1000u + 0x80u; }
    else if (Call(at, kIsSmall, {param, rd32(profile + kProfileId)})) n.small++;
    else n.big++;
}

bool LoadArea(const CPU& at, int i, int course, int scene, const std::vector<uint8_t>& raw) {
    const double t0 = Ms();
    const uint32_t root = rd32(kBlock + HRoot), heaps = rd32(kHeapMgr), mapmgr = rd32(kMapMgr), stage = rd32(kStageMgr), actors = rd32(kActorMgr), res = rd32(kResourceMgr);
    const uint32_t bytes = static_cast<uint32_t>(raw.size()), room = (bytes + 0x7Fu) & ~0x7Fu;
    const uint32_t c = At(i);
    std::memset(g_mem + c, 0, kContextSize);
    Store(i);   // (what loading does not set stays as it is: the names' own tables)
    const uint32_t heap = NewHeap(at, room + 0x200000u, "Area", root);
    if (!heap) { std::fprintf(stderr, "albw: living: no room for area %d of course %d (%u KB; %u KB free)\n", scene + 1, course, (room + 0x200000u) >> 10, Call(at, kHeapFree, {root}) >> 10); return false; }
    wr32(c + CCourse, static_cast<uint32_t>(course)); wr32(c + CScene, static_cast<uint32_t>(scene)); wr32(c + CHeap, heap);
    const uint32_t files = NewHeap(at, 0x100000u, "AreaFiles", heap);   // (the map's own heap takes all that is left when it is loaded)
    wr32(c + CFiles, files);
    const uint32_t head = c + CReceivers;
    wr32(head, head); wr32(head + 4, head); wr32(head + 8, 0); wr32(head + 0xC, rd32(rd32(kEventMgr) + kReceivers + 0xC));
    const uint32_t before = Call(at, kSetCurrentHeap, {heaps, heap});
    const uint32_t data = Call(at, kNew, {room, heap, 0x80}), archive = Call(at, kNew, {0x200, heap, 4});
    bool ok = data && archive && files;
    if (ok) {
        std::memcpy(g_mem + data, raw.data(), bytes);
        rt_mem_written(data, data + bytes);
        Call(at, kArchiveMake, {archive});
        Call(at, kResourceCreate, {archive + 0x10, data, bytes, room, 1, heap});
        g_mem[archive + 0xE0] = 3;
        g_mem[archive + 0xE1] = 4;
    }
    Need need;
    uint32_t count = 0;
    if (ok) {
        // the managers as for a new area, then the game's own loading of it
        std::array<uint8_t, 0x20> menu{};   // (what the menus are to have ready: by the area Link is in)
        const uint32_t menus = rd32(kMenuMgr), shadow = Mapped(menus) ? rd32(menus + 0x12C) : 0, flags = Mapped(menus) ? rd8(menus + 0x340) : 0;
        if (Mapped(shadow)) std::memcpy(menu.data(), g_mem + shadow + 0x10, 4);
        const uint32_t player = rd32(kPlayerMgr);
        (void)player;
        In in(i == now ? 0 : i);
        const uint32_t level = res + kLevels + rd32(res + kLevel) * kLevelSize;
        wr32(level, files); wr32(level + 4, files); wr32(level + 8, files);
        wr32(level + 0xC, 0); wr32(level + 0x10, 196); wr32(level + 0x14, level + 0x18);
        wr32(res + kCurrentHeap, files); wr32(res + kCurrentHeap + 4, level + 0xC);
        wr32(res + kArchive, archive);
        wr32(actors + kAsked, kRing); wr32(actors + kAskedMost, kRingMost); wr32(actors + kAskedFirst, 0); wr32(actors + kAskedCount, 0);
        for (const uint32_t l : {kNewActors, kDeadActors, kActors}) { wr32(actors + l, actors + l); wr32(actors + l + 4, actors + l); wr32(actors + l + 8, 0); }
        g_mem[stage + kCourse] = static_cast<uint8_t>(course); wr32(stage + kScene, static_cast<uint32_t>(scene)); wr32(stage + kLocation + 8, 0);
        wr16(stage + kHeapIndex, static_cast<uint16_t>(i));
        wr32(mapmgr + kRooms, 0); wr32(mapmgr + kRooms + 4, 0);
        const uint32_t returns = rd32(mapmgr + 0x7704);
        (void)returns;
        loading = true;
        Call(at, kMapLoad, {mapmgr});
        loading = false;
        // those asked for wait in the area's own memory; what it will need for them, and for those of its rooms not entered yet
        count = rd32(actors + kAskedCount);
        const uint32_t rooms = rd32(mapmgr + kRooms);
        for (uint32_t k = 0; k < count; k++) NeedOf(at, kRing + k * kAskedSize, need);
        const uint32_t placed = Mapped(rooms) ? rd32(rooms + 0x10) : 0;
        for (uint32_t k = 0; k < placed && k < 384; k++) NeedOf(at, rd32(rd32(rooms + 0x18) + 4 * k), need);
        if (dbg > 1) std::fprintf(stderr, "albw: living: %d: map loaded, %u KB of its heap free\n", i, Call(at, kHeapFree, {heap}) >> 10);
        const uint32_t waiting = count ? Call(at, kNew, {count * kAskedSize, heap, 4}) : 0, ring = Call(at, kNew, {kOwnRing * kAskedSize, heap, 4});
        ok = (waiting || !count) && ring;
        if (ok) {
            std::memcpy(g_mem + waiting, g_mem + kRing, count * kAskedSize);
            wr32(actors + kAsked, ring); wr32(actors + kAskedMost, kOwnRing); wr32(actors + kAskedFirst, 0); wr32(actors + kAskedCount, 0);
            need.big += 12; need.small += 24; need.bytes += need.mass ? 0x4000u : 0;
            const uint32_t size = need.big * 0x8000u + need.small * 0x1800u + need.bytes + 8 * kUnitRoom + 0x400u;
            const uint32_t mine = NewHeap(at, size, "AreaActors", root);
            wr32(c + CActorHeap, mine);
            ok = mine != 0;
            if (ok) {
                wr32(actors + kMassUnits, 0);
                wr32(actors + kMassUnits + 4, need.bytes ? NewHeap(at, need.bytes + 0x200u, "AreaMass", mine) : 0);
                wr32(actors + kMassUnits + 8, Units(at, 0x1800, need.small, "AreaSmall", mine));
                wr32(actors + kMassUnits + 0xC, Units(at, 0x8000, need.big, "AreaBig", mine));
                ok = rd32(actors + kMassUnits + 8) && rd32(actors + kMassUnits + 0xC);
            } else std::fprintf(stderr, "albw: living: no room for the actors of area %d of course %d (%u KB; %u KB free)\n", scene + 1, course, size >> 10, Call(at, kHeapFree, {root}) >> 10);
        }
        wr32(c + CWaiting, waiting); wr32(c + CWaitCount, count); wr32(c + CWaitNext, 0);
        if (Mapped(menus)) g_mem[menus + 0x340] = static_cast<uint8_t>(flags);
        if (Mapped(shadow)) std::memcpy(g_mem + shadow + 0x10, menu.data(), 4);
    }
    Call(at, kSetCurrentHeap, {heaps, before});
    wr32(c + CState, Loading);
    if (dbg > 0)
        std::fprintf(stderr, "albw: living: %d: area %d of course %d %s in %.1f ms: archive %u KB, %u KB of its heap free, %u KB of its files', %u actors wait (%u large, %u small, %u by the mass, %u KB), %u KB left\n",
                     i, scene + 1, course, ok ? "loaded" : "FAILED", Ms() - t0, bytes >> 10, Call(at, kHeapFree, {heap}) >> 10, files ? Call(at, kHeapFree, {files}) >> 10 : 0, count, need.big, need.small, need.mass, need.bytes >> 10, Call(at, kHeapFree, {root}) >> 10);
    return ok;
}

/// An area taken down: its actors, then its map. Its memory is let go a few frames later (the last picture's commands read it).
void Unload(const CPU& at, int i, const char* why) {
    const uint32_t c = At(i), state = rd32(c + CState);
    if (state != Loading && state != Living) return;
    const uint32_t renderer = rd32(kWorldRenderer), heaps = rd32(kHeapMgr), mgr = rd32(kActorMgr);
    if (Mapped(renderer)) g_mem[renderer + kCullingThread] = 0;
    const uint32_t before = Call(at, kSetCurrentHeap, {heaps, rd32(c + CHeap)});
    {
        In in(i);
        const uint32_t offset = rd32(mgr + kActorsOffset);
        int n = 0;
        for (const uint32_t list : {kActors, kNewActors})
            for (uint32_t node = rd32(mgr + list + 4); Mapped(node) && node != mgr + list && n < 4096; node = rd32(node + 4), n++) g_mem[node - offset + kDead] = 1;
        Call(at, kActorsDead, {mgr});
        Call(at, kHeapFreeAll, {rd32(c + CHeap)});
        if (rd32(c + CActorHeap)) Call(at, kHeapFreeAll, {rd32(c + CActorHeap)});
    }
    Call(at, kSetCurrentHeap, {heaps, before});
    if (dbg > 0) std::fprintf(stderr, "albw: living: %d: area %d of course %d gone (%s)\n", i, rd32(c + CScene) + 1, rd32(c + CCourse), why);
    wr32(c + CState, Going);
    wr32(c + CGone, 0);
}
void LetGo(const CPU& at, bool all) {
    for (int i = kFirst; i < kMost; i++) {
        const uint32_t c = At(i);
        if (rd32(c + CState) != Going) continue;
        wr32(c + CGone, rd32(c + CGone) + 1);
        if (!all && rd32(c + CGone) < 5) continue;
        for (const uint32_t h : {rd32(c + CActorHeap), rd32(c + CHeap)}) if (h) Call(at, kHeapDestroy, {h});
        wr32(c + CState, None);
    }
}

// ---- a frame ----
/// An area's turn: its rooms, a few more of its actors made, and all of them updated.
void Pass(const CPU& at, int i, double until) {
    const uint32_t c = At(i), mgr = rd32(kActorMgr), map = rd32(kMapMgr);
    In in(i);
    if (rd32(c + CState) == Loading) {
        const uint32_t count = rd32(c + CWaitCount), from = rd32(c + CWaiting);
        uint32_t next = rd32(c + CWaitNext);
        int made = 0;
        while (next < count && made < 24 && (!made || Ms() < until)) { Call(at, kActorsAsk, {mgr, from + next * kAskedSize}); next++; made++; }
        wr32(c + CWaitNext, next);
        if (next == count) wr32(c + CState, Living);
    }
    if (still && rd32(mgr + kAskedCount) == 0) return;
    if (const uint32_t rooms = rd32(map + kRooms); Mapped(rooms)) Call(at, kRoomsUpdate, {rooms});
    Call(at, kActorsCalc, {mgr});
}

bool Wanted(int* course, int* scene) {
    namespace P = ALBW::Presentation;
    const uint32_t s = rd32(kStageMgr);
    if (most_areas <= 0 || !Mapped(s) || !P::seamless.load(std::memory_order_relaxed) || P::original.load(std::memory_order_relaxed)) return false;
    *course = static_cast<int8_t>(rd8(s + kCourse));
    *scene = static_cast<int32_t>(rd32(s + kScene));
    const uint32_t g = rd32(kResourceMgr);
    if (!Mapped(g) || rd32(g + kLevel) != 4 + rd32(g + 0x1FA0)) return false;
    float q[4];
    return (*course == 0 || *course == 1) && static_cast<int8_t>(rd8(s + kPending)) == -1 && albw_area_square(*course, *scene, q);
}
void Clear(const CPU& at, const char* why) {
    if (k_region_state(kBlock) == 0 || rd32(kBlock) != kMagic) return;
    for (int i = kFirst; i < kMost; i++) Unload(at, i, why);
}

/// Right after Link's area has had its turn, once a frame.
void AfterActors(CPU* c) {
    if (now || !kStageMgr) return;
    int course, scene;
    if (!Wanted(&course, &scene)) { Clear(*c, "not wanted here"); if (k_region_state(kBlock) && rd32(kBlock) == kMagic) LetGo(*c, false); return; }
    if (!Ready(*c)) return;
    LetGo(*c, false);
    int beside[24];
    int n = std::min(albw_areas_beside(course, scene, beside, 24), std::min(most_areas, kMost - kFirst));
    for (int i = kFirst; i < kMost; i++) {
        const uint32_t x = At(i);
        if (rd32(x + CState) != Loading && rd32(x + CState) != Living) continue;
        const bool keep = static_cast<int>(rd32(x + CCourse)) == course && std::find(beside, beside + n, static_cast<int>(rd32(x + CScene))) != beside + n;
        if (!keep) Unload(*c, i, "too far");
    }
    // one more loaded at a time, once the one before has all its actors
    int free = 0;
    bool busy = false;
    std::set<int> have;
    for (int i = kMost - 1; i >= kFirst; i--) {
        const uint32_t state = rd32(At(i) + CState);
        if (state == None) free = i;
        if (state == Loading) busy = true;
        if (state == Loading || state == Living) have.insert(static_cast<int>(rd32(At(i) + CScene)));
    }
    static std::set<std::pair<int, int>> failed;
    if (!busy && free)
        for (int k = 0; k < n; k++) {
            if (have.count(beside[k]) || failed.count({course, beside[k]})) continue;
            const std::vector<uint8_t>* raw = Archive(course, beside[k]);
            if (!raw) break;
            if (raw->empty() || !LoadArea(*c, free, course, beside[k], *raw)) { failed.insert({course, beside[k]}); Unload(*c, free, "failed"); }
            Forget(course, beside[k]);
            break;
        }
    const double t0 = Ms(), until = t0 + 1.5;
    double each[kMost] = {};
    for (int i = kFirst; i < kMost; i++) {
        const uint32_t state = rd32(At(i) + CState);
        if (state != Loading && state != Living) continue;
        const double t = Ms();
        Pass(*c, i, until);
        each[i] = Ms() - t;
    }
    if (dbg > 0) {
        static unsigned frame;
        static double sum, worst;
        const double t = Ms() - t0;
        sum += t; worst = std::max(worst, t);
        if (++frame % 120 == 0) {
            std::fprintf(stderr, "albw: living: the others' turns %.2f ms a frame, %.2f at most:", sum / 120, worst);
            for (int i = kFirst; i < kMost; i++) if (each[i] > 0) std::fprintf(stderr, " %d:%.2f", i, each[i]);
            const uint32_t table = rd32(kActorMgr) + kTable;
            int alive = 0;
            for (uint32_t p = rd32(table + 4); p < rd32(table + 0xC); p += 4) alive += rd32(p) != 0;
            std::fprintf(stderr, "; %d actors in all, %u KB left\n", alive, Call(*c, kHeapFree, {rd32(kBlock + HRoot)}) >> 10);
            sum = worst = 0;
        }
    }
}

// ---- hooks ----
/// What an area must not do while it is not Link's: nothing instead.
void NotHere(CPU* c) { if (now) Return(c, 0); }
void NotLoading(CPU* c) { if (loading) Return(c, 0); }

/// An actor's models wait until it is made (all of an area's at once took up to 100 ms).
void ProfileModels(CPU* c) { if (loading && !alone && !inside) Return(c, 0); }
/// ... but one of the map's own is made at once: in a heap of its own in the map's, as the area's are not there yet.
void Spawn(CPU* c) {
    if (!loading || inside) return;
    const uint32_t mgr = rd32(kActorMgr), param = c->r[1];
    if (dbg > 1) std::fprintf(stderr, "albw: living: %d: made at once: %s\n", now, reinterpret_cast<const char*>(g_mem + rd32(rd32(param) + kProfileName)));
    wr32(mgr + kMassUnits + 8, Units(*c, 0x1800, 1, "AreaMapSmall", 0));
    wr32(mgr + kMassUnits + 0xC, Units(*c, 0x8000, 1, "AreaMap", 0));
    alone = true;
    const uint32_t r = Own(c);
    alone = false;
    Return(c, r);
}
const char* Chars(uint32_t string) { const uint32_t at = Mapped(string) ? rd32(string + 4) : 0; return Mapped(at) ? reinterpret_cast<const char*>(g_mem + at) : "?"; }
void ResourceLoad(CPU* c) {   // (the log's)
    if (!now || inside) return;
    const std::string path = Chars(c->r[1]);
    const uint32_t arg = c->r[1], archive = rd8(arg + 0x35), copies = rd8(arg + 0x37), listed = rd8(arg + 0x38), r = Own(c);
    std::fprintf(stderr, "albw: living: %d: file %s (archive %d, copied %u, unlisted %u): %08x, %u bytes\n", now, path.c_str(), static_cast<int8_t>(archive), copies, listed, r, Mapped(r) ? rd32(r + 0x18) : 0);
    Return(c, r);
}
/// Nothing of an area goes to the video memory: only one area's has room there.
void ModelLoad(CPU* c) { if (now) g_mem[c->r[1] + 0x4C] = 0; }

/// An actor by its number in the stage's file, by its kind, or how many: of the area that asks. (The numbers begin anew in every file.)
bool Of(uint32_t actor) {
    const int of = now ? now : static_cast<int>(rd16(rd32(kStageMgr) + kHeapIndex));
    return rd8(actor + kParity) == of || (rd8(actor + kActorFlags) & 1);
}
bool Enlarged(uint32_t table) { return rd32(table + 4) == kTableAt; }
void Find(CPU* c) {
    const uint32_t table = c->r[0];
    if (!Enlarged(table)) return;
    const int32_t id = static_cast<int32_t>(c->r[1]);
    int32_t skip = static_cast<int32_t>(c->r[2]);
    uint32_t found = 0;
    if (id > 0)
        for (uint32_t p = rd32(table + 4), end = rd32(table + 0xC); p < end && !found; p += 4)
            if (const uint32_t a = rd32(p); a && !rd8(a + kDead) && static_cast<int16_t>(rd16(a + kPlacement)) == id && Of(a) && --skip < 0) found = a;
    Return(c, found);
}
bool Passes(const CPU& at, uint32_t filter, uint32_t actor) { return (Call(at, rd32(rd32(filter)), {filter, actor}) & 0xFF) != 0; }
void Next(CPU* c) {
    const uint32_t table = c->r[0], filter = c->r[1], start = c->r[2];
    if (!Enlarged(table)) return;
    uint32_t p = start;
    if (start < kTableAt || start > rd32(table + 0xC)) p = rd32(table + 0xC);
    else for (; p != rd32(table + 0xC); p += 4) if (const uint32_t a = rd32(p); a && !rd8(a + kDead) && Of(a) && Passes(*c, filter, a)) break;
    Return(c, p);
}
void Count(CPU* c) {
    const uint32_t table = c->r[0], filter = c->r[1];
    if (!Enlarged(table)) return;
    uint32_t n = 0;
    for (uint32_t p = kTableAt; p != rd32(table + 0xC); p += 4) if (const uint32_t a = rd32(p); a && !rd8(a + kDead) && Of(a) && Passes(*c, filter, a)) n++;
    Return(c, n);
}
/// What an area has to say to Link goes on a list of its own, which nobody asks until he is there.
void Receiver(CPU* c) { if (now && c->r[0] == rd32(kEventMgr)) c->r[0] = At(now) + CReceivers - kReceivers; }
void Physical(CPU* c) { if (c->r[0] - kBlock < kBlockSize) Return(c, c->r[0] - kBlock + LIVING_PA); }
void ExitStage(CPU* c) { if (!now) { Clear(*c, "the stage ends"); if (k_region_state(kBlock) && rd32(kBlock) == kMagic) LetGo(*c, true); TableBack(); } }
}  // namespace

bool albw_living_pass() { return now != 0; }
bool albw_living_here(int course, int scene) {
    if (most_areas <= 0 || k_region_state(kBlock) == 0 || rd32(kBlock) != kMagic) return false;
    for (int i = kFirst; i < kMost; i++)
        if (rd32(At(i) + CState) == Living && static_cast<int>(rd32(At(i) + CCourse)) == course && static_cast<int>(rd32(At(i) + CScene)) == scene) return true;
    return false;
}

extern "C" void albw_living_install(void) {
    const char* e = std::getenv("PWR_ALBW_LIVING");
    most_areas = e ? std::atoi(e) : 0;
    if (most_areas <= 0) return;
    dbg = (e = std::getenv("PWR_ALBW_LIVING_LOG")) ? std::max(std::atoi(e), 1) : 0;
    still = (e = std::getenv("PWR_ALBW_LIVING_STILL")) && *e == '1';
    const GameAddr needed[] = {kExpHeapAt, kExpHeapIn, kUnitHeap, kHeapDestroy, kHeapFreeAll, kHeapFree, kSetCurrentHeap, kNew, kArchiveMake, kResourceCreate, kMapLoad, kRoomsUpdate, kActorsCalc,
        kActorsAsk, kActorSpawn, kActorsDead, kAfterActors, kProfileModels, kModelLoad, kIsMass, kIsSmall, kFind, kNext, kCount, kAddReceiver, kForceReceiver, kPhysical, kExitStage};
    // not to happen for an area that is not Link's: a change of place, music, the camera (decomp: Scene/StageMgr, Sound/SoundMgr, Camera/CameraMgr)
    const GameAddr not_here[] = {{0x004EF418u}, {0x004EF408u}, {0x004EFAE4u}, {0x004EFA7Cu}, {0x004EF64Cu},
        {0x00259354u}, {0x00297298u}, {0x00296B84u}, {0x004EC4FCu}, {0x004E9CD4u}, {0x004EC66Cu}, {0x004EBB28u}, {0x002944C4u}, {0x004EB4C8u}, {0x00293F34u}, {0x00295B6Cu}, {0x00295F98u},
        {0x004ED600u}, {0x004ED534u}, {0x004ED5E4u}, {0x004ED620u}, {0x004ED4DCu}, {0x004ED474u}};
    // ... nor when it is loaded: SceneEnvMgr::enterRoom, LightMgr::applyPlayerLights, the sky, MapMgr::addRecentStage, PlayerMgr::setItemsDisabled
    const GameAddr not_loading[] = {{0x002724E0u}, {0x0016B8DCu}, {0x0027B7B4u}, {0x004AC884u}, {0x00361580u}};
    const auto missing = [](const GameAddr& a) {
        if (a && rt_has_code(a)) return false;
        std::fprintf(stderr, "albw: living: %06X is not where this game has it: the areas around stay as they are\n", a.usa);
        return true;
    };
    for (const GameAddr& a : needed) if (missing(a)) { most_areas = 0; return; }
    for (const GameAddr& a : not_here) if (missing(a)) { most_areas = 0; return; }
    for (const GameAddr& a : not_loading) if (missing(a)) { most_areas = 0; return; }
    for (const GameAddr& a : not_here) rt_add_call_hook(a, NotHere);
    for (const GameAddr& a : not_loading) rt_add_call_hook(a, NotLoading);
    rt_add_call_hook(kAfterActors, AfterActors);
    rt_add_call_hook(kProfileModels, ProfileModels);
    rt_add_call_hook(kActorSpawn, Spawn);
    rt_add_call_hook(kModelLoad, ModelLoad);
    rt_add_call_hook(kFind, Find);
    rt_add_call_hook(kNext, Next);
    rt_add_call_hook(kCount, Count);
    rt_add_call_hook(kAddReceiver, Receiver);
    rt_add_call_hook(kForceReceiver, Receiver);
    rt_add_call_hook(kPhysical, Physical);
    rt_add_call_hook(kPhysical + 4u, Physical);
    rt_add_call_hook(kExitStage, ExitStage);
    if (dbg > 1 && kResourceLoad && rt_has_code(kResourceLoad)) rt_add_call_hook(kResourceLoad, ResourceLoad);
}
