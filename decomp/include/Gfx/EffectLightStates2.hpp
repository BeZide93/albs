#pragma once

#include "Types.hpp"

struct S_0026F81C;
struct S_0026F81C_0;
struct S_0026F81C_4;
struct S_0026F81C_4_8;
struct S_0026F8A4;
struct S_0026F8A4_4;
struct S_002FF068;

// 0x74 bytes, as far as is known
struct S_0026F81C
{
    S_0026F81C_0* unk0; // 0
    S_0026F81C_4* unk4; // 4
    s8 unk8; // 8
    u8 unk9[0x6a];
    u8 unk73; // 73
};

// 0x4 bytes, as far as is known
struct S_0026F81C_4_8
{
    S_002FF068* unk0; // 0
};

// 0x74 bytes, as far as is known
struct S_0026F8A4
{
    u8 unk0[0x4];
    S_0026F8A4_4* unk4; // 4
    u8 unk8[0x6b];
    u8 unk73; // 73
};

// 0xc bytes, as far as is known
struct S_0026F81C_0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0026F81C_4
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_0026F81C_4_8* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0026F8A4_4
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32* unk8; // 8
};
