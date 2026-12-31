// The Items and Gear screens up at once (2026-12-29, the user: "make the l2, r2, and select screens immediate").
//
// As the game has it, Items took half a second from the button to the whole board and Gear up to a second: the touch
// screen's buttons slide out, the map and the board slide past each other, Gear's pictures are read while its frame stands
// there empty, and its things come up after that; closing them is the same again. What the game does then is in the
// decompiled source (decomp/src/Menu/MainSystemBase*.cpp, ItemMenu.cpp, CollectMenu.cpp, CollectContents.cpp):
// - A chain of steps, each waiting for an animation, all of it run by one call a frame, LayoutMgr::updateWindows, with the
//   world stopped (SceneMgr::setPaused) from the first step to the last, when only the menu's own windows are updated. So
//   that call is made again and again within the frame the button was pressed in, until the chain is at its end: every step
//   runs as the game has it, sounds and all, and none is seen (28 updates for Items, 2 ms).
// - Gear's pictures are read by a thread of their own, in a few milliseconds, which are waited for. The game then tells that
//   thread to end and sleeps for 100 ms whatever it does (BackgroundThread::requestQuit): 1 ms at a time while Gear opens.
// - Select touches the Items button as it is pressed (TouchArea::updateShortcutButtons); Gear has no button on the 3DS, and
//   the port touched it on the touch screen for 0.12 s, which counts as it is let go. It is pressed the way Items is now.
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
extern "C" {
#include "../cpu.h"
#include "../kernel.h"
}
#include "../release.h"
#include "../runtime.h"

