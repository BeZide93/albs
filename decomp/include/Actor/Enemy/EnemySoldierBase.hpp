#pragma once

#include "Actor/Enemy/EnemySoldierJointCallback.hpp"
#include "Actor/Enemy/EnemySoldierType.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorParam;

// What all soldiers and Moriblins share: the model with its head that turns, the territory and the look for the player.
// 0x90c bytes, as far as is known
class EnemySoldierBase : public EnemySoldierType
{
public:
    EnemySoldierBase(ActorParam* param); // 002F9858
    ~EnemySoldierBase(); // 002F9C5C
    virtual void playWeaponAnim(s32 anim, s32 blendFrames) {} // 002F90FC, v7C
    bool walk(); // 002F8E54
    void lookAround(); // 002F9008
    bool chooseTarget(bool isRandom); // 002F93C8
    bool noticesPlayer(); // 002F9100
    s32 checkPlayer(s32* angleOut); // 002F928C
    void walkToward(sead::Vector3f* target, s32 maxTurn, f32 speed); // 002F97EC

    EnemySoldierJointCallback mJointCallback; // 8BC
    sead::Vector3f mTarget; // 8D0
    s32 mTargetAngle; // 8DC
    s8 mLastDirection; // 8E0
    u8 unk8E1[0x3];
    f32 mSpeed; // 8E4
    f32 mTerritoryRadius; // 8E8
    f32 mTerritoryRadiusSq; // 8EC
    s32 mLookFrames; // 8F0
    s32 mLookPhase; // 8F4
    f32 mNoticeDistance; // 8F8
    s32 mShadowJoint; // 8FC
    s32 mRightHandJoint; // 900
    s32 mLeftHandJoint; // 904
    bool mIsAlert; // 908
    bool mWatchesForPlayer; // 909
    bool mIsWalkBlocked; // 90A
    u8 unk90B[0x1];
};

inline EnemySoldierBase::~EnemySoldierBase()
{

}
