#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;
struct S_001B546C;
struct S_00393270_1C;

// 0x3dc bytes, as far as is known
struct S_001B546C
{
    s32 unk0; // 0
    u8 unk4[0x3cc];
    sead::Vector3f unk3D0; // 3D0
};

// 0x4 bytes, as far as is known
struct S_00393270_1C
{
    u8 unk0[0x4];
};

extern s32 sEnemyZazakkuSightAngle;
extern s32 sEnemyZazakkuHeadAngleMax;
extern sead::SafeString sEnemyZazakkuMaterialAnimNames[1];
extern sead::SafeString sEnemyZazakkuAnimNames[12];
extern sead::Vector3f sEnemyZazakkuExtraOffset;
extern EnemyParam sEnemyZazakkuParam;
