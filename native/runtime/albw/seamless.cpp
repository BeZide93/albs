// The overworld without its screen changes (#52): Link walks on into the next area.
//
// At an area's edge the game stops everybody, scrolls the view to the next area, walks Link a few steps into it and only then
// gives him back. It has both areas in memory for that (StageMgr's two stage heaps), at their own places on the one map, so
// all that is needed is there; what stops Link is the event around it. As the game has it (decomp/src: Actor/AreaChangeScene*.cpp,
// Actor/Player/PlayerObject.cpp PlayerStateMgr::onEventCalc, Scene/TaskMainGame.cpp StageMgr, Event/RoomChangeEvent.cpp):
//   1. Link touches the box at the edge (AreaChangeScene::onPlayerTouch); in the next frame AreaChangeScene::requestChange
//      starts StageMgr::preload, says 2, and Link's state becomes ZeldaScroll (95);
//   2. at the end of that frame StageMgr::switchToPreloaded makes the new area the current one: its map, rooms, collision;
//   3. in the next, StageMgr::onEventCalc has Link walk to the new area's entrance, which asks for the RoomChangeEvent: the
//      actors stand still, the camera moves, and at its end StageMgr::freeOldStage takes the old area away.
// Here 1 goes without the state (he walks, swims or dashes on in the one he is in) and 3 without the event. What the event
// did besides is done here: the place he comes back to after a fall, the lights, the old area taken away. Its enemies, and
// what was thrown or dropped, go at once; its land, plants, things and people stay to be seen (they stand still: their ground is
// not the current map's any more) until they are out of view or the game needs the room: another change, or the next area read
// ahead.
// The edge counts where the areas' squares meet, not where its box begins, so he can turn round on it at any time.
// With something in his hands or the big bomb behind him he goes the game's way, which knows how to bring them.
//
// The camera: the game keeps it inside an area (CameraLimitBox). Where an area of the map lies on that side it goes on. Where
// the map ends the game stops it so that a 3DS's view does not reach over the edge; a wider one, or the camera pulled back, did,
// and showed the sky's blue in up to a fifth of the picture. It stops for the view there is, then (EndOfMap, 2026-12-31).
//
// Only for edges the game scrolls over. Doors, caves, fades (the Lost Woods) and Link in a wall stay as they are, and so does
// all of it in an online room.
// What it has to know across frames is in the game's memory (4 bytes of StageMgr's that the game has no use for), so that a
// save state from the middle of it goes on.
// For tests: PWR_ALBW_SEAMLESS_LOG=1 to 3, PWR_ALBW_SEAMLESS_TIMES=1 (what a change's frames spend their time on),
// PWR_ALBW_SEAMLESS_SPREAD=<n> (the new area's actors made in a frame), PWR_ALBW_SEAMLESS_SAVE=<n> (a state saved n frames after a change),
// PWR_ALBW_MAP_ENDS=0 (the camera as before where the map ends).
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <thread>
#include <utility>
#include <vector>
extern "C" {
#include "../cpu.h"
#include "../kernel.h"
#include "../frame_interp.h"
}
#include "../release.h"
#include "../runtime.h"
#include "albw/presentation.h"
#include "coop_net.h"
#include "living.h"

bool albw_area_square(int course, int scene, float out[4]);          // neighbours.cpp: an area's middle (x, z) and half its size
bool albw_areas_reading(void);                             // ... the map is being read just now
extern "C" unsigned albw_world_camera(float out[6]);                 // screen.cpp: the last picture's camera (its place, the way back from what it looks at)
bool albw_map_ends(int course, float out[4]);                        // ... where the map ends: {x, z of its corner, of the opposite one}
bool albw_ground_seen(float over, float out[4]);                     // ... how far the ground is seen from below the camera, that much over it: {west, north, east, south}
bool albw_area_at(int course, int not_scene, float x, float z);      // ... whether another area of the map is at a place

