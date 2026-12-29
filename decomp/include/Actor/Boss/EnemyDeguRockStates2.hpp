#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00208EB4_40C;
struct S_00208EB4_40C_24;
struct S_00208EB4_C04;
struct S_00209298_;
struct S_00209298__;
struct S_002092E0_C60;
struct S_002092E0_CAC;
struct S_002092E0_D94;
struct S_002099A8_D4C;
struct S_0020AB50_BD0;
struct S_0020AB50_BE8;

// 0x8 bytes, as far as is known
struct S_00209298_
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_00209298__
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x28 bytes, as far as is known
struct S_00208EB4_40C
{
    u8 unk0[0x24];
    S_00208EB4_40C_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_00208EB4_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_002092E0_C60
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002092E0_CAC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002092E0_D94
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002099A8_D4C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00208EB4_C04
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0020AB50_BE8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0020AB50_BD0
{
    u8 unk0[0x4];
};

bool meltLavaUp(s32 actorId); // 0020B768

extern s32 sEnemyDeguRockJumpTilt;
extern sead::Vector3f sEnemyDeguRockOpeningCameraOffset;
extern sead::Vector3f sEnemyDeguRockEruptCameraOffset;
