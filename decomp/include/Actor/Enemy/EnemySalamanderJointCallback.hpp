#pragma once

#include "Actor/JointCallback.hpp"
#include "Types.hpp"

class EnemySalamander;
class EnemySalamanderJointCallback;
class H3dSkeletonState;
struct S_C_006E8FA4_4;
struct S_C_006E8FA4_4_40C;
struct S_C_006E8FA4_4_40C_24;

// 0x410 bytes, as far as is known
struct S_C_006E8FA4_4
{
    u8 unk0[0x40c];
    S_C_006E8FA4_4_40C* unk40C; // 40C
};

// 0x18 bytes, as far as is known
struct S_C_006E8FA4_4_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006E8FA4_4_40C
{
    u8 unk0[0x24];
    S_C_006E8FA4_4_40C_24* unk24; // 24
};

// Bends the body into the turn: the hip first, then the two joints of the tail.
// 0x20 bytes, as far as is known
class EnemySalamanderJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* a1, s32 joint); // 003AE670 v00

    EnemySalamander* mOwner; // 4
    s32 mHipJoint; // 8
    s32 mTail1Joint; // C
    s32 mTail2Joint; // 10
    s32 mHipAngle; // 14
    s32 mTail1Angle; // 18
    s32 mTail2Angle; // 1C
};
