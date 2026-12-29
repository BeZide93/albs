#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class TextureImage; } }

// 0x7c bytes, as far as is known
class nw::eft::TextureImage
{
public:
    u16 mWidth; // 0
    u16 mHeight; // 2
    u8 unk4[0x5c];
    s32 mFormat; // 60
    s32 mOriginalOffset; // 64
    s32 mOriginalSize; // 68
    u8 unk6C[0x4];
    s32 mNativeSize; // 70
    s32 mNativeOffset; // 74
    void* mImage; // 78
};
