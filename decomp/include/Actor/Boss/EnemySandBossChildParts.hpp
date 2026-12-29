#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyParam;
struct S_003581DC;
struct S_0066645C;

// 0x4 bytes, as far as is known
struct S_003581DC
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0066645C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

void createEnemySandBossChild(sead::Vector3f* position, s32* angle, s32 parentId); // 003581DC

extern s32 sEnemySandBossChildTurnSpeed;
extern EnemyParam sEnemySandBossChildParam;
