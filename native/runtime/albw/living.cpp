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
extern "C" double albw_test_clock(double t0);
extern "C" void albw_scene_note(const char* path);
extern "C" void k_add_region(uint32_t base, uint32_t size, uint32_t perm, uint32_t state);

namespace {
// ---- the game (North American addresses; release.h finds the others') ----
constexpr GameAddr kStageMgr{0x00709DF8u}, kTasks{0x00712468u}, kMapMgr{0x0070C8E0u}, kActorMgr{0x00706E20u}, kResourceMgr{0x00712538u}, kHeapMgr{0x00715210u},
    kEventMgr{0x0070B728u}, kMenuMgr{0x007142C8u}, kWorldRenderer{0x0070B960u}, kPlayerMgr{0x0070FB60u};
constexpr GameAddr kSafeStringVt{0x006F5988u};
constexpr GameAddr kHeapNum{0x0079E080u}, kHeapList{0x0079E088u};   // sead's heaps that are in no other: how many, their list
constexpr GameAddr kExpHeapAt{0x0010CC7Cu};       // ExpHeap::tryCreate(place, size, name, lock)
constexpr GameAddr kExpHeapIn{0x0010B954u};       // ExpHeap::tryCreate(size, name, parent, direction, lock)
constexpr GameAddr kUnitHeap{0x004A0038u};        // UnitHeap::tryCreate(a unit's size, units, name, alignment, parent, lock)
constexpr GameAddr kHeapDestroy{0x0049CAF8u}, kHeapFreeAll{0x0049CB68u}, kHeapFree{0x00580270u};   // ExpHeap::destroy, freeAll, getFreeSize
constexpr GameAddr kFrameFree{0x00580E64u};       // FrameHeap::getFreeSize
constexpr GameAddr kHeapAdjust{0x0049C924u}, kHeapGive{0x0049C840u};   // ExpHeap::adjust (what is free at its end goes back), free (a block)
constexpr GameAddr kSetCurrentHeap{0x0010983Cu}, kNew{0x0010CF28u};
constexpr GameAddr kArchiveMake{0x0025C060u}, kResourceCreate{0x0048FAF8u};   // ArchiveResource(), DirectResource::create(bytes, size, room, its own, heap)
constexpr GameAddr kMapLoad{0x004ABA98u}, kRoomsUpdate{0x002771F4u}, kActorsCalc{0x004C5100u}, kActorsAsk{0x004C43E0u}, kActorSpawn{0x004C4AF4u},
    kActorsDead{0x004C45C4u};                     // MapMgr::load, MapRooms::update, ActorMgr::calc, requestSpawn, spawn, removeDeadActors
constexpr GameAddr kAfterActors{0x00260E30u};     // ActorCircleMgr::update: what StageMgr::update calls right after the actors
constexpr GameAddr kProfileModels{0x0019B064u}, kProfileUnload{0x0026110Cu}, kModelNum{0x002E01ACu};   // ActorProfile::loadModels, unloadModels; getActorModelNum
constexpr GameAddr kModelLoad{0x00504D48u};       // ModelResourceMgr::load
constexpr GameAddr kProfiles{0x00727C28u};        // the actors' profiles, by actor id
constexpr GameAddr kModelVisible{0x004CF478u};    // ActorModel::setVisible(model, on)
constexpr GameAddr kResourceLoad{0x001E1EDCu};   // GameResourceMgr::load
constexpr GameAddr kIsMass{0x00547AE8u}, kIsSmall{0x00547904u};   // ActorParam::isMass, usesSmallHeap
constexpr GameAddr kFind{0x0052FBDCu}, kNext{0x0052FCA4u}, kCount{0x0052FD14u};   // ActorTable::findByPlacementId, findNextIf, countIf
constexpr GameAddr kAddReceiver{0x004CD7C8u}, kForceReceiver{0x004CDA94u};        // EventMgr::addReceiver, forceAddReceiver
constexpr GameAddr kPhysical{0x001139F8u};        // nngxGetPhysicalAddr; from +4 on it is a function of its own
constexpr GameAddr kExitStage{0x004EFCE8u};       // StageMgr::exitStage
constexpr GameAddr kInsert{0x004C4C80u};          // ActorMgr::insertActor
constexpr GameAddr kAddCollider{0x004A8BFCu};     // CollisionMgr::addCollider(collider, layer)
// what a change of area does beside the map (StageMgr::switchToPreloaded, 004EF7EC)
constexpr GameAddr kEnvMgr{0x0070BC60u}, kSceneCameraMgr{0x00708A50u}, kLightMgr{0x0070BB18u}, kPlayerObjectMgr{0x00711010u}, kCameraMgr{0x00708998u}, kSoundMgr{0x00711F50u}, kLimitAreaMgr{0x00708974u}, kEffectMgr{0x0070A500u}, kCullingMgr{0x0070B928u}, kPartEntry{0x001B80C0u}, kModelEntry{0x003A40D0u};   // (the last two: constructors of the culler's entries)
constexpr GameAddr kEnvExit{0x002738C0u}, kEnvPrepare{0x0027170Cu}, kEnvEnterRoom{0x002724E0u}, kCameraSelect{0x003280C4u}, kLightChange{0x0016B6F4u}, kPlayerChange{0x001DD34Cu},
    kCameraChange{0x004ED4B0u}, kMenuExit{0x0051C900u}, kMenuPrepare{0x00519594u}, kMusic{0x004EA1E4u}, kRecent{0x004AC884u}, kPlayerLights{0x0016B8DCu}, kItemsOff{0x00361580u};

constexpr uint32_t kCourse = 0x18, kScene = 0x1C, kLocation = 0x18, kLastEntrance = 0x24, kPending = 0x48, kPreload = 0x68, kHeapIndex = 0x6A;   // StageMgr
constexpr uint32_t kRooms = 0x38, kCourseInfo = 0x40, kMassUnits = 0x18, kAsked = 0x28, kAskedMost = 0x2C, kAskedFirst = 0x30, kAskedCount = 0x34, kAskedSize = 0x2C4;
constexpr uint32_t kNewActors = 0x3DB8C, kDeadActors = 0x3DB9C, kActors = 0x3DBAC, kActorsOffset = 0x3DBB8, kTable = 0x3DBBC;                     // ActorMgr
constexpr uint32_t kLevels = 0x10, kLevelSize = 0x328, kLevel = 0x1FA4, kCurrentHeap = 0x1FA8, kArchive = 0x1FE4;                                 // GameResourceMgr
constexpr uint32_t kReceivers = 0x38;                                                                                                          // EventMgr::mReceivers
constexpr uint32_t kFlagKinds = 0x34, kPlacement = 0x58, kActorFlags = 0x2C4, kProfile = 0x2D0, kParity = 0x2D4, kDead = 0x2D7;                    // an actor
constexpr uint32_t kProfileName = 0x10, kProfileId = 0x8, kMassBytes = 0x28, kLinkCount = 0x58;                                            // its profile; ActorParam
constexpr uint32_t kCullingThread = 0x2C1B;
constexpr uint32_t kId = 0x2CC, kRoom = 0x54, kBombState = 0x488, kPosition = 0x3D0, kLife = 0x508;                                                                            // an actor
constexpr uint32_t kRoomsAt = 0x183C, kRoomSize = 0x50C, kRoomNum = 0x15B3C, kRoomNow = 0x15B40, kRoomPlacement = 0x1C + 0x54, kRoomLimit = 0x3D0;   // MapRooms, MapRoom
constexpr uint32_t kStateMgr = 0x14, kPlayer = 0x10, kCarried = 0x2C;                                                                        // PlayerMgr, PlayerStateMgr
constexpr uint32_t kStageHeaps = 0x6C, kHeapStart = 0x1C, kHeapSize = 0x20, kCreateFlags = 0x340;                                            // StageMgr, a heap, MenuMgr

// ---- the block ----
// The game's own memory ends far below; as the graphics card's it is 19800000 to 20000000, beside the video memory's copy
// (gpu.h): a vertex buffer's place in a command counts from 18000000 in 28 bits, so nothing past 28000000 would do
constexpr uint32_t kBlock = LIVING_VA, kBlockSize = LIVING_SIZE;
constexpr uint32_t kMagic = 0x3256494Cu;          // "LIV2": this layout
enum : uint32_t { HMagic = 0, HRoot = 4, HNow = 8, HModels = 0xC, HTableMgr = 0x10, HTableOld = 0x14, HTableMost = 0x18, HAfter = 0x1C, HNative = 0x20, HStep = 0x24, HStepOld = 0x28 };
constexpr uint32_t kStrings = kBlock + 0x100u, kContexts = kBlock + 0x1000u, kContextSize = 0x800u, kRing = kBlock + 0x9000u, kTableAt = kBlock + 0x48000u, kHeapsAt = kBlock + 0xC0000u;
constexpr uint32_t kPartsAt = kBlock + 0x49000u, kModelsAt = kBlock + 0x54000u, kSeenAt = kBlock + 0x7E000u, kSeenList = kBlock + 0x81000u, kDrawList = kBlock + 0x83000u;   // (MoreToDraw)
constexpr uint32_t kPartsMost = 192, kModelsMost = 1536, kSeenMost = 2048;
constexpr int kMost = 16, kFirst = 2, kRingMost = 357, kTableMost = 1024, kOwnRing = 96;   // (contexts 0 and 1: the game's own two stage heaps')
// a context: 0 none, 1 loaded, its actors still made, 2 all there, 3 taken down, its memory still to be let go, 4 the one Link is in
// (0 for the game's own: only once Link has left it for one of ours is it one, HNative; its heaps stay till the stage ends)
enum : uint32_t { CState = 0, CCourse = 4, CScene = 8, CHeap = 0xC, CActorHeap = 0x10, CWaiting = 0x14, CWaitCount = 0x18, CWaitNext = 0x1C, CGone = 0x20, CFiles = 0x24, CReceivers = 0x28, CLast = 0x38, CMenu = 0x44, CItemsOff = 0x48, CLand = 0x4C, CSaved = 0x80 };
enum : uint32_t { None = 0, Loading = 1, Living = 2, Going = 3, Here = 4 };

int dbg, most_areas = -1;
bool still;
int now = -1;       // the context being run (-1: Link's area, the managers' own)
bool loading;       // MapMgr::load for one of ours
bool alone;         // spawn's models, during that
bool of_profile;    // ActorProfile::loadModels at work: models every area shares
bool items_off;     // the area being loaded lets Link use nothing
int cross_course = -1, cross_scene = -1;   // the area Link is to be in from this frame on
bool give_way;      // the next area is the game's own to change to: ours go first
std::set<std::pair<int, int>> failed;
int no_room;        // an area had none just now: frames until the next is tried
constexpr float kNear = 16.f, kFar = 30.f;   // made this near the picture's edge, gone that far from it (Link runs some 7 a second)
bool Block() { return k_region_state(kBlock) != 0 && rd32(kBlock) == kMagic; }
int Current() { return static_cast<int>(rd32(kBlock + HNow)); }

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
thread_local uint32_t inside;   // the hooked function being run by its hook
uint32_t Own(CPU* c) {
    const uint32_t before = inside;
    inside = c->r[15];
    CPU k = *c;
    k.r[13] = (c->r[13] - 0x200u) & ~7u;
    for (uint32_t i = 0; i < 8; i++) wr32(k.r[13] + 4 * i, rd32(c->r[13] + 4 * i));   // (what it is given on the stack)
    k.r[14] = EXIT_MAGIC;
    rt_run(&k);
    inside = before;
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
bool MoreToDraw(const CPU& at);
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
    return MoreToDraw(at);
}
/// The renderer's lists with room for the models of a dozen areas. The game's have 512 models seen, 320 that are culled whole
/// and 48 by their parts; past them the last place is shared, and what hides one model hides another (the moat's foam was gone).
bool MoreToDraw(const CPU& at) {
    const uint32_t w = rd32(kWorldRenderer), cull = rd32(kCullingMgr);
    if (!Mapped(w) || !Mapped(cull)) return false;
    constexpr uint32_t kBuffer = 0x5C1C, kPart = 0x70, kModel = 0x38;
    const uint32_t first = cull + 0x10;
    if (rd32(first + 0x88) != kPartsAt) {
        for (int k = 0; k < 2; k++) {   // (not while the culling thread is at one)
            const uint32_t b = first + k * kBuffer;
            if (!rd8(b + 0x7C) || rd8(b + 0x7D) || !rd8(b + 0x1608) || rd8(b + 0x1609)) return false;
            if (rd32(b + 0x80) > 48 || rd32(b + 0x160C) > 320) return false;
        }
        for (int k = 0; k < 2; k++) {
            const uint32_t b = first + k * kBuffer, parts = kPartsAt + k * kPartsMost * kPart, models = kModelsAt + k * kModelsMost * kModel, n = rd32(b + 0x80), m = rd32(b + 0x160C);
            for (uint32_t i = 0; i < kPartsMost; i++) Call(at, kPartEntry, {parts + i * kPart});
            for (uint32_t i = 0; i < kModelsMost; i++) Call(at, kModelEntry, {models + i * kModel});
            std::memcpy(g_mem + parts, g_mem + rd32(b + 0x88), n * kPart);
            std::memcpy(g_mem + models, g_mem + rd32(b + 0x1614), m * kModel);
            wr32(b + 0x84, kPartsMost); wr32(b + 0x88, parts);
            wr32(b + 0x1610, kModelsMost); wr32(b + 0x1614, models);
        }
    }
    if (rd32(w + 0x64) != kSeenList) {
        const uint32_t n = rd32(w + 0x5C), most = rd32(w + 0x60);
        if (n > most || most > 512) return false;
        std::memcpy(g_mem + kSeenList, g_mem + rd32(w + 0x64), 4 * n);
        wr32(w + 0x60, kSeenMost); wr32(w + 0x64, kSeenList);
        for (uint32_t i = 0; i < kSeenMost - most; i++) {   // (its free places: each points to the next)
            wr32(kSeenAt + 8 * i, rd32(w + 0x68)); wr32(kSeenAt + 8 * i + 4, 0);
            wr32(w + 0x68, kSeenAt + 8 * i);
        }
    }
    if (rd32(w + 0x1878) != kDrawList) {
        const uint32_t n = rd32(w + 0x1870);
        if (n > 512) return false;
        std::memcpy(g_mem + kDrawList, g_mem + rd32(w + 0x1878), 4 * n);
        wr32(w + 0x1874, kSeenMost); wr32(w + 0x1878, kDrawList);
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

/// The pieces of land of the area in the managers' place, each with whether it is one of the simple ones of the areas beside.
template <class Each> void Lands(Each each) {
    const uint32_t mgr = rd32(kActorMgr);
    for (const uint32_t list : {kActors, kNewActors})
        for (uint32_t node = rd32(mgr + list + 4), n = 0; Mapped(node) && node != mgr + list && n < 4096; node = rd32(node + 4), n++) {
            const uint32_t actor = node - rd32(mgr + list + 0xC);
            if (!std::strcmp(reinterpret_cast<const char*>(g_mem + rd32(rd32(actor + kProfile) + kProfileName)), "MapField")) each(actor, rd8(actor + 0x564) != 0);
        }
}
/// An area's own land is drawn while Link is in it; from another, neighbours.cpp's copy of it is, cut where the areas meet.
void LandShown(const CPU& at, bool on) {
    Lands([&](uint32_t actor, bool low) {
        if (dbg > 1) {
            const uint32_t m = rd32(kMapMgr), shared = rd32(m + 0x7728);
            std::fprintf(stderr, "albw: living: land %08x low %d on %d: model %08x, animations %u of its own, %u of %u shared (file %08x with %u), %u running of %u\n", actor, low, on, rd32(actor + 0x530), rd32(actor + 0x538), rd32(actor + 0x544),
                         rd32(actor + 0x548), shared, Mapped(shared) ? rd32(shared + 0xD4) : 0u, rd32(m + 0x7730), rd32(m + 0x7734));
        }
        if (const uint32_t model = rd32(actor + 0x530); Mapped(model)) Call(at, kModelVisible, {model, on && !low});
        g_mem[actor + 0x566] = !on;   // (not to be shown again by itself)
    });
}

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
    if (dbg > 1) std::fprintf(stderr, "albw: living: %d: area %d is to be made, Link's is %d\n", i, scene + 1, rd32(rd32(kStageMgr) + kScene) + 1);
    const uint32_t root = rd32(kBlock + HRoot), heaps = rd32(kHeapMgr), mapmgr = rd32(kMapMgr), stage = rd32(kStageMgr), actors = rd32(kActorMgr), res = rd32(kResourceMgr);
    const uint32_t bytes = static_cast<uint32_t>(raw.size()), room = (bytes + 0x7Fu) & ~0x7Fu;
    const uint32_t c = At(i);
    std::memset(g_mem + c, 0, kContextSize);
    Store(i);   // (what loading does not set stays as it is: the names' own tables)
    // (plenty while it is loaded, FieldLight16 takes 3 MB beside its file; what it does not need goes back below)
    const uint32_t heap = NewHeap(at, room + 0x800000u, "Area", root);
    if (!heap) { no_room = 1; std::fprintf(stderr, "albw: living: no room for area %d of course %d (%u KB; %u KB free)\n", scene + 1, course, (room + 0x800000u) >> 10, Call(at, kHeapFree, {root}) >> 10); return false; }
    wr32(c + CCourse, static_cast<uint32_t>(course)); wr32(c + CScene, static_cast<uint32_t>(scene)); wr32(c + CHeap, heap);
    const uint32_t files = NewHeap(at, 0x180000u, "AreaFiles", heap);   // (the map's own heap takes all that is left when it is loaded)
    wr32(c + CFiles, files);
    const uint32_t head = c + CReceivers;
    wr32(head, head); wr32(head + 4, head); wr32(head + 8, 0);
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
        const uint32_t menus = rd32(kMenuMgr), shadow = Mapped(menus) ? rd32(menus + 0x12C) : 0, flags = Mapped(menus) ? rd8(menus + kCreateFlags) : 0;
        if (Mapped(shadow)) std::memcpy(menu.data(), g_mem + shadow + 0x10, 4);
        items_off = false;
        In in(i);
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
        loading = true;
        Call(at, kMapLoad, {mapmgr});
        loading = false;
        std::memcpy(g_mem + c + CLast, g_mem + stage + kLastEntrance, 0xC);
        wr32(c + CMenu, Mapped(menus) ? rd8(menus + kCreateFlags) & ~flags : 0);
        wr32(c + CItemsOff, items_off);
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
            std::memset(g_mem + ring, 0, kOwnRing * kAskedSize);
            const uint32_t spare = Call(at, kNew, {0x20000u, heap, 4});
            Call(at, kHeapAdjust, {heap});
            if (spare) Call(at, kHeapGive, {heap, spare});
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
            } else no_room = 1, std::fprintf(stderr, "albw: living: no room for the actors of area %d of course %d (%u KB; %u KB free)\n", scene + 1, course, size >> 10, Call(at, kHeapFree, {root}) >> 10);
        }
        LandShown(at, false);
        wr32(c + CWaiting, waiting); wr32(c + CWaitCount, count); wr32(c + CWaitNext, 0);
        if (Mapped(menus)) g_mem[menus + kCreateFlags] = static_cast<uint8_t>(flags);
        if (Mapped(shadow)) std::memcpy(g_mem + shadow + 0x10, menu.data(), 4);
    }
    Call(at, kSetCurrentHeap, {heaps, before});
    wr32(c + CState, Loading);
    if (dbg > 0)
        std::fprintf(stderr, "albw: living: %d: area %d of course %d %s in %.1f ms: archive %u KB, %u KB beside it, %u KB of its files' free, %u actors wait (%u large, %u small, %u by the mass, %u KB), %u KB left\n",
                     i, scene + 1, course, ok ? "loaded" : "FAILED", Ms() - t0, bytes >> 10, (rd32(heap + kHeapSize) - room) >> 10, files ? Call(at, kHeapFree, {files}) >> 10 : 0, count, need.big, need.small, need.mass, need.bytes >> 10, Call(at, kHeapFree, {root}) >> 10);
    return ok;
}

