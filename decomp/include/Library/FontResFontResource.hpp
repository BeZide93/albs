#pragma once

#include "Library/Font/CharWidths.hpp"
#include "Types.hpp"

namespace nw { namespace font { class FontCodeMap; } }
namespace nw { namespace font { class FontInformation; } }
namespace nw { namespace font { class FontTextureGlyph; } }
namespace nw { namespace font { class FontWidthTable; } }

// 0x18 bytes, as far as is known
class nw::font::FontInformation
{
public:
    u8 mType; // 0
    u8 mHeight; // 1
    u8 mWidth; // 2
    u8 mAscent; // 3
    s16 mLineFeed; // 4
    u16 mAlternateGlyphIndex; // 6
    nw::font::CharWidths mDefaultWidths; // 8
    u8 mEncoding; // B
    nw::font::FontTextureGlyph* mGlyph; // C
    nw::font::FontWidthTable* mWidths; // 10
    nw::font::FontCodeMap* mCodeMap; // 14
};
