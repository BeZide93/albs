#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_C_006EB7B0_798_DC;
struct S_C_006EB7B0_798_DC_0;
struct S_C_006EB7B0_798_DC_0_0;
struct S_C_006EB7B0_79C;
struct S_C_006EB7B0_79C_DC;
struct S_C_006EB7B0_79C_DC_0;
struct S_C_006EB7B0_79C_DC_0_0;
struct S_C_006EB7B0_7A8;
struct S_C_006EB7B0_7C4;
struct S_C_006EB7B0_7C4_28;
struct S_C_006EB7B0_7C4_28_0;
struct S_C_006EB7B0_978;
struct S_C_006EB7B0_980;

// 0x4 bytes, as far as is known
struct S_C_006EB7B0_798_DC
{
    S_C_006EB7B0_798_DC_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_006EB7B0_798_DC_0_0
{
    s32 unk0; // 0
    u8 unk4[0x1];
    u8 unk5; // 5
    u8 unk6[0x2];
};

// 0x4 bytes, as far as is known
struct S_C_006EB7B0_79C_DC
{
    S_C_006EB7B0_79C_DC_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_006EB7B0_79C_DC_0_0
{
    s32 unk0; // 0
    u8 unk4[0x1];
    u8 unk5; // 5
    u8 unk6[0x2];
};

// 0xb0 bytes, as far as is known
struct S_C_006EB7B0_7A8
{
    u8 unk0[0x80];
    sead::Matrix34f unk80; // 80
};

// 0x4 bytes, as far as is known
struct S_C_006EB7B0_798_DC_0
{
    S_C_006EB7B0_798_DC_0_0* unk0; // 0
};

// 0xe0 bytes, as far as is known
struct S_C_006EB7B0_79C
{
    u8 unk0[0xd4];
    s32 unkD4; // D4
    u8 unkD8[0x4];
    S_C_006EB7B0_79C_DC* unkDC; // DC
};

// 0x4 bytes, as far as is known
struct S_C_006EB7B0_79C_DC_0
{
    S_C_006EB7B0_79C_DC_0_0* unk0; // 0
};

// 0x2c bytes, as far as is known
struct S_C_006EB7B0_7C4
{
    u8 unk0[0x20];
    s32 unk20; // 20
    u8 unk24[0x4];
    S_C_006EB7B0_7C4_28* unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_C_006EB7B0_7C4_28
{
    S_C_006EB7B0_7C4_28_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_C_006EB7B0_7C4_28_0
{
    u8 unk0[0x18];
    sead::Vector3f unk18; // 18
};

// 0x8 bytes, as far as is known
struct S_C_006EB7B0_980
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006EB7B0_978
{
    s32 unk0; // 0
    s32 unk4; // 4
};
