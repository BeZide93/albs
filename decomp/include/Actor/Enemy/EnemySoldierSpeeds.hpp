#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// One kind of soldier: how fast it walks and charges, and where its weapon's collision is.
// 0x14 bytes, as far as is known
class EnemySoldierSpeeds
{
public:
    f32 mWalkSpeed; // 0
    f32 mChargeSpeed; // 4
    sead::Vector3f mWeaponOffset; // 8
};
