#pragma once

#include "Library/Font.hpp"
#include "Library/FontMapMethod.hpp"
#include "Library/FontTextureObject.hpp"
#include "Types.hpp"

namespace nw { namespace font { class CharStrmReader; } }
namespace nw { namespace font { class FontCodeMap; } }
namespace nw { namespace font { class FontInformation; } }
namespace nw { namespace font { class FontKerningTable; } }
namespace nw { namespace font { class FontWidthTable; } }
namespace nw { namespace font { class Glyph; } }
namespace nw { namespace font { class ResFontBase; } }

// Where a character is in the font's texture, and its size.
// 0x18 bytes, as far as is known
class nw::font::Glyph
{
public:
    Glyph(); // 00420F00

    void* mTexture; // 0
    s8 mLeft; // 4
    u8 mGlyphWidth; // 5
    u8 mCharWidth; // 6
    u8 mHeight; // 7
    u16 mTextureWidth; // 8
    u16 mTextureHeight; // A
    u16 mCellX; // C
    u16 mCellY; // E
    u8 mTextureFormat; // 10
    u8 unk11; // 11
    u16 mSheet; // 12
    nw::font::TextureObject* mTextureObject; // 14
};

// 0x8 bytes, as far as is known
class nw::font::FontKerningTable
{
public:
    u16 mFirstCodeCount; // 0
    u16 unk2; // 2
    u16 unk4; // 4
    u8 unk6[0x2];
};

// 0x8 bytes, as far as is known
class nw::font::FontWidthTable
{
public:
    u16 mFirstIndex; // 0
    u16 mLastIndex; // 2
    nw::font::FontWidthTable* mNext; // 4
};

// 0x10 bytes, as far as is known
class nw::font::FontCodeMap
{
public:
    u16 mFirstCode; // 0
    u16 mLastCode; // 2
    FontMapMethod mMethod; // 4
    u8 unk6[0x2];
    nw::font::FontCodeMap* mNext; // 8
    u16 mInfo; // C
    u8 unkE[0x2];
};

// 0x2c bytes, as far as is known
class nw::font::ResFontBase : public nw::font::Font
{
public:
    ResFontBase(); // 00420308
    ~ResFontBase(); // 004203E0
    virtual s32 getWidth(); // 0056F878 v0C
    virtual s32 getHeight(); // 0056F890 v10
    virtual s32 getAscent(); // 0056F884 v14
    virtual s32 getLineFeed(); // 0056F560 v28
    virtual s32 getDefaultCharWidths(); // 0056F854 v2C
    virtual s32 getCharWidth(u16 code); // 0056F56C v3C
    virtual s32 getCharWidths(u16 code); // 0056F588 v40
    virtual void getGlyph(nw::font::Glyph* glyph, u16 code); // 0056F70C v44
    virtual s32 getKerning(u16 first, u16 second); // 0056F490 v4C
    virtual s32 getEncoding(); // 0056F6F8 v50
    virtual s32 getBaselineOffset(); // 0056F6F0 v54
    virtual bool hasBorder(); // 0056F860 v78
    virtual s32 getSheetCount(); // 0056F704 v7C
    s32 findGlyphIndex(u16 code); // 0056F600
    void getGlyphByIndex(nw::font::Glyph* glyph, u32 index); // 0056F744
    nw::font::CharStrmReader getCharStrmReader(); // 0056F89C
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual s32 vf48() { return 0; } // never called: not in the game, v48
    virtual s32 vf58() { return 0; } // never called: not in the game, v58
    virtual s32 vf5C() { return 0; } // never called: not in the game, v5C
    virtual s32 vf60() { return 0; } // never called: not in the game, v60
    virtual s32 vf64() { return 0; } // never called: not in the game, v64
    virtual s32 vf68() { return 0; } // never called: not in the game, v68
    virtual s32 vf6C() { return 0; } // never called: not in the game, v6C
    virtual s32 vf70() { return 0; } // never called: not in the game, v70
    virtual s32 vf74() { return 0; } // never called: not in the game, v74

    void* mResource; // 8
    nw::font::FontInformation* mFontInfo; // C
    nw::font::TextureObject mTexture; // 10
    s32 unk24; // 24
    nw::font::FontKerningTable* mKerningTable; // 28
};
