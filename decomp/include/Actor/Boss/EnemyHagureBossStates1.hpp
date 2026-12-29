#pragma once

#include "Types.hpp"

struct S_002A22CC_40C;
struct S_002A22CC_40C_24;
struct S_002A22CC_430;
struct S_002A22CC_510;
struct S_002A22CC_A18;
struct S_002A22CC_A28;
struct S_002A22CC_AF4;
struct S_002A22CC_B60;
struct S_002A22CC_B6C;

// 0x23 bytes, as far as is known
struct S_002A22CC_AF4
{
    u8 unk0[0x22];
    u8 unk22; // 22
};

// 0x5 bytes, as far as is known
struct S_002A22CC_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0x45 bytes, as far as is known
struct S_002A22CC_A18
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// 0x28 bytes, as far as is known
struct S_002A22CC_40C
{
    u8 unk0[0x24];
    S_002A22CC_40C_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_002A22CC_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_002A22CC_B6C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002A22CC_B60
{
    u8 unk0[0x4];
};

// 0x2a bytes, as far as is known
struct S_002A22CC_A28
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x2a bytes, as far as is known
struct S_002A22CC_430
{
    u8 unk0[0x28];
    u16 unk28; // 28
};
