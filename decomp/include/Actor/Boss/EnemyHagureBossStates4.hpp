#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002A56D0_430;
struct S_002A57BC_43C;

// 0x2a bytes, as far as is known
struct S_002A56D0_430
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x20 bytes, as far as is known
struct S_002A57BC_43C
{
    u8 unk0[0x14];
    sead::Vector3f unk14; // 14
};

extern s32 sEnemyHagureBossDemoTurnMaxStep;
extern sead::Vector3f sEnemyHagureBossOffShieldCameraOffset;
extern sead::Vector3f sEnemyHagureBossSeparationCameraOffset;
