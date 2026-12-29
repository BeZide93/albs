#pragma once

#include "Types.hpp"

class PinSticked;
struct S_004458B4_184;
struct S_004458B4_184_0;
struct S_004458B4_1B4;
struct S_004458B4_1C;
struct S_004458B4_1C_C;
struct S_004458B4_210;
struct S_004458B4_210_0;
struct S_004458B4_228;
struct S_004458B4_228_0;
struct S_004458B4_440;

// 0x4 bytes, as far as is known
struct S_004458B4_1B4
{
    PinSticked* unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_004458B4_1C_C
{
    u8 unk0[0x35];
    u8 unk35; // 35
    u8 unk36[0x2];
};

// 0x64 bytes, as far as is known
struct S_004458B4_228_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x38 bytes, as far as is known
struct S_004458B4_210_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x10 bytes, as far as is known
struct S_004458B4_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_004458B4_1C_C* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_004458B4_184
{
    S_004458B4_184_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_004458B4_184_0
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
    u8 unkC[0x8];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_004458B4_228
{
    S_004458B4_228_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_004458B4_210
{
    S_004458B4_210_0* unk0; // 0
    u8 unk4[0x9];
    u8 unkD; // D
    u8 unkE; // E
    u8 unkF[0x1];
};

// 0x4 bytes, as far as is known
struct S_004458B4_440
{
    u8 unk0[0x4];
};
