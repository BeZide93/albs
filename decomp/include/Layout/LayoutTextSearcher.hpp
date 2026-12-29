#pragma once

#include "Types.hpp"

class GameLayout;
class GameTextBox;
namespace nw { namespace lyt { class TextInfo; } }

// Finds the text of a text box in the game's message files while its layout is being made.
// 0x4 bytes, as far as is known
class LayoutTextSearcher
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void searchText(nw::lyt::TextInfo* out, const char* label, s32 a3, GameTextBox* textBox, GameLayout* layout); // 00167E48 v08

};
