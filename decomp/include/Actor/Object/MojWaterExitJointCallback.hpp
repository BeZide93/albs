#pragma once

#include "Actor/JointCallback.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class H3dSkeletonState;
class MojWaterExit;
class MojWaterExitJointCallback;
struct S_C_006E9D84_4;
struct S_C_006E9D84_4_428;
struct S_C_006E9D84_4_428_24;

// 0x42c bytes, as far as is known
struct S_C_006E9D84_4
{
    u8 unk0[0x428];
    S_C_006E9D84_4_428* unk428; // 428
};

// 0x18 bytes, as far as is known
struct S_C_006E9D84_4_428_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006E9D84_4_428
{
    u8 unk0[0x24];
    S_C_006E9D84_4_428_24* unk24; // 24
};

// 0x18 bytes, as far as is known
class MojWaterExitJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* a1, s32 joint); // 003BB680 v00

    MojWaterExit* mOwner; // 4
    sead::Vector3f mJointPosition; // 8
    s32 mJoint; // 14
};
