#pragma once

#include "Actor/Enemy/EnemyJointModel.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyBase;

// The stick in the hand of EnemyMedium.
// 0x34 bytes, as far as is known
class EnemyMediumStick : public EnemyJointModel
{
public:
    EnemyMediumStick(EnemyBase* owner, sead::SafeString* animNames, s32 animNum) : EnemyJointModel(owner, "wrist_r", 0, "Medium_Enemy_stick", animNames, animNum, NULL, 0, 0xB) {}
    ~EnemyMediumStick(); // 00394FCC

};
