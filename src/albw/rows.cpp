// Copyright 2026 aLinkBetweenScreens
// Licensed under GPLv2 or any later version
// Refer to the license.txt file included.

#include "albw/rows.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <map>
#include <vector>
#include <imgui_internal.h>
#include "albw/button_glyphs.h"
#include "albw/look.h"

namespace ALBW::Rows {
namespace {

using Look::C;
using Look::Face;
namespace M = Look::Menu;

struct Known { ImGuiID id; float top, y, h; };   // top: its heading's, where it has one right above it
struct Memory {
    ImGuiID chosen = 0;
    int at = 0;            // the chosen one's place in the list, for when it goes
    float scroll = 0.f, want = 0.f, total = 0.f;
    std::vector<Known> rows;
};
std::map<int, Memory> pages;

Page page;
Memory* mem = nullptr;
Keys* keys = nullptr;
bool* tabs = nullptr;
bool live = true, lit = false, bring = false;
std::vector<Known> rows;       // this frame's
float cursor_y = 0.f, heading_top = -1.f;
int disabled = 0;              // how many of the BeginDisabled around are on
std::vector<bool> off_stack;
Shown shown_row, next_shown;
std::string section_note;
bool row_here = false, row_since_heading = false;
double popped = -1.0;
bool type_next = false, entered = false;

bool keyed = true, dragging = false;
ImVec2 pressed_at{};
bool clicked = false;

// the plate, easing from row to row (in the page's own coordinates)
struct { int page = -1; float y = 0.f, h = 0.f, shown = 0.f, to_y = 0.f, to_h = 0.f, to_x = 0.f, x = 0.f; bool set = false; } plate;

constexpr float RowH = 38.f, Gap = 7.f, LabelPx = 25.f, ValuePx = 23.f, Pad = 18.f, Round = 7.f;
enum Layer { Boxes, Under, Words_ };   // (the plate goes between the boxes and what they say)

ImDrawList* Draw() { return ImGui::GetWindowDrawList(); }
bool Touch() { return ButtonGlyphs::device.load() == ButtonGlyphs::TouchScreen; }

struct Row {
    ImGuiID id = 0;
    bool seen = false, here = false, over = false, press = false, enabled = true;
    int step = 0;
    float x = 0.f, y = 0.f, x1 = 0.f, y1 = 0.f, vx = 0.f, cy = 0.f, dim = 1.f;
};

// text that shrinks a little before it is cut
void Words(Face face, float px, ImVec2 at, float width, ImU32 color, const std::string& text, bool centered) {
    const float size = Look::FitSize(face, px, text, width);
    const std::string t = Look::Fit(face, size, text, width);
    Look::Text(Draw(), face, size, {centered ? at.x + (width - Look::Measure(face, size, t).x) * .5f : at.x, at.y - size * .5f}, color, t);
}

Row Put(const std::string& label, float height, float side, bool selectable = true) {
    const float k = page.k;
    Row r;
    r.id = ImGui::GetCurrentWindow()->GetID((label + "##row").c_str());
    r.enabled = disabled == 0;
    r.dim = r.enabled ? 1.f : .45f;
    r.x = page.a.x;
    r.x1 = page.b.x;
    r.y = std::floor(page.a.y + cursor_y - mem->scroll);
    r.y1 = r.y + height;
    r.vx = r.x1 - std::floor((r.x1 - r.x) * side);
    r.cy = (r.y + r.y1) * .5f;
    if (selectable) {
        if (!mem->chosen) mem->chosen = r.id;
        rows.push_back({r.id, heading_top >= 0.f ? heading_top : cursor_y, cursor_y, height});
        r.over = Over({r.x, std::max(r.y, page.a.y)}, {r.x1, std::min(r.y1, page.b.y)}) && live;
        const ImGuiIO& io = ImGui::GetIO();
        if (r.over && !dragging && (clicked || (!Touch() && (io.MouseDelta.x != 0.f || io.MouseDelta.y != 0.f)))) {
            mem->chosen = r.id;
            keyed = false;
            if (tabs) *tabs = false;
            lit = true;
        }
        r.here = lit && mem->chosen == r.id;
        if (r.here) {
            plate.to_y = cursor_y;
            plate.to_h = height;
            plate.to_x = r.vx;
            plate.set = true;
            if (live && keys->accept) r.press = r.enabled, keys->accept = false;
            if (live && keys->left) r.step = -1;
            if (live && keys->right) r.step = 1;
        }
        if (r.over && clicked) {
            r.press = true;
            if (io.MousePos.x >= r.vx) r.step = io.MousePos.x < r.vx + (r.x1 - r.vx) * .36f ? -1 : 1;
        }
        if (!r.enabled) r.press = false, r.step = 0;
    }
    heading_top = -1.f;
    row_here = r.here;
    row_since_heading = true;
    if (r.here) next_shown = {label, section_note};
    cursor_y += height + Gap * k;
    r.seen = r.y1 >= page.a.y - 4.f * k && r.y <= page.b.y + 4.f * k;
    if (r.seen) {
        ImDrawList* const d = Draw();
        const float line = std::max(1.f, 1.3f * k), round = Round * k;
        d->ChannelsSetCurrent(Boxes);
        d->AddRectFilled({r.x, r.y}, {r.x1, r.y1}, C(r.over && !r.here ? M::RowHot : M::Row, r.dim * .97f), round);
        if (side > 0.f) {
            d->AddRectFilled({r.vx, r.y}, {r.x1, r.y1}, C(M::RowValue, r.dim), round, ImDrawFlags_RoundCornersRight);
            d->AddLine({r.vx, r.y + 1.f}, {r.vx, r.y1 - 1.f}, C(M::Line, .8f * r.dim), std::max(1.f, k));
        }
        d->AddRect({r.x, r.y}, {r.x1, r.y1}, C(M::Line, r.dim), round, 0, line);
        d->ChannelsSetCurrent(Words_);
    }
    return r;
}

void Name(const Row& r, const std::string& label, float room = 0.f) {
    if (!r.seen) return;
    const float k = page.k;
    if (r.here) Draw()->AddCircleFilled({r.x + 10.f * k, r.cy}, 4.f * k, C(M::Yellow, r.dim), 12);
    Words(Face::Game, LabelPx * k, {r.x + Pad * k, r.cy}, r.vx - r.x - (Pad + 10.f) * k - room, C(M::White, r.dim), label, false);
}
ImU32 ValueColor(const Row& r) { return r.here ? C(M::Ink, r.dim) : C(M::White, r.dim); }
void Value(const Row& r, const std::string& text, ImU32 color, float margin) {
    if (r.seen) Words(Face::Game, ValuePx * page.k, {r.vx + margin, r.cy}, r.x1 - r.vx - margin * 2.f, color, text, true);
}
void Arrows(const Row& r) {
    if (!r.seen) return;
    const float k = page.k;
    const ImU32 color = r.here ? C(M::Ink, r.dim) : C(M::White, .8f * r.dim);
    Look::Arrow(Draw(), {r.vx + 14.f * k, r.cy}, 6.f * k, -1, color);
    Look::Arrow(Draw(), {r.x1 - 14.f * k, r.cy}, 6.f * k, 1, color);
}
void Halves(const Row& r, bool on) {
    if (!r.seen) return;
    const float k = page.k, half = (r.x1 - r.vx) * .5f;
    for (int s = 0; s < 2; s++) {
        const ImVec2 a{r.vx + half * static_cast<float>(s) + 4.f * k, r.y + 4.f * k}, b{r.vx + half * static_cast<float>(s + 1) - 4.f * k, r.y1 - 4.f * k};
        const bool chosen = on == (s == 1);
        if (chosen) Draw()->AddRectFilled(a, b, C(r.here ? M::Green : M::GreenDark, r.dim), 5.f * k);
        Words(Face::Game, ValuePx * k, {a.x, r.cy}, b.x - a.x, chosen ? C(M::White, r.dim) : r.here ? C(M::Ink, .55f * r.dim) : C(M::Dim, .8f * r.dim), s ? "On" : "Off", true);
    }
}

bool Typing() {
    const ImGuiContext& g = *ImGui::GetCurrentContext();
    return g.ActiveId && g.InputTextState.ID == g.ActiveId;
}

} // namespace

bool Keyed() { return keyed; }
bool Clicked() { return clicked; }
bool Over(ImVec2 a, ImVec2 b) {
    const ImVec2 m = ImGui::GetIO().MousePos;
    return m.x >= a.x && m.x < b.x && m.y >= a.y && m.y < b.y;
}
float Ease() { return 1.f - std::exp(-ImGui::GetIO().DeltaTime * 20.f); }
const Shown& Selected() { return shown_row; }
bool Here() { return row_here; }
void Pop() { popped = ImGui::GetTime(); }
void TypeNext() { type_next = true; }
bool Entered() { return entered; }
void Restart(int id) { pages[id] = {}; }

Keys ReadKeys() {
    // the mouse, or a finger: its press counts where it is let go of, unless it drew the page along
    const ImGuiIO& io = ImGui::GetIO();
    if (Touch()) {
        if (io.MouseClicked[0]) pressed_at = io.MousePos, dragging = false;
        if (io.MouseDown[0] && std::fabs(io.MousePos.y - pressed_at.y) > io.DisplaySize.y * .015f) dragging = true;
        clicked = io.MouseReleased[0] && !dragging;
        if (!io.MouseDown[0] && !io.MouseReleased[0]) dragging = false;
    } else {
        clicked = io.MouseClicked[0];
        dragging = false;
    }
    if (clicked) keyed = false;

    Keys k;
    const auto pressed = [](std::initializer_list<ImGuiKey> all, bool repeat) {
        return std::any_of(all.begin(), all.end(), [&](ImGuiKey key) { return ImGui::IsKeyPressed(key, repeat); });
    };
    if (Typing()) {   // the keyboard is the field's; a pad's directions and its back button leave it
        if (pressed({ImGuiKey_GamepadDpadUp, ImGuiKey_GamepadDpadDown, ImGuiKey_GamepadFaceDown}, false)) ImGui::ClearActiveID();
        return k;
    }
    k.up = pressed({ImGuiKey_UpArrow, ImGuiKey_GamepadDpadUp, ImGuiKey_GamepadLStickUp}, true);
    k.down = pressed({ImGuiKey_DownArrow, ImGuiKey_GamepadDpadDown, ImGuiKey_GamepadLStickDown}, true);
    k.left = pressed({ImGuiKey_LeftArrow, ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadLStickLeft}, true);
    k.right = pressed({ImGuiKey_RightArrow, ImGuiKey_GamepadDpadRight, ImGuiKey_GamepadLStickRight}, true);
    k.accept = pressed({ImGuiKey_Enter, ImGuiKey_KeypadEnter, ImGuiKey_Space, ImGuiKey_GamepadFaceRight}, false);
    k.back = pressed({ImGuiKey_Escape, ImGuiKey_GamepadFaceDown}, false);
    k.previous = pressed({ImGuiKey_GamepadL1, ImGuiKey_PageUp, ImGuiKey_Q}, false);
    k.next = pressed({ImGuiKey_GamepadR1, ImGuiKey_PageDown, ImGuiKey_E}, false);
    k.raise = pressed({ImGuiKey_GamepadFaceLeft, ImGuiKey_Home}, false);
    k.lower = pressed({ImGuiKey_GamepadFaceUp, ImGuiKey_End}, false);
    if (k.up || k.down || k.left || k.right || k.accept || k.previous || k.next) keyed = true;
    return k;
}

void Begin(const Page& p, Keys& pressed, bool* on_tabs, bool is_live) {
    page = p;
    keys = &pressed;
    tabs = on_tabs;
    live = is_live;
    mem = &pages[p.id];
    rows.clear();
    cursor_y = 0.f;
    heading_top = -1.f;
    disabled = 0;
    off_stack.clear();
    next_shown = {};
    section_note.clear();
    row_here = row_since_heading = false;
    plate.set = false;
    const auto& known = mem->rows;
    const int count = static_cast<int>(known.size());
    int at = -1;
    for (int i = 0; i < count; i++) if (known[static_cast<std::size_t>(i)].id == mem->chosen) at = i;
    const auto choose = [&](int i) {
        mem->chosen = known[static_cast<std::size_t>(i)].id;
        mem->at = at = i;
        bring = true;
    };
    if (count && at < 0) choose(std::min(mem->at, count - 1));   // (its row went)
    if (at >= 0) mem->at = at;
    if (live && count) {
        if (tabs && *tabs && (keys->down || keys->accept)) {
            *tabs = false;
            choose(0);
            keys->down = keys->accept = false;
        } else if (!tabs || !*tabs) {
            if (keys->up) {
                if (at > 0) choose(at - 1);
                else if (tabs) *tabs = true, bring = true;
            } else if (keys->down && at + 1 < count) {
                choose(at + 1);
            }
        }
    }
    lit = !tabs || !*tabs;
    // the page follows the selection, the wheel and a finger
    const float height = page.b.y - page.a.y, k = page.k;
    if (bring && at >= 0) {
        const Known& r = known[static_cast<std::size_t>(at)];
        const float top = at == 0 ? 0.f : r.top - 4.f * k, bottom = at + 1 == count ? mem->total : r.y + r.h + 4.f * k;
        if (bottom - mem->want > height) mem->want = bottom - height;
        if (top < mem->want) mem->want = top;
    }
    bring = false;
    const ImGuiIO& io = ImGui::GetIO();
    const bool inside = Over({page.a.x - 20.f * k, page.a.y}, page.b);
    if (io.MouseWheel != 0.f && inside) mem->want -= io.MouseWheel * (RowH + Gap) * 2.f * k;
    if (dragging && io.MouseDown[0]) mem->want -= io.MouseDelta.y;
    mem->want = std::clamp(mem->want, 0.f, std::max(0.f, mem->total - height));
    mem->scroll += (mem->want - mem->scroll) * (dragging ? 1.f : Ease());
    if (std::fabs(mem->want - mem->scroll) < .5f) mem->scroll = mem->want;

    ImGui::PushClipRect({page.a.x - 20.f * k, page.a.y - 4.f * k}, {page.b.x + 8.f * k, page.b.y + 4.f * k}, true);
    Draw()->ChannelsSplit(3);
    Draw()->ChannelsSetCurrent(Words_);
}

void End() {
    ImDrawList* const d = Draw();
    const float k = page.k;
    // the selection, under the words
    d->ChannelsSetCurrent(Under);
    if (plate.set) {
        if (plate.page != page.id || plate.shown < .02f) plate.y = plate.to_y, plate.h = plate.to_h, plate.x = plate.to_x;
        plate.page = page.id;
        plate.y += (plate.to_y - plate.y) * Ease();
        plate.h += (plate.to_h - plate.h) * Ease();
        plate.x += (plate.to_x - plate.x) * Ease();
    } else if (plate.page != page.id) {
        plate.shown = 0.f;
    }
    plate.shown += ((plate.set ? 1.f : 0.f) - plate.shown) * Ease();
    if (plate.shown > .02f) {
        const float y = std::floor(page.a.y + plate.y - mem->scroll), x1 = page.b.x;
        d->AddRectFilled({page.a.x, y}, {plate.x, y + plate.h}, C(M::Green, plate.shown), Round * k, ImDrawFlags_RoundCornersLeft);
        const float t = static_cast<float>(std::clamp((ImGui::GetTime() - popped) / .14, 0.0, 1.0)), pop = popped < 0.0 ? 1.f : 1.f + .05f * (1.f - t) * (1.f - t);
        const ImVec2 c{(plate.x + x1) * .5f, y + plate.h * .5f}, half{(x1 - plate.x) * .5f * pop, plate.h * .5f * pop};
        Look::Plate(d, {c.x - half.x, c.y - half.y}, {c.x + half.x, c.y + half.y}, Round * k, k, plate.shown);
    }
    d->ChannelsMerge();
    ImGui::PopClipRect();
    mem->total = std::max(0.f, cursor_y - Gap * k);
    mem->rows = rows;
    // how far down the page is, at the rows' left
    const float height = page.b.y - page.a.y;
    if (mem->total > height + 1.f) {
        const float x = page.a.x - 14.f * k, top = page.a.y + 4.f * k, length = height - 8.f * k, part = height / mem->total;
        const float at = top + length * (1.f - part) * mem->scroll / (mem->total - height);
        d->AddRectFilled({x, top}, {x + 3.f * k, top + length}, C(M::Line, .5f), 2.f * k);
        d->AddRectFilled({x, at}, {x + 3.f * k, at + length * part}, C(M::Yellow), 2.f * k);
    }
    shown_row = next_shown;
}

void Heading(const std::string& text) {
    const float k = page.k, px = LabelPx * k;
    if (cursor_y > 0.f) cursor_y += 13.f * k;
    const float y = std::floor(page.a.y + cursor_y - mem->scroll), w = Look::Measure(Face::Game, px, text).x;
    Look::Text(Draw(), Face::Game, px, {page.a.x + 4.f * k, y}, C(M::Yellow), text);
    if (const float from = page.a.x + 18.f * k + w; from < page.b.x)
        Draw()->AddLine({from, y + px * .55f}, {page.b.x, y + px * .55f}, C(M::Line, .7f), std::max(1.f, 1.2f * k));
    heading_top = cursor_y;
    cursor_y += px + Gap * k;
    section_note.clear();
    row_here = row_since_heading = false;
}

void Note(const std::string& text) {
    if (text.empty()) return;
    if (!row_since_heading) {
        section_note += (section_note.empty() ? "" : "\n\n") + text;
        return;
    }
    if (!row_here) return;
    if (next_shown.note == section_note) next_shown.note.clear();
    next_shown.note += (next_shown.note.empty() ? "" : "\n\n") + text;
}

void Line(const std::string& text, unsigned color) {
    if (text.empty()) return;
    const float k = page.k, px = 21.f * k;
    for (const std::string& line : Look::Wrap(Face::Game, px, text, page.b.x - page.a.x - 12.f * k)) {
        Look::Text(Draw(), Face::Game, px, {page.a.x + 6.f * k, std::floor(page.a.y + cursor_y - mem->scroll)}, C(color), line);
        cursor_y += px * 1.12f;
    }
    cursor_y += Gap * k;
}

void Info(const std::string& label, const std::string& value, unsigned color) {
    const Row r = Put(label, RowH * page.k, page.side, false);
    Name(r, label);
    Value(r, value, C(color ? color : M::Dim, r.dim), 14.f * page.k);
}

void BeginDisabled(bool off) {
    off_stack.push_back(off);
    disabled += off ? 1 : 0;
}
void EndDisabled() {
    if (off_stack.empty()) return;
    disabled -= off_stack.back() ? 1 : 0;
    off_stack.pop_back();
}

bool Switch(const std::string& label, bool* value) {
    const Row r = Put(label, RowH * page.k, page.side);
    const bool was = *value;
    if (r.step) *value = r.over && clicked ? ImGui::GetIO().MousePos.x >= (r.vx + r.x1) * .5f : r.step > 0;
    else if (r.press) *value = !*value;
    Name(r, label);
    Halves(r, *value);
    if (*value != was) Pop();
    return *value != was;
}

static bool ChoiceOf(const std::string& label, int* at, int count, const std::function<std::string(int)>& name, const unsigned* swatch) {
    const Row r = Put(label, RowH * page.k, page.side);
    const int was = *at, step = r.step ? r.step : r.press ? 1 : 0;
    if (step && count > 0) *at = (std::clamp(*at, -1, count - 1) + step + count) % count;
    Name(r, label);
    Arrows(r);
    const float k = page.k;
    Value(r, name(*at), ValueColor(r), (swatch ? 62.f : 28.f) * k);
    if (swatch && r.seen) {
        const ImVec2 a{r.vx + 30.f * k, r.y + 9.f * k}, b{a.x + 26.f * k, r.y1 - 9.f * k};
        Draw()->AddRectFilled(a, b, C(*swatch, r.dim), 4.f * k);
        Draw()->AddRect(a, b, C(M::Ink, .8f * r.dim), 4.f * k, 0, std::max(1.f, 1.5f * k));
    }
    if (*at != was) Pop();
    return *at != was;
}
bool Choice(const std::string& label, int* at, std::span<const char* const> names, const unsigned* swatch) {
    return ChoiceOf(label, at, static_cast<int>(names.size()), [&](int i) { return std::string(i >= 0 && i < static_cast<int>(names.size()) ? names[static_cast<std::size_t>(i)] : "Custom"); }, swatch);
}
bool Choice(const std::string& label, int* at, const std::vector<std::string>& names, const unsigned* swatch) {
    return ChoiceOf(label, at, static_cast<int>(names.size()), [&](int i) { return i >= 0 && i < static_cast<int>(names.size()) ? names[static_cast<std::size_t>(i)] : std::string("Custom"); }, swatch);
}

bool Number(const std::string& label, int* value, int low, int high, int step, const char* format) {
    Row r = Put(label, RowH * page.k, page.side);
    const ImGuiIO& io = ImGui::GetIO();
    // (the mouse held on an arrow goes on)
    if (!r.step && r.enabled && r.over && !Touch() && io.MousePos.x >= r.vx && ImGui::IsMouseClicked(0, true)) r.step = io.MousePos.x < r.vx + (r.x1 - r.vx) * .36f ? -1 : 1;
    const int was = *value;
    if (r.step) {   // to the next whole step
        const int from = *value - low;
        *value = std::clamp(low + (r.step > 0 ? (from / step + 1) * step : ((from + step - 1) / step - 1) * step), low, high);
    }
    Name(r, label);
    Arrows(r);
    char text[64];
    std::snprintf(text, sizeof text, format, *value);
    Value(r, text, ValueColor(r), 28.f * page.k);
    if (r.seen && high > low) {   // how far along it is
        const float k = page.k, x0 = r.vx + 28.f * k, x1 = r.x1 - 28.f * k, y = r.y1 - 6.f * k, part = std::clamp(static_cast<float>(*value - low) / static_cast<float>(high - low), 0.f, 1.f);
        Draw()->AddRectFilled({x0, y}, {x1, y + 2.f * k}, r.here ? C(M::Ink, .25f) : C(M::Line, .45f * r.dim), k);
        Draw()->AddRectFilled({x0, y}, {x0 + (x1 - x0) * part, y + 2.f * k}, r.here ? C(M::Green) : C(M::YellowLow, .9f * r.dim), k);
    }
    if (*value != was) Pop();
    return *value != was;
}

bool Percent(const std::string& label, float* value, float low, float high, float step, float whole) {
    const auto hundred = [&](float v) { return static_cast<int>(std::lround(v / whole * 100.f)); };
    int v = hundred(*value);
    if (!Number(label, &v, hundred(low), hundred(high), std::max(1, static_cast<int>(std::lround(step * 100.f))), "%d%%")) return false;
    *value = std::clamp(static_cast<float>(v) / 100.f * whole, low, high);
    return true;
}

bool Action(const std::string& label, const std::string& value) {
    const Row r = Put(label, RowH * page.k, page.side);
    Name(r, label);
    if (!value.empty()) Value(r, value, r.here ? C(M::Ink, r.dim) : C(M::Dim, r.dim), 24.f * page.k);
    if (r.seen) Look::Arrow(Draw(), {r.x1 - 14.f * page.k, r.cy}, 6.f * page.k, 1, r.here ? C(M::Ink, r.dim) : C(M::White, .8f * r.dim));
    if (r.press) Pop();
    return r.press;
}

bool Binding(const std::string& label, const std::string& value, bool waiting) {
    const Row r = Put(label, RowH * page.k, page.side);
    Name(r, label);
    const float k = page.k;
    if (waiting && r.seen) Draw()->AddRectFilled({r.vx + 4.f * k, r.y + 4.f * k}, {r.x1 - 4.f * k, r.y1 - 4.f * k}, C(M::Green), 5.f * k);
    Value(r, value, waiting ? C(M::White) : ValueColor(r), 12.f * k);
    return r.press;
}

// The field of a text row: ImGui's, without its frame. What was typed stays when it is left (Escape puts back what it held before,
// which would throw a written report away).
static bool Typed(const Row& r, char* text, std::size_t size, const char* hint, ImGuiInputTextFlags flags, int letters, float lines) {
    static std::string kept;
    static ImGuiID kept_id = 0;
    static int most = 0;
    const float k = page.k, line = ImGui::GetFontSize();
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {0.f, 0.f});
    for (const ImGuiCol c : {ImGuiCol_FrameBg, ImGuiCol_FrameBgHovered, ImGuiCol_FrameBgActive, ImGuiCol_ChildBg}) ImGui::PushStyleColor(c, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_Text, r.here ? C(M::Ink) : C(M::White, r.dim));
    ImGui::PushStyleColor(ImGuiCol_TextDisabled, r.here ? C(M::Ink, .55f) : C(M::Dim, .7f * r.dim));
    ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, C(M::Green, .45f));
    const float width = r.x1 - r.vx - 24.f * k;
    bool changed = false;
    ImGui::PushID(static_cast<int>(r.id));
    if (lines > 1.f) {
        ImGui::SetCursorScreenPos({r.vx + 12.f * k, r.y + 7.f * k});
        changed = ImGui::InputTextMultiline("##text", text, size, {width, r.y1 - r.y - 14.f * k}, flags);
    } else {
        ImGui::SetCursorScreenPos({r.vx + 12.f * k, std::floor(r.cy - line * .5f)});
        ImGui::SetNextItemWidth(width);
        if (letters > 0) {
            // (letters, as the game counts them: an accented one or a kana takes two or three bytes)
            most = letters;
            const auto fit = [](ImGuiInputTextCallbackData* data) {
                for (int at = 0, n = 0; at < data->BufTextLen; at++)
                    if ((data->Buf[at] & 0xC0) != 0x80 && ++n > most) {
                        data->DeleteChars(at, data->BufTextLen - at);
                        break;
                    }
                return 0;
            };
            changed = ImGui::InputTextWithHint("##text", hint, text, size, flags | ImGuiInputTextFlags_CallbackEdit, fit);
        } else {
            changed = ImGui::InputTextWithHint("##text", hint, text, size, flags);
        }
    }
    const ImGuiID id = ImGui::GetItemID();
    entered = ImGui::IsItemDeactivated() && (ImGui::IsKeyPressed(ImGuiKey_Enter, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false));
    if (ImGui::IsItemActive()) {
        kept = text;
        kept_id = id;
    } else if (kept_id == id && ImGui::IsItemDeactivated()) {
        if (kept != text) std::snprintf(text, size, "%s", kept.c_str()), changed = true;
        kept_id = 0;
    }
    // opened by a click anywhere on the row: ImGui takes no focus request while the button is down beside the text itself, so
    // it is asked for until the field is open
    static ImGuiID wanted = 0;
    if (r.press || type_next) wanted = r.id;
    else if (wanted == r.id && !r.here) wanted = 0;
    type_next = false;
    if (wanted == r.id) {
        if (ImGui::IsItemActive()) wanted = 0;
        else if (!ImGui::IsMouseDown(ImGuiMouseButton_Left)) ImGui::SetKeyboardFocusHere(-1);
    }
    ImGui::PopID();
    ImGui::PopStyleColor(7);
    ImGui::PopStyleVar();
    return changed;
}

