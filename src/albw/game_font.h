// Copyright 2026 aLinkBetweenScreens
// Licensed under GPLv2 or any later version
// Refer to the license.txt file included.

// The game's own lettering (its message font), read from the player's game file for the settings (look.cpp): nothing of it
// comes with the program. native/runtime/albw/game_font.cpp.

#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace ALBW::GameFont {

struct Glyph {
    unsigned code;      ///< Unicode
    int left, advance;  ///< In the font's own pixels
    std::vector<float> ink;   ///< Font::width by Font::height: how much of each pixel the letter covers, without its outline
};
struct Font {
    int width = 0, height = 0;   ///< A letter's cell
    int baseline = 0;            ///< From the cell's top
    std::vector<Glyph> glyphs;
};

/// The font once it was read, else none.
std::shared_ptr<const Font> Get();
/// Counts the fonts read: another number, another font.
unsigned Version();
/// Read it from a game file (the launcher's, whose game doesn't run). Any thread.
void ReadFrom(const std::string& dump);
/// Read it from the running game's: true once its file was open (whether or not the font could be read).
bool ReadGame();

} // namespace ALBW::GameFont
