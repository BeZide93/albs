#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;
struct S_00211B00_8C8;
struct S_00211B00_8D4;
struct S_00211B00_8DC;

// 0x128 bytes, as far as is known
struct S_00211B00_8C8
{
    u8 unk0[0x120];
    sead::SafeString unk120; // 120
};

// 0x8 bytes, as far as is known
struct S_00211B00_8DC
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00211B00_8D4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

extern sead::SafeString sEnemyDevilandAnimNames[10];
extern EnemyParam sEnemyDevilandParam;
