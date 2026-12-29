#pragma once

#include "Actor/JointCallback.hpp"
#include "Types.hpp"

class EnemyLynel;
class EnemyLynelJointCallback;
class H3dSkeletonState;
struct S_C_006E3714_4;
struct S_C_006E3714_4_40C;
struct S_C_006E3714_4_40C_24;

// 0x410 bytes, as far as is known
struct S_C_006E3714_4
{
    u8 unk0[0x40c];
    S_C_006E3714_4_40C* unk40C; // 40C
};

// 0x18 bytes, as far as is known
struct S_C_006E3714_4_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006E3714_4_40C
{
    u8 unk0[0x24];
    S_C_006E3714_4_40C_24* unk24; // 24
};

// Turns the head of a Lynel: 70 percent of the angle in the head's joint, the rest in the chest's.
// 0x1c bytes, as far as is known
class EnemyLynelJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* a1, s32 joint); // 00359794 v00

    EnemyLynel* mOwner; // 4
    s32 mHeadJoint; // 8
    s32 mChestJoint; // C
    u8 unk10[0x4];
    s32 mAngle; // 14
    s32 unk18; // 18
};
