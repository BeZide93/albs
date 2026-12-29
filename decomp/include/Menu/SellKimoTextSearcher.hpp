#pragma once

#include "Layout/LayoutTextSearcher.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GameLayout;
class GameTextBox;
namespace nw { namespace lyt { class TextInfo; } }

// Gives the message's text box a buffer that is long enough for each of the menu's messages.
// 0x4 bytes, as far as is known
class SellKimoTextSearcher : public LayoutTextSearcher
{
public:
    virtual void searchText(nw::lyt::TextInfo* out, const char* label, s32 a3, GameTextBox* textBox, GameLayout* layout); // 004507C8 v08

};

extern sead::SafeString sSellKimoMessagePaneName;
