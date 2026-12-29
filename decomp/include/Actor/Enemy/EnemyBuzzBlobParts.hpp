#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyParam;

// 0x2c bytes, as far as is known
struct S_00205310
{
    u8 unk0[0x2a];
    u16 unk2A; // 2A
};

extern s32 sEnemyBuzzBlobTurnMax;
extern sead::Vector3f sEnemyBuzzBlobExtraOffset;
extern EnemyParam sEnemyBuzzBlobParam;
