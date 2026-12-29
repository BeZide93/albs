#pragma once

#include "Actor/JointCallback.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyMediumGanon;
class EnemyMediumGanonJointCallback;
class H3dSkeletonState;
struct S_C_006E83C0_8;
struct S_C_006E83C0_8_24;

// 0x18 bytes, as far as is known
struct S_C_006E83C0_8_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006E83C0_8
{
    u8 unk0[0x24];
    S_C_006E83C0_8_24* unk24; // 24
};

// Turns the head and the chest of Yuga Ganon to the target, and twists the arm with the trident.
// 0x44 bytes, as far as is known
class EnemyMediumGanonJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* skeleton, s32 joint); // 003A42E8 v00
    void update(); // 003A40E4
    void setMode(s32 mode); // 003A42B0

    EnemyMediumGanon* mOwner; // 4
    ActorModel* mModel; // 8
    s32 mHeadJoint; // C
    s32 mChestJoint; // 10
    s32 mArmJoint; // 14
    s32 mAngle; // 18
    s32 mTargetAngle; // 1C
    Timer mSwingTimer; // 20
    s32 mTargetActorId; // 2C
    s32 mMode; // 30
    s32 mArmMode; // 34
    s32 mArmAngle; // 38
    f32 mTargetHeadRate; // 3C
    f32 mHeadRate; // 40
};
