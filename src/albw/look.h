// Copyright 2026 aLinkBetweenScreens
// Licensed under GPLv2 or any later version
// Refer to the license.txt file included.

// What the port's own screens are drawn with (the launcher's start screen, the settings, the cards over the game): their
// lettering, colors, icons and shapes. The start screen is set in Inter on near-black, the settings in the game's own
// lettering (game_font.h) on its item boards' wood, with the green of Link's tunic and gold.

#pragma once

#include <string>
#include <vector>
#include <imgui.h>

namespace ALBW::Look {

enum class Face { Game, Regular, SemiBold, Bold };   ///< Game: the game's own lettering (Inter until it was read)

/// The settings' colors.
namespace Menu {
constexpr unsigned Bar = 0x3E8E3A, Mark = 0x59AD4C, Green = 0x3B8A37, GreenDark = 0x2C6A2C;
constexpr unsigned Yellow = 0xFFD45C, YellowLow = 0xE9A92E;
constexpr unsigned Backdrop = 0x170D06, Row = 0x4B2F1A, RowHot = 0x5E3D22, RowValue = 0x2F1C0F, Line = 0x8C6538, Card = 0x2A190D;
constexpr unsigned Ink = 0x3A1F08, White = 0xFFF8E8, Dim = 0xD9C298, Cream = 0xFFF3D2, Bad = 0xFF9A7C, Good = 0x9BE08A;
} // namespace Menu
/// The start screen's.
namespace Start {
constexpr unsigned Back = 0x101216, Surface = 0x1A1D23, SurfaceHigh = 0x23272F, Border = 0x2D323B;
constexpr unsigned Text = 0xEDEFF2, TextDim = 0x9CA4B0, TextFaint = 0x6E7582;
constexpr unsigned Accent = 0x35893A, AccentHigh = 0x43A047, Gold = 0xF4BE45, Good = 0x4CC366, Bad = 0xF96158;
} // namespace Start

/// How much of everything shows (a screen that fades in): C multiplies by it.
extern float shown;
ImU32 C(unsigned rgb, float alpha = 1.f);

/// The fonts made for text `row` pixels high (the settings' rows; ImGui's own widgets take it too), and with `start` for a
/// start screen of that scale. Between two frames; the backend then sends the atlas.
void LoadFonts(float row, float start);
/// Another font of the game's was read since LoadFonts.
bool FontsOld();

ImVec2 Measure(Face face, float px, const std::string& text);
void Text(ImDrawList* draw, Face face, float px, ImVec2 at, ImU32 color, const std::string& text);
void TextCentered(ImDrawList* draw, Face face, float px, float x, float y, ImU32 color, const std::string& text);
/// `text`, cut to `width` with an ellipsis where it is longer.
std::string Fit(Face face, float px, const std::string& text, float width);
/// The size at which the text fits the width, down to three fifths of px (Fit cuts what is still too long)
float FitSize(Face face, float px, const std::string& text, float width);
/// `text` in lines at most `width` wide (its own line breaks kept).
std::vector<std::string> Wrap(Face face, float px, const std::string& text, float width);
/// The ImFont used for text of this height.
ImFont* FontFor(Face face, float px);

enum class Icon { None, Play, Gear, Close, Folder, Box, Check, Star, Heart, Download, Discord, Back, Flag, Chip };
void DrawIcon(ImDrawList* draw, Icon icon, ImVec2 center, float size, ImU32 color);
/// The program's icon: a beveled triangle of gold in a box of `size`, its top left at `at`.
void Triangle(ImDrawList* draw, ImVec2 at, float size);
/// A round glow, fading to nothing at `radius`.
void Glow(ImDrawList* draw, ImVec2 center, float radius, unsigned rgb, float alpha);
/// The gold plate under what is selected, rimmed in ink and cream.
void Plate(ImDrawList* draw, ImVec2 a, ImVec2 b, float round, float k, float alpha = 1.f);
/// A board as the game's own menus have them: `head`, a green edge at its top.
void Board(ImDrawList* draw, ImVec2 a, ImVec2 b, float k, bool head = true);
/// A key's or button's cap with its name, `height` high. Its width (`shows` false: that alone).
float Cap(ImDrawList* draw, ImVec2 at, float height, const std::string& name, bool shows = true);
void Arrow(ImDrawList* draw, ImVec2 center, float size, int dir, ImU32 color);
/// A strip of the tab bar's green with its faint Triforces, from `a` to `b`.
void GreenStrip(ImDrawList* draw, ImVec2 a, ImVec2 b, float k);

} // namespace ALBW::Look
