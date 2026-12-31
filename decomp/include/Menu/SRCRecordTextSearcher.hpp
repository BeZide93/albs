#pragma once

#include "Layout/LayoutTextSearcher.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GameLayout;
class GameTextBox;
namespace nw { namespace lyt { class TextInfo; } }

// Gives the record's text box a buffer that is long enough for the text of every record.
// 0x4 bytes, as far as is known
class SRCRecordTextSearcher : public LayoutTextSearcher
{
public:
    virtual void searchText(nw::lyt::TextInfo* out, const char* label, s32 a3, GameTextBox* textBox, GameLayout* layout); // 004A4388 v08

};

extern sead::SafeString sSRCRecordMessageFile;
extern sead::SafeString sSRCRecordMessageLabelFormat;
