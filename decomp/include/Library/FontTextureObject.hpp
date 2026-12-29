#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace font { class TextureObject; } }

// 0x14 bytes, as far as is known
class nw::font::TextureObject
{
public:
    void set(s32 name, void* image, s32 format, u16 width, u16 height, u16 sheetCount, u32 sheetSize, bool isInterpolated); // 0042128C

    s32 mName; // 0
    u32 mImageAddress; // 4
    u16 mHeight; // 8
    u16 mWidth; // A
    u16 mSheetCount; // C
    u8 mFormat; // E
    u8 unkF; // F
    u32 mSheetSize; // 10
};
