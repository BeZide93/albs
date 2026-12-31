#pragma once

#include "Types.hpp"

struct S_00115F10;

// 0x4 bytes, as far as is known
struct S_00115F10
{
    s32 unk0; // 0
};

s32 svcDuplicateHandle(u32* outHandle, u32 handle); // 00115F10
