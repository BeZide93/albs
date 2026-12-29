#pragma once

#include "Library/GxMemoryArea.hpp"
#include "Types.hpp"

namespace nngx { class Displaybuffer; }

// 0x1c bytes, as far as is known
class nngx::Displaybuffer
{
public:
    s32 mId; // 0
    s32 mAddress; // 4
    s32 mFormat; // 8
    s32 mWidth; // C
    s32 mHeight; // 10
    GxMemoryArea mMemoryArea; // 14
    nngx::Displaybuffer* mNext; // 18
};
