#pragma once

#include "Actor/JointCallback.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyRopa;
class EnemyRopaJointCallback;
class H3dSkeletonState;
struct S_C_006E8010_8;
struct S_C_006E8010_8_24;

// 0x28 bytes, as far as is known
struct S_C_006E8010_8
{
    u8 unk0[0x24];
    S_C_006E8010_8_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_C_006E8010_8_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// Tilts the whole body about its foot, away from a direction.
// 0x30 bytes, as far as is known
class EnemyRopaJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* skeleton, s32 joint); // 0039FC50 v00

    EnemyRopa* mOwner; // 4
    ActorModel* mModel; // 8
    s32 mTilt; // C
    s32 mStartTilt; // 10
    s32 mTargetTilt; // 14
    Timer mTimer; // 18
    s32 mTiltDirection; // 24
    s32 mTiltCurve; // 28
    s32 mJoint; // 2C
};