/// The camera's limits of an area's rooms: their places given back (there are 64, and past them the game writes through a null).
void LimitsBack(uint32_t rooms) {
    const uint32_t mgr = rd32(kLimitAreaMgr);
    if (!Mapped(rooms) || !Mapped(mgr)) return;
    for (uint32_t k = 0, n = rd32(rooms + kRoomNum); k < n && k < 64; k++) {
        const uint32_t area = rd32(rooms + kRoomsAt + k * kRoomSize + kRoomLimit), num = rd32(mgr + 0x10), list = rd32(mgr + 0x18);
        for (uint32_t i = 0; area && i < num; i++) {
            const uint32_t node = rd32(list + 4 * i);
            if (rd32(node) != area) continue;
            std::memmove(g_mem + list + 4 * i, g_mem + list + 4 * i + 4, 4 * (num - 1 - i));
            wr32(mgr + 0x10, num - 1);
            wr32(node, rd32(mgr + 0x1C));
            wr32(mgr + 0x1C, node);
            break;
        }
    }
}
bool Within(uint32_t a, uint32_t heap) { return heap && a - rd32(heap + kHeapStart) < rd32(heap + kHeapSize); }
/// Whether something another area has now (what Link carries) is in this one's memory.
bool Holds(int i) {
    const uint32_t c = At(i), table = rd32(kActorMgr) + kTable;
    if (i < kFirst) return false;
    for (uint32_t p = rd32(table + 4); p < rd32(table + 0xC); p += 4)
        if (const uint32_t a = rd32(p); a && rd8(a + kParity) != i && (Within(a, rd32(c + CActorHeap)) || Within(a, rd32(c + CHeap)))) return true;
    return false;
}
/// (the log's) What still points into an area's memory when it is about to go: the effects' and sounds' records of an actor, the table of actors.
void Left(int i, const char* when) {
    const uint32_t c = At(i), effects = rd32(kEffectMgr), table = rd32(kActorMgr) + kTable;
    const auto in = [&](uint32_t a) { return Within(a, rd32(c + CHeap)) || Within(a, rd32(c + CActorHeap)); };
    for (const uint32_t at : {0x10u, 0x30u}) {
        const uint32_t system = rd32(effects + at), offset = rd32(system + 0x10);
        for (uint32_t node = rd32(system + 8), n = 0; Mapped(node) && node != system + 4 && n < 5000; node = rd32(node + 4), n++)
            if (in(node)) std::fprintf(stderr, "albw: living: %d: %s: a record left of %s, %s\n", i, when, reinterpret_cast<const char*>(g_mem + rd32(node - offset + 8)), at == 0x10u ? "effects" : "sounds");
    }
    for (uint32_t p = rd32(table + 4); p < rd32(table + 0xC); p += 4)
        if (const uint32_t a = rd32(p); a && in(a)) std::fprintf(stderr, "albw: living: %d: %s: an actor left: %s\n", i, when, reinterpret_cast<const char*>(g_mem + rd32(rd32(a + kProfile) + kProfileName)));
}
/// An area taken down: its actors, then its map. Its memory is let go a few frames later (the last picture's commands read it).
void Unload(const CPU& at, int i, const char* why) {
    const uint32_t c = At(i), state = rd32(c + CState);
    if (state != Loading && state != Living) return;
    const uint32_t renderer = rd32(kWorldRenderer), heaps = rd32(kHeapMgr), mgr = rd32(kActorMgr);
    if (Mapped(renderer)) g_mem[renderer + kCullingThread] = 0;
    const uint32_t before = Call(at, kSetCurrentHeap, {heaps, i < kFirst ? rd32(kBlock + HRoot) : rd32(c + CHeap)});
    {
        In in(i);
        const uint32_t rooms = rd32(rd32(kMapMgr) + kRooms);
        int n = 0;
        for (const uint32_t list : {kActors, kNewActors})
            for (uint32_t node = rd32(mgr + list + 4); Mapped(node) && node != mgr + list && n < 4096; node = rd32(node + 4), n++) g_mem[node - rd32(mgr + list + 0xC) + kDead] = 1;
        Call(at, kActorsDead, {mgr});
        LimitsBack(rooms);
        if (dbg > 0) Left(i, "its actors gone");
        if (i < kFirst) {   // (the rest of the game's own area stays till the stage ends: models others use are in its heap)
            if (Mapped(rooms)) Call(at, rd32(rd32(rooms)), {rooms});
            wr32(rd32(kMapMgr) + kRooms, 0);
        } else {
            Call(at, kHeapFreeAll, {rd32(c + CHeap)});
            if (rd32(c + CActorHeap)) Call(at, kHeapFreeAll, {rd32(c + CActorHeap)});
        }
    }
    Call(at, kSetCurrentHeap, {heaps, before});
    if (dbg > 0) std::fprintf(stderr, "albw: living: %d: area %d of course %d gone (%s)\n", i, rd32(c + CScene) + 1, rd32(c + CCourse), why);
    wr32(c + CState, i < kFirst ? None : Going);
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

// ---- from one area into the next ----
void NodeOut(uint32_t node) { wr32(rd32(node) + 4, rd32(node + 4)); wr32(rd32(node + 4), rd32(node)); wr32(node, 0); wr32(node + 4, 0); }
void NodeIn(uint32_t node, uint32_t list) { const uint32_t last = rd32(list); wr32(node, last); wr32(node + 4, list); wr32(last + 4, node); wr32(list, node); wr32(list + 8, rd32(list + 8) + 1); }
/// Those the game asks each frame whether an event begins (talks, doors, shops): the area's Link leaves are put aside, the next one's in.
void Receivers(int from, int to) {
    const uint32_t main = rd32(kEventMgr) + kReceivers, table = rd32(kActorMgr) + kTable;
    const uint32_t mine = At(from) + CReceivers, theirs = At(to) + CReceivers;
    if (from < kFirst && !rd32(mine)) { wr32(mine, mine); wr32(mine + 4, mine); wr32(mine + 8, 0); }
    int out = 0, in = 0;
    const auto move = [&](uint32_t node, uint32_t list, uint32_t to_list) {
        NodeOut(node);
        wr32(list + 8, rd32(list + 8) - 1);
        NodeIn(node, to_list);
        wr32(node + 0xC, to_list);   // (its list, beside whom it is of)
    };
    for (uint32_t node = rd32(main + 4), next, n = 0; Mapped(node) && node != main && n < 2000; node = next, n++) {
        next = rd32(node + 4);
        const uint32_t receiver = rd32(node + 8);
        // whose it is: the actor it is a part of, or the area's map
        uint32_t of = 0;
        for (uint32_t p = rd32(table + 4); p < rd32(table + 0xC); p += 4) if (const uint32_t a = rd32(p); a && a <= receiver && receiver - a < 0x10000u && a > of) of = a;
        bool gone = of && receiver - of < 0x8000u ? rd8(of + kParity) == from && !(rd32(of + kActorFlags) & 1) : false;
        if (!gone && from >= kFirst) gone = !of && (Within(receiver, rd32(At(from) + CHeap)) || Within(receiver, rd32(At(from) + CActorHeap)));
        if (gone) { move(node, main, mine); out++; }
    }
    if (rd32(theirs))
        for (uint32_t node = rd32(theirs + 4), next, n = 0; Mapped(node) && node != theirs && n < 2000; node = next, n++) { next = rd32(node + 4); move(node, theirs, main); in++; }
    if (dbg > 0) std::fprintf(stderr, "albw: living: %d of the event receivers put aside, %d in their place, %u in all\n", out, in, rd32(main + 8));
}
/// Another area in the managers' place for good: Link and what goes with him change over.
void SwapTo(const CPU& at, int to) {
    const int from = Current();
    const uint32_t mgr = rd32(kActorMgr), stage = rd32(kStageMgr), p = rd32(kPlayerMgr);
    const uint32_t link = rd32(rd32(p + kStateMgr) + kPlayer), carried = rd32(rd32(p + kCarried));
    std::vector<std::pair<uint32_t, uint32_t>> go;   // (list, actor)
    for (const uint32_t list : {kActors, kNewActors})
        for (uint32_t node = rd32(mgr + list + 4), n = 0; Mapped(node) && node != mgr + list && n < 4096; node = rd32(node + 4), n++) {
            const uint32_t a = node - rd32(mgr + list + 0xC);
            const char* name = reinterpret_cast<const char*>(g_mem + rd32(rd32(a + kProfile) + kProfileName));
            if (a == link || (rd32(a + kActorFlags) & 1) || (carried && rd32(a + kId) == carried) || (rd8(a + kBombState) == 4 && !std::strcmp(name, "ObjBombL"))) go.push_back({list, a});
        }
    for (const auto& [list, a] : go) { NodeOut(a + rd32(mgr + list + 0xC)); wr32(mgr + list + 8, rd32(mgr + list + 8) - 1); g_mem[a + kParity] = static_cast<uint8_t>(to); }
    Receivers(from, to);
    const uint32_t c = At(from);
    std::memcpy(g_mem + c + CLast, g_mem + stage + kLastEntrance, 0xC);
    if (from < kFirst) { wr32(c + CCourse, static_cast<uint32_t>(static_cast<int8_t>(rd8(stage + kCourse)))); wr32(c + CScene, rd32(stage + kScene)); wr32(kBlock + HNative, static_cast<uint32_t>(from)); }
    Store(from);
    wr32(c + CState, Living);
    Load(to);
    wr32(kBlock + HNow, static_cast<uint32_t>(to));
    wr32(At(to) + CState, Here);
    const uint32_t rooms = rd32(rd32(kMapMgr) + kRooms);
    for (const auto& [list, a] : go) {
        if (Mapped(rooms) && static_cast<int16_t>(rd16(a + kRoom)) >= 0) wr16(a + kRoom, rd16(rooms + kRoomNow));
        if (list == kActors) Call(at, kInsert, {mgr, a}); else NodeIn(a + rd32(mgr + list + 0xC), mgr + list);
    }
}
/// What a change of area does beside the map, without its scroll: light and colors, the camera's distance, the menus, the music.
void Cross(const CPU& at, int to) {
    const double t0 = Ms();
    const int from = Current();
    const uint32_t heaps = rd32(kHeapMgr), stage = rd32(kStageMgr), renderer = rd32(kWorldRenderer), menus = rd32(kMenuMgr), root = rd32(kBlock + HRoot);
    if (Mapped(renderer)) g_mem[renderer + kCullingThread] = 0;
    // what these make (a menu's windows) in a heap of its own, till the change after the next
    if (const uint32_t old = rd32(kBlock + HStepOld)) { Call(at, kHeapFreeAll, {old}); Call(at, kHeapDestroy, {old}); }
    wr32(kBlock + HStepOld, rd32(kBlock + HStep));
    const uint32_t step = NewHeap(at, 0x80000u, "AreaStep", root);
    wr32(kBlock + HStep, step);
    const uint32_t before = Call(at, kSetCurrentHeap, {heaps, step ? step : root});
    Call(at, kEnvExit, {rd32(kEnvMgr), 1});
    Call(at, kMenuExit, {menus});
    const double t1 = Ms();
    SwapTo(at, to);
    const double t2 = Ms();
    const uint32_t c = At(to), rooms = rd32(rd32(kMapMgr) + kRooms), room = rd16(rooms + kRoomNow);
    std::memcpy(g_mem + stage + kLastEntrance, g_mem + c + CLast, 0xC);
    Call(at, kEnvPrepare, {rd32(kEnvMgr), stage + kLocation});
    Call(at, kCameraSelect, {rd32(kSceneCameraMgr)});
    Call(at, kEnvEnterRoom, {rd32(kEnvMgr), rd16(rooms + kRoomsAt + room * kRoomSize + kRoomPlacement), room});
    Call(at, kRecent, {rd32(kMapMgr), stage + kLocation});
    Call(at, kItemsOff, {rd32(kPlayerMgr), rd32(c + CItemsOff)});
    Call(at, kLightChange, {rd32(kLightMgr)});
    Call(at, kPlayerChange, {rd32(kPlayerObjectMgr)});
    Call(at, kCameraChange, {rd32(kCameraMgr)});
    g_mem[menus + kCreateFlags] |= static_cast<uint8_t>(rd32(c + CMenu));
    const double t3 = Ms();
    Call(at, kMenuPrepare, {menus});
    const double t4 = Ms();
    Call(at, kMusic, {rd32(kSoundMgr), 1});
    LandShown(at, true);
    wr32(At(from) + CLand, 6);
    wr32(c + CLand, 0);
    wr32(kBlock + HAfter, 15);
    Call(at, kSetCurrentHeap, {heaps, before});
    albw_seamless_changed();
    {   // (the log's and the presence's: where he is now)
        char place[64];
        std::snprintf(place, sizeof place, "World/Byaml/%s%d_stage.byaml", rd32(c + CCourse) ? "FieldDark" : "FieldLight", static_cast<int>(rd32(c + CScene)) + 1);
        albw_scene_note(place);
    }
    if (dbg > 0)
        std::fprintf(stderr, "albw: living: from %d (area %d) into %d (area %d) in %.2f ms: put away %.2f, changed over %.2f, light %.2f, menus %.2f, music and land %.2f; %u KB of %u left for it\n", from,
                     rd32(At(from) + CScene) + 1, to, rd32(c + CScene) + 1, Ms() - t0, t1 - t0, t2 - t1, t3 - t2, t4 - t3, Ms() - t4, step ? Call(at, kHeapFree, {step}) >> 10 : 0, 0x80000u >> 10);
}

// ---- a frame ----
double test_off = -1, test_on = 1e9;   // PWR_ALBW_LIVING_OFF=<s>-<s>: the option off from then to then (from the quick load)
int test_area = 0, test_from = 0, test_to = 1 << 30;   // PWR_ALBW_LIVING_ONLY=<area>, PWR_ALBW_LIVING_ACTORS=<from>-<to>: to find what does something
/// An area's turn: its rooms, a few more of its actors made, and all of them updated.
void Pass(const CPU& at, int i, double until) {
    const uint32_t c = At(i), mgr = rd32(kActorMgr), map = rd32(kMapMgr);
    In in(i);
    // (its land goes when neighbours.cpp's of it has been drawn: with neither, a picture without)
    if (const uint32_t n = rd32(c + CLand)) { wr32(c + CLand, n - 1); if (n == 1) LandShown(at, false); }
    if (rd32(c + CState) == Loading) {
        const uint32_t count = rd32(c + CWaitCount), from = rd32(c + CWaiting);
        uint32_t next = rd32(c + CWaitNext);
        int made = 0;
        while (next < count && made < 24 && (!made || Ms() < until)) { if (static_cast<int>(next) >= test_from && static_cast<int>(next) < test_to) {
                if (dbg > 1) std::fprintf(stderr, "albw: living: %d: actor %u of %u: %s\n", i, next, count, reinterpret_cast<const char*>(g_mem + rd32(rd32(from + next * kAskedSize) + kProfileName)));
                Call(at, kActorsAsk, {mgr, from + next * kAskedSize});
            }
            next++; made++;
        }
        wr32(c + CWaitNext, next);
        if (next == count) wr32(c + CState, Living);
    }
    if (still && rd32(mgr + kAskedCount) == 0) return;
    if (const uint32_t rooms = rd32(map + kRooms); Mapped(rooms)) Call(at, kRoomsUpdate, {rooms});
    Call(at, kActorsCalc, {mgr});
}

/// The player's option, and nothing on that goes against it.
bool Wished() {
    namespace P = ALBW::Presentation;
    if (test_off >= 0) if (const double t = albw_test_clock(0); t >= test_off && t < test_on) return false;
    return P::living.load(std::memory_order_relaxed) && P::seamless.load(std::memory_order_relaxed) && !P::original.load(std::memory_order_relaxed) && !albw_seamless_in_room();
}
enum How { Off, Hold, On };   // no areas but Link's; those there stay, no others come; all of them
How Wanted(int* course, int* scene) {
    const uint32_t s = rd32(kStageMgr);
    if (most_areas <= 0 || !Mapped(s)) return Off;
    *course = static_cast<int8_t>(rd8(s + kCourse));
    *scene = static_cast<int32_t>(rd32(s + kScene));
    const uint32_t g = rd32(kResourceMgr);
    if (!Mapped(g) || rd32(g + kLevel) != 4 + rd32(g + 0x1FA0)) return Off;
    float q[4];
    if ((*course != 0 && *course != 1) || !Wished()) return Off;
    if (!albw_area_square(*course, *scene, q)) return albw_areas_unread() ? Hold : Off;   // (a state loaded just after the start)
    const uint32_t tasks = rd32(kTasks);   // (+0x25: 0 while the game is played; the title's demo and the file select have a Link and an area too)
    if (Mapped(tasks) && rd8(tasks + 0x25) != 0) return Hold;
    return static_cast<int8_t>(rd8(s + kPending)) == -1 ? On : Hold;
}
void Clear(const CPU& at, const char* why) {
    if (Block()) for (int i = 0; i < kMost; i++) if (i != Current()) Unload(at, i, why);
}
/// The area of these, if it is there.
int Of(int course, int scene) {
    for (int i = 0; i < kMost; i++) {
        const uint32_t c = At(i), state = rd32(c + CState);
        if (i != Current() && (state == Loading || state == Living) && static_cast<int>(rd32(c + CCourse)) == course && static_cast<int>(rd32(c + CScene)) == scene) return i;
    }
    return -1;
}
int FreePlace() { for (int i = kFirst; i < kMost; i++) if (rd32(At(i) + CState) == None) return i; return -1; }
bool Load(const CPU& at, int i, int course, int scene, const std::vector<uint8_t>* raw) {
    no_room = 0;
    const bool ok = !raw->empty() && LoadArea(at, i, course, scene, *raw);
    if (!ok) { if (!no_room) failed.insert({course, scene}); Unload(at, i, no_room ? "no room" : "failed"); }
    if (!no_room) Forget(course, scene);
    return ok;
}
/// The one farthest from the picture goes, for one closer than it (its memory is free some frames later).
template <class Far> bool MakeRoom(const CPU& at, int course, const Far& far, float past) {
    int worst = -1;
    float most = past;
    for (int i = 0; i < kMost; i++) {
        const uint32_t c = At(i);
        if (i == Current() || (rd32(c + CState) != Living && rd32(c + CState) != Loading) || Holds(i)) continue;
        if (const float d = static_cast<int>(rd32(c + CCourse)) == course ? far(static_cast<int>(rd32(c + CScene))) : 1e9f; d > most) { most = d; worst = i; }
    }
    if (worst < 0) { no_room = 300; return false; }   // (asked again in some seconds)
    Unload(at, worst, "room for a closer one");
    no_room = 8;
    return true;
}
/// The area Link walks into: made ready at once if it is not yet (a longer frame rather than a hole).
void CrossInto(const CPU& at, int course, int scene) {
    if (scene == static_cast<int32_t>(rd32(rd32(kStageMgr) + kScene))) return;   // (he is in it)
    int to = Of(course, scene);
    const double t0 = Ms();
    if (to < 0) {
        const std::vector<uint8_t>* raw = nullptr;
        while (!(raw = Archive(course, scene)) && Ms() - t0 < 3000.) std::this_thread::sleep_for(std::chrono::milliseconds(1));
        const int free = FreePlace();
        if (raw && free >= 0 && !Load(at, free, course, scene, raw) && no_room) {   // (he waits at the edge for some frames)
            int beside[80];
            float gap[80];
            const int all = albw_areas_near(course, scene, beside, gap, 80);
            if (MakeRoom(at, course, [&](int of) { for (int k = 0; k < all; k++) if (beside[k] == of) return gap[k]; return 1e9f; }, -1e9f)) return;
        }
        if (Of(course, scene) < 0) { failed.insert({course, scene}); std::fprintf(stderr, "albw: living: area %d of course %d could not be made\n", scene + 1, course); return; }
        to = free;
    }
    for (int n = 0; rd32(At(to) + CState) == Loading && n < 100; n++) Pass(at, to, Ms() + 1000.);
    if (const double t = Ms() - t0; t > 1.) std::fprintf(stderr, "albw: living: area %d was not ready when Link came: %.1f ms\n", scene + 1, t);
    Cross(at, to);
}

/// Right after Link's area has had its turn, once a frame.
void AfterActors(CPU* c) {
    if (now >= 0 || !kStageMgr) return;
    int course = -1, scene = -1;
    How how = Wanted(&course, &scene);
    if (Block()) {
        LetGo(*c, false);
        if (Current() < kFirst) wr32(kBlock + HNow, rd16(rd32(kStageMgr) + kHeapIndex));
        if (how == Off || give_way) {
            Clear(*c, give_way ? "the game's own change" : "not wanted here");
            if (Current() < kFirst) return;
            how = Hold;
        }
    } else if (how != On) return;
    if (!Ready(*c)) return;
    if (cross_scene >= 0) {
        const int to = cross_scene;
        cross_scene = -1;
        if (how != Off && cross_course == course) CrossInto(*c, course, to);
        how = Wanted(&course, &scene);
        if (how == Off) how = Hold;
    }
    // (the land around is firm here: over an edge that has no way across he would stand in the next area and be counted in this one)
    static int outside;
    int stands = -1;
    if (float q[4]; how == On && albw_area_square(course, scene, q))
        if (const uint32_t p = rd32(kPlayerMgr), link = Mapped(p) ? rd32(rd32(p + kStateMgr) + kPlayer) : 0; Mapped(link)) {
            float x, z;
            std::memcpy(&x, g_mem + link + kPosition, 4);
            std::memcpy(&z, g_mem + link + kPosition + 8, 4);
            if (std::fabs(x - q[0]) > q[2] + 3.f || std::fabs(z - q[1]) > q[3] + 3.f)
                for (int i = 0; i < kMost && stands < 0; i++)
                    if (float o[4]; i != Current() && rd32(At(i) + CState) == Living && static_cast<int>(rd32(At(i) + CCourse)) == course && albw_area_square(course, static_cast<int>(rd32(At(i) + CScene)), o)
                                    && std::fabs(x - o[0]) < o[2] && std::fabs(z - o[1]) < o[3]) stands = static_cast<int>(rd32(At(i) + CScene));
        }
    outside = stands < 0 ? 0 : outside + 1;
    if (outside >= 30) {
        outside = 0;
        std::fprintf(stderr, "albw: living: Link stands in area %d, no way led there\n", stands + 1);
        CrossInto(*c, course, stands);
        how = Wanted(&course, &scene);
        if (how == Off) how = Hold;
    }
    if (const uint32_t n = rd32(kBlock + HAfter)) { wr32(kBlock + HAfter, n - 1); if (n == 1) Call(*c, kPlayerLights, {rd32(kLightMgr)}); }
    // the areas by how far they are from the picture: one is made before it can be seen, and goes once well past it
    int beside[80];
    float gap[80];
    const int all = albw_areas_near(course, scene, beside, gap, 80);
    const auto far = [&](int of) { for (int k = 0; k < all; k++) if (beside[k] == of) return gap[k]; return 1e9f; };
    int n = 0;
    while (n < all && n < std::min(most_areas, kMost - kFirst - 1) && gap[n] < kNear) n++;
    static uint32_t commands_most[2];   // (... and the most the renderer's command lists held)
    if (const uint32_t w = rd32(kWorldRenderer); dbg > 0 && Mapped(w))
        for (int k = 0; k < 2; k++)
            if (const uint32_t l = rd32(w + 0x40 + 4 * k); Mapped(l)) { const uint32_t done = 4 * (1 - rd8(l + 0x44)); commands_most[k] = std::max(commands_most[k], rd32(l + 0x30 + done) - rd32(l + 0x38 + done)); }
    static int short_of, short_most;   // (the log's: frames with an area in the picture that is not there, the most of them at once)
    if (dbg > 0) {
        int away = 0;
        for (int k = 0; k < n && gap[k] < 0.f; k++) { const int i = Of(course, beside[k]); away += i < 0 || rd32(At(i) + CState) != Living; }
        short_of += away > 0; short_most = std::max(short_most, away);
    }
    if (how == On)
        for (int i = 0; i < kMost; i++) {
            const uint32_t x = At(i);
            if (i == Current() || (rd32(x + CState) != Loading && rd32(x + CState) != Living)) continue;
            const bool keep = static_cast<int>(rd32(x + CCourse)) == course && far(static_cast<int>(rd32(x + CScene))) < kFar;
            if (!keep && albw_view_known() && !Holds(i)) Unload(*c, i, "too far");
        }
    // one more loaded at a time, once the one before has all its actors
    bool busy = how != On;
    for (int i = kFirst; i < kMost; i++) busy |= rd32(At(i) + CState) == Loading;
    if (const int free = FreePlace(); !busy && free >= 0)
        for (int k = 0; k < n; k++) {
            if (Of(course, beside[k]) >= 0 || failed.count({course, beside[k]}) || (test_area && beside[k] + 1 != test_area)) continue;
            const std::vector<uint8_t>* raw = Archive(course, beside[k]);
            if (!raw || no_room) break;
            if (!Load(*c, free, course, beside[k], raw) && no_room) MakeRoom(*c, course, far, gap[k] + 4.f);
            break;
        }
    if (no_room > 0) no_room--;
    const double t0 = Ms(), until = t0 + 1.5;
    double each[kMost] = {};
    for (int i = 0; i < kMost; i++) {
        const uint32_t x = At(i), state = rd32(x + CState);
        if (i == Current() || (state != Loading && state != Living)) continue;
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
            for (int i = 0; i < kMost; i++) if (each[i] > 0) std::fprintf(stderr, " %d:%.2f", i, each[i]);
            const uint32_t table = rd32(kActorMgr) + kTable;
            int alive = 0;
            for (uint32_t p = rd32(table + 4); p < rd32(table + 0xC); p += 4) alive += rd32(p) != 0;
            const uint32_t w = rd32(kWorldRenderer), cull = rd32(kCullingMgr), side = Mapped(cull) ? cull + 0x10 + rd32(cull + 0xB848) * 0x5C1C : 0;
            std::fprintf(stderr, "; in the picture but not there: up to %d for %d frames; %d actors in all, %u KB left; to draw: %u models and %u other things of %u, to cull: %u parts of %u, %u models of %u\n", short_most, short_of, alive, Call(*c, kHeapFree, {rd32(kBlock + HRoot)}) >> 10,
                         rd32(w + 0x5C), rd32(w + 0x1870), rd32(w + 0x60), side ? rd32(side + 0x80) : 0u, side ? rd32(side + 0x84) : 0u, side ? rd32(side + 0x160C) : 0u, side ? rd32(side + 0x1610) : 0u);
            if (dbg > 2)   // (a test: the enemies near Link, whose they are and what life they have)
                if (const uint32_t p = rd32(kPlayerMgr), link = Mapped(p) ? rd32(rd32(p + kStateMgr) + kPlayer) : 0; Mapped(link)) {
                    float at_[3], o[3];
                    std::memcpy(at_, g_mem + link + kPosition, sizeof at_);
                    for (uint32_t q = rd32(table + 4); q < rd32(table + 0xC); q += 4) {
                        const uint32_t a = rd32(q);
                        const char* name = a ? reinterpret_cast<const char*>(g_mem + rd32(rd32(a + kProfile) + kProfileName)) : "";
                        if (std::strncmp(name, "Enemy", 5)) continue;
                        std::memcpy(o, g_mem + a + kPosition, sizeof o);
                        if (std::hypot(o[0] - at_[0], o[2] - at_[2]) < 24.f)
                            std::fprintf(stderr, "albw: living: near Link (%.1f %.1f %.1f, in %d): %s %08x of %d at %.1f %.1f %.1f, life %d\n", at_[0], at_[1], at_[2], Current(), name, a, rd8(a + kParity), o[0], o[1], o[2],
                                         static_cast<int16_t>(rd16(a + kLife)));
                    }
                }
            std::fprintf(stderr, "albw: living: the renderer's command lists held up to %u of 348 and %u of 64 KB\n", commands_most[0] >> 10, commands_most[1] >> 10);
            short_of = short_most = 0;
            std::fill(commands_most, commands_most + 2, 0u);
            sum = worst = 0;
        }
    }
}

