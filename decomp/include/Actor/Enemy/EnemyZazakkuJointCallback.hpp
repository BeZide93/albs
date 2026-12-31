#pragma once

#include "Actor/JointCallback.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyZazakku;
class H3dSkeletonState;

// Turns the head of a Zazak: 70 percent of the angle in the head's joint, the rest in the chest's.
// 0x30 bytes, as far as is known
class EnemyZazakkuJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* a1, s32 joint); // 00393410 v00
    void update(); // 00393270

    EnemyZazakku* mOwner; // 4
    ActorModel* mModel; // 8
    s32 mHeadJoint; // C
    s32 mChestJoint; // 10
    s32 mAngle; // 14
    s32 mTargetAngle; // 18
    Timer mSwingTimer; // 1C
    s32 mTargetId; // 28
    s32 mMode; // 2C
};
