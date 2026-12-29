#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00529C1C;
struct S_00529D00;

// 0xc bytes, as far as is known
struct S_00529D00
{
    u8 unk0[0x4];
    const char* unk4; // 4
    s32 unk8; // 8
};

// 0xf8 bytes, as far as is known
struct S_00529C1C
{
    s32 unk0; // 0
    const char* unk4; // 4
    s32 unk8; // 8
    u8 unkC; // C
    u8 unkD[0x1e];
    u8 unk2B; // 2B
    S_00529D00 unk2C; // 2C
    u8 unk38; // 38
    u8 unk39[0x1e];
    u8 unk57; // 57
    u8 unk58[0x8];
    sead::FixedSafeString<64> unk60; // 60
    sead::FixedSafeString<64> unkAC; // AC
};
