#pragma once

#include "Actor/Enemy/EnemyLikeLikeType.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyParam;

// Swallows the player and sucks out rupees or the shield until enough buttons are pressed. Part of EnemyLikeLike and EnemyRupeeLike.
// 0x8f0 bytes, as far as is known
class EnemyLikeLikeBase : public EnemyLikeLikeType
{
public:
    EnemyLikeLikeBase(ActorParam* param, bool isRupeeLike, EnemyParam* enemyParam); // 00219968
    ~EnemyLikeLikeBase(); // 00219AA8
    f32 updateWalk(f32 speed); // 00219548
    bool isNearHome(sead::Vector3f* position, f32 range); // 00219630
    void turnHome(); // 00219668
    void countStruggles(); // 00219738
    void setDieAnim(s8 anim, s8 landAnim); // 0021992C

    sead::Vector3f mEatStartPosition; // 8BC
    f32 mHomeRange; // 8C8
    f32 mAttackSpeed; // 8CC
    s32 mCenterJoint; // 8D0
    s32 unk8D4; // 8D4
    s32 mTargetAngle; // 8D8
    s32 mWalkPhase; // 8DC
    u16 mTurnTimer; // 8E0
    u16 mTimer; // 8E2
    u16 mChaseWaitTimer; // 8E4
    u16 mStruggleNum; // 8E6
    u16 mRupeeTimer; // 8E8
    u16 mEatDamage; // 8EA
    bool mIsStruggling; // 8EC
    bool mIsRupeeLike; // 8ED
    u8 unk8EE[0x2];
};

inline EnemyLikeLikeBase::~EnemyLikeLikeBase()
{

}
