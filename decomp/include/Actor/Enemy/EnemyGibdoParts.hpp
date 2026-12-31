#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;
struct S_00124A4C_8C8;
struct S_00124A4C_8D4;
struct S_00124A4C_8DC;

// 0x74 bytes, as far as is known
struct S_00124A4C_8C8
{
    u8 unk0[0x6c];
    sead::SafeString unk6C; // 6C
};

// 0x8 bytes, as far as is known
struct S_00124A4C_8DC
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00124A4C_8D4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

extern sead::SafeString sEnemyGibdoAnimNames[9];
extern sead::Vector3f sEnemyGibdoExtraOffset;
extern EnemyParam sEnemyGibdoParam;
