#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class PrimitiveBuffer; } }

// 0x14 bytes, as far as is known
class nw::eft::PrimitiveBuffer
{
public:
    u8 unk0[0x4];
    s32 mComponentNum; // 4
    s32 mSize; // 8
    void* mData; // C
    void* mVramData; // 10
};
