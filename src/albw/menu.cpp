// Copyright 2026 aLinkBetweenScreens
// Licensed under GPLv2 or any later version
// Refer to the license.txt file included.

// The settings: a bar of tabs over pages of rows (rows.h), with a board beside them that says what the selected row does. Over
// the game they come up with F1 or Back + Start; the launcher opens them from its start screen (start.cpp).

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <utility>
#include <imgui.h>
#include <imgui_internal.h>
#include "albw/button_glyphs.h"
#include "albw/cheats.h"
#include "albw/frame_rate.h"
#include "albw/look.h"
#include "albw/overlay.h"
#include "albw/presentation.h"
#include "albw/rows.h"
#include "coop_net.h"
#include "dump.h"   // (native/runtime: the game file's release)
#include "../../native/runtime/albw/coop.h"
#include "../../native/runtime/albw/coop_share.h"

extern "C" int albw_touchpad_here(void);   // the touch controls (native/runtime/albw/touch_controls.cpp, #45): on a phone or a tablet
extern "C" void dsp_levels(float peak[2], float rms[2]);   // the sound going out since the last look (native/runtime/dsp.c)

namespace ALBW {
namespace {

using Look::C;
using Look::Face;
namespace M = Look::Menu;
using Kind = OverlayAction::Kind;

constexpr const char* TabNames[Overlay::TabCount] = {"Prelaunch", "Gameplay", "Save states", "Co-op", "Video", "HUD", "Controls", "Mods", "Cheats", "Report", "Quit"};
// what each page is for: on the board while the tab bar has the keys
constexpr const char* TabNotes[Overlay::TabCount] = {
    "What there is to choose before the game starts.",
    "The volume, how the game plays, and Discord.",
    "The game kept exactly as it is at one moment, and gone back to.",
    "Play with somebody else over the internet.",
    "The picture: its quality, the display, the view and HDR.",
    "What shows over the game, where, and how large.",
    "The buttons, the sticks, the rumble and the keyboard.",
    "Tunic colors, game mods and texture packs.",
    "Help with the harder parts.",
    "Tell us about a problem, with the log of the session it happened in.",
    "Back to the start screen, or out of the game."};
constexpr float BarHeight = 46.f;

std::string Name(ButtonGlyphs::PadRole role) {
    const auto f = ButtonGlyphs::role_name.load();
    const char* const n = f ? f(role) : nullptr;
    return n ? n : "";
}
bool Pads() {
    const auto d = ButtonGlyphs::device.load();
    return d == ButtonGlyphs::Xbox || d == ButtonGlyphs::PlayStation || d == ButtonGlyphs::Nintendo;
}

// ---- the video presets ----

int PresetResolution(const VideoPreset& preset, const EmulatorSettings& e) {
    return std::clamp(preset.resolution, 1, std::max(e.max_resolution, 1));
}

/// The video preset (VideoPresets) the Video page's settings make, or -1: Custom.
int VideoPresetOf(const PlayerSettings& p, const EmulatorSettings& e) {
    for (std::size_t i = 0; i < VideoPresets.size(); ++i) {
        const auto& preset = VideoPresets[i];
        const bool rate = preset.frame_rate <= 30 ? p.frame_rate == preset.frame_rate : p.frame_rate >= preset.frame_rate;
        // power-saving waits count only for the preset that turns them on (Minimum); the others leave them
        if (rate && e.resolution == PresetResolution(preset, e) && (!e.aniso_option || e.aniso == preset.aniso) &&
            (!e.performance_options || (e.fsr == preset.fsr && p.wide_culling != preset.only_3ds_view && (!preset.power_saving || e.power_saving)))) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void ApplyVideoPreset(const VideoPreset& preset, PlayerSettings& p, EmulatorSettings& e) {
    e.resolution = PresetResolution(preset, e);
    if (e.aniso_option) e.aniso = preset.aniso;
    if (e.performance_options) {
        e.fsr = preset.fsr;
        p.wide_culling = !preset.only_3ds_view;
        e.power_saving = e.power_saving || preset.power_saving;
    }
    if (preset.frame_rate <= 30 || p.frame_rate < preset.frame_rate) p.frame_rate = preset.frame_rate;
}

/// What a video preset sets, for the board.
std::string VideoPresetNote(const VideoPreset& preset, const EmulatorSettings& e) {
    std::string note = std::string(ResolutionNames[static_cast<std::size_t>(PresetResolution(preset, e))]) + " internal resolution";
    if (e.aniso_option) {
        const auto aniso = std::find(AnisoChoices.begin(), AnisoChoices.end(), preset.aniso);
        note += preset.aniso > 1 ? std::string(", ") + AnisoNames[static_cast<std::size_t>(aniso - AnisoChoices.begin())] + " anisotropic filtering" : ", no anisotropic filtering";
    }
    if (e.performance_options) note += preset.fsr ? ", FSR 1 upscaling" : ", linear upscaling";
    note += ", " + std::to_string(preset.frame_rate) + " FPS (a faster rate you chose stays)";
    if (e.performance_options && preset.only_3ds_view) note += preset.power_saving ? "; only the 3DS's view drawn, power-saving waits (below)" : "; only the 3DS's view drawn (below)";
    return note + ".";
}

/// Video settings that make no preset are the player's own (set by hand, or an older version's settings.ini): kept, so the
/// Video preset row's Custom brings them back after a preset replaced them. Whether they changed.
bool KeepCustomVideo(PlayerSettings& p, const EmulatorSettings& e) {
    if (VideoPresetOf(p, e) >= 0) return false;
    if (p.custom_video && p.custom_resolution == e.resolution && p.custom_aniso == e.aniso && p.custom_fsr == e.fsr &&
        p.custom_frame_rate == p.frame_rate && p.custom_wide_culling == p.wide_culling && p.custom_power_saving == e.power_saving) return false;
    p.custom_video = true;
    p.custom_resolution = e.resolution;
    p.custom_aniso = e.aniso;
    p.custom_fsr = e.fsr;
    p.custom_frame_rate = p.frame_rate;
    p.custom_wide_culling = p.wide_culling;
    p.custom_power_saving = e.power_saving;
    return true;
}

/// A gamepad combo's capture (Save state, Load state) counting down to when it takes what is held. `until` is on the host's
/// clock (steady_clock, seconds).
std::string ComboPrompt(double until) {
    const double now = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    return "Hold the buttons: " + std::to_string(std::max(0, static_cast<int>(std::ceil(until - now))));
}

// ---- the board's pictures ----

/// Where the HUD's pieces are (2026-12-10, the user: "the HUD element locations should be user defined ... make a grid in the
/// launcher where you can define what goes where"): the view in small, with its corners and the middles of its top and bottom
/// edges, and a Hidden tray under it. A piece is picked up, then put down where it goes: into a place, and there before or
/// after the others in it (#49), which make room for it as it is held over them. The mouse does it straight on the board; the
/// keys once the Move the pieces row gave them to it (`active`). Whether something changed.
struct Grid {
    bool active = false;
    int moving = -1;   // the piece picked up
    int on = 0;        // the piece the keys are on
    int cell = 0, at = 0;   // the piece picked up: the place it is held over (6: the tray), and how many of the others there come before it
};
bool HudGrid(Grid& grid, std::array<int, 6>& place, std::array<int, 6>& order, ImVec2 a, float w, float k, Rows::Keys& keys, bool enabled, float* bottom) {
    static constexpr std::array<const char*, 6> names{"Hearts", "Rupees", "Items", "Counters", "Minimap", "A button"};
    constexpr int count = static_cast<int>(names.size()), Tray = 6;
    ImDrawList* const d = ImGui::GetWindowDrawList();
    const float line = std::max(1.f, 1.3f * k), pad = 8.f * k, gap = 5.f * k, h = std::round(w * .66f);
    const float cw = (w - pad * 4.f) / 3.f, chip = 24.f * k, ch = (h - pad * 3.f) * .5f, tray_h = chip * 2.f + gap * 3.f;
    d->AddRectFilled(a, {a.x + w, a.y + h}, C(M::Backdrop), 7.f * k);
    d->AddRect(a, {a.x + w, a.y + h}, C(M::Line), 7.f * k, 0, line);
    const auto cell = [&](int c) -> ImRect {
        if (c == Tray) return {{a.x, a.y + h + 10.f * k}, {a.x + w, a.y + h + 10.f * k + tray_h}};
        const ImVec2 p{a.x + pad + static_cast<float>(c % 3) * (cw + pad), a.y + pad + static_cast<float>(c / 3) * (ch + pad)};
        return {p, {p.x + cw, p.y + ch}};
    };
    *bottom = cell(Tray).Max.y;
    if (!enabled) grid = {};
    // the pieces in a place (its own number, or the tray), from its edge inward, the one picked up left out
    const auto in = [&](int c) {
        std::vector<int> v;
        for (const int i : order) if (i != grid.moving && place[static_cast<std::size_t>(i)] == (c == Tray ? -1 : c)) v.push_back(i);
        return v;
    };
    // the nth of `of` pieces in a place
    const auto slot = [&](int c, int n, int of) -> ImRect {
        const ImRect r = cell(c);
        if (c == Tray) {
            const float width = (w - gap * 4.f) / 3.f;
            const ImVec2 p{r.Min.x + gap + static_cast<float>(n % 3) * (width + gap), r.Min.y + gap + static_cast<float>(n / 3) * (chip + gap)};
            return {p, {p.x + width, p.y + chip}};
        }
        const float step = std::min(chip + gap, (ch - gap) / static_cast<float>(std::max(1, of))), tall = step - gap * std::min(1.f, step / (chip + gap));
        const float y = c < 3 ? r.Min.y + gap + static_cast<float>(n) * step : r.Max.y - gap - tall - static_cast<float>(n) * step;
        return {{r.Min.x + gap, y}, {r.Max.x - gap, y + tall}};
    };
    const auto pick = [&](int i) {
        const int c = place[static_cast<std::size_t>(i)] < 0 ? Tray : place[static_cast<std::size_t>(i)];
        const std::vector<int> v = in(c);
        grid.at = static_cast<int>(std::find(v.begin(), v.end(), i) - v.begin());
        grid.cell = c;
        grid.on = grid.moving = i;
    };
    bool changed = false;
    const auto put = [&] {
        const auto was_place = place;
        const auto was_order = order;
        const std::vector<int> v = in(grid.cell);
        std::vector<int> all;
        for (const int i : order) if (i != grid.moving) all.push_back(i);
        // before the piece it was put before, else after the last one there
        auto to = all.end();
        if (grid.at < static_cast<int>(v.size())) to = std::find(all.begin(), all.end(), v[static_cast<std::size_t>(std::max(0, grid.at))]);
        else if (!v.empty()) to = std::find(all.begin(), all.end(), v.back()) + 1;
        all.insert(to, grid.moving);
        std::copy(all.begin(), all.end(), order.begin());
        place[static_cast<std::size_t>(grid.moving)] = grid.cell == Tray ? -1 : grid.cell;
        changed = place != was_place || order != was_order;
        grid.on = grid.moving;
        grid.moving = -1;
        Rows::Pop();
    };
    // the keys: to the nearest piece that way, or to the nearest spot for the one picked up
    if (grid.active) {
        const float dx = static_cast<float>(keys.right) - static_cast<float>(keys.left), dy = static_cast<float>(keys.down) - static_cast<float>(keys.up);
        if (dx != 0.f || dy != 0.f) {
            float best = 1e9f;
            const auto score = [&](ImVec2 from, ImVec2 c) {
                const float along = (c.x - from.x) * dx + (c.y - from.y) * dy, off = std::fabs((c.x - from.x) * dy) + std::fabs((c.y - from.y) * dx);
                if (along <= 4.f * k || along + off * 2.f >= best) return false;
                best = along + off * 2.f;
                return true;
            };
            if (grid.moving < 0) {
                std::array<ImVec2, 6> center;
                for (int c = 0; c <= Tray; c++) {
                    const std::vector<int> v = in(c);
                    for (std::size_t n = 0; n < v.size(); n++) center[static_cast<std::size_t>(v[n])] = slot(c, static_cast<int>(n), static_cast<int>(v.size())).GetCenter();
                }
                const ImVec2 from = center[static_cast<std::size_t>(grid.on)];
                for (int i = 0; i < count; i++) if (i != grid.on && score(from, center[static_cast<std::size_t>(i)])) grid.on = i;
            } else {
                const ImVec2 from = slot(grid.cell, grid.at, static_cast<int>(in(grid.cell).size()) + 1).GetCenter();
                int cell_to = grid.cell, at_to = grid.at;
                for (int c = 0; c <= Tray; c++) {
                    const int others = c == Tray ? 0 : static_cast<int>(in(c).size());   // (the tray has no order)
                    for (int n = 0; n <= others; n++) if ((c != grid.cell || n != grid.at) && score(from, c == Tray ? cell(c).GetCenter() : slot(c, n, others + 1).GetCenter())) cell_to = c, at_to = n;
                }
                grid.cell = cell_to; grid.at = at_to;
            }
        }
        if (keys.accept) {
            if (grid.moving < 0) pick(grid.on);
            else put();
        } else if (keys.back) {
            if (grid.moving >= 0) grid.moving = -1;
            else grid.active = false;
        }
        keys = {};
    }
    const bool click = enabled && Rows::Clicked();
    bool taken = false;
    // the mouse, the piece picked up: the spot under it
    if (grid.moving >= 0 && enabled && !Rows::Keyed()) {
        for (int c = 0; c <= Tray; c++) {
            const ImRect r = cell(c);
            if (!Rows::Over(r.Min, r.Max)) continue;
            const int others = static_cast<int>(in(c).size());
            int at = others;
            float near = 1e9f;
            for (int n = 0; n <= others && c != Tray; n++) {
                const float off = std::fabs(slot(c, n, others + 1).GetCenter().y - ImGui::GetIO().MousePos.y);
                if (off < near) near = off, at = n;
            }
            grid.cell = c; grid.at = at;
            if (click && !taken) put(), taken = true;
            break;
        }
    }
    for (int c = 0; c <= Tray; c++) {
        const ImRect r = cell(c);
        const bool target = grid.moving >= 0, lit = target && grid.cell == c;
        if (target) d->AddRectFilled(r.Min, r.Max, C(M::Green, lit ? .75f : .25f), 5.f * k);
        d->AddRect(r.Min, r.Max, C(lit ? M::Yellow : M::Line, target || c == Tray ? 1.f : .55f), 5.f * k, 0, lit ? line * 2.f : line);
    }
    bool hidden = false;
    for (int c = 0; c <= Tray; c++) {
        std::vector<int> v = in(c);
        if (grid.moving >= 0 && grid.cell == c) v.insert(v.begin() + std::clamp(grid.at, 0, static_cast<int>(v.size())), grid.moving);
        for (std::size_t n = 0; n < v.size(); n++) {
            const int i = v[n];
            const ImRect r = slot(c, static_cast<int>(n), static_cast<int>(v.size()));
            hidden |= c == Tray;
            const bool over = enabled && grid.moving < 0 && Rows::Over(r.Min, r.Max);
            const bool lit = over || grid.moving == i || (grid.active && grid.moving < 0 && Rows::Keyed() && grid.on == i);
            if (lit) Look::Plate(d, r.Min, r.Max, 5.f * k, k * .7f);
            else d->AddRectFilled(r.Min, r.Max, C(M::Row), 5.f * k), d->AddRect(r.Min, r.Max, C(M::Line), 5.f * k, 0, line);
            const float px = std::min(19.f * k, r.GetHeight() * .9f);
            Look::TextCentered(d, Face::Game, px, r.GetCenter().x, r.GetCenter().y - px * .5f, C(lit ? M::Ink : M::White), Look::Fit(Face::Game, px, names[static_cast<std::size_t>(i)], r.GetWidth() - 6.f * k));
            if (over && click && !taken) pick(i), taken = true;
        }
    }
    if (!hidden) {
        const float px = 19.f * k;
        Look::TextCentered(d, Face::Game, px, cell(Tray).GetCenter().x, cell(Tray).GetCenter().y - px * .5f, C(M::Dim), "Hidden");
    }
    return changed;
}

/// The controller's four face buttons as the pad in use names them (a PlayStation pad's symbols, an Xbox pad's letters, a
/// Nintendo pad's by position), what each does beside it (2026-12-10, the user: "make a grid for the button layouts on the
/// controller face as well"). `lit`: the one whose row is selected.
void FaceDiamond(const std::array<int, 4>& face, const std::function<std::string(int)>& does, ImVec2 a, float w, float k, int lit, float* bottom) {
    namespace G = ButtonGlyphs;
    const u32 dev = G::device.load();
    ImDrawList* const d = ImGui::GetWindowDrawList();
    k = std::min(k, w / 360.f);   // (a large menu in a small window: the words need the room more)
    const float r = 25.f * k, step = 52.f * k, px = 20.f * k, line = std::max(1.f, 1.5f * k);
    const ImVec2 mid{a.x + w * .5f, a.y + step + r + 4.f * k};
    *bottom = mid.y + step + r + 4.f * k;
    static constexpr ImVec2 dir[4] = {{0.f, 1.f}, {1.f, 0.f}, {-1.f, 0.f}, {0.f, -1.f}};   // bottom, right, left, top
    for (int b = 0; b < 4; b++) {
        const ImVec2 c{mid.x + dir[b].x * step, mid.y + dir[b].y * step};
        const bool on = b == lit;
        d->AddCircleFilled(c, r, C(on ? M::Green : M::RowValue), 40);
        d->AddCircle(c, r, C(on ? M::Yellow : M::Line), 40, on ? line * 2.f : line);
        const float m = r * .46f, t = std::max(2.f, r * .14f);
        if (dev == G::PlayStation) {
            switch (b) {
            case 0:   // cross
                d->AddLine({c.x - m, c.y - m}, {c.x + m, c.y + m}, C(0x7DB3F2), t);
                d->AddLine({c.x - m, c.y + m}, {c.x + m, c.y - m}, C(0x7DB3F2), t);
                break;
            case 1: d->AddCircle(c, m * 1.05f, C(0xF25C61), 32, t); break;
            case 2: d->AddRect({c.x - m * .9f, c.y - m * .9f}, {c.x + m * .9f, c.y + m * .9f}, C(0xE08FCC), 0.f, 0, t); break;
            default: d->AddTriangle({c.x, c.y - m * 1.05f}, {c.x + m * 1.1f, c.y + m * .75f}, {c.x - m * 1.1f, c.y + m * .75f}, C(0x4DD1B3), t); break;
            }
        } else {
            static constexpr const char* xbox[4] = {"A", "B", "X", "Y"};
            static constexpr const char* nintendo[4] = {"B", "A", "Y", "X"};
            static constexpr unsigned colors[4] = {0x73CC4D, 0xED544D, 0x6AA6F2, 0xFACC40};
            const float size = 29.f * k;
            Look::TextCentered(d, Face::Game, size, c.x, c.y - size * .5f, C(dev == G::Nintendo ? M::White : colors[b]), (dev == G::Nintendo ? nintendo : xbox)[b]);
        }
        // what it does: beside it, the top and bottom ones' at the right
        const std::string text = does(face[static_cast<std::size_t>(b)]);
        const float room = b == 2 ? c.x - r - 8.f * k - a.x : a.x + w - c.x - r - 8.f * k;
        const float own = Look::FitSize(Face::Game, px, text, room);
        const std::string t2 = Look::Fit(Face::Game, own, text, room);
        const float x = b == 2 ? c.x - r - 8.f * k - Look::Measure(Face::Game, own, t2).x : c.x + r + 8.f * k;
        Look::Text(d, Face::Game, own, {x, c.y - own * .5f}, C(on ? M::Yellow : M::White), t2);
    }
}

Grid grid;
int face_row = -1;          // the face button whose row is selected
int quit_asked = 0;         // the Quit page's question: 1 the launcher, 2 the desktop, 3 a restart
double page_since = -1.0;
bool pill_there = false;    // the open tab's pill: at once where it belongs as the settings open

} // namespace

bool Overlay::Shows(int t, const LauncherSnapshot& l) {
    switch (t) {
    case TabPrelaunch: return l.active;
    case TabStates:
    case TabQuit: return !l.active;
    case TabReport: return l.report_tab;
    default: return true;
    }
}

void Overlay::OpenTab(int to, bool on_bar) {
    if (to != tab || screen != Screen::Settings) page_since = ImGui::GetTime();
    if (to != tab) grid = {}, quit_asked = 0;
    if (screen != Screen::Settings) pill_there = false;
    screen = Screen::Settings;
    tab = to;
    on_tabs = on_bar;
    if (to == TabReport) Act(Kind::LauncherReportLogs);   // (the logs as they are now)
}

// The tab bar: the green of Link's tunic with faint Triforces, the open tab on a cream pill that slides to it.
void Overlay::DrawTabs(const LauncherSnapshot& l, float k, Rows::Keys& keys) {
    ImDrawList* const d = ImGui::GetWindowDrawList();
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    const float bar = BarHeight * k, reach = std::min(640.f * k, size.x * .5f), x0 = size.x * .5f - reach, x1 = size.x * .5f + reach;
    Look::GreenStrip(d, {0.f, 0.f}, {size.x, bar}, k);
    d->AddRectFilled({0.f, bar}, {size.x, bar + 3.f * k}, C(M::White));
    const bool fingers = ButtonGlyphs::device.load() == ButtonGlyphs::TouchScreen, pad = Pads();
    std::string left = pad ? Name(ButtonGlyphs::PadL1) : "Q", right = pad ? Name(ButtonGlyphs::PadR1) : "E";
    if (left.empty()) left = "LB";
    if (right.empty()) right = "RB";
    const float cap = 24.f * k, cap_gap = 14.f * k, side = 14.f * k, ph = 32.f * k, end = 40.f * k;
    const float left_w = fingers ? 0.f : Look::Cap(d, {}, cap, left, false), right_w = fingers ? 0.f : Look::Cap(d, {}, cap, right, false);
    const float room = x1 - x0 - left_w - right_w - cap_gap * 2.f - end * 2.f;
    float px = 27.f * k, pad_x = side, wide = 0.f;
    std::array<float, TabCount> xs{}, ws{};
    for (;; px -= k * .5f) {   // (all of them on the bar: smaller words if need be)
        pad_x = side * std::clamp(px / (24.f * k), .6f, 1.f);
        wide = 0.f;
        for (int i = 0; i < TabCount; i++)
            if (Shows(i, l)) wide += ws[static_cast<std::size_t>(i)] = Look::Measure(Face::Game, px, TabNames[i]).x + pad_x * 2.f;
        if (wide <= room || px <= 10.f * k) break;
    }
    float x = (x0 + x1 - wide) * .5f;
    const float y = (bar - ph) * .5f, cap_y = (bar - cap) * .5f;
    const bool click = Rows::Clicked();
    const auto step = [&](int by) {
        int t = tab;
        do t = (t + by + TabCount) % TabCount;
        while (!Shows(t, l));
        OpenTab(t, on_tabs);
    };
    if (!fingers) {
        const ImVec2 a{x - cap_gap - left_w, cap_y}, b{x + wide + cap_gap, cap_y};
        Look::Cap(d, a, cap, left);
        Look::Cap(d, b, cap, right);
        if (click && Rows::Over(a, {a.x + left_w, a.y + cap})) step(-1);
        if (click && Rows::Over(b, {b.x + right_w, b.y + cap})) step(1);
    }
    if (keys.previous) step(-1);
    if (keys.next) step(1);
    if (on_tabs && (keys.left || keys.right)) step(keys.left ? -1 : 1);
    if (fingers || !Rows::Keyed()) {   // for the mouse and a finger: a cross at the bar's end
        const float r = 13.f * k, to = fingers ? 23.f * k : r;
        const ImVec2 c{x1 - 22.f * k, bar * .5f};
        const bool over = Rows::Over({c.x - to, c.y - to}, {c.x + to, c.y + to});
        if (over) d->AddCircleFilled(c, r, C(M::White, .25f), 32);
        Look::DrawIcon(d, Look::Icon::Close, c, 17.f * k, C(M::White));
        if (over && click) keys.back = true, grid = {};
    }
    for (int i = 0; i < TabCount; i++) {
        if (!Shows(i, l)) continue;
        const auto n = static_cast<std::size_t>(i);
        xs[n] = x;
        x += ws[n];
        if (click && Rows::Over({xs[n], 0.f}, {x, bar})) OpenTab(i, false);
    }
    const auto open = static_cast<std::size_t>(tab);
    static float pill_x = 0.f, pill_w = 0.f, pill_for = 0.f;
    if (!pill_there || pill_for != size.x + k) pill_x = xs[open], pill_w = ws[open], pill_for = size.x + k, pill_there = true;
    pill_x += (xs[open] - pill_x) * Rows::Ease();
    pill_w += (ws[open] - pill_w) * Rows::Ease();
    d->AddRectFilled({pill_x, y}, {pill_x + pill_w, y + ph}, C(M::White), ph * .5f);
    for (int i = 0; i < TabCount; i++) {
        if (!Shows(i, l)) continue;
        const auto n = static_cast<std::size_t>(i);
        if (i != tab && Rows::Over({xs[n], y}, {xs[n] + ws[n], y + ph})) d->AddRectFilled({xs[n], y}, {xs[n] + ws[n], y + ph}, C(M::White, .18f), ph * .5f);
        const ImVec2 at{xs[n] + pad_x, bar * .5f - px * .5f};
        if (i != tab || std::fabs(pill_x - xs[n]) > .5f) Look::Text(d, Face::Game, px, at, C(M::White), TabNames[i]);
        if (pill_x < xs[n] + ws[n] && xs[n] < pill_x + pill_w) {   // (dark where the pill is, on its way too)
            d->PushClipRect({pill_x, 0.f}, {pill_x + pill_w, bar}, true);
            Look::Text(d, Face::Game, px, at, C(M::GreenDark), TabNames[i]);
            d->PopClipRect();
        }
        if (i == tab && on_tabs && Rows::Keyed()) d->AddRectFilled({xs[n] + pad_x, y + ph + 2.f * k}, {xs[n] + ws[n] - pad_x, y + ph + 6.f * k}, C(M::Yellow), 2.f * k);
    }
}

void Overlay::DrawSettings(Edit& s, float k, Rows::Keys& keys) {
    ImDrawList* const d = ImGui::GetWindowDrawList();
    const LauncherSnapshot& l = s.l;
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    if (!Shows(tab, l)) tab = l.active ? TabPrelaunch : TabGameplay;
    ControlsSnapshot c;
    {
        std::scoped_lock lock{mutex};
        c = controls;
    }
    const bool capturing = c.capturing >= 0;
    if (capturing) keys = {};   // (what is pressed is the binding's)

    // over the game: its own menus' dark wood, less of it at the right
    const float from = l.active ? 1.f : .90f, to = l.active ? 1.f : .62f;
    d->AddRectFilledMultiColor({0.f, 0.f}, size, C(M::Backdrop, from), C(M::Backdrop, to), C(M::Backdrop, to), C(M::Backdrop, from));
    if (l.active) d->AddRectFilledMultiColor({0.f, 0.f}, size, C(0x2A1A0D), C(0x20140A), C(M::Backdrop), C(M::Backdrop));
    if (!grid.active) DrawTabs(l, k, keys);
    else {
        Rows::Keys none;
        DrawTabs(l, k, none);
        keys.back |= none.back;
    }

    // the page slides in from the right
    const float t = static_cast<float>(std::clamp((ImGui::GetTime() - page_since) / .16, 0.0, 1.0)), slide = (1.f - t) * (1.f - t) * (1.f - t);
    const float fade = Look::shown;
    Look::shown = fade * (1.f - slide * .8f);
    const float half = std::min(604.f * k, size.x * .5f - 20.f * k), x0 = size.x * .5f - half + slide * 40.f * k, x1 = size.x * .5f + half + slide * 40.f * k;
    const float y0 = (BarHeight + 24.f) * k, y1 = size.y - 30.f * k, gutter = 18.f * k;
    const bool beside = tab != TabQuit;
    const float rows_end = beside ? x0 + (x1 - x0) * .6f : x1;

    Rows::Keys mine = grid.active ? Rows::Keys{} : keys;
    if (!grid.active) keys.accept = keys.up = keys.down = keys.left = keys.right = false;
    Rows::Begin({tab, k, {x0 + gutter, y0}, {rows_end, y1}, tab == TabControls ? .5f : tab == TabReport ? .5f : .42f}, mine, &on_tabs, !capturing && !grid.active);
    face_row = -1;
    switch (tab) {
    case TabPrelaunch: PagePrelaunch(s); break;
    case TabGameplay: PageGameplay(s); break;
    case TabStates: PageStates(s, c); break;
    case TabCoop: PageCoop(s); break;
    case TabVideo: PageVideo(s); break;
    case TabHud: PageHud(s); break;
    case TabControls: PageControls(s, c); break;
    case TabMods: PageMods(s); break;
    case TabCheats: PageCheats(s); break;
    case TabReport: PageReport(s); break;
    default: PageQuit(s); break;
    }
    Rows::End();

    if (beside) {   // the board: a picture where the page has one, and what the selected row does
        const ImVec2 a{rows_end + 24.f * k, y0 + 32.f * k}, b{x1, y1};
        Look::Board(d, a, b, k);
        const float pad = 20.f * k, w = b.x - a.x - pad * 2.f;
        float y = a.y + 24.f * k;
        if (tab == TabHud) {
            const bool own = Presentation::original.load(std::memory_order_relaxed) && !l.active;
            float bottom = y;
            const float lit = Look::shown;
            if (own || (l.active && s.p.original_3ds)) Look::shown *= .45f;
            if (HudGrid(grid, s.p.hud_place, s.p.hud_order, {a.x + pad, y}, w, k, keys, !own && !(l.active && s.p.original_3ds), &bottom)) s.player = true;
            Look::shown = lit;
            y = bottom + 18.f * k;
        }
        if (tab == TabControls && c.face_option) {
            float bottom = y;
            FaceDiamond(c.face, [&](int control) { return FaceDoes(c, control); }, {a.x + pad, y}, w, k, face_row, &bottom);
            y = bottom + 16.f * k;
        }
        std::string label = Rows::Selected().label, note = Rows::Selected().note;
        if (tab == TabHud && (grid.active || grid.moving >= 0)) {
            label = grid.moving >= 0 ? "Where does it go?" : "Move the pieces";
            note = grid.moving >= 0 ? "Choose its place, and there before or after what is in it: the first is nearest the edge. Hidden leaves it out." : "Choose a piece, then the place it goes.";
        }
        if (on_tabs) label = TabNames[tab], note = TabNotes[tab];
        if (!label.empty()) {
            const float px = 25.f * k;
            for (const std::string& line : Look::Wrap(Face::Game, px, label, w)) {
                Look::Text(d, Face::Game, px, {a.x + pad, y}, C(M::Yellow), line);
                y += px * 1.1f;
            }
            y += 7.f * k;
        }
        if (!note.empty()) {
            float px = 21.f * k;
            std::vector<std::string> lines = Look::Wrap(Face::Game, px, note, w);
            const auto tall = [&] {
                float t = 0.f;
                for (const std::string& line : lines) t += line.empty() ? px * .6f : px * 1.22f;
                return t;
            };
            while (px > 10.f * k && tall() > b.y - 14.f * k - y) lines = Look::Wrap(Face::Game, px -= k, note, w);
            for (const std::string& line : lines) {
                Look::Text(d, Face::Game, px, {a.x + pad, y}, C(M::White, .94f), line);
                y += line.empty() ? px * .6f : px * 1.22f;
            }
        }
    }
    Look::shown = fade;
}

void Overlay::DrawMenu(float k, bool appearing) {
    Edit s;
    {
        std::scoped_lock lock{mutex};
        s.p = player;
        s.e = emulator;
        s.l = launcher;
    }
    const PlayerSettings before = s.p;
    if (!s.l.active) screen = Screen::Settings;
    if (appearing) {
        page_since = ImGui::GetTime();
        opened_at = ImGui::GetTime();
        pill_there = false;
        grid = {};
        quit_asked = 0;
        if (tab == TabReport) Act(Kind::LauncherReportLogs);
        if (!s.l.active) on_tabs = false;
    }
    // it comes up over the game in a moment
    const float rise = s.l.active ? 1.f : static_cast<float>(std::clamp((ImGui::GetTime() - opened_at) / .14, 0.0, 1.0));
    Look::shown = rise * rise * (3.f - 2.f * rise);
    ImGui::SetNextWindowPos({0.f, 0.f});
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0.f, 0.f});
    ImGui::Begin("##menu", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                                        ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoNav);
    Rows::Keys keys = Rows::ReadKeys();
    if (s.l.active && screen != Screen::Settings) {
        DrawStart(s, keys);
    } else {
        DrawSettings(s, k, keys);
        const bool menu_key = !s.l.active && (ImGui::IsKeyPressed(ImGuiKey_GamepadBack, false) || ImGui::IsKeyPressed(ImGuiKey_GamepadStart, false));
        if (keys.back || menu_key) {
            if (quit_asked) quit_asked = 0, Rows::Restart(TabQuit);
            else if (s.l.active) screen = Screen::Start, Act(Kind::Player);
            else SetVisible(false);
        }
    }
    ImGui::End();
    ImGui::PopStyleVar();
    Look::shown = 1.f;