namespace {
// ---- the game (North American addresses; release.h finds the European and Japanese ones) ----
constexpr GameAddr kTouch{0x0029E5E0u};          // AreaChangeScene::onPlayerTouch
constexpr GameAddr kDestination{0x0052138Cu};    // AreaChangeScene::getDestination (the area, out)
constexpr GameAddr kRequest{0x005416A0u};        // AreaChangeScene::requestChange: 2 the next area comes in by its edge
constexpr GameAddr kChangeState{0x002D55D0u};    // PlayerState::changeState (the state, which): null or its arguments' place
constexpr GameAddr kStageEvents{0x004EF2E4u};    // StageMgr::onEventCalc, once a frame
constexpr GameAddr kFreeOld{0x004EF004u};        // StageMgr::freeOldStage
constexpr GameAddr kActorRuns{0x004ECEB0u};      // ActorBase::preCalc: whether an actor is updated in this frame
constexpr GameAddr kLimitBox{0x0037DC1Cu};       // CameraLimitBox::limitCamera (the box, the push so far, the camera, Link)
constexpr uint32_t kBoxRoom = 0x0C, kRoomCenter = 0x3C4;   // CameraLimitBox::mRoom, MapRoom::mCenter
constexpr GameAddr kLimitSmooth{0x00581DACu};    // MapMgr::isCameraLimitSmooth
constexpr GameAddr kSafePoint{0x00341A34u};      // PlayerMover::updateSafePoint (the mover, a place, 1, 1)
constexpr GameAddr kPlayerLights{0x0016B8DCu};   // LightMgr::applyPlayerLights
constexpr GameAddr kReadAhead{0x004C5D28u};      // AreaLoad::onPlayerTouch: an area's file read while Link nears its edge (StageMgr::preloadArchive, asked for only there)
constexpr GameAddr kChange{0x004EF418u};         // StageMgr::requestChange: any other way to another place
constexpr GameAddr kExitStage{0x004EFCE8u};      // StageMgr::exitStage
constexpr GameAddr kCanLeave{0x0053FD30u};       // PlayerStateMgr::canLeave
constexpr GameAddr kSwitchHeap{0x001E1D44u};     // GameResourceMgr::switchStageHeap: the areas' models change places
constexpr GameAddr kModelKind{0x002E0168u};      // getActorModelKind (which): 0 models that are always there (Link's weapons, what is dropped)
constexpr GameAddr kStageMgr{0x00709DF8u}, kPlayerMgr{0x0070FB60u}, kLightMgr{0x0070BB18u}, kActorMgr{0x00706E20u}, kWorldRenderer{0x0070B960u};
constexpr uint32_t kCourse = 0x18, kScene = 0x1C, kArriving = 0x63, kFreesOther = 0x67, kHeapIndex = 0x6A, kHeaps = 0x6C, kMark = 0x88, kBefore = 0xD8;   // StageMgr
constexpr uint32_t kStateMgr = 0x14, kPlace = 0x1C, kWall = 0x28, kCarried = 0x2C;                                      // PlayerMgr
constexpr uint32_t kPlayer = 0x10, kMover = 0x1C, kGround = 0x324, kOnGround = 0x168, kSafeStage = 0x84;                // PlayerStateMgr; PlayerMover
constexpr uint32_t kActors = 0x3DBAC, kActorsOffset = 0x3DBB8;                                                          // ActorMgr: the list of all, its node's place in one
constexpr uint32_t kLinks = 0x5E, kActorFlags = 0x2C4, kProfile = 0x2D0, kParity = 0x2D4, kDead = 0x2D7, kShape = 0x414, kBombState = 0x488;   // an actor
constexpr uint32_t kName = 0x10, kLeaves = 0x24;                                                                        // its kind's name; ActorBase::onRoomLeave in its table
constexpr uint32_t kCullingThread = 0x2C1B;                                                                             // WorldRenderer: whether the next picture's models may be picked beside the game
constexpr uint32_t kLoads = 0x424;                                                                                      // AreaLoad: the area
constexpr GameAddr kActorsCalc{0x004C5100u};     // ActorMgr::calc: makes the actors asked for, then updates all
constexpr GameAddr kCancelAsked{0x004C5070u};    // ActorMgr::cancelRequests
constexpr uint32_t kAsked = 0x28, kAskedMost = 0x2C, kAskedFirst = 0x30, kAskedCount = 0x34, kAskedSize = 0x2C4;        // ActorMgr: the actors asked for, a ring
constexpr int kZeldaScroll = 95;

// the mark: 0x53 'S', 0x4D 'M', then the frames since the new area became the current one (0xFFFF: that is being done;
// 0xFFFE: the old one goes in the next frame)
constexpr uint32_t kMagic = 0x534D0000u;
constexpr int kStarted = 0xFFFF, kGoing = 0xFFFE, kLast = 0xFFFD;

int dbg;
thread_local bool inside;      // the game's own function, run from its hook
bool taken;                    // requestChange said 2: the state that follows is not for Link
int since_change = 1 << 20;    // frames since the last change (the camera's pushes smoothed for a while)

bool Mapped(uint32_t a) { return a >= 0x00100000u && k_region_state(a) != 0; }
float F(uint32_t a) { float f; const uint32_t w = rd32(a); std::memcpy(&f, &w, 4); return f; }
void SetF(uint32_t a, float f) { uint32_t w; std::memcpy(&w, &f, 4); wr32(a, w); }
uint32_t Stage() { const uint32_t s = rd32(kStageMgr); return Mapped(s) ? s : 0; }
uint32_t Player() { const uint32_t p = rd32(kPlayerMgr); return Mapped(p) ? p : 0; }
int Mark(uint32_t s) { const uint32_t w = rd32(s + kMark); return (w & 0xFFFF0000u) == kMagic ? static_cast<int>(w & 0xFFFFu) : 0; }
void SetMark(uint32_t s, int n) { wr32(s + kMark, kMagic | static_cast<uint32_t>(n)); }

bool in_room;                  // an online room is open: the others are told of what stands in Link's area, and the old one's would be among it
bool On() {
    return !in_room && ALBW::Presentation::seamless.load(std::memory_order_relaxed) && !ALBW::Presentation::original.load(std::memory_order_relaxed);
}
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
/// The hooked function itself, from its hook.
uint32_t Own(CPU* c) {
    inside = true;
    CPU k = *c;
    k.r[13] = (c->r[13] - 0x200u) & ~7u;
    k.r[14] = EXIT_MAGIC;
    rt_run(&k);
    inside = false;
    return k.r[0];
}
void Return(CPU* c, uint32_t value) { c->r[0] = value; c->r[15] = c->r[14]; }

/// Whether Link is within that much of an area's square (one that is not on the map: yes).
bool Near(uint32_t p, int course, int scene, float dx, float dz) {
    float a[4];
    const uint32_t at = rd32(p + kPlace);
    return !albw_area_square(course, scene, a) || (std::fabs(F(at) - a[0]) < a[2] + dx && std::fabs(F(at + 8) - a[1]) < a[3] + dz);
}
/// Every actor of the area that is not the current one any more, but Link: what `each` says of it.
template <class Each> void OldActors(uint32_t s, Each each) {
    const uint32_t mgr = rd32(kActorMgr), p = Player();
    if (!Mapped(mgr) || !p) return;
    const uint32_t link = rd32(rd32(p + kStateMgr) + kPlayer), head = mgr + kActors, offset = rd32(mgr + kActorsOffset), now = rd16(s + kHeapIndex) & 0xFF;
    uint32_t next;
    int guard = 0;
    for (uint32_t n = rd32(head + 4); n != head && Mapped(n) && guard < 2000; n = next, guard++) {
        next = rd32(n + 4);
        const uint32_t a = n - offset;
        if (a != link && rd8(a + kParity) != now && !rd8(a + kDead) && !(rd32(a + kActorFlags) & 1)) each(a);
    }
}
const char* Name(uint32_t actor) {
    const uint32_t kind = rd32(actor + kProfile), name = Mapped(kind) ? rd32(kind + kName) : 0;
    return Mapped(name) ? reinterpret_cast<const char*>(g_mem + name) : "";
}
/// What stays to be seen of the area left behind: its land, what grows, stands and lies on it, and its people.
bool Stays(const CPU& at, uint32_t actor) {
    const char* name = Name(actor);
    if (!std::strncmp(name, "Map", 3) || !std::strncmp(name, "Mass", 4)) return true;
    return (!std::strncmp(name, "Obj", 3) || !std::strncmp(name, "Moj", 3) || !std::strncmp(name, "Npc", 3)) &&
           Call(at, kModelKind, rd32(rd32(actor + kProfile) + 8)) == 1;
}
/// Whether Link has something in his hands, or the big bomb behind him.
bool Brings(uint32_t p) {
    if (rd32(rd32(p + kCarried))) return true;
    const uint32_t mgr = rd32(kActorMgr);
    if (!Mapped(mgr)) return false;
    const uint32_t head = mgr + kActors, offset = rd32(mgr + kActorsOffset);
    int guard = 0;
    for (uint32_t n = rd32(head + 4); n != head && Mapped(n) && guard < 2000; n = rd32(n + 4), guard++)
        if (const uint32_t a = n - offset; !rd8(a + kDead) && rd8(a + kBombState) == 4 && !std::strcmp(Name(a), "ObjBombL")) return true;
    return false;
}

/// Whether the box `area` is an edge the game scrolls over to another area of the same course, on the map: that area's scene.
int Edge(const CPU& at, uint32_t area, uint32_t s) {
    const int course = static_cast<int8_t>(rd8(s + kCourse));
    if (course != 0 && course != 1) return -1;
    if (static_cast<int16_t>(rd16(area + kLinks)) <= 0) return -1;   // (no AreaLoad: a fade)
    const uint32_t out = (at.r[13] - 0x100u) & ~7u;
    wr32(out, 0); wr32(out + 4, 0); wr32(out + 8, 0);
    if (!Call(at, kDestination, area, out) || static_cast<int8_t>(rd8(out)) != course) return -1;
    return static_cast<int32_t>(rd32(out + 4));
}

float was[2], went[2];   // Link's place (x, z) at the last frame's start, and how far he went in the frame before

// 1. the box touched: only once Link is at the line between the two squares
void Touch(CPU* c) {
    if (albw_living_pass()) { c->r[15] = c->r[14]; return; }   // (an area beside: Link is not in it)
    if (!On() || inside) return;
    const uint32_t s = Stage(), p = Player();
    if (!s || !p || Mark(s) == kStarted || F(rd32(p + kWall) + 4) != 1.f) return;   // (in a wall: the game's own)
    const int to = Edge(*c, c->r[0], s);
    float a[4], b[4];
    const int course = static_cast<int8_t>(rd8(s + kCourse)), from = static_cast<int32_t>(rd32(s + kScene));
    // (a state loaded in a new start, Link standing just over an edge: the game's box took him back before the map was there,
    // 2026-12-31. Once he walks it counts as the game has it: he must not get past it)
    if (to >= 0 && albw_areas_reading() && std::fabs(went[0]) < .01f && std::fabs(went[1]) < .01f) { c->r[15] = c->r[14]; return; }
    if (to < 0 || !albw_area_square(course, from, a) || !albw_area_square(course, to, b)) return;
    const uint32_t at = rd32(p + kPlace);
    const float x = F(at), z = F(at + 8);
    // how far past this area's square he is, toward the other
    const float gap_x = std::fabs(b[0] - a[0]) - (a[2] + b[2]), gap_z = std::fabs(b[1] - a[1]) - (a[3] + b[3]);
    const bool along_x = gap_x > gap_z, up = along_x ? b[0] > a[0] : b[1] > a[1];
    const float past = along_x ? (up ? x - (a[0] + a[2]) : (a[0] - a[2]) - x) : (up ? z - (a[1] + a[3]) : (a[1] - a[3]) - z);
    const float step = std::clamp((along_x ? went[0] : went[1]) * (up ? 1.f : -1.f), 0.f, .5f);
    if (dbg > 1) {
        const uint32_t shape = rd32(c->r[0] + kShape);
        std::fprintf(stderr, "albw: seamless: at the edge to %d: Link %.2f %.2f %.2f, %.2f past the line; box %.1f..%.1f, %.1f..%.1f, %.1f..%.1f\n", to, x, F(at + 4), z, past,
                     F(shape + 0x34), F(shape + 0x40), F(shape + 0x38), F(shape + 0x44), F(shape + 0x3C), F(shape + 0x48));
    }
    // Asked for now, the next area's ground is there from the frame after the next one on, and this one's ends at the line:
    // two steps before it (a frame over neither had him sink by a few hundredths, and the camera with him)
    if (past + 2.f * step < 0.f || (step == 0.f && past <= 0.f)) c->r[15] = c->r[14];
}

/// This frame's picture picks its models itself, as it does during the game's own scroll: otherwise a second thread goes through
/// the next one's while the game changes them, and an area's memory would be freed under it.
void NoCullingThread() { if (const uint32_t w = rd32(kWorldRenderer); Mapped(w)) wr8(w + kCullingThread, 0); }

bool Lingers(uint32_t s) { const int n = Mark(s); return n && n != kStarted; }
/// The old area goes in the next frame, when no thread is at its models any more.
void Leave(uint32_t s, const char* why) {
    NoCullingThread();
    if (Mark(s) == kGoing) return;
    SetMark(s, kGoing);
    if (dbg) std::fprintf(stderr, "albw: seamless: area %d goes (%s)\n", static_cast<int32_t>(rd32(s + kBefore + 4)), why);
}

// the actors still to be made in the area Link came into (ActorsCalc below)
constexpr uint32_t kWaitMark = 0x54494157u;   // "WAIT"
int spread = 6;
int count_in = 0;   // (frames till TellActors)
struct Waiting { uint32_t head = 0, list = 0, most = 0, count = 0, plants = 0; };   // (count: left; of those the first are plants)
Waiting Waits(uint32_t m) {
    Waiting w;
    if (!Mapped(m)) return w;
    w.list = rd32(m + kAsked); w.most = rd32(m + kAskedMost);
    if (!Mapped(w.list) || w.most < 64 || w.most > 4096) return {};
    w.head = w.list + (w.most - 1) * kAskedSize + 0x100;   // (among its links: written whole before the game reads them)
    if (rd32(w.head) == kWaitMark) { w.count = std::min(rd32(w.head + 4), w.most / 2); w.plants = std::min(rd32(w.head + 8), w.count); }
    return w;
}
void SetWaits(const Waiting& w) { wr32(w.head, w.count ? kWaitMark : 0u); wr32(w.head + 4, w.count); wr32(w.head + 8, w.plants); }
uint32_t WaitsAt(const Waiting& w, uint32_t i) { return w.list + (w.most - 1 - w.count + i) * kAskedSize; }   // (the last is always the last asked for)

// ... and the next area asked for: 2, without the state that would have him walk to it by himself
void Request(CPU* c) {
    if (inside) return;
    if (albw_living_pass()) { Return(c, 0); return; }
    const uint32_t s = Stage();
    if (!s) return;
    if (const int to = Edge(*c, c->r[0], s); to >= 0) {   // the areas around live: Link just goes over into that one
        const uint32_t link = Player();
        const int how = albw_living_cross(static_cast<int8_t>(rd8(s + kCourse)), to, On() && link && F(rd32(link + kWall) + 4) == 1.f);
        if (how == 1) { Return(c, 0); return; }
        if (how == 2) {
            const uint32_t links = c->r[0] + kLinks, was_link = rd16(links);
            wr16(links, 0);
            const uint32_t got = Own(c);
            wr16(links, was_link);
            Return(c, got);
            return;
        }
    }
    if (Lingers(s)) {   // the area before the last is still there: it goes first, this one is asked for again in the next frame
        Leave(s, "the next change");
        Return(c, 0);
        return;
    }
    if (rd8(s + kFreesOther) || Waits(rd32(kActorMgr)).count) { Return(c, 0); return; }   // (... and so while its actors are being made)
    const uint32_t p = Player();
    if (!On() || !p || F(rd32(p + kWall) + 4) != 1.f || Brings(p) || Edge(*c, c->r[0], s) < 0) return;
    const uint32_t got = Own(c);
    if (dbg > 2) std::fprintf(stderr, "albw: seamless: asked for: %u, now %d, before %d, archive %08x, sp %08x\n", got, static_cast<int32_t>(rd32(s + kScene)), static_cast<int32_t>(rd32(s + kBefore + 4)), rd32(s + 0xD4), c->r[13]);
    taken = got == 2;
    if (taken) { SetMark(s, kStarted); NoCullingThread(); }
    Return(c, got);
}
void ChangeState(CPU* c) {
    if (!taken || c->r[1] != static_cast<uint32_t>(kZeldaScroll)) return;
    taken = false;
    Return(c, c->r[0]);   // (only looked at for being one)
}

// PWR_ALBW_SEAMLESS_TIMES=1 (a test, 2026-12-30): what the frames of a change spend their time on. Each of these functions notes
// when it is entered; the time to the next one's is counted as its own. Told frame by frame, 12 frames after the change
struct Step { GameAddr at; const char* name; };
constexpr Step kSteps[] = {
    {{0x004EF2E4u}, "frame"}, {{0x004EF06Cu}, "preload"}, {{0x004EF7ECu}, "switchToPreloaded"}, {{0x006017F0u}, "nngxWaitCmdlistDone"},
    {{0x002738C0u}, "SceneEnvMgr::exitStage"}, {{0x004AD918u}, "MapMgr::exitStage"}, {{0x0026110Cu}, "unloadModels"}, {{0x004C5070u}, "cancelRequests"},
    {{0x0027170Cu}, "SceneEnvMgr::prepareStage"}, {{0x002714A4u}, "loadAreaEnvs"}, {{0x00270E38u}, "loadLightSets"}, {{0x003280C4u}, "selectStage"},
    {{0x004ABA98u}, "MapMgr::load"}, {{0x0016B6F4u}, "startStageTransition"}, {{0x001DD34Cu}, "Player onStageSwitch"}, {{0x004ED4B0u}, "Camera onStageSwitch"},
    {{0x002976F8u}, "Sound onStageSwitch"}, {{0x001E1D44u}, "switchStageHeap"}, {{0x0019B064u}, "loadModels"}, {{0x004C4884u}, "createActor"},
    {{0x003FC460u}, "H3dModel::bind"}, {{0x004D1E9Cu}, "MapField"}, {{0x004C5100u}, "ActorMgr::calc"}, {{0x001312BCu}, "WorldRenderer::calc"},
    {{0x001321B8u}, "drawWorld"}, {{0x00322BF0u}, "finishDrawing"}, {{0x00601390u}, "nngxRunCmdlist"}, {{0x00601658u}, "nngxSwapBuffers"}, {{0x004EF004u}, "freeOldStage"}};
constexpr size_t kStepCount = sizeof kSteps / sizeof *kSteps;
struct Entered { double at; uint32_t step, what; };   // (what: an actor's profile)
std::vector<Entered> entered;
bool times;
double Now() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
constexpr size_t kMakes = 19;   // createActor
template <size_t I> void Enter(CPU* c) { if (entered.size() < 200000) entered.push_back({Now(), static_cast<uint32_t>(I), I == kMakes ? rd32(c->r[1] + 0u /* its profile */) : 0u}); }
static_assert(kSteps[kMakes].at.usa == 0x004C4884u);
template <size_t... I> void AddSteps(std::index_sequence<I...>) { ((rt_has_code(kSteps[I].at) ? rt_add_call_hook(kSteps[I].at, Enter<I>) : 0), ...); }
void TellTimes() {
    double sum[kStepCount] = {}, from = 0.;
    unsigned count[kStepCount] = {};
    int frame = 0;
    std::vector<std::pair<double, uint32_t>> made;
    for (size_t i = 0; i + 1 < entered.size(); i++) {
        const uint32_t s = entered[i].step;
        if (s == kMakes) made.push_back({entered[i + 1].at - entered[i].at, entered[i].what});
        if (s == 0) from = entered[i].at;
        sum[s] += entered[i + 1].at - entered[i].at; count[s]++;
        if (entered[i + 1].step != 0) continue;
        std::string line;
        for (size_t k = 0; k < kStepCount; k++) if (sum[k] >= .3) {
            char t[96]; std::snprintf(t, sizeof t, ", %s %.1f (%u)", kSteps[k].name, sum[k], count[k]); line += t;
        }
        if (from > 0.) std::fprintf(stderr, "albw: seamless: times: frame %d: %.1f ms%s\n", frame, entered[i + 1].at - from, line.c_str());
        std::sort(made.rbegin(), made.rend());
        if (!made.empty() && made[0].first >= .5) {
            line.clear();
            for (size_t k = 0; k < made.size() && k < 8; k++) {
                const uint32_t name = Mapped(made[k].second) ? rd32(made[k].second + kName) : 0;
                char t[96]; std::snprintf(t, sizeof t, " %s %.1f", Mapped(name) ? reinterpret_cast<const char*>(g_mem + name) : "?", made[k].first); line += t;
            }
            std::fprintf(stderr, "albw: seamless: times: ... its %zu actors, the longest:%s\n", made.size(), line.c_str());
        }
        made.clear();
        std::fill(sum, sum + kStepCount, 0.); std::fill(count, count + kStepCount, 0u); frame++;
    }
}

// The new area's actors a few a frame. In its own scroll the game makes the plants first and then 8 actors a frame, as long as the
// RoomChangeEvent goes on (ActorMgr::calc); without that event it made all 30 to 80 in the one frame after the change, which
// took 40 to 70 ms: the view stood still for three or four pictures at each edge (2026-12-30). Here those left wait at the far
// end of the game's own list of them, with how many there are in its last place, so a save state from the middle of it goes
// on; the new area's actors stand still until all are there, as in the scroll.
// PWR_ALBW_SEAMLESS_SPREAD=<how many a frame> (a test; 0: all at once, as before)
void ActorsCalc(CPU* c) {
    if (inside || spread <= 0 || albw_living_pass()) return;
    const uint32_t m = c->r[0], s = Stage();
    Waiting w = Waits(m);
    if (!w.head) return;
    uint32_t n = rd32(m + kAskedCount);
    if (s && Mark(s) == 1 && since_change == 0 && !w.count && rd32(m + kAskedFirst) == 0 && n > static_cast<uint32_t>(spread) && 2 * n + 8 < w.most) {
        std::vector<uint8_t> all;
        for (int plants = 1; plants >= 0; plants--) {
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t p = w.list + i * kAskedSize;
                if ((static_cast<int16_t>(rd16(p + 0x56)) >= 0 && rd32(p + 0x48) == 9 ? 1 : 0) == plants)   // (ActorParam::isMass)
                    all.insert(all.end(), g_mem + p, g_mem + p + kAskedSize);
            }
            if (plants) w.plants = static_cast<uint32_t>(all.size() / kAskedSize);
        }
        w.count = n;
        std::memcpy(g_mem + WaitsAt(w, 0), all.data(), all.size());
        SetWaits(w);
        wr32(m + kAskedCount, n = 0);
        if (dbg) std::fprintf(stderr, "albw: seamless: %u actors to make, %u of them plants, %d a frame\n", w.count, w.plants, spread);
    }
    if (!w.count) return;
    if (rd32(m + kAskedFirst) != 0) return;   // (the game takes them from a list that goes on: a scroll of its own)
    for (int k = 0; k < spread && w.count && n + w.count + 1 < w.most; k++) {
        std::memcpy(g_mem + w.list + n * kAskedSize, g_mem + WaitsAt(w, 0), kAskedSize);
        wr32(m + kAskedCount, ++n);
        w.count--;
        if (w.plants) w.plants--;
    }
    SetWaits(w);
    if (dbg && !w.count) { std::fprintf(stderr, "albw: seamless: all made, %d frames after the change\n", since_change); count_in = 40; }
}
/// PWR_ALBW_SEAMLESS_LOG: what there is of the new area 40 frames after the last was made, to compare one run with another
void TellActors(uint32_t s) {
    const uint32_t mgr = rd32(kActorMgr);
    if (!Mapped(mgr)) return;
    const uint32_t head = mgr + kActors, offset = rd32(mgr + kActorsOffset);
    std::map<std::string, int> there;
    int all = 0;
    for (uint32_t n = rd32(head + 4); n != head && Mapped(n) && all < 2000; n = rd32(n + 4))
        if (const uint32_t a = n - offset; rd8(a + kParity) == (rd16(s + kHeapIndex) & 0xFF) && !rd8(a + kDead)) there[Name(a)]++, all++;
    std::string line;
    for (const auto& [name, count] : there) line += " " + name + (count > 1 ? "*" + std::to_string(count) : "");
    std::fprintf(stderr, "albw: seamless: area %d has %d actors:%s\n", static_cast<int32_t>(rd32(s + kScene)), all, line.c_str());
}
// PWR_ALBW_SEAMLESS_SAVE=<n> (a test, 2026-12-31): the quick state saved in the n-th frame after a change, once a run: a time could not
// be set so well as to fall among the few frames the actors are made in. The game's thread waits here till main.c begins to
// freeze it, and stops at its next look, in this frame
int save_at = -1;
std::atomic<int> save_asked{0};   // 1: asked for, 2: being taken
void TestSave(CPU*) {
    if (inside || since_change != save_at || save_asked) return;
    std::fprintf(stderr, "albw: seamless: a state saved %d frames after the change, %u actors still to make\n", since_change, Waits(rd32(kActorMgr)).count);
    save_asked = 1;
    for (int i = 0; i < 2000 && save_asked == 1; i++) std::this_thread::sleep_for(std::chrono::milliseconds(1));
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
}
// another place: those left are not made any more
void CancelAsked(CPU* c) {
    if (Waiting w = Waits(c->r[0]); w.count) { w.count = w.plants = 0; SetWaits(w); }
}

