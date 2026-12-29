#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002E44E0_424;
struct S_002E44E0_8C8;
struct S_002E4544_424;
struct S_002E4544_8C8;
struct S_002E47D0_8C4;
struct S_002E4858_8C4;
struct S_002E497C__2C;

// 0x62 bytes, as far as is known
struct S_002E44E0_8C8
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x62 bytes, as far as is known
struct S_002E4544_8C8
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x45 bytes, as far as is known
struct S_002E47D0_8C4
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// 0x45 bytes, as far as is known
struct S_002E4858_8C4
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// 0x30 bytes, as far as is known
struct S_002E44E0_424
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_002E4544_424
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x2 bytes, as far as is known
struct S_002E497C__2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

extern sead::Vector3f sEnemyBigIceGimosSphereOffset;
