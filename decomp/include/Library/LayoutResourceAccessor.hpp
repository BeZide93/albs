#pragma once

#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/BinaryBlockHeader.hpp"
#include "Library/Layout/FontRefLinkList.hpp"
#include "Library/Layout/TextureLinkList.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_003FE1A4;
struct S_003FE1A4__4;
namespace nw { namespace font { class ResFont; } }
namespace nw { namespace lyt { class ArcResourceAccessor; } }
namespace nw { namespace lyt { class TextureInfo; } }

// 0x9c bytes, as far as is known
struct S_003FE1A4
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8; // 8
    u8 unk9[0x7f];
    s32 unk88; // 88
    u16 unk8C; // 8C
    u16 unk8E; // 8E
    u8 unk90[0x4];
    u16 unk94; // 94
    u16 unk96; // 96
    s32 unk98; // 98
};

// 0x88 bytes, as far as is known
struct S_003FE1A4__4
{
    S_003FE1A4__4* unk0; // 0
    u8 unk4[0x84];
};

// 0x7c bytes, as far as is known
class nw::lyt::ArcResourceAccessor : public nw::lyt::ResourceAccessor
{
public:
    ArcResourceAccessor(); // 003FF260
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void* getResource(u32 type, const char* name, s32* outSize); // 003FF0D8 v0C
    virtual nw::font::ResFont* getFont(const char* name); // 003FF20C v10
    virtual nw::lyt::TextureInfo* getTexture(const char* name); // 003FF088 v14

    SarcReader mReader; // 4
    void* mData; // 20
    nw::lyt::FontRefLinkList mFonts; // 24
    nw::lyt::TextureLinkList mTextures; // 30
    char mRootDirectory[64]; // 3C
};