/// Where Link comes back to after a fall: in this area.
void SafePoint(CPU* c, uint32_t s, uint32_t p) {
    if (const uint32_t mover = rd32(rd32(p + kStateMgr) + kMover); Mapped(mover) && rd32(mover + kSafeStage) != rd32(s + kScene) &&
        ((rd8(mover + kGround) & 9) || rd8(mover + kOnGround)))
        Call(*c, kSafePoint, mover, rd32(p + kPlace), 1, 1);
}

// 3. once a frame, among the event's receivers
void StageEvents(CPU* c) {
    if (inside) return;
    if (times) {   // (kept: this frame's and the six before; told once the change is 12 frames old)
        if (since_change == 12) TellTimes();
        size_t frames = 0, i = entered.size();
        while (i && frames < 8) if (entered[--i].step == 0) frames++;
        if (since_change > 12 && i) entered.erase(entered.begin(), entered.begin() + static_cast<std::ptrdiff_t>(i));
    }
    taken = false;
    in_room = CoopNet::Active() && CoopNet::GetStatus().phase == CoopNet::InRoom;
    if (since_change < 1 << 20) since_change++;
    const uint32_t s = c->r[0];
    if (count_in && !--count_in) TellActors(s);
    int n = Mark(s);
    if (dbg > 2) if (const uint32_t p = Player(); p) {
        float cam[6];
        albw_world_camera(cam);
        std::fprintf(stderr, "albw: seamless: frame: scene %d, mark %d, Link %.3f %.3f %.3f, camera %.3f %.3f %.3f to %.4f %.4f %.4f\n", static_cast<int32_t>(rd32(s + kScene)), n,
                     F(rd32(p + kPlace)), F(rd32(p + kPlace) + 4), F(rd32(p + kPlace) + 8), cam[0], cam[1], cam[2], cam[3], cam[4], cam[5]);
    }
    const uint32_t p = Player();
    if (p) {
        const float x = F(rd32(p + kPlace)), z = F(rd32(p + kPlace) + 8);
        went[0] = x - was[0]; went[1] = z - was[1];
        if (std::fabs(went[0]) > 1.f || std::fabs(went[1]) > 1.f) went[0] = went[1] = 0.f;   // (put somewhere else: a state loaded, a warp)
        was[0] = x; was[1] = z;
    }
    if (!n && p && albw_living_in()) SafePoint(c, s, p);
    if (!n) return;
    if (n == kStarted || n == kGoing || n < 30) NoCullingThread();
    if (n == kGoing) {
        SetMark(s, 0);
        if (rd32(s + kHeaps) != rd32(s + kHeaps + 4)) Call(*c, kFreeOld, s);   // (a place with one heap: there is no old one)
        return;
    }
    if (n == kStarted) {
        if (!rd8(s + kArriving)) return;
        wr8(s + kArriving, 0);
        SetMark(s, 1);
        since_change = 0;
        const CPU at = *c;
        const uint32_t old = 1u - (rd16(s + kHeapIndex) & 0xFF);
        if (dbg) std::fprintf(stderr, "albw: seamless: in area %d (course %d)\n", static_cast<int32_t>(rd32(s + kScene)), static_cast<int8_t>(rd8(s + kCourse)));
        OldActors(s, [&](uint32_t a) {
            const bool stays = Stays(at, a);
            if (dbg > 1) std::fprintf(stderr, "albw: seamless: %s %s\n", Name(a), stays ? "stays" : "goes");
            if (!stays) Call(at, rd32(rd32(a) + kLeaves), a, 1, old);
        });
        return;
    }
    SetMark(s, n = n < kLast ? n + 1 : n);
    if (!p) return;
    SafePoint(c, s, p);
    if (n == 15) Call(*c, kPlayerLights, rd32(kLightMgr));
    // out of view: 48 past its square (the widest view with the camera pulled back shows less), and its land there as a neighbour's
    const int course = static_cast<int8_t>(rd8(s + kBefore)), scene = static_cast<int32_t>(rd32(s + kBefore + 4));
    if (n < 20 || Near(p, course, scene, 48.f, 48.f)) return;
    Leave(s, "out of view");
}

