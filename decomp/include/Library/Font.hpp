#pragma once

#include "Types.hpp"

namespace nw { namespace font { class Font; } }
namespace nw { namespace font { class Glyph; } }

// 0x8 bytes, as far as is known
class nw::font::Font
{
public:
    Font(); // 00420EE0
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual ~Font(); // 00420EFC v04
    virtual s32 getWidth() = 0; // v0C
    virtual s32 getHeight() = 0; // v10
    virtual s32 getAscent() = 0; // v14
    virtual s32 vf18() = 0; // v18
    virtual s32 vf1C() = 0; // v1C
    virtual s32 vf20() = 0; // v20
    virtual s32 vf24() = 0; // v24
    virtual s32 getLineFeed() = 0; // v28
    virtual s32 getDefaultCharWidths() = 0; // v2C
    virtual s32 vf30() = 0; // v30
    virtual s32 vf34() = 0; // v34
    virtual s32 vf38() = 0; // v38
    virtual s32 getCharWidth(u16 code) = 0; // v3C
    virtual s32 getCharWidths(u16 code) = 0; // v40
    virtual void getGlyph(nw::font::Glyph* glyph, u16 code) = 0; // v44
    virtual s32 vf48() = 0; // v48
    virtual s32 getKerning(u16 first, u16 second) = 0; // v4C
    virtual s32 getEncoding() = 0; // v50
    virtual s32 getBaselineOffset() = 0; // v54
    virtual s32 vf58() = 0; // v58
    virtual s32 vf5C() = 0; // v5C
    virtual s32 vf60() = 0; // v60
    virtual s32 vf64() = 0; // v64
    virtual s32 vf68() = 0; // v68
    virtual s32 vf6C() = 0; // v6C
    virtual s32 vf70() = 0; // v70
    virtual s32 vf74() = 0; // v74
    virtual bool hasBorder() = 0; // v78

    bool mIsKerningEnabled; // 4
    u8 unk5; // 5
    u8 unk6[0x2];
};