bool Field(const std::string& label, char* text, std::size_t size, const char* hint, ImGuiInputTextFlags flags, int letters) {
    const Row r = Put(label, RowH * page.k, page.side);
    Name(r, label);
    return Typed(r, text, size, hint, flags, letters, 1.f);
}

bool TextBox(const std::string& label, char* text, std::size_t size, int lines) {
    const float k = page.k;
    const Row r = Put(label, static_cast<float>(lines) * ImGui::GetFontSize() + 14.f * k, .62f);
    if (r.seen) {
        if (r.here) Draw()->AddCircleFilled({r.x + 10.f * k, r.y + RowH * .5f * k}, 4.f * k, C(M::Yellow), 12);
        float y = r.y + 7.f * k;
        for (const std::string& line : Look::Wrap(Face::Game, LabelPx * k, label, r.vx - r.x - (Pad + 10.f) * k)) {
            Look::Text(Draw(), Face::Game, LabelPx * k, {r.x + Pad * k, y}, C(M::White, r.dim), line);
            y += LabelPx * k;
        }
    }
    return Typed(r, text, size, "", 0, 0, static_cast<float>(lines));
}

void Levels(const float level[2], const float mark[2], float lot) {
    const float k = page.k, wide = page.b.x - page.a.x, x0 = page.b.x - std::floor(wide * page.side) + 14.f * k, x1 = page.b.x - 14.f * k, bar = 5.f * k, gap = 3.f * k;
    const float y0 = std::floor(page.a.y + cursor_y - mem->scroll) - 2.f * k;
    for (int c = 0; c < 2; ++c) {
        const float y = y0 + static_cast<float>(c) * (bar + gap), to = x0 + (x1 - x0) * level[c], split = x0 + (x1 - x0) * lot;
        Draw()->AddRectFilled({x0, y}, {x1, y + bar}, C(M::RowValue), bar * .5f);
        if (to > x0 + 1.f) Draw()->AddRectFilled({x0, y}, {std::min(to, split), y + bar}, C(M::Mark), bar * .5f);
        if (to > split) Draw()->AddRectFilled({split, y}, {to, y + bar}, C(M::YellowLow), bar * .5f);
        if (mark[c] > 0.f) {
            const float mx = x0 + (x1 - x0) * mark[c], half = std::max(1.f, 1.3f * k);
            Draw()->AddRectFilled({mx - half, y}, {mx + half, y + bar}, C(mark[c] >= lot ? M::Yellow : M::White));
        }
    }
    cursor_y += bar * 2.f + gap + Gap * k;
}
void Bar(const std::string& label, float part, const std::string& text) {
    const float k = page.k;
    const Row r = Put(label, RowH * k, page.side, false);
    Name(r, label);
    if (!r.seen) return;
    const float x0 = r.vx + 4.f * k, x1 = r.x1 - 4.f * k, y0 = r.y + 4.f * k, y1 = r.y1 - 4.f * k, w = x1 - x0;
    if (part >= 0.f) {
        Draw()->AddRectFilled({x0, y0}, {x0 + std::max(10.f * k, w * std::min(part, 1.f)), y1}, C(M::Green), 5.f * k);
    } else {   // under way: a stretch of it going along
        const float t = static_cast<float>(std::fmod(ImGui::GetTime() * .7, 1.0)) * 1.4f - .2f;
        Draw()->PushClipRect({x0, y0}, {x1, y1}, true);
        Draw()->AddRectFilled({x0 + w * (t - .15f), y0}, {x0 + w * (t + .15f), y1}, C(M::Green), 5.f * k);
        Draw()->PopClipRect();
    }
    Value(r, text, C(M::White), 12.f * k);
}

