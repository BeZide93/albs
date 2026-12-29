#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0035E958;
struct S_0035E958_;
struct S_0035EA04_508;
struct S_0035EA04_50C;
struct S_0035EA04__2C;
struct S_0035EE90;
struct S_0035EE90_;
struct S_0035EF44__2C;
struct S_0035EFF8_508;
struct S_0035EFF8_50C;
struct S_0035F158;

// 0xc bytes, as far as is known
struct S_0035E958
{
    s32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0035EE90
{
    s32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0035E958_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0035EE90_
{
    s32 unk0; // 0
};

// 0x40 bytes, as far as is known
struct S_0035F158
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    u8 unk20[0x8];
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    u8 unk34[0x8];
    s32 unk3C; // 3C
};

// 0x2 bytes, as far as is known
struct S_0035EA04__2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

// 0x4 bytes, as far as is known
struct S_0035EA04_508
{
    u8 unk0[0x4];
};

// 0x64 bytes, as far as is known
struct S_0035EA04_50C
{
    u8 unk0[0x64];
};

// 0x2 bytes, as far as is known
struct S_0035EF44__2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// 0x4 bytes, as far as is known
struct S_0035EFF8_508
{
    u8 unk0[0x4];
};

// 0x64 bytes, as far as is known
struct S_0035EFF8_50C
{
    u8 unk0[0x64];
};

void spawnMediumGanonBall(sead::Vector3f* position, s32* parentId, s16 level, s16 index); // 0035E958
void spawnMediumGanonMultiBall(sead::Vector3f* position, s32* parentId, s16 level, s16 index); // 0035EE90

extern s32 sGanonBallPairAngle;