// the next area read ahead goes where the old one still is: that goes first, and it is asked for again as long as Link is near.
// The game asks from half an area away; the file takes some milliseconds, so with the old area in view it waits until Link is 6
// from the edge (20 frames of a dash)
void ReadAhead(CPU* c) {
    if (albw_living_pass() || albw_living_on()) { Return(c, 0); return; }
    const uint32_t s = Stage(), to = c->r[0] + kLoads;
    if (!s || rd8(to) == 0xFF) return;
    if (dbg > 2) std::fprintf(stderr, "albw: seamless: read ahead %d, before %d, mark %d, lr %08x\n", static_cast<int32_t>(rd32(to + 4)), static_cast<int32_t>(rd32(s + kBefore + 4)), Mark(s), c->r[14]);
    if (Mark(s) == kStarted) { Return(c, 0); return; }
    if (!Lingers(s) || (rd8(to) == rd8(s + kBefore) && rd32(to + 4) == rd32(s + kBefore + 4))) return;
    if (const uint32_t p = Player(); !p || !Near(p, static_cast<int8_t>(rd8(s + kBefore)), static_cast<int32_t>(rd32(s + kBefore + 4)), 40.f, 18.f) ||
                                     Near(p, static_cast<int8_t>(rd8(to)), static_cast<int32_t>(rd32(to + 4)), 6.f, 6.f))
        Leave(s, "the next area read");
    Return(c, 0);
}
// While the next area becomes the current one Link leaves for nowhere else, as in the state he would be in: the boxes of the
// old area are asked once more in that frame, and the one that reads the next area ahead read over the area in use
void CanLeave(CPU* c) {
    const uint32_t s = Stage();
    if (s && Mark(s) == kStarted) Return(c, 0);
}
void Change(CPU* c) { if (Lingers(c->r[0])) Leave(c->r[0], "another place"); }
void ExitStage(CPU* c) {
    const uint32_t s = c->r[0];
    if (Lingers(s)) std::fprintf(stderr, "albw: seamless: the stage ends with area %d still there\n", static_cast<int32_t>(rd32(s + kBefore + 4)));
    if (Mark(s)) SetMark(s, 0);
}

