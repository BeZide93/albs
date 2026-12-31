#pragma once

#include "Actor/JointCallback.hpp"
#include "Types.hpp"

class EnemyTektight;
class EnemyTektightJointCallback;
class H3dSkeletonState;
struct S_C_006E812C_4;
struct S_C_006E812C_4_40C;
struct S_C_006E812C_4_40C_24;

// 0x410 bytes, as far as is known
struct S_C_006E812C_4
{
    u8 unk0[0x40c];
    S_C_006E812C_4_40C* unk40C; // 40C
};

// 0x18 bytes, as far as is known
struct S_C_006E812C_4_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006E812C_4_40C
{
    u8 unk0[0x24];
    S_C_006E812C_4_40C_24* unk24; // 24
};

// Turns the eye toward the player.
// 0x10 bytes, as far as is known
class EnemyTektightJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* skeleton, s32 joint); // 003A066C v00

    EnemyTektight* mOwner; // 4
    s32 mJoint; // 8
    s32 mAngle; // C
};
