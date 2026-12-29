#pragma once

#include "Gfx/TextureFilter.hpp"
#include "Types.hpp"

namespace nn { namespace gr { class SmallTextureUnit; } }
namespace nn { namespace gr { class TextureUnit; } }

// Texture unit 1 or 2; only unit 0 can show cube maps and shadows.
// 0x24 bytes, as far as is known
class nn::gr::SmallTextureUnit
{
public:
    u32* makeUnit1Command(u32* command, bool isEnableIncluded); // 00563548
    u32* makeUnit2Command(u32* command, bool isEnableIncluded); // 00563750

    s32 mAddress; // 0
    u16 mWidth; // 4
    u16 mHeight; // 6
    u8 mFormat; // 8
    u8 mWrapT; // 9
    u8 mWrapS; // A
    u8 mMagFilter; // B
    TextureFilter mMinFilter; // C
    u8 unkD[0x3];
    f32 mLodBias; // 10
    u8 mMinLod; // 14
    u8 mMaxLod; // 15
    u8 mBorderColor[4]; // 16
    u8 unk1A[0x2];
    bool mIsEnabled; // 1C
    bool mUsesTexCoord1; // 1D
    u8 unk1E[0x2];
    nn::gr::TextureUnit* mParent; // 20
};
