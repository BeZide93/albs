#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0039ABB8_0;
struct S_0039ABB8_AC;
struct S_0039ABB8_C;

// 0x18 bytes, as far as is known
struct S_0039ABB8_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_0039ABB8_C
{
    u16 unk0; // 0
    u8 unk2; // 2
    u8 unk3; // 3
};

// 0x4 bytes, as far as is known
struct S_0039ABB8_AC
{
    const char* unk0; // 0
};

extern sead::SafeString sLightNames[5];
