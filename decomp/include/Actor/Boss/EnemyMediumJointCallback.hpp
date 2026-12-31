#pragma once

#include "Actor/JointCallback.hpp"
#include "Types.hpp"

class EnemyMedium;
class EnemyMediumJointCallback;
class H3dSkeletonState;
struct S_C_006E38DC_4;
struct S_C_006E38DC_4_40C;
struct S_C_006E38DC_4_40C_24;

// 0x410 bytes, as far as is known
struct S_C_006E38DC_4
{
    u8 unk0[0x40c];
    S_C_006E38DC_4_40C* unk40C; // 40C
};

// 0x18 bytes, as far as is known
struct S_C_006E38DC_4_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006E38DC_4_40C
{
    u8 unk0[0x24];
    S_C_006E38DC_4_40C_24* unk24; // 24
};

// 0x10 bytes, as far as is known
class EnemyMediumJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* a1, s32 joint); // 0035A2AC v00

    EnemyMedium* mMedium; // 4
    s32 mJoint; // 8
    s32 mAngle; // C
};
