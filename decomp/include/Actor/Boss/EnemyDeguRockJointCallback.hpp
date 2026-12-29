#pragma once

#include "Actor/JointCallback.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyDeguRock;
class H3dSkeletonState;

// Turns and stretches the neck and head and tilts the body.
// 0x90 bytes, as far as is known
class EnemyDeguRockJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* a1, s32 joint); // 0037E6F0 v00
    void findJoints(); // 0037E580
    void updateTilt(s32 direction); // 0037E4D0

    EnemyDeguRock* mOwner; // 4
    sead::Vector3f mHeadPosition; // 8
    sead::Vector3f mFacePosition; // 14
    s32 mFaceJoint; // 20
    s32 unk24; // 24
    s32 mFaceYaw; // 28
    bool mLooksAtPlayer; // 2C
    u8 unk2D[0x3];
    s32 mHeadJoint; // 30
    s32 mHeadYaw; // 34
    s32 mSwingAngle; // 38
    s32 mWaveSize; // 3C
    s32 mWavePhase; // 40
    bool mIsSwinging; // 44
    bool mIsIceKnockBack; // 45
    u8 unk46[0x2];
    ActorModel* mModel; // 48
    s32 mForeheadJoint; // 4C
    s32 mNeckJoints[6]; // 50
    f32 mNeckStretch; // 68
    s32 mTilt; // 6C
    s32 mStartTilt; // 70
    s32 mTargetTilt; // 74
    Timer mTiltTimer; // 78
    s32 mTiltDirection; // 84
    s32 mTiltCurve; // 88
    s32 mRootJoint; // 8C
};
