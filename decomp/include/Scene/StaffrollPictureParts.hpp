#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0031D4D4_0;
struct S_0031D4D4_1C;
struct S_0031D4D4_28;
struct S_0031D4D4_30;
struct S_0031D4D4_3C;
struct S_0031D4D4_3C_14;
struct S_0031D8CC_1C;
struct S_0031D8CC_28;
struct S_0031D8CC_30;

// 0xc bytes, as far as is known
struct S_0031D4D4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x74 bytes, as far as is known
struct S_0031D4D4_1C
{
    u8 unk0[0x6c];
    sead::SafeString unk6C; // 6C
};

// 0x18 bytes, as far as is known
struct S_0031D4D4_3C
{
    u8 unk0[0x14];
    S_0031D4D4_3C_14* unk14; // 14
};

// 0x98 bytes, as far as is known
struct S_0031D8CC_1C
{
    u8 unk0[0x90];
    sead::SafeString unk90; // 90
};

// 0x8 bytes, as far as is known
struct S_0031D4D4_30
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0031D4D4_28
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x28 bytes, as far as is known
struct S_0031D4D4_3C_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x1a];
    u8 unk26; // 26
    u8 unk27[0x1];
};

// 0x20 bytes, as far as is known
struct S_0031D8CC_30
{
    u8 unk0[0x18];
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// 0x8 bytes, as far as is known
struct S_0031D8CC_28
{
    s32 unk0; // 0
    s32 unk4; // 4
};
