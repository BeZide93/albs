#pragma once

#include "Layout/LayoutTextSearcher.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GameLayout;
class GameTextBox;
namespace nw { namespace lyt { class TextInfo; } }

// Gives the message's text box a buffer that is long enough for the message of every room.
// 0x4 bytes, as far as is known
class SRCSignBoardTextSearcher : public LayoutTextSearcher
{
public:
    virtual void searchText(nw::lyt::TextInfo* out, const char* label, s32 a3, GameTextBox* textBox, GameLayout* layout); // 00453E48 v08

};

extern sead::SafeString sSRCSignBoardTMessagePaneName;