Moved Entry(const std::string& name, const std::string& detail, bool* on, bool first, bool last) {
    const float k = page.k;
    const float room = (page.b.x - page.a.x) * (1.f - page.side * .72f) - 70.f * k;
    const std::vector<std::string> lines = detail.empty() ? std::vector<std::string>{} : Look::Wrap(Face::Game, 19.f * k, detail, room);
    Row r = Put(name, (38.f + 21.f * static_cast<float>(lines.size())) * k, page.side * .72f);
    Moved m;
    // the arrows that move it, for the mouse and a finger; the pad and the keyboard have a button each
    const float ax = r.vx - 20.f * k;
    const auto arrow = [&](float y, bool up, bool can) {
        const bool over = r.over && can && Over({ax - 14.f * k, y - 11.f * k}, {ax + 14.f * k, y + 11.f * k});
        if (r.seen) {
            const float s = 6.f * k, d = up ? -1.f : 1.f;
            const ImVec2 tip{ax, y + d * s}, p{ax - s, y - d * s * .6f}, q{ax + s, y - d * s * .6f};
            const ImU32 color = C(over ? M::Yellow : M::White, can ? .9f : .25f);
            if (up) Draw()->AddTriangleFilled(tip, q, p, color);
            else Draw()->AddTriangleFilled(tip, p, q, color);
        }
        return over && clicked;
    };
    const float mid = 11.f * k;
    m.up = arrow(r.cy - mid, true, !first) || (r.here && live && keys->raise && !first);
    m.down = arrow(r.cy + mid, false, !last) || (r.here && live && keys->lower && !last);
    if (m.up || m.down) {
        r.press = false;
        r.step = 0;
        bring = true;
    }
    const bool was = *on;
    if (r.step) *on = r.over && clicked ? ImGui::GetIO().MousePos.x >= (r.vx + r.x1) * .5f : r.step > 0;
    else if (r.press) *on = !*on;
    m.toggled = *on != was;
    if (m.toggled) Pop();
    if (r.seen) {
        if (r.here) Draw()->AddCircleFilled({r.x + 10.f * k, r.y + 19.f * k}, 4.f * k, C(M::Yellow), 12);
        Words(Face::Game, LabelPx * k, {r.x + Pad * k, r.y + 19.f * k}, room, C(M::White), name, false);
        float y = r.y + 34.f * k;
        for (const std::string& line : lines) {
            Look::Text(Draw(), Face::Game, 19.f * k, {r.x + Pad * k, y}, C(r.here ? M::White : M::Dim), line);
            y += 21.f * k;
        }
    }
    Halves(r, *on);
    return m;
}

} // namespace ALBW::Rows