// ---- hooks ----
/// What an area must not do while it is not Link's: nothing instead.
void NotHere(CPU* c) { if (now >= 0) Return(c, 0); }
void NotLoading(CPU* c) { if (loading) Return(c, 0); }
void ItemsOff(CPU* c) { if (now >= 0) { items_off |= loading && (c->r[1] & 0xFF); Return(c, 0); } }

/// Whether an area of ours asks: one that is not Link's has its turn, or his is one.
bool Ours() { return now >= kFirst || (k_region_state(kBlock) && rd32(kBlock) == kMagic && rd32(kBlock + HNow) >= static_cast<uint32_t>(kFirst)); }
/// An actor's models wait until it is made (all of an area's at once took up to 100 ms).
void ProfileModels(CPU* c) {
    if (inside == kProfileModels || !Ours()) return;
    if (loading && !alone) { Return(c, 0); return; }
    of_profile = true;
    const uint32_t r = Own(c);
    of_profile = false;
    Return(c, r);
}
/// Where the models of enemies and the like are: the same file in every area that has one, so read once for all, with bytes of its own.
uint32_t SharedModels(const CPU& at) {
    if (!rd32(kBlock + HModels)) wr32(kBlock + HModels, NewHeap(at, 0xE00000u, "AreaModels", rd32(kBlock + HRoot)));
    return rd32(kBlock + HModels);
}
/// ... but one of the map's own is made at once: in a heap of its own in the map's, as the area's are not there yet.
void Spawn(CPU* c) {
    if (!loading || inside == kActorSpawn) return;
    const uint32_t mgr = rd32(kActorMgr), param = c->r[1];
    if (dbg > 1) std::fprintf(stderr, "albw: living: %d: made at once: %s\n", now, reinterpret_cast<const char*>(g_mem + rd32(rd32(param) + kProfileName)));
    wr32(mgr + kMassUnits + 8, Units(*c, 0x1800, 1, "AreaMapSmall", 0));
    // (the land of FieldLight21 and 22 does not fit the 32 KB an actor has)
    wr32(mgr + kMassUnits + 0xC, Units(*c, 0x20000, 1, "AreaMap", 0));
    alone = true;
    const uint32_t r = Own(c);
    alone = false;
    if (dbg > 1)
        for (const uint32_t list : {kActors, kNewActors})
            if (const uint32_t node = rd32(mgr + list); node != mgr + list && Mapped(node))
                if (const uint32_t a = node - rd32(mgr + list + 0xC), heap = rd32(a + 0x2C8); Mapped(heap))
                    std::fprintf(stderr, "albw: living: %d: ... the last on list %05x is %s, %u of %u bytes free\n", now, list, reinterpret_cast<const char*>(g_mem + rd32(rd32(a + kProfile) + kProfileName)),
                                 Call(*c, kFrameFree, {heap}), rd32(heap + kHeapSize));
    Return(c, r);
}
const char* Chars(uint32_t string) { const uint32_t at = Mapped(string) ? rd32(string + 4) : 0; return Mapped(at) ? reinterpret_cast<const char*>(g_mem + at) : "?"; }
void ResourceLoad(CPU* c) {   // (the log's)
    if (now < 0 || inside == kResourceLoad) return;
    const std::string path = Chars(c->r[1]);
    const uint32_t arg = c->r[1], archive = rd8(arg + 0x35), copies = rd8(arg + 0x37), listed = rd8(arg + 0x38), r = Own(c);
    std::fprintf(stderr, "albw: living: %d: file %s (archive %d, copied %u, unlisted %u): %08x, %u bytes\n", now, path.c_str(), static_cast<int8_t>(archive), copies, listed, r, Mapped(r) ? rd32(r + 0x18) : 0);
    Return(c, r);
}
/// Nothing of an area goes to the video memory: only one area's has room there.
void ModelLoad(CPU* c) {
    if (!Ours()) return;
    const uint32_t arg = c->r[1];
    g_mem[arg + 0x4C] = 0;
    if (!of_profile) return;
    const uint32_t heap = SharedModels(*c);
    if (!heap) return;
    wr32(arg + 0x44, heap);
    g_mem[arg + 0x37] = 1;   // (bytes of its own)
    g_mem[arg + 0x38] = 1;   // (on no level's list)
}

