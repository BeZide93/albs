#pragma once

#include "Actor/JointCallback.hpp"
#include "Types.hpp"

class BlackShueyesTriangleJointCallback;
class EnemyBlackShueyes;
class H3dSkeletonState;
struct S_C_006E99E0_4;
struct S_C_006E99E0_4_970;
struct S_C_006E99E0_4_970_24;

// 0x18 bytes, as far as is known
struct S_C_006E99E0_4_970_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0xa4c bytes, as far as is known
struct S_C_006E99E0_4
{
    u8 unk0[0x970];
    S_C_006E99E0_4_970* unk970; // 970
    u8 unk974[0xd4];
    S_C_006E99E0_4_970* unkA48; // A48
};

// 0x34 bytes, as far as is known
struct S_C_006E99E0_4_970
{
    u8 unk0[0x24];
    S_C_006E99E0_4_970_24* unk24; // 24
    u8 unk28[0x8];
    u8 unk30; // 30
    u8 unk31[0x3];
};

// Puts the corners of the triangle of light at the three balls.
// 0x18 bytes, as far as is known
class BlackShueyesTriangleJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* skeletonState, s32 joint); // 003B6DEC v00

    EnemyBlackShueyes* mOwner; // 4
    s32 mTopJoint; // 8
    s32 mLeftJoint; // C
    s32 mRightJoint; // 10
    bool mIsMain; // 14
    u8 unk15[0x3];
};
