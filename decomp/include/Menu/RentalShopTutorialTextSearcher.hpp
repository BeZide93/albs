#pragma once

#include "Layout/LayoutTextSearcher.hpp"
#include "Types.hpp"

class GameLayout;
class GameTextBox;
namespace nw { namespace lyt { class TextInfo; } }

// Gives the tutorial's text box a buffer that is long enough for the text of every item.
// 0x4 bytes, as far as is known
class RentalShopTutorialTextSearcher : public LayoutTextSearcher
{
public:
    virtual void searchText(nw::lyt::TextInfo* out, const char* label, s32 a3, GameTextBox* textBox, GameLayout* layout); // 00488AE4 v08

};
