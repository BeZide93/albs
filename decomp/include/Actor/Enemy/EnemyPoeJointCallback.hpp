#pragma once

#include "Actor/JointCallback.hpp"
#include "Types.hpp"

class EnemyPoe;
class EnemyPoeJointCallback;
class H3dSkeletonState;
struct S_C_006E0784_4;
struct S_C_006E0784_4_40C;
struct S_C_006E0784_4_40C_24;

// 0x410 bytes, as far as is known
struct S_C_006E0784_4
{
    u8 unk0[0x40c];
    S_C_006E0784_4_40C* unk40C; // 40C
};

// 0x18 bytes, as far as is known
struct S_C_006E0784_4_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006E0784_4_40C
{
    u8 unk0[0x24];
    S_C_006E0784_4_40C_24* unk24; // 24
};

// Turns the eye of a Poe in the direction it looks.
// 0x10 bytes, as far as is known
class EnemyPoeJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* a1, s32 joint); // 00320AB8 v00

    EnemyPoe* mOwner; // 4
    s32 mEyeJoint; // 8
    s32 mAngle; // C
};
