#pragma once

#include "Actor/JointCallback.hpp"
#include "Types.hpp"

class H3dSkeletonState;
class PlayerFresco;
class PlayerFrescoJointCallback;
struct S_C_006EF744_4;

// 0xec bytes, as far as is known
struct S_C_006EF744_4
{
    u8 unk0[0xd8];
    s32 unkD8; // D8
    u8 unkDC[0x4];
    s32 unkE0; // E0
    s32 unkE4; // E4
    s32 unkE8; // E8
};

// Lets the lamp swing in the hand of the painting.
// 0xc bytes, as far as is known
class PlayerFrescoJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* skeleton, s32 joint); // 002D1BB8 v00

    PlayerFresco* mFresco; // 4
    s32 mJoint; // 8
};