    s.player |= KeepCustomVideo(s.p, s.e);
    {
        std::scoped_lock lock{mutex};
        player = s.p;
        emulator = s.e;
    }
    if (s.player) {
        PlayerChanged(s.p.widescreen != before.widescreen || s.p.ultrawide != before.ultrawide || s.p.fill_16_10 != before.fill_16_10 || s.p.aspect_4_3 != before.aspect_4_3 ||
                      s.p.aspect_5_3 != before.aspect_5_3 || s.p.panel_scale != before.panel_scale || s.p.fit_pause != before.fit_pause);
        if (s.p.frame_rate != before.frame_rate) Act(Kind::FrameRate);
    }
    if (s.emulator) EmulatorChanged();
}

// Something that a restart brings: said, with the restart itself
void Overlay::OfferRestart(const std::string& why) {
    Rows::Line(why, M::Good);
    if (Rows::Action("Restart now")) {
        Act(Kind::Restart);
        SetVisible(false);
    }
}

// ---- the pages ----

void Overlay::Original3ds(Edit& s) {
    // 3DS mode (PlayerSettings::original_3ds): in the launcher its setting, in the game what the game started with
    // (Presentation::original). The Video and HUD pages' rows that it sets wait while it is on.
    const bool running = Presentation::original.load(std::memory_order_relaxed);
    s.player |= Rows::Switch("3DS mode", &s.p.original_3ds);
    Rows::Note("The game as the 3DS shows it: both screens, the top one above the touch screen, in the 3DS's 5:3 view, with the game's own HUD and menus on the "
               "touch screen. The mouse is the stylus.\n\nYour video and texture settings still apply. Widescreen, 5:3 and 4:3 mode and the HUD page wait while it's on.");
    if (!s.l.active && s.p.original_3ds != running) OfferRestart(s.p.original_3ds ? "Restart the game to play in 3DS mode." : "Restart the game to leave 3DS mode.");
}

// The line over the rows that wait while 3DS mode is on
static bool OriginalWaits(bool on, bool launcher) {
    if (on) Rows::Line(launcher ? "3DS mode is on (Prelaunch): the rows below that it sets wait until it's off." : "In 3DS mode (Gameplay): the rows below that it sets wait until it's off.", M::Yellow);
    return on;
}

void Overlay::PagePrelaunch(Edit& s) {
    PlayerSettings& p = s.p;
    const LauncherSnapshot& l = s.l;
    Rows::Heading("The game");
    // The game reads the language when it starts: in the launcher only
    if (g_release == ALBW_JAPAN) {   // (the game file's release: the launcher's CheckGame, dump.h)
        Rows::Info("Language", "Japanese");
    } else {   // the game file's release's languages (the North American game has three of the five)
        std::vector<std::string> names;
        std::vector<int> values;
        int at = 0;
        for (const Language& entry : Languages) {
            if (g_release != ALBW_EUROPE && !entry.usa) continue;
            if (entry.value == p.language) at = static_cast<int>(names.size());
            names.push_back(entry.name);
            values.push_back(entry.value);
        }
        if (Rows::Choice("Language", &at, names)) p.language = values[static_cast<std::size_t>(at)], s.player = true;
        Rows::Note(g_release == ALBW_EUROPE ? "The game's text." : "The game's text. German and Italian are the European release's.");
    }
#ifdef ALBW_NATIVE
    Original3ds(s);
#endif
#if !defined(__ANDROID__) && !defined(__SWITCH__)   // (the Switch's game cannot go back to it)
    Rows::Heading("Start screen");
    s.player |= Rows::Switch("Skip the start screen", &p.skip_launcher);
    Rows::Note("From the next start, A Link Between Screens goes straight into the game. Quit to the launcher in the game's menu comes back here; so does an update "
               "waiting, or the game failing to start or crashing." + (l.direct.empty() ? std::string{} : "\n\nTo play without it once, start " + l.direct + " in the program's folder."));
#endif
    // The Android app on an Adreno GPU: the game's Vulkan driver, the system's or one the player installed
    if (l.gpu_driver_option) {
        Rows::Heading("GPU driver");
        std::vector<std::string> names{"The system's"};
        int at = 0;
        for (const auto& d : l.gpu_drivers) {
            if (d.first == l.gpu_driver) at = static_cast<int>(names.size());
            names.push_back(d.second);
        }
        const char* const about = "For the game: a driver package (.zip) made for emulators like Azahar and Eden, such as Mesa's Turnip. If the game closes or draws wrongly with "
                                  "it, choose the system's.";
        if (Rows::Choice("Driver", &at, names)) Act(Kind::LauncherGpuDriver, 0, at ? l.gpu_drivers[static_cast<std::size_t>(at - 1)].first : std::string{});
        Rows::Note(about);
        if (Rows::Action("Install a driver")) Act(Kind::LauncherGpuDriverInstall);
        Rows::Note(about);
        Rows::BeginDisabled(l.gpu_driver.empty());
        if (Rows::Action("Remove the chosen one")) Act(Kind::LauncherGpuDriverRemove, 0, l.gpu_driver);
        Rows::EndDisabled();
        Rows::Line(l.gpu_driver_note, l.gpu_driver_bad ? M::Bad : M::Good);
    }
    // The Android app: the user folder on the phone's storage or the SD card, and a move between them (#39)
    if (l.place_option) {
        using Place = LauncherSnapshot::Place;
        Rows::Heading("User folder");
        Rows::Note("Saves, settings, mods, the game file and its native code. Uninstalling the app deletes it, on the SD card too: keep a copy of your saves.");
        Rows::Info("It is", l.place_on_sd ? "On the SD card" : "On the phone's storage");
        if (l.place == Place::Confirm) {
            Rows::Line(l.place_note, M::Yellow);
            if (Rows::Action("Move it")) Act(Kind::LauncherPlaceConfirm);
            if (Rows::Action("Cancel")) Act(Kind::LauncherPlaceCancel);
        } else if (l.place == Place::Moving) {
            Rows::Bar("Moving", l.place_progress, l.place_note);
        } else {
            Rows::BeginDisabled(!l.place_on_sd && !l.place_sd);
            if (Rows::Action(l.place_on_sd ? "Move it to the phone's storage" : "Move it to the SD card")) Act(Kind::LauncherPlaceMove);
            Rows::EndDisabled();
            if (!l.place_note.empty()) Rows::Line(l.place_note, l.place_bad ? M::Bad : M::Good);
            else if (!l.place_on_sd && !l.place_sd) Rows::Line("No SD card was found.", M::Dim);
        }
    }
    Rows::Heading("Files");
#if defined(__ANDROID__)
    Rows::Line("The user folder is " + l.folder + ". From a PC over USB: Android/data/io.github.gminustwo.albw/files/user.", M::Dim);
#elif defined(__SWITCH__)
    Rows::Line("The user folder is switch/alinkbetweenscreens/user on the SD card.", M::Dim);
#else
    if (Rows::Action("Open the user folder")) Act(Kind::LauncherFolder);
    Rows::Note("Saves, settings, logs, mods and texture packs:\n" + l.folder);
#endif
}

// Save sync with the player's own save server (native/runtime/albw/save_sync.cpp), shown only while it is on: what it did last
// and, when this device and another both changed the save, its two answers, each asked again before it is done.
void Overlay::SaveSync(const LauncherSnapshot& l) {
    using Sync = LauncherSnapshot::Sync;
    if (l.sync != Sync::Conflict) sync_confirm = 0;
    if (l.sync == Sync::Off) return;
    Rows::Heading("Save sync");
    Rows::Line(l.sync_text, l.sync == Sync::Synced ? M::Good : l.sync == Sync::Conflict || l.sync == Sync::Failed ? M::Bad : l.sync == Sync::Offline ? M::Yellow : M::Dim);
    if (l.sync == Sync::Conflict) {
        const std::string both = "This device's save: changed " + (l.sync_local_when.empty() ? std::string("since the last sync") : l.sync_local_when) + ".\n\nThe server's: " + l.sync_server + ".";
        if (sync_confirm == 0) {
            if (Rows::Action("Keep this device's save")) sync_confirm = 1;
            Rows::Note(both);
            if (Rows::Action("Use the server's save")) sync_confirm = 2;
            Rows::Note(both);
        } else {
            const bool keep = sync_confirm == 1;
            if (Rows::Action(keep ? "Yes, keep this device's save" : "Yes, use the server's save")) {
                Act(keep ? Kind::LauncherSyncKeep : Kind::LauncherSyncUseServer);
                sync_confirm = 0;
            }
            Rows::Note(keep            ? "It goes to the server as the newest. The other stays in the server's history."
                       : l.sync_booted ? "It replaces this device's at the game's next start."
                                       : "This device's is replaced. A copy is kept in user/save-sync/backups.");
            if (Rows::Action("Cancel")) sync_confirm = 0;
        }
    } else if (l.sync == Sync::Offline || l.sync == Sync::Failed) {
        if (Rows::Action("Try again")) Act(Kind::LauncherSyncRetry);
    }
}

/// Under the Volume row, while the game runs: what its sound is doing now, as Polterscreen's menu shows it. The left and
/// right channels as heard (after the volume), each a bar to its loudness (RMS: up at once, down at 1.5 of the scale a
/// second) with a mark at its loudest of the last 1.5 s, from -48 dB at the left to 0 at the right, gold
/// from -6 dB.
static void VolumeMeter() {
    static float level[2], hold[2], held[2];
    float peak[2], rms[2];
    dsp_levels(peak, rms);
    const float dt = std::clamp(ImGui::GetIO().DeltaTime, 0.f, .1f);
    const auto scale = [](float v) { return v > 1e-5f ? std::clamp(1.f + 20.f * std::log10(v) / 48.f, 0.f, 1.f) : 0.f; };
    for (int c = 0; c < 2; c++) {
        const float r = scale(rms[c]), p = scale(peak[c]);
        level[c] = r >= level[c] ? r : std::max(r, level[c] - dt * 1.5f);
        if (p >= hold[c]) { hold[c] = p; held[c] = 1.5f; }
        else if ((held[c] -= dt) <= 0.f) hold[c] = std::max(p, hold[c] - dt * .8f);
    }
    Rows::Levels(level, hold, 1.f - 6.f / 48.f);
}

void Overlay::PageGameplay(Edit& s) {
    PlayerSettings& p = s.p;
    SaveSync(s.l);
    Rows::Heading("Sound");
    s.emulator |= Rows::Number("Volume", &s.e.volume, 0, 100, 5, "%d%%");
    Rows::Note("The game's music and sounds.");
    if (!s.l.active) VolumeMeter();
    Rows::Heading("Play");
    s.player |= Rows::Switch("Pause while the map is up", &p.map_pauses);
    Rows::Note("The game stops while the map is over the view, as it does for Items and Gear. Online co-op goes on.");
    s.player |= Rows::Switch("Straight movement", &p.straight_stick);
    Rows::Note("Link walks exactly where you push. The 3DS game turns the stick about 5 degrees, so pushing straight up walks him up and a little to the left. On, up is "
               "straight up, with a controller or the keyboard.");
    s.player |= Rows::Switch("Seamless overworld", &p.seamless);
    Rows::Note("Link walks from one part of Hyrule or Lorule into the next without the stop while the screen scrolls over, and the camera follows him across. Doors, "
               "caves and the places the game fades to stay as they are, and so does the scroll while Link carries something. Not in 3DS mode or online co-op.");
    s.player |= Rows::Switch("Draw the areas around Link", &p.around);
    Rows::Note("All the parts of Hyrule or Lorule around the one Link is in stay ready, with their trees, bushes, grass, rocks and pots, and show as soon as the view reaches them. Off, only the "
               "land comes, read when it comes into view. On takes some more memory. Not in 3DS mode.");
    Rows::BeginDisabled(!p.seamless);
    s.player |= Rows::Switch("Life in the areas around Link", &p.living);
    Rows::Note("The enemies, people and things in the areas around are there before Link is, go on as you watch, and stay when he walks over; the castle's look too. Only the music and the light "
               "change on the way. Off, they come as Link walks in, as on the 3DS. Goes with Seamless overworld, and takes about 100 MB more memory. Not in 3DS mode or online co-op.");
    Rows::EndDisabled();
    s.player |= Rows::Switch("Hero Mode from the start", &p.hero_mode);
    Rows::Note("A new file asks for Normal or Hero Mode right away. The game itself offers Hero Mode, in which enemies do four times the damage, only after it has been "
               "beaten once. Files you already have stay as they are.");
#ifdef ALBW_NATIVE
    if (!s.l.active) Original3ds(s);
#endif
#if defined(ALBW_NATIVE) && !defined(__ANDROID__)
    Rows::Heading("Discord");
    s.player |= Rows::Switch("Discord status", &p.discord_presence);
    Rows::Note("Your Discord profile shows that you're playing and where you are: Hyrule, a dungeon, the file select. It needs the Discord app open on this computer.");
#else
    if (!s.l.discord.empty()) Rows::Heading("Discord");
#endif
    if (!s.l.discord.empty()) {
        if (Rows::Action("Join the Discord server")) Act(Kind::LauncherDiscord);
        Rows::Note("Chat and news, in your browser. Problems go on the Report page, to GitHub Issues.");
    }
}

void Overlay::PageStates(Edit& s, const ControlsSnapshot& c) {
    Rows::BeginDisabled(!s.e.quick_saves);
    Rows::Heading("Save states");
    if (Rows::Action("Save state")) {
        Act(Kind::QuickSave);
        SetVisible(false);
    }
    Rows::Note("Keeps the game exactly as it is at this moment, your three save files too, in place of the state before. It doesn't replace saving in the game.");
    Rows::BeginDisabled(s.e.state_when.empty());
    if (Rows::Action("Load state", s.e.state_when.empty() ? "None yet" : s.e.state_when)) {
        Act(Kind::QuickLoad);
        SetVisible(false);
    }
    Rows::Note("Goes back to the moment you last saved a state. Your save files go back to that moment too.");
    Rows::EndDisabled();
    Rows::BeginDisabled(s.e.undo_when.empty());
    if (Rows::Action("Undo the last load", s.e.undo_when.empty() ? "None yet" : s.e.undo_when)) {
        Act(Kind::UndoLoad);
        SetVisible(false);
    }
    Rows::Note("Goes back to the moment before a state was last loaded, with the save files you had then.");
    Rows::EndDisabled();
    Rows::Heading("Buttons");
    for (int i = 0; i < 2; i++) {
        const int row = ControlsSnapshot::ComboRow + i;
        const bool waits = c.capturing == row;
        bool on = c.combo_on[static_cast<std::size_t>(i)];
        if (Rows::Switch(i ? "Load state with buttons" : "Save state with buttons", &on)) {
            {
                std::scoped_lock lock{mutex};   // (shown at once; the host keeps it and refreshes)
                controls.combo_on[static_cast<std::size_t>(i)] = on;
            }
            Act(Kind::ComboOn, i << 1 | (on ? 1 : 0));
        }
        Rows::Note(i ? "Off, no buttons load a state in play, so it can't happen by accident. Load state above still does." : "Off, no buttons save a state in play. Save state above still does.");
        Rows::BeginDisabled(!on);
        if (Rows::Binding(i ? "Load state in play" : "Save state in play", waits ? ComboPrompt(c.combo_until) : c.combos[i].empty() ? "None" : c.combos[i], waits))
            Act(waits ? Kind::CancelBind : Kind::Bind, waits ? 0 : row);
        Rows::Note(waits ? "Hold two controller buttons or more until the count ends. Esc cancels."
                         : "Held together in play, they do it at once. Choose this row, then hold the new buttons for five seconds.");
        Rows::EndDisabled();
    }
    Rows::EndDisabled();
}

// Online co-op (native/runtime/coop_net.cpp): this player's name, how to connect, hosting and joining a room (in the game), and
// who is in it.
void Overlay::PageCoop(Edit& s) {
    PlayerSettings& p = s.p;
    const LauncherSnapshot& l = s.l;
    const CoopNet::Status st = CoopNet::GetStatus();
    const auto field = [&](const char* label, const char* hint, std::string& value, int most, ImGuiInputTextFlags flags) {   // kept as typed
        char b[64];
        std::snprintf(b, sizeof b, "%s", value.c_str());
        if (Rows::Field(label, b, static_cast<std::size_t>(std::min(most + 1, 64)), hint, flags)) value = b, s.player = true;
    };
    const auto settings = [&] {
        CoopNet::Settings n;
        n.mode = p.online_mode;
        n.listed = p.online_public;
        n.name = p.online_name;
        return n;
    };
    const auto names = [&] {
        s.player |= Rows::Switch("Names over players", &p.online_names);
        Rows::Note("Each friend's name over their Link, and an arrow toward one out of view.");
    };
    const auto enemies = [&] {
        s.player |= Rows::Switch("Shared enemies", &p.online_enemies);
        Rows::Note("Experimental: in the same area you fight the same enemies, and a boss loses what each of you takes from it. Friends need it on too.");
    };
    if (st.phase == CoopNet::Connecting) {
        Rows::Heading("Co-op");
        Rows::Line(st.message.empty() ? "Connecting..." : st.message, M::Yellow);
        if (Rows::Action("Cancel")) CoopNet::Leave();
        return;
    }
    if (st.phase == CoopNet::Off || l.active) {
        Rows::Line(st.message, M::Bad);   // (why the last room ended)
        const char* const about = "Play with up to three friends online. Everyone plays their own game; in the same area, you see and hear each other's Link.";
        if (!l.active) {
            Rows::Heading("Host");
            if (Rows::Action("Host a room")) CoopNet::Host(settings());
            Rows::Note(about);
            if (p.online_mode != 2) {
                s.player |= Rows::Switch("In the public list", &p.online_public);
                Rows::Note("Anyone can find and join your room, not only friends with its code.");
            }
            Rows::Heading("Join");
            if (p.online_mode == 2) field("Host's address", "192.168.1.20", p.online_address, 60, 0);
            else field("Room code", "A friend's code", p.online_code, 7, ImGuiInputTextFlags_CharsUppercase | ImGuiInputTextFlags_CharsNoBlank);
            const std::string to = p.online_mode == 2 ? p.online_address : CoopNet::CleanCode(p.online_code);
            Rows::BeginDisabled(to.empty());
            if (Rows::Action("Join the room")) CoopNet::Join(settings(), to);
            Rows::EndDisabled();
            if (p.online_mode != 2 && CoopNet::RoomsAvailable()) {
                if (Rows::Action("Join any public room")) CoopNet::JoinAny(settings());
                Rows::Note("Into whichever public room has space, the fullest first.");
                const std::vector<CoopNet::Room> rooms = CoopNet::PublicRooms();
                Rows::Heading("Public rooms");
                if (rooms.empty()) Rows::Info("None right now", "");
                for (std::size_t i = 0; i < rooms.size() && i < 20; ++i) {
                    ImGui::PushID(static_cast<int>(i));
                    Rows::BeginDisabled(rooms[i].players >= rooms[i].max);
                    if (Rows::Action(rooms[i].name + "'s room", std::to_string(rooms[i].players) + " of " + std::to_string(rooms[i].max) + " players")) CoopNet::Join(settings(), rooms[i].code);
                    Rows::EndDisabled();
                    ImGui::PopID();
                }
            }
        }
        Rows::Heading("You");
        Rows::Note(about);
        field("Your name", "Player", p.online_name, CoopNet::kNameMax, 0);
        Rows::Note("As your friends see it.");
        static constexpr const char* modes[] = {"Private relay", "Direct if possible", "LAN or address"};
        s.player |= Rows::Choice("Connection", &p.online_mode, modes);
        Rows::Note(p.online_mode == 0   ? "A room code to give your friends. Play goes through our relay: no router setup, and nobody sees your address."
                   : p.online_mode == 1 ? "A room code too, but the players' computers connect to each other where they can: faster, and they can see each other's address."
                                        : "No room service: friends on your network, on a VPN like Tailscale, or with UDP port 24874 forwarded to the host.");
        if (p.online_mode != 2 && !CoopNet::RoomsAvailable()) Rows::Line("This build has no room codes: choose LAN or address.", M::Yellow);
        names();
        Rows::Heading("Progress");
        s.player |= Rows::Switch("Co-op save", &p.online_save);
        if (l.active) {
            Rows::Note(p.online_save ? "Play starts your co-op save, apart from your normal one. With friends who play theirs, the story, items, keys, chests, doors and hearts are shared. Your "
                                       "wallet is your own."
                                     : "Off: you play your normal save, and nothing of your friends' progress touches it.");
            if (p.online_save) {
                enemies();
                if (Rows::Action("Copy my normal save to it")) Act(Kind::LauncherCoopCopy);
                Rows::Note("To go on from where you are. Or leave it, and start a new file together.");
                Rows::Line(l.coop_note, M::Good);
            }
            Rows::Line("Host or join a room from this page in the game: F1, or Back + Start.", M::Dim);
        } else if (p.online_save != Share::On()) {
            Rows::Note(p.online_save ? "Your co-op save is played from the game's next start." : "Your normal save is played from the game's next start.");
        } else {
            Rows::Note(p.online_save ? "This is your co-op save: the story, items, keys, chests, doors and hearts are shared with friends who play theirs."
                                     : "This is your normal save: nothing of your friends' progress touches it.");
        }
        return;
    }
    // in a room
    Rows::Line(st.message, M::Yellow);
    const bool address = st.mode == CoopNet::Address;
    const std::string& give = address ? st.address : st.code;
    Rows::Heading("The room");
    if (!give.empty()) {
        if (Rows::Action(address ? "Your address" : "Room code", give)) ImGui::SetClipboardText(give.c_str());
        Rows::Note(std::string(!st.host ? "" : address ? "Friends on your network type this; others need your internet address and the port forwarded. " : "Friends type this code on their Co-op page. ") +
                   "Choosing it copies it.");
    }
    if (Rows::Action(st.host ? "Close the room" : "Leave the room")) CoopNet::Leave();
    Rows::Heading("Players");
    for (int i = 0; i < CoopNet::kPlayers; ++i) {
        const CoopNet::Player& o = st.players[i];
        if (!o.here) continue;
        ImGui::PushID(i);
        const std::string who = o.name + (i == 0 ? " (host)" : "");
        if (i == st.self) {
            Rows::Info(who, "You", M::White);
        } else {
            const Coop::Where w = Coop::WhereIs(i);
            char area[64] = "In a menu";
            if (w.same_area) std::snprintf(area, sizeof area, "Here with you");
            else if (w.in_play) albw_area_name(w.course, w.stage + 1, area, sizeof area);
            Rows::Info(who, std::string(area) + (o.ping_ms >= 0 ? ", " + std::to_string(o.ping_ms) + " ms" : ""), M::White);
            if (Share::On()) {
                const int with = Share::With(i);
                Rows::Line(with == 1 ? "Shares your progress" + (o.route.empty() ? std::string{} : " (" + o.route + ")")
                           : with == 2 ? std::string("Plays another randomizer seed: progress isn't shared") : std::string("Not in their co-op save yet: progress isn't shared"), M::Dim);
            }
        }
        ImGui::PopID();
    }
    if (!Share::On()) Rows::Line("You play your normal save, so progress isn't shared. The co-op save is on this page when you are in no room.", M::Dim);
    Rows::Heading("Options");
    if (Share::On()) enemies();
    names();
}

void Overlay::PageVideo(Edit& s) {
    PlayerSettings& p = s.p;
    EmulatorSettings& e = s.e;
    const LauncherSnapshot& l = s.l;
    const bool original = OriginalWaits(l.active ? p.original_3ds : Presentation::original.load(std::memory_order_relaxed), l.active);
    const auto one_of = [&](const char* label, int* at, std::span<const char* const> names, bool& changed) { return Rows::Choice(label, at, names) ? changed = true : false; };

    Rows::Heading("Quality");
    if (e.deck_preset) {
        // msr2ds measured on a Steam Deck OLED (2026-11-03, Samus Returns): 3x, the Deck's own 720p, left 40% of the GPU spare
        // at 60 FPS
        const bool in_use = e.resolution == 3 && e.vsync && p.frame_rate == 60;
        if (Rows::Action("Steam Deck settings", in_use ? "In use" : "")) {
            e.resolution = 3;
            e.vsync = true;
            p.frame_rate = 60;
            s.emulator = s.player = true;
        }
        Rows::Note("3x internal resolution (the Deck's 720p), 60 FPS and V-Sync. For even frames, set the Deck's refresh rate to 60 Hz (Quick Access menu, Performance).");
    }
    {   // Minimum, Medium, High, Ultra, or Custom: the player's own values, brought back once a preset replaced them
        std::vector<std::string> names;
        for (const auto& preset : VideoPresets) names.push_back(preset.name);
        const int now = VideoPresetOf(p, e), custom = static_cast<int>(names.size());
        if (now < 0 || p.custom_video) names.push_back("Custom");
        int at = now < 0 ? custom : now;
        if (Rows::Choice("Preset", &at, names)) {
            if (at < custom) {
                KeepCustomVideo(p, e);
                ApplyVideoPreset(VideoPresets[static_cast<std::size_t>(at)], p, e);
            } else {
                e.resolution = std::clamp(p.custom_resolution, 0, e.max_resolution);
                if (e.aniso_option) e.aniso = AnisoChoice(p.custom_aniso);
                if (e.performance_options) {
                    e.fsr = p.custom_fsr;
                    p.wide_culling = p.custom_wide_culling;
                    e.power_saving = p.custom_power_saving;
                }
                p.frame_rate = p.custom_frame_rate;
            }
            s.player = s.emulator = true;
        }
        const int shown = VideoPresetOf(p, e);
        Rows::Note(shown >= 0 ? VideoPresetNote(VideoPresets[static_cast<std::size_t>(shown)], e)
                              : "Your own settings, as the rows below have them. They are kept when you choose a preset: Custom brings them back.");
    }
    {
        const int count = std::clamp(e.max_resolution + 1, 2, static_cast<int>(ResolutionNames.size()));
        int at = std::clamp(e.resolution, 0, count - 1);
        if (Rows::Choice("Internal resolution", &at, std::span(ResolutionNames.data(), static_cast<std::size_t>(count)))) e.resolution = at, s.emulator = true;
        Rows::Note("How finely the game is drawn, by the 3DS's own 240 lines. Match window follows the window's size.");
    }
    if (e.aniso_option) {
        int at = static_cast<int>(std::find(AnisoChoices.begin(), AnisoChoices.end(), AnisoChoice(e.aniso)) - AnisoChoices.begin());
        if (one_of("Anisotropic filtering", &at, AnisoNames, s.emulator)) e.aniso = AnisoChoices[static_cast<std::size_t>(at)];
        Rows::Note("Keeps the ground sharp where it goes off into the distance.");
    }
    if (e.performance_options) {
        static constexpr std::array<const char*, 2> names{"FSR 1", "Linear"};
        int at = e.fsr ? 0 : 1;
        if (one_of("Upscaling", &at, names, s.emulator)) e.fsr = at == 0;
        Rows::Note("How the picture gets to the window's size. FSR 1 is sharper, Linear lighter.");
    }
    if (e.bloom_option) {   // anti-aliasing, texture packs' filtering (#51)
        s.player |= Rows::Switch("Anti-aliasing (FXAA)", &p.fxaa);
        Rows::Note("Smooths the game's jagged edges, before the picture is scaled to the window. A higher internal resolution smooths them too, at a higher cost.");
        s.player |= Rows::Switch("Smooth texture packs", &p.smooth_packs);
        Rows::Note("A texture pack's textures filtered smoothly, also where the game shows its own with sharp pixels.");
    }

    Rows::Heading("Display");
    s.emulator |= Rows::Switch("Fullscreen", &e.fullscreen);
    Rows::Note("F11 switches it too.");
    if (e.displays.size() > 1 || !e.display.empty()) {
        std::vector<std::string> names{"Automatic"};
        int at = 0;
        for (const auto& [name, label] : e.displays) {
            if (name == e.display) at = static_cast<int>(names.size());
            names.push_back(label);
        }
        const bool gone = !e.display.empty() && at == 0;
        if (gone) at = static_cast<int>(names.size()), names.push_back(e.display + " (not connected)");
        if (Rows::Choice("Display", &at, names)) {
            e.display = at >= 1 && at <= static_cast<int>(e.displays.size()) ? e.displays[static_cast<std::size_t>(at - 1)].first : std::string{};
            s.emulator = true;
        }
        Rows::Note("The display the game opens on, for a TV or a pair of glasses beside your main one. Automatic, or when it isn't connected: your main display. The launcher stays on the main one.");
    }
    {
        const auto& choices = FrameRate::Choices;
        int at = static_cast<int>(std::find(choices.begin(), choices.end(), p.frame_rate) - choices.begin());
        static constexpr std::array<const char*, 5> names{"60 FPS", "90 FPS", "120 FPS", "144 FPS", "Unlimited"};
        if (one_of("Frame rate", &at, names, s.player)) p.frame_rate = choices[static_cast<std::size_t>(at)];
        Rows::Note("60 is the game's own. Above it, pictures are made between the game's frames: experimental (some effects and moving pieces may flicker or jump). Unlimited: as many as your display shows, or with V-Sync off as many as this device can make. The game itself always runs at its own speed.");
    }
    s.emulator |= Rows::Switch("V-Sync", &e.vsync);
    Rows::Note("Each picture is shown whole, without tearing, and none faster than your display shows them.");

    Rows::Heading("View");
    Rows::BeginDisabled(original);
    Rows::BeginDisabled(p.aspect_4_3 || p.aspect_5_3);   // (both have the 3DS's width: these wait while one is on)
    if (Rows::Switch("Widescreen (16:9)", &p.widescreen)) {
        s.player = true;   // Ultrawide and Fill 16:10 widen the 16:9 view: on, they turn it on; it off turns them off
        p.ultrawide = p.ultrawide && p.widescreen;
        p.fill_16_10 = p.fill_16_10 && p.widescreen;
    }
    Rows::Note("The view fills a 16:9 window and shows more of the level at the sides than the 3DS.");
    if (e.ultrawide_option) {
        if (Rows::Switch("Ultrawide (up to 32:9)", &p.ultrawide)) s.player = true, p.widescreen = p.widescreen || p.ultrawide;
        Rows::Note("In play, a window wider than 16:9 shows more of the level. It turns Widescreen on.");
        if (Rows::Switch("Fill 16:10 screens", &p.fill_16_10)) s.player = true, p.widescreen = p.widescreen || p.fill_16_10;   // (#38)
        Rows::Note("In play, a window taller than 16:9, down to 16:10 (Steam Deck, most laptops, a Mac in fullscreen), shows more of the level above and below instead of bars. It turns Widescreen on.");
    }
    Rows::EndDisabled();
    if (e.ultrawide_option) {
        if (Rows::Switch("5:3 mode (3DS)", &p.aspect_5_3)) s.player = true, p.aspect_4_3 = p.aspect_4_3 && !p.aspect_5_3;
        Rows::Note("The shape of the 3DS's top screen, with bars at the sides of a wider one. With the camera zoom at 100%, the view is the 3DS's own. Widescreen, ultrawide and Fill 16:10 wait while it's on.");
        if (Rows::Switch("4:3 mode", &p.aspect_4_3)) s.player = true, p.aspect_5_3 = p.aspect_5_3 && !p.aspect_4_3;
        Rows::Note("The 3DS's width with a quarter more of the level above and below. It fills a 4:3 screen, with bars at the sides of a wider one. Widescreen, ultrawide and Fill 16:10 wait while it's on.");
    }
    s.player |= Rows::Percent("Camera zoom", &p.camera_zoom, CameraZoomMin, CameraZoomMax);
    Rows::Note("In play, below 100% the camera pulls back and shows more of the world around Link; above it comes closer. 100% is the 3DS's own view. Menus, the title and the file select keep the game's framing.");
    Rows::EndDisabled();

    if (e.bloom_option || e.hdr_option) Rows::Heading("Picture");
    if (e.bloom_option) {   // (#25)
        s.player |= Rows::Percent("Brightness", &p.brightness, .5f, 1.5f);
    Rows::Note("100% is the game's own picture.");
        s.player |= Rows::Percent("Contrast", &p.contrast, .5f, 1.5f);
    Rows::Note("How far the light and the dark parts are apart. 100% is the game's own picture.");
        s.player |= Rows::Percent("Saturation", &p.saturation, .5f, 1.5f);
    Rows::Note("How strong the colors are. 100% is the game's own picture.");
        if (p.brightness != 1.f || p.contrast != 1.f || p.saturation != 1.f) {
            if (Rows::Action("The game's own colors")) p.brightness = p.contrast = p.saturation = 1.f, s.player = true;
            Rows::Note("Brightness, contrast and saturation back to 100%.");
        }
    }
    if (e.hdr_option) {
        bool hdr = p.hdr && e.hdr_option == 2;
        Rows::BeginDisabled(e.hdr_option < 2);
        if (Rows::Switch("HDR", &hdr)) p.hdr = hdr, s.player = true;
        Rows::EndDisabled();
        Rows::Note(e.hdr_option < 2 ? "Turn on Use HDR in Windows' display settings first." : "Lights and glows as bright as your display shows them.");
        if (hdr) {
            int peak = static_cast<int>(p.hdr_peak > 0.f ? p.hdr_peak : e.display_peak), paper = static_cast<int>(p.hdr_paper > 0.f ? p.hdr_paper : e.display_paper);
            if (Rows::Number("HDR highlights", &peak, 400, 4000, 50, "%d nits")) p.hdr_peak = static_cast<float>(peak), s.player = true;
            Rows::Note("The brightest lights and glows.");
            if (Rows::Number("HDR paper white", &paper, 80, 500, 10, "%d nits")) p.hdr_paper = static_cast<float>(paper), s.player = true;
            Rows::Note("The game's white, menus and HUD.");
            // 2026-11-15, the user: a reset to the defaults (0: the display's peak up to 1000 nits, and the brightness Windows
            // gives SDR content)
            if (p.hdr_peak > 0.f || p.hdr_paper > 0.f) {
                if (Rows::Action("Reset HDR to the defaults")) p.hdr_peak = p.hdr_paper = 0.f, s.player = true;
                Rows::Note("Highlights at " + std::to_string(static_cast<int>(e.display_peak)) + " nits (the display's peak, up to 1000), paper white at " + std::to_string(static_cast<int>(e.display_paper)) +
                           " nits (Windows' SDR content brightness).");
            }
        }
    }
    if (e.stereo_option) {   // stereoscopic 3D (#17), the presenter's (video.c) with Vulkan only
        const bool vulkan = e.renderer_active != 2;
        Rows::Heading("Stereoscopic 3D");
        static constexpr std::array<const char*, 3> names{"Off", "Half width", "Full width"};
        Rows::BeginDisabled(!vulkan);
        one_of("Side by side", &p.stereo, names, s.player);
        Rows::EndDisabled();
        Rows::Note(!vulkan ? "Needs Vulkan: set Graphics API to Automatic or Vulkan, then restart."
                           : "The game's own 3D, as a 3DS shows it with its 3D slider up, for 3D TVs, Acer SpatialLabs displays and VR headsets.\n\nHalf width squeezes each eye into half the screen (3D "
                             "TVs, SpatialLabs). Full width gives each eye half the window at its own shape (VR players, a window twice as wide). The launcher itself stays flat.");
        if (p.stereo && vulkan) {
            s.player |= Rows::Percent("3D depth", &p.stereo_depth, StereoDepthMin, StereoDepthMax, .1f);
            Rows::Note("The 3DS's 3D slider: 100% is its top, and up to 300% goes deeper than a 3DS can, for large 3D displays and VR.");
            s.player |= Rows::Switch("Swap eyes", &p.stereo_swap);
            Rows::Note("Puts the right eye's picture on the left, for cross-eyed viewing or a display that takes the eyes the other way round.");
        }
    }

    Rows::Heading("Menu and counter");
    s.player |= Rows::Percent("Menu size", &p.menu_scale, .67f, 1.675f, .05f, 1.34f);
    Rows::Note("These settings' size, and that of the messages over the game.");
    s.player |= Rows::Switch("Show FPS", &p.show_fps);
    Rows::Note("The pictures shown each second, over the game.");
    if (p.show_fps) {   // (#16)
        static constexpr const char* places[] = {"Top left", "Top middle", "Top right", "Bottom left", "Bottom middle", "Bottom right"};
        one_of("FPS place", &p.fps_place, places, s.player);
        s.player |= Rows::Percent("FPS size", &p.fps_size, .5f, 2.f);
        s.player |= Rows::Switch("FPS background", &p.fps_background);
    }

    if (e.performance_options) {
        Rows::Heading("For slower computers");
        s.emulator |= Rows::Switch("Power-saving waits", &e.power_saving);
        Rows::Note("While the game waits (for the next frame, for the graphics), it sleeps instead of checking in a loop: more of a slow processor for the game, and on a handheld or laptop more power for the "
                   "graphics. On by default with 4 processor threads or fewer.");
        bool only_3ds = !p.wide_culling;   // (on lightens the load, as the row above: the setting kept is its opposite)
        if (Rows::Switch("Draw only the 3DS's view", &only_3ds)) p.wide_culling = !only_3ds, s.player = true;
        Rows::Note("With widescreen or ultrawide, the game draws only what the 3DS's own screen would show, so the ground, enemies and objects at the sides appear as they come within it: fewer draws.");
        static constexpr std::array<const char*, 3> sizes{"Full", "Half", "Quarter"};
        int size = e.texture_detail >= 4 ? 2 : e.texture_detail >= 2 ? 1 : 0;
        if (one_of("Texture pack size", &size, sizes, s.emulator)) e.texture_detail = size == 2 ? 4 : size == 1 ? 2 : 1;
        Rows::Note("Texture pack images are shrunk as they load, never below the game's own size: half takes a quarter of the graphics memory, a quarter a sixteenth. For graphics with 2 GB or less. Applies "
                   "when the game starts.");
        if (!l.active && e.texture_detail != e.texture_detail_running) OfferRestart("Restart the game to load the packs at this size.");
        if (e.renderer_option) {
            static constexpr std::array<const char*, 3> apis{"Automatic", "Vulkan", "OpenGL"};
            ImGui::PushID("api");
            one_of("Graphics API", &e.renderer, apis, s.emulator);
            Rows::Note(e.renderer_active == 2 ? "In use: OpenGL, for graphics without Vulkan 1.3 (no HDR with it). Automatic uses Vulkan where it can."
                                              : "Automatic uses Vulkan where the graphics have Vulkan 1.3, else OpenGL 3.3 (no HDR with it).");
            if (!l.active && e.renderer != e.renderer_running) OfferRestart("Restart the game to use it.");
            ImGui::PopID();
        }
    }
}

void Overlay::PageHud(Edit& s) {
    PlayerSettings& p = s.p;
    const bool original = OriginalWaits(s.l.active ? p.original_3ds : Presentation::original.load(std::memory_order_relaxed), s.l.active);
    Rows::BeginDisabled(original);
    Rows::Heading("HUD");
    s.player |= Rows::Switch("Show the HUD", &p.show_hud);
    Rows::Note("The hearts, the energy gauge, the rupees, the A button's prompt and the counters in play. Off: the picture alone; dialogs still show.");
    if (Rows::Action("Move the pieces")) grid.active = true, grid.moving = -1, grid.on = 0;
    Rows::Note("Where each piece goes, and in which order those in one place come. The mouse moves them on the board above. The A button's prompt keeps its room "
                   "when it isn't there.");
    if (Rows::Action("Standard places")) p.hud_place = PlayerSettings{}.hud_place, p.hud_order = PlayerSettings{}.hud_order, s.player = true;
    Rows::Note("Every piece back where it goes by default.");
    s.player |= Rows::Percent("Hearts and energy size", &p.hearts_size, .5f, 1.f);
    Rows::Note("100%: as the game draws them.");
    if (s.e.ultrawide_option) {
        s.player |= Rows::Switch("Within 16:9", &p.hud_within_16_9);
        Rows::Note("In a wider view (21:9, 32:9), the HUD keeps to the corners of its middle 16:9 instead of the window's.");
    }
    Rows::Heading("Minimap");
    s.player |= Rows::Switch("Minimap", &p.corner_map);
    Rows::Note("The touch screen's map, small and see-through, in play. The H key switches it as you play; the Controls page gives it a controller button.");
    Rows::BeginDisabled(!p.corner_map);
    s.player |= Rows::Percent("Minimap size", &p.corner_map_size, .25f, .8f);
    Rows::Note("Its height, of the view's.");
    s.player |= Rows::Percent("Minimap opacity", &p.corner_map_opacity, .2f, 1.f);
    Rows::Note("Lower lets more of the game show through it.");
    Rows::EndDisabled();
    Rows::Heading("The game's menus");
    s.player |= Rows::Percent("Size", &p.panel_scale, .5f, 1.f);
    Rows::Note("The file select, the pause menu and the other menus the 3DS shows on its touch screen: their height in the view.");
    s.player |= Rows::Percent("Darkness behind", &p.menu_backdrop, 0.f, 1.f);
    Rows::Note("The picture behind the file select's menus, and the card under the title's \"Press A\".");
    Rows::EndDisabled();
}

std::string Overlay::FaceDoes(const ControlsSnapshot& c, int control) {
    switch (control) {
    case 0: return "A: action";
    case 1: return "B: sword";
    case 2: return "X: item";
    case 3: return "Y: item";
    case -1: return "Nothing";
    }
    for (const auto& row : c.rows) if (row.id == control) return row.label;
    return "Another button";
}

void Overlay::PageControls(Edit& s, const ControlsSnapshot& c) {
    PlayerSettings& p = s.p;
    if (albw_touchpad_here()) {   // phones and tablets (#45)
        Rows::Heading("Touch controls");
        s.player |= Rows::Switch("Show them", &p.touch_controls);
        Rows::Note("The 3DS's buttons and circle pad drawn over the game, to play with your fingers. The stick is wherever your finger lands at the left. The map, Items, Gear and the game's other menus are "
                   "touched directly. They go away while a controller is used and come back at a touch.");
        Rows::BeginDisabled(!p.touch_controls);
        s.player |= Rows::Percent("Size", &p.touch_size, .7f, 1.3f);
        s.player |= Rows::Percent("Opacity", &p.touch_opacity, .15f, 1.f);
        Rows::EndDisabled();
    }
    // what each face button does, in play and in the game's menus alike
    if (c.face_option) {
        Rows::Heading("Face buttons");
        static constexpr const char* where[4] = {"Bottom button", "Right button", "Left button", "Top button"};
        static constexpr const char* games[4] = {"A: action, choose", "B: sword, back", "X: item", "Y: item"};
        for (const int b : {3, 2, 1, 0}) {
            const int now = c.face[static_cast<std::size_t>(b)];
            std::vector<std::string> names(games, games + 4);
            int at = now >= 0 && now < 4 ? now : 4;
            if (at == 4) names.push_back(FaceDoes(c, now));
            if (Rows::Choice(where[b], &at, names) && at < 4) {
                {
                    std::scoped_lock lock{mutex};   // (shown at once; the host swaps the bindings and refreshes)
                    for (auto& f : controls.face) if (f == at) f = now;
                    controls.face[static_cast<std::size_t>(b)] = at;
                }
                Act(Kind::FaceButton, b << 8 | at);
            }
            if (Rows::Here()) face_row = b;
            Rows::Note(ButtonGlyphs::Keys("The button that did that takes its old job. The game's menus follow it as play does.\n\nThese settings always choose with {MenuChoose} and go back with {MenuBack}."));
        }
        const bool nintendo = ButtonGlyphs::device.load() == ButtonGlyphs::Nintendo;   // (#29: by its letters; input.c face_auto)
        if (Rows::Action("Standard", nintendo ? "By the pad's letters" : "A at the bottom")) Act(Kind::FaceButton, OverlayAction::FaceDefault);
        if (Rows::Action("As on the 3DS", "A at the right")) Act(Kind::FaceButton, OverlayAction::Face3ds);
    }
    Rows::Heading("Controller");
    // the 3DS D-pad on the right stick, the pad's D-pad moving Link as the left stick does (the right stick moves the touch
    // screen's pointer whenever that shows, either way)
    if (c.right_stick_option) {
        bool on = c.right_stick_dpad;
        if (Rows::Switch("3DS D-pad on the right stick", &on)) Act(Kind::RightStickDpad, on ? 1 : 0);
        Rows::Note("The pad's own D-pad then moves Link, as the left stick does. On by default.");
    }
    if (c.rumble_option) {
        static constexpr std::array<const char*, 4> levels{"Off", "Low", "Medium", "High"};
        int level = std::clamp(c.rumble_level, 0, 3);
        if (Rows::Choice("Rumble", &level, levels)) Act(Kind::RumbleLevel, level);
        Rows::Note("From what happens to Link, the camera's shakes and the game's actions. The 3DS has none.");
        bool beat = c.rumble_heartbeat;
        if (Rows::Switch("Heartbeat at low hearts", &beat)) Act(Kind::RumbleHeartbeat, beat ? 1 : 0);
        Rows::Note("The controller beats while your hearts are low.");
    }
    if (c.trigger_option) {   // (#35)
        int press = c.trigger_press, dead = c.stick_deadzone;
        if (Rows::Number("Trigger press point", &press, 10, 90, 5, "%d%%")) {
            {
                std::scoped_lock lock{mutex};
                controls.trigger_press = press;
            }
            Act(Kind::TriggerPress, press);
        }
        Rows::Note("How far a trigger is pulled before it counts as pressed.");
        if (Rows::Number("Stick dead zone", &dead, 0, 30, 1, "%d%%")) {
            {
                std::scoped_lock lock{mutex};
                controls.stick_deadzone = dead;
            }
            Act(Kind::StickDeadzone, dead);
        }
        Rows::Note("How far the left stick moves before Link does. Raise it if he walks on his own.");
    }
    const auto bind = [&](const ControlsSnapshot::Row& row) {
        ImGui::PushID(row.id);
        const bool waits = c.capturing == row.id;
        const std::string prompt = row.id >= ControlsSnapshot::ComboRow ? ComboPrompt(c.combo_until) : row.id >= 100 ? "Move a stick..." : "Press a button or key...";
        if (Rows::Binding(row.label, waits ? prompt : row.binding, waits)) Act(waits ? Kind::CancelBind : Kind::Bind, waits ? 0 : row.id);
        Rows::Note(waits ? "Esc cancels." : row.id >= ControlsSnapshot::ComboRow ? "Two controller buttons or more, held together in play. Choose this row, then hold the new ones for five seconds."
                                                                                 : "Choose this row, then press the controller's button or trigger, or the key.");
        ImGui::PopID();
    };
    Rows::Heading("Buttons");
    for (const auto& row : c.rows) if (row.id < ControlsSnapshot::ComboRow) bind(row);
    Rows::BeginDisabled(!c.controller_connected);
    if (Rows::Action("Standard controller buttons")) Act(Kind::GamepadLayout);
    Rows::EndDisabled();
    if (Rows::Action("Standard keys")) Act(Kind::KeyboardLayout);
    Rows::Heading("Save states");
    for (const auto& row : c.rows) if (row.id >= ControlsSnapshot::ComboRow) bind(row);

    // The reference, at the page's end: the keys or buttons of the device in use (ButtonGlyphs::Keys)
    Rows::Heading("In play");
    const auto say = [](const char* what, const std::string& with) { Rows::Info(what, ButtonGlyphs::Keys(with), M::White); };
    const u32 dev = ButtonGlyphs::device.load();
    if (dev == ButtonGlyphs::TouchScreen) {   // (nothing to press a key with)
        for (const char* line : {"Move: the stick at the left, wherever your finger lands. Action, merge: A. Sword: B. Items: X, Y.",
                                 "Items, Map, Gear: their buttons. Pause: Start. L, R: as the game uses them.",
                                 "The map, Items, Gear and the game's other menus: touch them.", "Settings: Menu, or Android's Back."}) Rows::Line(line, M::Dim);
        return;
    }
    say("Move", "{Stick}");
    say("Action, merge", "{A}");
    say("Sword", "{B}");
    say("Items in hand", "{X}, {Y}");
    say("Items, Gear, Pause", "{Select}, {Gear}, {Start}");
    say("The map, up and away", "{ZL}");
    say("The map's pointer", dev == ButtonGlyphs::Keyboard ? "The mouse" : "Either stick; {A} touches");
    say("Fast-forward, held", dev == ButtonGlyphs::Keyboard ? "G" : "The right stick's click");
    say("Settings", "{Close}");
    say("Fullscreen", "F11");
}

ModsSnapshot Overlay::ModsCopy() {
    std::scoped_lock lock{mutex};
    return mods;
}

bool Overlay::ModsTabShown() const { return was_visible && screen == Screen::Settings && tab == TabMods; }

void Overlay::ChangeMods(OverlayAction::Kind kind, int value, const std::function<void(ModsSnapshot&)>& edit) {
    std::scoped_lock lock{mutex};
    edit(mods);
    actions.push_back({kind, emulator, value});
}

/// The rows of a mod list: enable each one, move it up or down.
void Overlay::ModList(const ModsSnapshot& snapshot, std::vector<ModsSnapshot::Entry> ModsSnapshot::*list, OverlayAction::Kind toggle, OverlayAction::Kind up, OverlayAction::Kind down) {
    const auto& entries = snapshot.*list;
    const int count = static_cast<int>(entries.size());
    for (int i = 0; i < count; ++i) {
        const auto& entry = entries[static_cast<std::size_t>(i)];
        ImGui::PushID(entry.name.c_str());   // (by name, so the selection stays with an entry as it moves)
        bool on = entry.enabled;
        const Rows::Moved m = Rows::Entry(entry.name, entry.detail, &on, i == 0, i + 1 == count);
        const auto n = static_cast<std::size_t>(i);
        if (m.toggled) ChangeMods(toggle, i, [list, n, on](ModsSnapshot& mods_) { (mods_.*list)[n].enabled = on; });
        if (m.up) ChangeMods(up, i, [list, n](ModsSnapshot& mods_) { std::swap((mods_.*list)[n], (mods_.*list)[n - 1]); });
        if (m.down) ChangeMods(down, i, [list, n](ModsSnapshot& mods_) { std::swap((mods_.*list)[n], (mods_.*list)[n + 1]); });
        if (count > 1) {
            const bool pad = Pads();
            const std::string raise = pad ? Name(ButtonGlyphs::PadWest) : "Home", lower = pad ? Name(ButtonGlyphs::PadNorth) : "End";
            Rows::Note("Where two change the same thing, the one higher in the list wins.\n\n" + (ButtonGlyphs::device.load() == ButtonGlyphs::TouchScreen ? std::string("Its arrows move it.")
                                                                                                                                            : raise + " moves it up, " + lower + " down."));
        }
        ImGui::PopID();
    }
}

// Link's tunics and their caps: a color each (albw/tunic_colors.h), shown at once in the game
void Overlay::Tunics(Edit& s) {
    PlayerSettings& p = s.p;
    // one choice: slot 0 to 2 the tunics', 3 to 5 the caps'; own: the game's color, about; shows: what it shows now
    const auto choose = [&](const std::string& label, Tunic::Choice& c, int slot, unsigned own, unsigned shows, unsigned tunic) {
        ImGui::PushID(slot);
        const int first = slot < 3 ? Tunic::Default : Tunic::Same;
        std::vector<std::string> names;
        for (int pick = first; pick < Tunic::Count; ++pick) names.push_back(Tunic::NameOf(pick));
        int at = c.pick - first;
        const unsigned swatch = c.pick == Tunic::Same ? tunic : c.pick == Tunic::Default ? own : c.pick == Tunic::Custom ? c.rgb
                                : c.pick == Tunic::Random ? (shows ? shows : own) : Tunic::Colors[static_cast<std::size_t>(c.pick - 1)].rgb;
        if (Rows::Choice(label, &at, names, &swatch)) {
            if (at + first == Tunic::Custom) c.rgb = (shows ? shows : own) & 0xFFFFFFu;   // (from the color shown so far)
            c.pick = at + first;
            s.player = true;
        }
        Rows::Note("Shown at once, with a texture pack too: on Link, in his paintings on the walls, on the map and the Gear screen. Random is another color each time you play.");
        if (c.pick == Tunic::Custom) {
            static constexpr const char* parts[3] = {"Red", "Green", "Blue"};
            for (int i = 0; i < 3; i++) {
                const int shift = 16 - i * 8;
                int v = static_cast<int>(c.rgb >> shift & 255);
                if (Rows::Number(std::string("   ") + parts[i], &v, 0, 255, 5, "%d")) c.rgb = (c.rgb & ~(255u << shift)) | static_cast<unsigned>(v) << shift, s.player = true;
            }
        }
        ImGui::PopID();
    };
    Rows::Heading("Link's tunics");
    for (int i = 0; i < 3; ++i) {
        const auto at = static_cast<std::size_t>(i);
        const unsigned tunic = Tunic::Target(p.tunics[at], i), cap = Tunic::CapTarget(p.caps[at], p.tunics[at], i);
        const bool worn = Presentation::tunic_worn.load(std::memory_order_relaxed) == i + 1;
        choose(std::string(Tunic::Names[at]) + (worn ? " (worn)" : ""), p.tunics[at], i, Tunic::Own[at], tunic, 0);
        choose("   Its cap", p.caps[at], i + 3, Tunic::Own[at], cap, tunic ? tunic : Tunic::Own[at]);
    }
}

// The randomizer: rickfay's program, downloaded and run by the launcher (launcher.cpp), its options and the seeds made
void Overlay::RandomizerRows() {
    Randomizer::Snapshot r;
    {
        std::scoped_lock lock{mutex};
        r = randomizer;
    }
    if (!r.option || (r.option == 2 && r.active.empty())) return;
    Rows::Heading("Randomizer");
    Rows::Note("Puts every item somewhere else, for a new game each time. Made by rickfay and the ALBW Randomizer's contributors; downloaded from their page the first time (1.3 MB).");
    const auto title = [&](const std::string& folder) {
        for (const auto& seed : r.seeds) if (seed.folder == folder) return seed.title;
        return folder;
    };
    if (r.option == 2) {   // in the game: the seed played; another, or none, is the launcher's
        Rows::Info("Seed", title(r.active), M::White);
        if (r.archipelago) Rows::Info("Archipelago", r.archipelago == 2 ? "Connected" : "Not connected", r.archipelago == 2 ? M::Good : M::Yellow);
        Rows::Line("This game has its own saves. To play another seed or the normal game, quit to the launcher.", M::Dim);
        if (r.archipelago == 1) Rows::Line("Start its A Link Between Worlds client on this computer. What you find meanwhile is sent once it's connected.", M::Dim);
        return;
    }
    if (r.option == 3) {
        Rows::Line(r.seeds.empty() ? "Only for the USA game: choose it under Game files to make seeds." : "Only for the USA game: choose it under Game files to make seeds or play yours. They are kept.", M::Dim);
        return;
    }
    if (!r.seeds.empty()) {
        std::vector<std::string> names{"The normal game"};
        int at = 0;
        for (const auto& seed : r.seeds) {
            if (seed.folder == r.active) at = static_cast<int>(names.size());
            names.push_back(seed.title);
        }
        if (Rows::Choice("Game to play", &at, names)) Act(Kind::RandomizerUse, 0, at ? r.seeds[static_cast<std::size_t>(at - 1)].folder : std::string{});
        Rows::Note("Each seed has its own saves and its own save state: begin a new file in it. Your normal saves stay as they are.");
    }
    Rows::BeginDisabled(r.state == 1);
    Rows::Field("New seed's number", randomizer_seed.data(), randomizer_seed.size(), "Any", ImGuiInputTextFlags_CharsDecimal);
    Rows::Note("Leave it empty for any seed, or type a friend's number (with the same options) to play the same one.");
    Rows::Switch("Its options", &randomizer_options);
    Rows::Note("What is shuffled, and what it takes to win.");
    if (randomizer_options) {
        bool changed = false;
        for (int i = 0; i < Randomizer::OptionCount; ++i) {
            const Randomizer::Option& o = Randomizer::Options[i];
            int& v = r.values[static_cast<std::size_t>(i)];
            if (o.group) Rows::Heading(o.group);
            ImGui::PushID(i);
            bool now = false;
            if (o.kind == Randomizer::Kind::Toggle) {
                bool on = v != 0;
                now = Rows::Switch(o.label, &on);
                v = on ? 1 : 0;
            } else if (o.kind == Randomizer::Kind::Number) {
                now = Rows::Number(o.label, &v, o.low, o.high, 1, "%d");
            } else {
                std::vector<std::string> names;
                for (int n = 0; n < Randomizer::CountOf(o.names); ++n) names.push_back(Randomizer::Nth(o.names, n));
                now = Rows::Choice(o.label, &v, names);
            }
            if (now) Randomizer::Agree(r.values, i), changed = true;
            if (o.note) Rows::Note(o.note);
            ImGui::PopID();
        }
        if (Rows::Action("Usual options")) r.values = Randomizer::Standard(), changed = true;
        if (changed) {
            std::string text;
            for (const int v : r.values) text += (text.empty() ? "" : ",") + std::to_string(v);
            {
                std::scoped_lock lock{mutex};
                randomizer.values = r.values;
            }
            Act(Kind::RandomizerOptions, 0, text);
        }
        Rows::Heading("Make it");
    }
    Rows::EndDisabled();
    if (r.state == 1 && !r.added) {
        Rows::Bar("Making a seed", r.progress, r.note);
        if (Rows::Action("Cancel")) Act(Kind::RandomizerCancel);
    } else {
        Rows::BeginDisabled(r.state == 1);
        if (Rows::Action("Make a seed")) Act(Kind::RandomizerMake, 0, randomizer_seed.data());
        Rows::EndDisabled();
        if (!r.added) Rows::Line(r.note, M::Good);
        if (Rows::Action("Its page", "github.com/rickfay")) Act(Kind::RandomizerPage);
        Rows::Note("github.com/rickfay/z17-randomizer, in your browser.");
    }
    Rows::Heading("Archipelago");
    Rows::Note("Plays your part of a multiworld, where your items are in other players' games and theirs in yours. It needs Archipelago and its A Link Between Worlds add-on, by randomsalience, on this "
               "computer. Open your .apalbw file with Archipelago: it makes a .zip beside it. Add that here, press Play, and connect in the client Archipelago opened. In English only.");
    if (r.state == 1 && r.added) {
        Rows::Bar("Adding it", r.progress, r.note);
        if (Rows::Action("Cancel")) Act(Kind::RandomizerCancel);
    } else {
        Rows::BeginDisabled(r.state == 1);
        if (Rows::Action("Add an Archipelago game")) Act(Kind::ArchipelagoAdd);
        Rows::EndDisabled();
        if (r.added) Rows::Line(r.note, M::Good);
    }
    ImGui::PushID("archipelago");
    if (Rows::Action("Its page", "github.com/randomsalience")) Act(Kind::ArchipelagoPage);
    Rows::Note("github.com/randomsalience/albw-archipelago, in your browser.");
    ImGui::PopID();
}

void Overlay::PageMods(Edit& s) {
    const ModsSnapshot m = ModsCopy();
    if (m.restart_needed && !s.l.active) OfferRestart("Restart the game to load the changes.");
#if defined(__ANDROID__) || defined(__SWITCH__)   // (the folders are reached from a PC)
    constexpr bool folders = false;
#else
    constexpr bool folders = true;
#endif
    // Android (#58): the system's file picker, and the app copies what is chosen there (its own files, which it can read)
    const auto add = [&](const char* what, int folder) {
        if (!s.l.can_import_code) return;
        ImGui::PushID(folder);
        const bool mine = s.l.import_what == folder || s.l.import_what == folder + 1, busy = s.l.import_progress >= 0.f;
        if (mine && busy) Rows::Bar(std::string("Adding the ") + what, s.l.import_progress, s.l.import_note);
        else {
            Rows::BeginDisabled(busy || s.l.code == LauncherSnapshot::Code::Building);
            if (Rows::Action(std::string("Add a ") + what, "From a .zip")) Act(Kind::LauncherAdd, 0, std::to_string(folder + 1));
            Rows::Note(std::string("Choose the ") + what + "'s .zip file: it's unpacked into the user folder.");
            ImGui::PushID("folder");
            if (Rows::Action(std::string("Add a ") + what, "From a folder")) Act(Kind::LauncherAdd, 0, std::to_string(folder));
            Rows::Note(std::string("Choose the ") + what + "'s own folder: it's copied into the user folder.");
            ImGui::PopID();
            Rows::EndDisabled();
            if (mine && !s.l.import_note.empty()) Rows::Line(s.l.import_note, s.l.import_bad ? M::Bad : M::Good);
        }
        ImGui::PopID();
    };
    Tunics(s);
    Rows::Heading("Game mods");
    Rows::Note("Game mods, as 3DS emulators take them: romfs, exefs, code patches. Each in its own folder. They load when the game starts.");
    if (m.mods.empty()) Rows::Info("None yet", "");
#ifdef __ANDROID__
    if (!s.l.can_import_code) Rows::Line("Add mods on the start screen's Mods page.", M::Dim);   // (in the game)
#else
    if (m.mods.empty() && !folders) Rows::Line("Put each mod in its own folder in " + m.mod_folder, M::Dim);
#endif
    ModList(m, &ModsSnapshot::mods, Kind::GameMod, Kind::GameModUp, Kind::GameModDown);
    if (folders && Rows::Action("Open the mods folder")) Act(Kind::GameModsFolder);
    add("game mod", 4);
    if (m.fps60_option) {   // AlonBorodAHub's 60 FPS patch made into a mod here (launcher.cpp)
        if (m.fps60_state == 1) Rows::Bar("60 FPS patch", -1.f, m.fps60_note);
        else if (Rows::Action("60 FPS patch by AlonBorodAHub", m.fps60_installed ? "Install again" : "Install")) Act(Kind::Fps60Install, 1);
        if (m.fps60_state >= 2) Rows::Line(m.fps60_note, m.fps60_state == 2 ? M::Good : M::Bad);
    }
    Rows::Heading("Texture packs");
    Rows::Note("Each in its own folder. They load when the game starts.");
    if (m.packs.empty()) Rows::Info("None yet", "");
#ifdef __ANDROID__
    if (!s.l.can_import_code) Rows::Line("Add texture packs on the start screen's Mods page.", M::Dim);
#else
    if (m.packs.empty() && !folders) Rows::Line("Put each pack in its own folder in " + m.folder, M::Dim);
#endif
    ImGui::PushID("packs");
    ModList(m, &ModsSnapshot::packs, Kind::TexturePack, Kind::TexturePackUp, Kind::TexturePackDown);
    if (folders && Rows::Action("Open the texture packs folder")) Act(Kind::ModsFolder);
    add("texture pack", 2);
    ImGui::PopID();
    const auto toggle = [&](const char* label, bool value, Kind kind, bool ModsSnapshot::*field) {
        if (Rows::Switch(label, &value)) ChangeMods(kind, value ? 1 : 0, [field, value](ModsSnapshot& x) { x.*field = value; });
    };
    Rows::BeginDisabled(!m.texture_options);
    toggle("Preload textures", m.preload, Kind::PreloadTextures, &ModsSnapshot::preload);
    Rows::Note("Loads every texture of the packs in the background from the start and keeps them in memory (about 2 GB for a full 4K pack), so none shows the game's own texture first. Off: each loads the "
               "first time it's drawn.");
    Rows::EndDisabled();
    Rows::BeginDisabled(!m.dump_option);
    toggle("Dump game textures", m.dump, Kind::DumpTextures, &ModsSnapshot::dump);
    Rows::Note("For making packs: the game's textures are written to user/dump/textures as it draws them.");
    Rows::EndDisabled();
    if (m.dump && !m.dump_folder.empty()) {
        Rows::Info("Dumped so far", std::to_string(m.dumped));
#ifndef __ANDROID__
        if (Rows::Action("Open the dumped textures")) Act(Kind::DumpFolder);
#endif
    }
    RandomizerRows();
}

void Overlay::PageCheats(Edit& s) {
    Rows::Heading("Cheats");
    s.player |= Rows::Switch("Invincible", &s.p.invincible);
    Rows::Note("Link takes no damage: no hit, fall or trap takes a heart.");
    s.player |= Rows::Switch("Infinite energy", &s.p.infinite_energy);
    Rows::Note("The purple gauge stays where it is: items, Merge and dashing use none of it.");
    s.player |= Rows::Switch("Max rupees", &s.p.max_rupees);
    Rows::Note("Your rupees are kept at 9999: what you spend comes back at once. Your save keeps the count.");
}

void Overlay::PageQuit(Edit& s) {
    static constexpr const char* asked[] = {"", "Quit to the launcher?", "Quit the game?", "Restart the game?"};
    if (quit_asked) {
        Rows::Heading(asked[quit_asked]);
        if (Rows::Action(quit_asked == 3 ? "Yes, restart" : "Yes, quit", "What you didn't save is lost")) {
            Act(quit_asked == 1 ? Kind::QuitToLauncher : quit_asked == 2 ? Kind::Quit : Kind::Restart);
            if (quit_asked != 2) SetVisible(false);
            quit_asked = 0;
        }
        if (Rows::Action("Cancel")) quit_asked = 0, Rows::Restart(TabQuit);
        return;
    }
    Rows::Heading("Quit");
    const auto ask = [](int what) { quit_asked = what, Rows::Restart(TabQuit); };
    if (Rows::Action("Resume the game")) SetVisible(false);
    if (Rows::Action("Restart the game")) ask(3);
    if (s.l.quit_to_launcher && Rows::Action("Quit to the launcher")) ask(1);   // (started by a launcher's process: this goes back to it)
    if (Rows::Action("Quit to desktop")) ask(2);
}

// The Report page (launcher.cpp's bug reports section): the repository's bug report form, asked here and sent to GitHub Issues
// with the log of the play session the player chooses. Sending signs them in to GitHub with a code; the log goes up first, and no
// report goes without it.
void Overlay::PageReport(Edit& s) {
    const LauncherSnapshot& l = s.l;
    using Report = LauncherSnapshot::Report;
    if (!l.report_option) {   // no app to sign in with in this build, or no curl: the form on GitHub
        Rows::Heading("Report a problem");
#if defined(__ANDROID__)
        const char* const how = "Bug reports go on GitHub Issues, with the log of the play session where the problem happened. This opens the form in your browser. The logs are in the user folder's logs folder "
                                "(Android/data/io.github.gminustwo.albw/files/user/logs): attach the one from that session.";
#elif defined(__SWITCH__)
        const char* const how = "Bug reports go on GitHub Issues (github.com/gminustwo/albs/issues), with the log of the play session where the problem happened: switch/alinkbetweenscreens/user/logs on the "
                                "SD card, each named by its date and time.";
#else
        const char* const how = "Bug reports go on GitHub Issues, with the log of the play session where the problem happened. This opens the form in your browser and the logs folder: drag the log of that "
                                "session into the form's Session log box.";
#endif
        if (Rows::Action("Open the bug report form")) Act(Kind::LauncherReportWebForm);
        Rows::Note(how);
        Rows::Heading("The sessions' logs");
        if (l.report_logs.empty()) Rows::Line("No logs yet: each start of the game writes one.", M::Dim);
        for (const auto& log : l.report_logs) {
            ImGui::PushID(log.name.c_str());
            Rows::Info(log.when, log.ended_badly ? "Ended early: a crash?" : log.detail, log.ended_badly ? M::Bad : M::Dim);
            ImGui::PopID();
        }
        return;
    }
    if (l.report == Report::SigningIn) {
        Rows::Heading("Sign in to GitHub");
        std::string page = l.report_code_page;
        if (page.rfind("https://", 0) == 0) page.erase(0, 8);
        const std::string about = "Enter this code on GitHub's page, which opened in your browser. On a phone or another computer: open " + page +
                                  " and enter it there.\n\nSign in with your GitHub account (a free one is enough) and allow A Link Between Screens bug reports: it may open issues on A Link Between Screens and "
                                  "make a gist for your log, nothing else. The report goes out under your GitHub name, so you see the replies. " +
                                  (l.active ? "This launcher keeps the sign-in until it closes." : "The game keeps the sign-in until it closes.");
        if (Rows::Action("Your code", l.report_code.empty() ? "..." : l.report_code)) Act(Kind::LauncherReportCopyCode);
        Rows::Note(about + "\n\nChoosing the code copies it.");
        if (Rows::Action("Open the page again")) Act(Kind::LauncherReportCodePage);
        Rows::Note(about);
        if (Rows::Action("Cancel")) Act(Kind::LauncherReportCancel);
        return;
    }
    if (l.report == Report::Sending) {
        Rows::Heading("Sending");
        Rows::Bar("The report", -1.f, l.report_note);
        Rows::Line("The log goes up first, then the issue that links it.", M::Dim);
        return;
    }
    if (l.report == Report::Sent) {
        Rows::Heading("Sent");
        Rows::Line(l.report_note, M::Good);
        if (Rows::Action("Open the issue")) Act(Kind::LauncherReportOpenIssue);
        Rows::Note("On its page you can add screenshots or a clip, and answer questions about it.");
        if (Rows::Action("Write another report")) {
            Act(Kind::LauncherReportNew);
            report_title.fill(0);
            report_what.fill(0);
            report_where.fill(0);
            report_setup.fill(0);
            report_media.fill(0);
            report_own_dump = report_log_checked = false;
            report_log.clear();
        }
        return;
    }

    // Idle, or Failed: the form's fields
    if (l.report == Report::Failed && !l.report_note.empty()) {
        Rows::Line(l.report_note, M::Bad);
        if (Rows::Action("Open the form on GitHub instead")) Act(Kind::LauncherReportWebForm);
    } else {
        Rows::Line(l.report_note, M::Dim);
    }
    Rows::Heading("Session log");
    const LauncherSnapshot::SessionLog* chosen = nullptr;   // by its file name; the newest when none was chosen
    std::vector<std::string> names;
    int at = 0;
    for (const auto& log : l.report_logs) {
        if (log.name == report_log) at = static_cast<int>(names.size());
        names.push_back(log.when);
    }
    if (names.empty()) {
        Rows::Info("The session", "No logs yet");
    } else {
        if (Rows::Choice("The session", &at, names)) report_log = l.report_logs[static_cast<std::size_t>(at)].name;
        chosen = &l.report_logs[static_cast<std::size_t>(at)];
        Rows::Note(chosen->detail + "\n\n" +
                   (l.active ? "Each start of the game writes its own log, named by when it started (the newest 10 are kept). Choose the one from the session where the problem happened, not a later start."
                             : "Each start of the game writes its own log. This session's is first: it goes up as it is now. For a problem in an earlier session, choose that one."));
        if (chosen->ended_badly) Rows::Line(chosen->detail, M::Bad);
    }
#ifndef __ANDROID__
    if (Rows::Action("Open the logs folder")) Act(Kind::LauncherReportLogsFolder);
#endif
    Rows::Heading("The problem");
    Rows::Field("Title", report_title.data(), report_title.size(), "What went wrong, and where");
    Rows::Note("Short. One problem per report, please. It goes on A Link Between Screens' GitHub Issues.");
    Rows::TextBox("What happened?", report_what.data(), report_what.size(), 4);
    Rows::Note("What you saw or heard, and what you expected instead.");
    Rows::TextBox("Where, and how to make it happen", report_where.data(), report_where.size(), 4);
    Rows::Note("The area (or a menu, a cutscene, the launcher) and the moment. Does it happen every time? The steps to get there help a lot.");
    Rows::Heading("If you can");
    Rows::TextBox("Your setup", report_setup.data(), report_setup.size(), 3);
    Rows::Note("Your controller and whether you start the game through Steam, your display and aspect ratio, the frame rate, texture packs or game mods. Your PC, graphics, controllers and settings are in the "
               "log already.");
    Rows::Field("Screenshots or video", report_media.data(), report_media.size(), "Links to them");
    Rows::Note("Or add them on the issue's page once it is sent.");
    Rows::Heading("Before you send it");
    Rows::Switch("I play my own dump", &report_own_dump);
    Rows::Note("I'm playing my own decrypted dump of the game.");
    Rows::Switch("It's the right session's log", &report_log_checked);
    Rows::Note("The log above is from the play session where the problem happened, not from a later start of the game: I checked its date and time.");

    std::vector<const char*> missing;
    if (!chosen) missing.push_back("a log");
    if (!report_title[0]) missing.push_back("a title");
    if (!report_what[0]) missing.push_back("what happened");
    if (!report_where[0]) missing.push_back("where and how");
    if (!report_own_dump || !report_log_checked) missing.push_back("both checks");
    std::string needs;
    for (std::size_t i = 0; i < missing.size(); ++i) needs += (i == 0 ? "" : i + 1 == missing.size() ? " and " : ", ") + std::string(missing[i]);
    Rows::BeginDisabled(!missing.empty());
    if (Rows::Action(l.report_signed_in ? "Send the report" : "Sign in to GitHub and send") && missing.empty() && chosen) {
        std::string fields = chosen->name;
        for (const char* text : {report_title.data(), report_what.data(), report_where.data(), report_setup.data(), report_media.data()}) fields += '\x1f', fields += text;
        Act(Kind::LauncherReportSend, 0, fields);
    }
    Rows::EndDisabled();
    Rows::Note((missing.empty() ? std::string{} : "To send it: " + needs + ".\n\n") +
               "The report and the log go on GitHub, where anyone can read them. The log names no account, and it writes your home folder as ~ or %USERPROFILE%." +
               (l.report_signed_in ? "" : "\n\nGitHub's sign-in page opens with a code to enter: the report then goes out under your GitHub name."));
    if (!missing.empty()) Rows::Line("To send it: " + needs + ".", M::Dim);
}

} // namespace ALBW