namespace {
// ---- the game (North American addresses; release.h finds the European and Japanese ones) ----
constexpr GameAddr kUpdateWindows{0x0012E878u};   // LayoutMgr::updateWindows (the manager)
constexpr GameAddr kPadUpdate{0x0019ADE8u};       // PadMgr::update (the manager, which): PauseMenuMgr::calc's last call, with 2, right after the windows'
constexpr GameAddr kShortcut{0x002C020Cu};        // TouchArea::updateShortcutButtons (the area, the pad): the focused window's areas in turn, until one says 1
constexpr GameAddr kThreadQuit{0x0025D4F4u}, kThreadSleep{0x0049BCF4u};   // BackgroundThread::requestQuit; sead::Thread::sleep (nanoseconds)
constexpr GameAddr kWarpCanceled{0x0058D954u};     // MenuMgr::isWarpMapCanceled: asked each frame by the bell's event (BellEvent::executeUI) while its map is up
constexpr GameAddr kMenuMgr{0x007142C8u}, kLayoutMgr{0x0070B800u}, kSceneMgr{0x00712468u};
constexpr uint32_t kPaused = 0x22;   // SceneMgr: the world stopped by a menu
constexpr uint32_t kMainSystem = 0x80, kBottomWindow = 0x48 + 0xC;   // MenuMgr: the touch screen in play; the window over it (Gear)
constexpr uint32_t kState = 0x78, kStep = 0x9C, kGearButton = 0x130, kItemsButton = 0x140, kContents = 0x148, kSliding = 0x188;   // MainSystemBase
constexpr uint32_t kWidgetState = 0xD, kWidgetNext = 0xE;   // Widget: 0 hidden, 1 coming, 2 turning back, 3 there, 4 going
constexpr uint32_t kWidgetFlags = 0x18, kWhilePaused = 0x40;   // (a window updated while the world is stopped)
constexpr uint32_t kWidgetArea = 0x14, kAreaFlags = 0x16;   // its TouchArea; there: 4 pressed by its button just now, 0x80 held
constexpr uint32_t kGearContents = 0x78, kGearThread = 0x134, kGearLoad = 0x14C;   // CollectMenu; CollectContents: 1 its pictures being read, 2 there
constexpr uint32_t kThreadBusy = 0x10C;   // BackgroundLoadThread: 0 once it has read them
enum { StateCollect = 3, StateItem = 4 };
enum { StepItemOpen = 5, StepItemSelect, StepItemClose, StepCollectOpen = 0xA, StepCollectWait, StepCollectClose };

bool Mapped(uint32_t a) { return a >= 0x00100000u && k_region_state(a) != 0; }
double Seconds() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

struct Now { int state = -1, step = -1, contents = -1, contents_next = -1, gear = -1, gear_next = -1, load = -1; bool reading = false; uint32_t main = 0; };
Now Look() {
    Now n;
    const uint32_t mgr = kMenuMgr ? rd32(kMenuMgr) : 0;
    if (!Mapped(mgr)) return n;
    n.main = rd32(mgr + kMainSystem);
    if (!Mapped(n.main)) { n.main = 0; return n; }
    n.state = static_cast<int8_t>(rd8(n.main + kState));
    n.step = static_cast<int8_t>(rd8(n.main + kStep));
    if (const uint32_t w = rd32(n.main + kContents); Mapped(w)) { n.contents = rd8(w + kWidgetState); n.contents_next = rd8(w + kWidgetNext); }
    if (n.state == StateCollect) {
        if (const uint32_t w = rd32(mgr + kBottomWindow); Mapped(w)) {
            if (const uint32_t g = rd32(w + kGearContents); Mapped(g)) {
                n.gear = rd8(g + kWidgetState); n.gear_next = rd8(g + kWidgetNext); n.load = static_cast<int>(rd32(g + kGearLoad));
                if (const uint32_t t = n.load == 1 ? rd32(g + kGearThread) : 0; Mapped(t)) n.reading = rd8(t + kThreadBusy) != 0;
            }
        }
    }
    return n;
}

// The chain of steps isn't at its end: something of the menu's still comes or goes
bool Moving(const Now& n) {
    const bool map_gone = n.contents < 0 || (n.contents == 0 && n.contents_next == 0);
    if (n.state == StateItem) return n.step == StepItemOpen || n.step == StepItemClose || (n.step == StepItemSelect && !map_gone);
    if (n.state == StateCollect) return !(n.step == StepCollectWait && map_gone && n.gear == 3 && n.gear_next == 3);
    return false;
}

void Call(const CPU* c, uint32_t pc, uint32_t r0, uint32_t r1) {   // the game's code run from a hook (the stack below it)
    CPU k = *c;
    k.r[0] = r0; k.r[1] = r1;
    k.r[13] = (c->r[13] - 0x200u) & ~7u;
    k.r[14] = EXIT_MAGIC;
    k.r[15] = pc;
    k.thumb = 0;
    rt_run(&k);
}

// ---- Gear's loader told to end: the sleep after it (both on the frame's thread, one inside the other) ----
uint32_t quit_sp;   // the stack where requestQuit was called while Gear opens; 0 else
void QuitHook(CPU* c) { quit_sp = Look().state == StateCollect ? c->r[13] : 0; }
void SleepHook(CPU* c) {
    if (quit_sp && c->r[13] <= quit_sp && quit_sp - c->r[13] < 0x100 && !c->r[1] && c->r[0] > 1000000u) c->r[0] = 1000000u;
}

// ---- a menu closed: the buttons under the map come back ----
// They slide in once play goes on, and answer after that: RT or LT again within 0.15 s of closing did nothing. They come in at
// once, too: the windows updated on, the world stopped for them alone (its flag, and nothing else that updates then).
bool ButtonsComing(uint32_t main) {
    if (rd8(main + kSliding) == 1) return true;   // (sliding; then each is asked to come)
    const uint32_t b = rd32(main + kItemsButton);
    return Mapped(b) && rd8(b + kWidgetNext) != 0 && !(rd8(b + kWidgetState) == 3 && rd8(b + kWidgetNext) == 3);
}
int ButtonsBack(const CPU* c, uint32_t main) {
    const uint32_t scenes = rd32(kSceneMgr);
    if (!Mapped(scenes) || rd8(scenes + kPaused)) return 0;
    const uint32_t own = rd32(main + kWidgetFlags) & kWhilePaused;
    int times = 0;
    wr8(scenes + kPaused, 1);
    wr32(main + kWidgetFlags, rd32(main + kWidgetFlags) | kWhilePaused);
    while (times < 40 && ButtonsComing(main) && !k_abandoned()) { Call(c, kUpdateWindows, rd32(kLayoutMgr), 0); times++; }
    if (k_abandoned()) return times;   // (a save state loaded: the memory is another moment's)
    wr32(main + kWidgetFlags, (rd32(main + kWidgetFlags) & ~kWhilePaused) | own);
    wr8(scenes + kPaused, 0);
    return times;
}

// ---- the chain of steps, right after the windows' update of the frame ----
constexpr int kMost = 120;   // (28 for Items, 19 for Gear, fewer to close them: a chain that hasn't ended by then goes on as the game has it)
constexpr double kReadWait = .1;   // (Gear's pictures not read by then: the frame goes out, and the next one goes on)
void PadHook(CPU* c) {
    if (c->r[1] != 2) return;
    static bool given_up;
    static const bool trace = std::getenv("PWR_ALBW_MENU_STEPS") != nullptr, off = std::getenv("PWR_ALBW_SLOW_MENUS") != nullptr;   // (tests)
    Now n = Look();
    quit_sp = 0;
    if (!Moving(n)) { given_up = false; if (!trace) return; }
    int times = 0;
    const double t0 = Seconds();
    while (!off && !given_up && Moving(n) && !k_abandoned()) {
        if (n.reading) {
            if (Seconds() - t0 > kReadWait) break;
            Call(c, kThreadSleep, 1000000u, 0);   // (its thread gets on meanwhile)
        } else {
            if (times == kMost) { given_up = true; std::fprintf(stderr, "albw: a menu still moves after %d updates (state %d, step %d): left to the game\n", times, n.state, n.step); break; }
            Call(c, kUpdateWindows, rd32(kLayoutMgr), 0);
            times++;
        }
        n = Look();
    }
    quit_sp = 0;
    const int back = times && n.state == 0 && n.main && kSceneMgr && !k_abandoned() ? ButtonsBack(c, n.main) : 0;
    if (trace) {
        static Now was; static unsigned frame; frame++;
        if (times || n.state != was.state || n.step != was.step || n.contents != was.contents || n.gear != was.gear || n.load != was.load)
            std::fprintf(stderr, "[menu] t=%.3f frame %u: state %d step %d contents %d/%d gear %d/%d load %d; %d + %d more updates in %.1f ms\n", t0, frame, n.state,
                         n.step, n.contents, n.contents_next, n.gear, n.gear_next, n.load, times, back, (Seconds() - t0) * 1e3);
        was = n;
    }
}

// ---- Gear and Items pressed by the port ----
std::atomic<int> press{0};          // 1 Gear, 2 Items
std::atomic<double> press_until{0.0};
bool can_press;
void ShortcutHook(CPU* c) {
    const int which = press.load(std::memory_order_relaxed);
    if (!which) return;
    if (Seconds() > press_until.load(std::memory_order_relaxed)) { press = 0; return; }   // (not taken: the game is at something else)
    const Now n = Look();
    if (!n.main) return;
    const uint32_t button = rd32(n.main + (which == 1 ? kGearButton : kItemsButton));
    if (!Mapped(button) || rd32(button + kWidgetArea) != c->r[0]) return;
    press = 0;
    wr16(c->r[0] + kAreaFlags, static_cast<uint16_t>(rd16(c->r[0] + kAreaFlags) | 0x84u));   // (as with its button pressed on the pad)
    c->r[0] = 1;
    c->r[15] = c->r[14];
}

// ---- the bell's map of the weathervanes given up by the port ----
// The bell's event asks whether its map was canceled, and then closes it and ends itself: it is told yes, once the map is all
// there (closed before that, the map stayed: MenuMgr::closeWarpMap leaves one that is still coming alone).
constexpr uint32_t kBottomKind = 0x48 + 0x10, kWarpChoices = 2;   // MenuMgr's touch screen slot: which window is in it
std::atomic<double> cancel_until{0.0};
bool can_cancel;
void CanceledHook(CPU* c) {
    if (Seconds() > cancel_until.load(std::memory_order_relaxed)) return;
    const uint32_t mgr = c->r[0], w = Mapped(mgr) ? rd32(mgr + kBottomWindow) : 0;
    if (!Mapped(w) || rd16(mgr + kBottomKind) != kWarpChoices || rd8(w + kWidgetState) != 3 || rd8(w + kWidgetNext) != 3) return;
    cancel_until = 0.0;
    std::fprintf(stderr, "[input] the bell's map given up\n");
    c->r[0] = 1;
    c->r[15] = c->r[14];
}
}  // namespace

