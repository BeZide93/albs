#pragma once

#include "Actor/JointCallback.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyJewelRock;
class EnemyJewelRockJointCallback;
class H3dSkeletonState;
struct S_C_006E75A0_4;
struct S_C_006E75A0_4_40C;
struct S_C_006E75A0_4_40C_24;

// 0x410 bytes, as far as is known
struct S_C_006E75A0_4
{
    u8 unk0[0x40c];
    S_C_006E75A0_4_40C* unk40C; // 40C
};

// 0x18 bytes, as far as is known
struct S_C_006E75A0_4_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006E75A0_4_40C
{
    u8 unk0[0x24];
    S_C_006E75A0_4_40C_24* unk24; // 24
};

// 0x20 bytes, as far as is known
class EnemyJewelRockJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* skeleton, s32 joint); // 0039AF40 v00

    EnemyJewelRock* mOwner; // 4
    s32 mHeadJoint; // 8
    s32 mChestJoint; // C
    s32 mTailJoint; // 10
    s32 mHeadYaw; // 14
    s32 mChestYaw; // 18
    s32 mTailYaw; // 1C
};

extern sead::Matrix34f sZeroMatrix34;
