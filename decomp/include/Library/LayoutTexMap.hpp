#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class TexMap; } }
namespace nw { namespace lyt { class TextureInfo; } }

// 0x14 bytes, as far as is known
class nw::lyt::TextureInfo
{
public:
    void freeTexture(); // 003FDDC0
    bool load(void* data, u32 size); // 003FD738

    u32 mTexture; // 0
    u16 mWidth; // 4
    u16 mHeight; // 6
    u8 mFormat; // 8
    u8 unk9; // 9
    u8 unkA[0x2];
    u16 mBufferWidth; // C
    u16 mBufferHeight; // E
    u32 mAddress; // 10
};

// A texture as a pane uses it; the values are what goes into the registers of the graphics chip.
// 0x20 bytes, as far as is known
class nw::lyt::TexMap
{
public:
    TexMap(); // 00404FBC
    void updateValues(); // 00404CF0
    void set(nw::lyt::TextureInfo* texture); // 00404F24
    void setWrapMode(s32 wrapS, s32 wrapT); // 00404CC8
    void setFilter(s32 minFilter, s32 magFilter); // 00404F88

    u32 mTexture; // 0
    u16 mWidth; // 4
    u16 mHeight; // 6
    u32 mFlags; // 8
    u32 mAddress; // C
    u16 mBufferWidth; // 10
    u16 mBufferHeight; // 12
    s32 mParamValue; // 14
    s32 mSizeValue; // 18
    s32 mHardwareFormat; // 1C
};