// screen.cpp: Select on the bell's map (#55): Irene isn't called after all; 0: it can't be here
extern "C" int albw_warp_map_cancel(void) {
    if (!can_cancel) return 0;
    cancel_until = Seconds() + 1.5;
    return 1;
}

// screen.cpp: Gear's (1) or Items' (2) button pressed; 0: it can't be here, touch it
extern "C" int albw_quick_menu_press(int which) {
    if (!can_press) return 0;
    press_until = Seconds() + .15;
    press = which;
    return 1;
}
extern "C" void albw_quick_menus_install(void) {
    can_cancel = kWarpCanceled && kMenuMgr && rt_has_code(kWarpCanceled) && rt_add_call_hook(kWarpCanceled, CanceledHook);
    if (!kUpdateWindows || !kPadUpdate || !kMenuMgr || !kLayoutMgr || !kThreadSleep || !rt_has_code(kUpdateWindows) || !rt_add_call_hook(kPadUpdate, PadHook)) {
        std::fprintf(stderr, "albw: the menus are not updated where this game updates them: Items and Gear slide in\n");
        return;
    }
    if (kThreadQuit && rt_add_call_hook(kThreadQuit, QuitHook)) rt_add_call_hook(kThreadSleep, SleepHook);
    can_press = kShortcut && rt_has_code(kShortcut) && rt_add_call_hook(kShortcut, ShortcutHook);
}
