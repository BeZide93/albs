#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;

// 0x4 bytes, as far as is known
struct S_002E669C_8E4
{
    u8 unk0[0x4];
};

extern s32 sNpcHinoxActorId;
extern sead::SafeString sEnemyHinoxChargeMaterialAnimNames[1];
extern sead::SafeString sEnemyHinoxChargeAnimNames[8];
extern EnemyParam sEnemyHinoxChargeParam;
