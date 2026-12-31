#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0044D0EC_118;
struct S_0044D0EC_14;
struct S_0044D0EC_48;
struct S_0044D0EC_6C;
struct S_0044D0EC_6C_0;
struct S_0044D0EC_84;
struct S_0044D0EC_D0;
struct S_0044D0EC_F8;
struct S_0044E4F8;
struct S_0058D6C0;

// 0x8 bytes, as far as is known
struct S_0044E4F8
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x2c bytes, as far as is known
struct S_0044D0EC_6C_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0xf bytes, as far as is known
struct S_0044D0EC_118
{
    u8 unk0[0xe];
    u8 unkE; // E
};

// 0xc bytes, as far as is known
struct S_0044D0EC_48
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0044D0EC_14
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xf bytes, as far as is known
struct S_0044D0EC_F8
{
    u8 unk0[0xd];
    s8 unkD; // D
    u8 unkE; // E
};

// 0x4 bytes, as far as is known
struct S_0044D0EC_D0
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
struct S_0044D0EC_84
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_0044D0EC_6C
{
    S_0044D0EC_6C_0* unk0; // 0
};

// 0xe9 bytes, as far as is known
struct S_0058D6C0
{
    u8 unk0[0xe8];
    u8 unkE8; // E8
};

extern sead::SafeString sPinLayoutName;
