#pragma once

#include "Library/Font/CharWidths.hpp"
#include "Types.hpp"

struct S_004201B8_0;
namespace nw { namespace font { class FontCodeMap; } }
namespace nw { namespace font { class FontTextureGlyph; } }
namespace nw { namespace font { class FontWidthTable; } }
namespace nw { namespace font { class OldFontInformation; } }
namespace nw { namespace font { class OldFontTextureGlyph; } }

// 0x8 bytes, as far as is known
struct S_004201B8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x18 bytes, as far as is known
class nw::font::OldFontInformation
{
public:
    u8 mType; // 0
    s8 mLineFeed; // 1
    u16 mAlternateGlyphIndex; // 2
    nw::font::CharWidths mDefaultWidths; // 4
    u8 mEncoding; // 7
    nw::font::OldFontTextureGlyph* mGlyph; // 8
    nw::font::FontWidthTable* mWidths; // C
    nw::font::FontCodeMap* mCodeMap; // 10
    u8 mHeight; // 14
    u8 mWidth; // 15
    u8 mAscent; // 16
    u8 unk17[0x1];
};

// 0xa bytes, as far as is known
class nw::font::OldFontTextureGlyph
{
public:
    u8 unk0[0x2];
    s8 mBaseline; // 2
    u8 unk3[0x5];
    u16 mSheetCount; // 8
};

// 0x18 bytes, as far as is known
class nw::font::FontTextureGlyph
{
public:
    u8 mCellWidth; // 0
    u8 mCellHeight; // 1
    u8 mSheetCount; // 2
    u8 mMaxCharWidth; // 3
    u32 mSheetSize; // 4
    s16 mBaseline; // 8
    u16 mSheetFormat; // A
    u16 mSheetRow; // C
    u16 mSheetLine; // E
    u16 mSheetWidth; // 10
    u16 mSheetHeight; // 12
    u8* mSheetImage; // 14
};
