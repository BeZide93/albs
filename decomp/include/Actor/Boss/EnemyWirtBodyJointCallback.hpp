#pragma once

#include "Actor/JointCallback.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyWirtBody;
class EnemyWirtBodyJointCallback;
class H3dSkeletonState;
struct S_C_006E32C0_4;
struct S_C_006E32C0_4_40C;
struct S_C_006E32C0_4_40C_24;

// 0x410 bytes, as far as is known
struct S_C_006E32C0_4
{
    u8 unk0[0x40c];
    S_C_006E32C0_4_40C* unk40C; // 40C
};

// 0x18 bytes, as far as is known
struct S_C_006E32C0_4_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006E32C0_4_40C
{
    u8 unk0[0x24];
    S_C_006E32C0_4_40C_24* unk24; // 24
};

// 0x38 bytes, as far as is known
class EnemyWirtBodyJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* a1, s32 joint); // 0034C7C8 v00

    EnemyWirtBody* mOwner; // 4
    s32 mRootJoint; // 8
    s32 mEyeJoint; // C
    s32 mUpperEyelidJoint; // 10
    s32 mLowerEyelidJoint; // 14
    s32 mUpperEyelidAngle; // 18
    s32 mLowerEyelidAngle; // 1C
    sead::Vector3f mRootPosition; // 20
    sead::Vector3f mEyePosition; // 2C
};