// the old area's actors stand still until it goes: their ground is not the current map's any more
void ActorRuns(CPU* c) {
    if (albw_living_pass()) return;
    const uint32_t s = rd32(kStageMgr);
    if (s < 0x00100000u) return;
    const bool made = !Waits(rd32(kActorMgr)).count;
    if (made && !Lingers(s)) return;
    const uint32_t a = c->r[0], p = Player();
    if ((!made || rd8(a + kParity) != (rd16(s + kHeapIndex) & 0xFF)) && !(rd32(a + kActorFlags) & 1) && p && a != rd32(rd32(p + kStateMgr) + kPlayer)) Return(c, 0);
}

// The camera stops where the view would reach past the land at the map's edge (its models go on for 5 to 9 units there west and
// east, for 10 and more south). Link stays in the inner three quarters of the picture whatever that leaves to be seen.
// Not on Death Mountain, whose sky goes on there
void EndOfMap(int course, int scene, uint32_t push, uint32_t camera, uint32_t place) {
    static const bool can = [] { const char* e = std::getenv("PWR_ALBW_MAP_ENDS"); return !(e && *e == '0'); }();
    float end[4], seen[4];
    if (!can || (scene >= 2 && scene <= 4) || !albw_map_ends(course, end) || !albw_ground_seen(F(camera + 4) + F(push + 4) - std::min(F(place + 4), 0.f), seen)) return;
    for (int k = 0; k < 2; k++) {
        const uint32_t at = push + 8 * k;
        const float land = k ? 10.f : 5.f, from = F(camera + 8 * k) + F(at), link = F(place + 8 * k);
        const float low = end[k] - land - (from + seen[k]), high = end[k + 2] + land - (from + seen[k + 2]);
        if (low > 0.f && high < 0.f) continue;   // (a view wider than the map)
        if (low > 0.f) SetF(at, F(at) + std::max(std::min(low, link - .75f * seen[k] - from), 0.f));
        else if (high < 0.f) SetF(at, F(at) + std::min(std::max(high, link - .75f * seen[k + 2] - from), 0.f));
    }
    if (dbg > 2) std::fprintf(stderr, "albw: seamless: camera %.1f %.1f %.1f, Link %.1f %.1f %.1f, seen %.1f %.1f %.1f %.1f, push %.1f %.1f\n", F(camera), F(camera + 4), F(camera + 8), F(place), F(place + 4), F(place + 8), seen[0], seen[1], seen[2], seen[3], F(push), F(push + 8));
}
// the camera's limits: none on a side where the map goes on
void LimitBox(CPU* c) {
    if (inside) return;
    if (!On()) {
        const uint32_t s = Stage(), p = Player();
        const int course = s ? static_cast<int8_t>(rd8(s + kCourse)) : -1;
        if (!p || !ALBW::Presentation::around.load(std::memory_order_relaxed) || ALBW::Presentation::original.load(std::memory_order_relaxed) || (course != 0 && course != 1) || !albw_area_square(course, static_cast<int32_t>(rd32(s + kScene)), std::array<float, 4>{}.data())) return;
        const uint32_t push = c->r[1], camera = c->r[2];
        Own(c);
        EndOfMap(course, static_cast<int32_t>(rd32(s + kScene)), push, camera, rd32(p + kPlace));
        c->r[15] = c->r[14];
        return;
    }
    const uint32_t s = Stage(), p = Player();
    if (!s || !p) return;
    const int course = static_cast<int8_t>(rd8(s + kCourse));
    int scene = static_cast<int32_t>(rd32(s + kScene));
    float a[4], b[4];
    if ((course != 0 && course != 1) || !albw_area_square(course, scene, a)) return;
    // Right after a change the box may still be the area's before (its room says where it is): then what lies beside that one
    // counts. South from FieldLight28 into FieldLight35 its box pushed the view back north, and as south of FieldLight35 the
    // world ends that push was let be: the view jumped 4 up and took a second to come back (2026-12-30)
    const uint32_t room = rd32(c->r[0] + kBoxRoom);
    const int before = static_cast<int32_t>(rd32(s + kBefore + 4));
    if (Mapped(room) && static_cast<int8_t>(rd8(s + kBefore)) == course && before != scene && albw_area_square(course, before, b)) {
        const float cx = F(room + kRoomCenter), cz = F(room + kRoomCenter + 8);
        const auto in = [&](const float* q) { return std::fabs(cx - q[0]) < q[2] && std::fabs(cz - q[1]) < q[3]; };
        if (in(b) && !in(a)) { scene = before; std::copy(b, b + 4, a); }
    }
    const uint32_t push = c->r[1], camera = c->r[2], place = rd32(p + kPlace);
    const float x0 = F(push), z0 = F(push + 8);
    Own(c);
    const float dx = F(push) - x0, dz = F(push + 8) - z0, x = F(place), z = F(place + 8);
    if (dx != 0.f && albw_area_at(course, scene, a[0] + (dx > 0.f ? -a[2] - 4.f : a[2] + 4.f), z)) SetF(push, x0);
    if (dz != 0.f && albw_area_at(course, scene, x, a[1] + (dz > 0.f ? -a[3] - 4.f : a[3] + 4.f))) SetF(push + 8, z0);
    if (ALBW::Presentation::around.load(std::memory_order_relaxed)) EndOfMap(course, scene, push, camera, place);
    c->r[15] = c->r[14];
}
void LimitSmooth(CPU* c) {
    if (since_change < 120 && On()) Return(c, 1);
}
// What is in view is looked for by the game's culling thread, a frame ahead, or by the game itself in the frames it asks for
// that (the screen scrolling over, a file being read). The thread rests meanwhile, and what it had been asked last, if it had
// not begun it, waited until the game asked it again: it then worked that out, with the camera from before the scroll, and its
// answer counted as the newest. One picture without the ground, trees and pots that had come into view since, the blue behind
// them instead (#43, found and fixed by schakko2). On the 3DS the thread has a core of its own and has always begun. A question
// that old is taken back: the game's own answers are newer. PWR_CULL_STALE=1: as before (a test).
constexpr GameAddr kCullFrame{0x00232D34u};   // CullingMgr::beginFrame(frustum, by the thread)
constexpr uint32_t kCullBuffers = 0x10, kCullBuffer = 0x5C1C;                                // CullingMgr: its two buffers
constexpr uint32_t kPartsDone = 0x7C, kPartsAsked = 0x7D, kModelsDone = 0x1608, kModelsAsked = 0x1609;   // in one
void CullFrame(CPU* c) {
    static int own;   // frames the game looked itself, in a row
    if (!(c->r[2] & 0xFF)) { own++; return; }
    if (own >= 3)   // (by then it is done with what it had begun: the game waits for each VBlank)
        for (uint32_t i = 0; i < 2; i++) {
            const uint32_t b = c->r[0] + kCullBuffers + i * kCullBuffer;
            if (rd8(b + kPartsAsked) != 1 || rd8(b + kModelsAsked) != 1 || rd8(b + kPartsDone) || rd8(b + kModelsDone)) continue;
            g_mem[b + kPartsAsked] = g_mem[b + kModelsAsked] = 0;
            g_mem[b + kPartsDone] = g_mem[b + kModelsDone] = 1;
            static int told;
            if (told++ < 40) std::fprintf(stderr, "albw: culling: a question from before %d frames of the game's own taken back (%d)\n", own, told);
        }
    own = 0;
}
}  // namespace