/// An actor by its number in the stage's file, by its kind, or how many: of the area that asks. (The numbers begin anew in every file.)
bool InPlay(uint32_t actor) {
    const int of = now >= 0 ? now : static_cast<int>(rd16(rd32(kStageMgr) + kHeapIndex));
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
            if (const uint32_t a = rd32(p); a && !rd8(a + kDead) && static_cast<int16_t>(rd16(a + kPlacement)) == id && InPlay(a) && --skip < 0) found = a;
    Return(c, found);
}
bool Passes(const CPU& at, uint32_t filter, uint32_t actor) { return (Call(at, rd32(rd32(filter)), {filter, actor}) & 0xFF) != 0; }
void Next(CPU* c) {
    const uint32_t table = c->r[0], filter = c->r[1], start = c->r[2];
    if (!Enlarged(table)) return;
    uint32_t p = start;
    if (start < kTableAt || start > rd32(table + 0xC)) p = rd32(table + 0xC);
    else for (; p != rd32(table + 0xC); p += 4) if (const uint32_t a = rd32(p); a && !rd8(a + kDead) && InPlay(a) && Passes(*c, filter, a)) break;
    Return(c, p);
}
void Count(CPU* c) {
    const uint32_t table = c->r[0], filter = c->r[1];
    if (!Enlarged(table)) return;
    uint32_t n = 0;
    for (uint32_t p = kTableAt; p != rd32(table + 0xC); p += 4) if (const uint32_t a = rd32(p); a && !rd8(a + kDead) && InPlay(a) && Passes(*c, filter, a)) n++;
    Return(c, n);
}
/// What an area has to say to Link goes on a list of its own, which nobody asks until he is there.
void Receiver(CPU* c) { if (now >= 0 && c->r[0] == rd32(kEventMgr)) c->r[0] = At(now) + CReceivers - kReceivers; }
void Physical(CPU* c) { if (c->r[0] - kBlock < kBlockSize) Return(c, c->r[0] - kBlock + LIVING_PA); }
/// What Link shoots or throws (hit layer 12) is asked for by the enemies of its own area's room, and by those of every room if it is
/// in none: so an arrow over a border hits there as Link's sword does, which is in none either.
void Weapon(CPU* c) {
    if ((c->r[2] & 0xFF) != 12 || !Block()) return;
    for (int i = kFirst; i < kMost; i++)
        if (rd32(At(i) + CState) != None) { wr16(c->r[1] + 0x18, 0xFFFF); return; }
}
/// The shared models go when the stage does: no profile keeps one.
void ModelsGone(const CPU& at) {
    const uint32_t heap = rd32(kBlock + HModels);
    if (!heap) return;
    int n = 0;
    for (uint32_t i = 0; i < 0x280; i++) {
        const uint32_t profile = rd32(kProfiles + 4 * i);
        if (Mapped(profile)) for (uint32_t k = 0; k < 32; k++) if (const uint32_t at_ = profile + 0x1C8 + 4 * k; rd32(at_) - kBlock < kBlockSize) { wr32(at_, 0); n++; }
    }
    Call(at, kHeapDestroy, {heap});
    wr32(kBlock + HModels, 0);
    if (dbg > 0) std::fprintf(stderr, "albw: living: %d shared models gone\n", n);
}
void ExitStage(CPU* c) {
    if (now >= 0 || inside == kExitStage || !Block()) return;
    const uint32_t stage = rd32(kStageMgr);
    if (const int n = Current(); n >= kFirst) {   // the game's own heaps and places again, as it takes them down
        uint8_t place[0xC];
        std::memcpy(place, g_mem + stage + kLocation, sizeof place);
        uint8_t last[0xC];
        std::memcpy(last, g_mem + stage + kLastEntrance, sizeof last);
        SwapTo(*c, static_cast<int>(rd32(kBlock + HNative)));
        std::memcpy(g_mem + stage + kLocation, place, sizeof place);
        std::memcpy(g_mem + stage + kLastEntrance, last, sizeof last);
        wr32(At(Current()) + CState, None);
    }
    Clear(*c, "the stage ends");
    Own(c);
    LetGo(*c, true);
    ModelsGone(*c);
    for (const uint32_t h : {HStep, HStepOld}) if (const uint32_t heap = rd32(kBlock + h)) { Call(*c, kHeapFreeAll, {heap}); Call(*c, kHeapDestroy, {heap}); wr32(kBlock + h, 0); }
    for (int i = 0; i < kFirst; i++) std::memset(g_mem + At(i), 0, kContextSize);
    TableBack();
    Return(c, 0);
}
}  // namespace

