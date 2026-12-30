// Copyright 2026 aLinkBetweenScreens
// Licensed under GPLv2 or any later version
// Refer to the license.txt file included.

// The settings' rows: a list of them on a page, each a label with its value beside it, the selected one's on a gold plate. A
// page calls them in order, each frame: every one draws itself and answers whether its value changed. Up and Down go from row to
// row, Left and Right change the value, A (Enter) chooses; the mouse selects the row under it, and a finger draws the page up
// and down. What Note says of a row shows beside the page while the row is selected (Selected).

#pragma once

#include <functional>
#include <span>
#include <string>
#include <vector>
#include <imgui.h>

namespace ALBW::Rows {

/// This frame's presses, a key's, a pad's button's or its stick's. None while a text field is typed in.
struct Keys {
    bool up = false, down = false, left = false, right = false, accept = false, back = false;
    bool previous = false, next = false;   ///< The page before and after (LB and RB, Q and E, Page Up and Page Down)
    bool raise = false, lower = false;     ///< A mod up or down its list (the pad's left and top face buttons, Home and End)
};
Keys ReadKeys();
/// The keys or a pad were used last, not the mouse or a finger: the selection is theirs.
bool Keyed();
/// The left mouse button or a finger, this frame: pressed (a finger: let go of where it came down).
bool Clicked();
bool Over(ImVec2 a, ImVec2 b);
/// A step of anything easing toward its place: the share of the way left gone in this frame.
float Ease();

struct Page {
    int id;              ///< Each page keeps its selected row and how far down it is
    float k;             ///< The scale: 1 at 720 lines
    ImVec2 a, b;         ///< Where its rows are
    float side = .42f;   ///< The values' share of a row
};
/// `tabs`: whether the selection is on the tab bar above the page (Up from the first row goes there), or null without one.
/// `live`: the keys are this page's (not another part's of the screen, or a binding's being chosen).
void Begin(const Page& page, Keys& keys, bool* tabs, bool live);
void End();
/// The page from its top, its first row selected.
void Restart(int page);

void Heading(const std::string& text);
/// An explanation of the row before it (of the rows that follow, right after a heading), shown beside the page.
void Note(const std::string& text);
/// A line on the page itself: what something did, or what is in the way.
void Line(const std::string& text, unsigned color);
void Info(const std::string& label, const std::string& value, unsigned color = 0);

/// Rows between them can be read but not changed.
void BeginDisabled(bool disabled = true);
void EndDisabled();

bool Switch(const std::string& label, bool* value);
bool Choice(const std::string& label, int* at, std::span<const char* const> names, const unsigned* swatch = nullptr);
bool Choice(const std::string& label, int* at, const std::vector<std::string>& names, const unsigned* swatch = nullptr);
/// `format`: printf's, for an int. `far`: where Left and Right end.
bool Number(const std::string& label, int* value, int low, int high, int step, const char* format);
/// A share shown as a percentage of `whole`.
bool Percent(const std::string& label, float* value, float low, float high, float step = .05f, float whole = 1.f);
/// Something to do: `value` beside it, or an arrow.
bool Action(const std::string& label, const std::string& value = {});
/// A button's or key's binding; `waiting`: for the one to come.
bool Binding(const std::string& label, const std::string& value, bool waiting);
/// Text typed in; `letters`: at most so many characters (0: as the buffer holds).
bool Field(const std::string& label, char* text, std::size_t size, const char* hint, ImGuiInputTextFlags flags = 0, int letters = 0);
/// The next field is typed in at once; the last one was left with Enter.
void TypeNext();
bool Entered();
bool TextBox(const std::string& label, char* text, std::size_t size, int lines);
/// How far something is, 0..1 (below 0: under way).
void Bar(const std::string& label, float part, const std::string& text);
/// Two thin bars under the row above, as wide as its value: how far each goes and a mark on it (0 to 1), and from where on
/// it is colored as a lot.
void Levels(const float level[2], const float mark[2], float lot);
/// A mod or a texture pack: its name over what it is.
struct Moved { bool toggled = false, up = false, down = false; };
Moved Entry(const std::string& name, const std::string& detail, bool* on, bool first, bool last);

/// The selected row, for the board beside the page.
struct Shown { std::string label, note; };
const Shown& Selected();
/// The row just drawn is the selected one.
bool Here();
/// Something changed now: the plate gives a little.
void Pop();

} // namespace ALBW::Rows
