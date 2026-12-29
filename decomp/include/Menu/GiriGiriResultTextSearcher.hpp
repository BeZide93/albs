#pragma once

#include "Layout/LayoutTextSearcher.hpp"
#include "Types.hpp"

class GameLayout;
class GameTextBox;
namespace nw { namespace lyt { class TextInfo; } }

// Gives the result's text box a buffer that is long enough for each of its messages.
// 0x4 bytes, as far as is known
class GiriGiriResultTextSearcher : public LayoutTextSearcher
{
public:
    virtual void searchText(nw::lyt::TextInfo* out, const char* label, s32 a3, GameTextBox* textBox, GameLayout* layout); // 00482E80 v08

};