bool albw_living_pass() { return now >= 0; }
bool albw_living_making() { return loading; }
bool albw_living_on() { return most_areas > 0 && !give_way && Block() && (Current() >= kFirst || (failed.empty() && Wished())); }
bool albw_living_in() { return most_areas > 0 && Block() && Current() >= kFirst; }
int albw_living_cross(int course, int scene, bool can) {
    if (most_areas <= 0 || !Block()) { give_way = false; return 0; }
    if (dbg > 1) std::fprintf(stderr, "albw: living: area %d asked for from %d (turn %d)\n", scene + 1, Current(), now);
    if (can && Wished() && !give_way && !failed.count({course, scene})) { cross_course = course; cross_scene = scene; return 1; }
    if (Current() >= kFirst) return 2;
    give_way = true;   // (all of ours gone, the game's own change comes)
    for (int i = kFirst; i < kMost; i++) if (rd32(At(i) + CState) != None) return 1;
    return 0;
}
bool albw_living_here(int course, int scene) {
    if (most_areas <= 0 || !Block()) return false;
    for (int i = 0; i < kMost; i++)
        if (rd32(At(i) + CState) == Living && static_cast<int>(rd32(At(i) + CCourse)) == course && static_cast<int>(rd32(At(i) + CScene)) == scene) return true;
    return false;
}

