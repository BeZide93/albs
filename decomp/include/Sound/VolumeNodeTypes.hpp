#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_006F5784_0;
struct S_C_006F5784_14;

// 0xb4 bytes, as far as is known
struct S_C_006F5784_0
{
    s32 unk0; // 0
    u8 unk4[0x6c];
    s32 unk70; // 70
    u8 unk74[0x34];
    sead::BufferedSafeString unkA8; // A8
};

// 0x4 bytes, as far as is known
struct S_C_006F5784_14
{
    s32* unk0; // 0
};
