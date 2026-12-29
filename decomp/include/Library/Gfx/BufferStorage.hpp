#pragma once

#include "Types.hpp"

namespace nngx { class BufferStorage; }

// 0xc bytes, as far as is known
class nngx::BufferStorage
{
public:
    s32 mGpuAddress; // 0
    u8 unk4[0x4];
    s32 mCpuAddress; // 8
};