extern "C" void albw_living_install(void) {
    const char* e = std::getenv("PWR_ALBW_LIVING");
    most_areas = e ? std::atoi(e) : kMost - kFirst - 1;   // (0: none of this at all)
    if (most_areas <= 0) return;
    dbg = (e = std::getenv("PWR_ALBW_LIVING_LOG")) ? std::max(std::atoi(e), 1) : 0;
    still = (e = std::getenv("PWR_ALBW_LIVING_STILL")) && *e == '1';
    if ((e = std::getenv("PWR_ALBW_LIVING_ONLY"))) test_area = std::atoi(e);
    if ((e = std::getenv("PWR_ALBW_LIVING_OFF"))) std::sscanf(e, "%lf-%lf", &test_off, &test_on);
    if ((e = std::getenv("PWR_ALBW_LIVING_ACTORS"))) std::sscanf(e, "%d-%d", &test_from, &test_to);
    const GameAddr needed[] = {kExpHeapAt, kExpHeapIn, kUnitHeap, kHeapDestroy, kHeapFreeAll, kHeapFree, kHeapAdjust, kHeapGive, kSetCurrentHeap, kNew, kArchiveMake, kResourceCreate, kMapLoad, kRoomsUpdate, kActorsCalc,
        kActorsAsk, kActorSpawn, kActorsDead, kAfterActors, kProfileModels, kModelLoad, kModelVisible, kIsMass, kIsSmall, kFind, kNext, kCount, kAddReceiver, kForceReceiver, kPhysical, kExitStage,
        kInsert, kEnvExit, kEnvPrepare, kEnvEnterRoom, kCameraSelect, kLightChange, kPlayerChange, kCameraChange, kMenuExit, kMenuPrepare, kMusic, kRecent, kPlayerLights, kItemsOff, kAddCollider};
    // not to happen for an area that is not Link's: a change of place, music, the camera (decomp: Scene/StageMgr, Sound/SoundMgr, Camera/CameraMgr)
    const GameAddr not_here[] = {{0x004EF418u}, {0x004EF408u}, {0x004EFAE4u}, {0x004EFA7Cu}, {0x004EF64Cu},
        {0x00259354u}, {0x00297298u}, {0x00296B84u}, {0x004EC4FCu}, {0x004E9CD4u}, {0x004EC66Cu}, {0x004EBB28u}, {0x002944C4u}, {0x004EB4C8u}, {0x00293F34u}, {0x00295B6Cu}, {0x00295F98u},
        {0x004ED600u}, {0x004ED534u}, {0x004ED5E4u}, {0x004ED620u}, {0x004ED4DCu}, {0x004ED474u}};
    // ... nor when it is loaded: SceneEnvMgr::enterRoom, LightMgr::applyPlayerLights, the sky, MapMgr::addRecentStage
    const GameAddr not_loading[] = {{0x002724E0u}, {0x0016B8DCu}, {0x0027B7B4u}, {0x004AC884u}};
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
    rt_add_call_hook(kItemsOff, ItemsOff);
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
    rt_add_call_hook(kAddCollider, Weapon);
    if (dbg > 1 && kResourceLoad && rt_has_code(kResourceLoad)) rt_add_call_hook(kResourceLoad, ResourceLoad);
}
