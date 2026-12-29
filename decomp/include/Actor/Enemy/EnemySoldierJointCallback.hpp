#pragma once

#include "Actor/JointCallback.hpp"
#include "Types.hpp"

class EnemyBase;
class EnemySoldierJointCallback;
class H3dSkeletonState;
struct S_C_006E6E08_4;
struct S_C_006E6E08_4_40C;
struct S_C_006E6E08_4_40C_24;

// 0x410 bytes, as far as is known
struct S_C_006E6E08_4
{
    u8 unk0[0x40c];
    S_C_006E6E08_4_40C* unk40C; // 40C
};

// 0x18 bytes, as far as is known
struct S_C_006E6E08_4_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006E6E08_4_40C
{
    u8 unk0[0x24];
    S_C_006E6E08_4_40C_24* unk24; // 24
};

// Turns the head and, less, the chest of a soldier.
// 0x14 bytes, as far as is known
class EnemySoldierJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* a1, s32 joint); // 0038F1D4 v00

    EnemyBase* mOwner; // 4
    s32 mHeadJoint; // 8
    s32 mChestJoint; // C
    s32 mAngle; // 10
};