// living.cpp
void albw_seamless_changed() { since_change = 0; }
bool albw_seamless_in_room() { return in_room; }

// main.c: whether the test's state is to be saved now (once)
extern "C" int albw_seamless_save_asked(void) { int one = 1; return save_asked.compare_exchange_strong(one, 2); }

// neighbours.cpp: the area left, while its land, plants and people are still there
extern "C" bool albw_seamless_before(int* course, int* scene) {
    const uint32_t s = kStageMgr ? Stage() : 0;
    if (!s || !Lingers(s)) return false;
    *course = static_cast<int8_t>(rd8(s + kBefore));
    *scene = static_cast<int32_t>(rd32(s + kBefore + 4));
    return true;
}
/// Whether the plants of the area Link is in are still to be made (neighbours.cpp keeps its own there until then).
extern "C" bool albw_seamless_plants_wait() { return spread > 0 && Waits(rd32(kActorMgr)).plants != 0; }

extern "C" void albw_seamless_install(void) {
    const char* e = std::getenv("PWR_ALBW_SEAMLESS_LOG");
    dbg = e ? std::atoi(e) : 0;
    times = (e = std::getenv("PWR_ALBW_SEAMLESS_TIMES")) && *e == '1';
    if (times) AddSteps(std::make_index_sequence<kStepCount>{});
    if (!std::getenv("PWR_CULL_STALE") && kCullFrame && rt_has_code(kCullFrame)) rt_add_call_hook(kCullFrame, CullFrame);
    if (kSwitchHeap && rt_has_code(kSwitchHeap)) rt_add_call_hook(kSwitchHeap, [](CPU*) { fi_hold(); });   // (in the game's own scroll too)
    for (const GameAddr& at : {kTouch, kDestination, kRequest, kChangeState, kStageEvents, kFreeOld, kActorRuns, kLimitBox, kLimitSmooth, kSafePoint, kPlayerLights, kReadAhead, kChange, kExitStage, kCanLeave, kModelKind})
        if (!at || !rt_has_code(at)) {
            std::fprintf(stderr, "albw: the overworld's edges are not where this game has them (%06X): its own screen changes only\n", static_cast<uint32_t>(at));
            return;
        }
    rt_add_call_hook(kTouch, Touch);
    rt_add_call_hook(kRequest, Request);
    rt_add_call_hook(kChangeState, ChangeState);
    rt_add_call_hook(kStageEvents, StageEvents);
    rt_add_call_hook(kReadAhead, ReadAhead);
    rt_add_call_hook(kChange, Change);
    rt_add_call_hook(kCanLeave, CanLeave);
    rt_add_call_hook(kExitStage, ExitStage);
    rt_add_call_hook(kActorRuns, ActorRuns);
    if (rt_has_code(kActorsCalc) && rt_has_code(kCancelAsked)) {
        if (const char* n = std::getenv("PWR_ALBW_SEAMLESS_SPREAD")) spread = std::atoi(n);
        rt_add_call_hook(kActorsCalc, ActorsCalc);
        if (const char* n = std::getenv("PWR_ALBW_SEAMLESS_SAVE")) { save_at = std::atoi(n); rt_add_call_hook(kActorsCalc, TestSave); }
        rt_add_call_hook(kCancelAsked, CancelAsked);
    } else spread = 0;
    rt_add_call_hook(kLimitBox, LimitBox);
    rt_add_call_hook(kLimitSmooth, LimitSmooth);
}
