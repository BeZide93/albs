#pragma once

#include "Types.hpp"

struct S_003C23B8_0;
struct S_003C23B8_3C;
struct S_003C23B8_4;
struct S_003C23B8_8;

// 0xc bytes, as far as is known
struct S_003C23B8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x5a0 bytes, as far as is known
struct S_003C23B8_4
{
    s32* unk0; // 0
    u8 unk4[0x598];
    s32 unk59C; // 59C
};

// 0x8 bytes, as far as is known
struct S_003C23B8_8
{
    u8 unk0[0x4];
    f32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003C23B8_3C
{
    u8 unk0[0x4];
};
