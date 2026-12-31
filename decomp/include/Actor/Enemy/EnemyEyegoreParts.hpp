#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyParam;
struct S_001A367C_978;
struct S_001A36F0_96C;

// 0x4 bytes, as far as is known
struct S_001A367C_978
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001A36F0_96C
{
    u8 unk0[0x4];
};

extern s32 sEnemyEyegoreWalkTurnStep;
extern s32 sEnemyEyegoreTurnStep;
extern s32 sEnemyEyegoreSwingAmplitude;
extern s32 sEnemyEyegoreSwingMaxStep;
extern s32 sEnemyEyegoreSwingMinStep;
extern s32 sEnemyEyegoreSwingStopAmplitude;
extern sead::Vector3f sEnemyEyegoreExtraOffset;
extern EnemyParam sEnemyEyegoreParam;
