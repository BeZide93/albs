#pragma once

#include "Actor/JointCallback.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class H3dSkeletonState;
class MojTombBase;
class MojTombJointCallback;
struct S_C_006E6590_4;
struct S_C_006E6590_4_52C;
struct S_C_006E6590_4_52C_24;

// 0x530 bytes, as far as is known
struct S_C_006E6590_4
{
    u8 unk0[0x52c];
    S_C_006E6590_4_52C* unk52C; // 52C
};

// 0x18 bytes, as far as is known
struct S_C_006E6590_4_52C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006E6590_4_52C
{
    u8 unk0[0x24];
    S_C_006E6590_4_52C_24* unk24; // 24
};

// Takes the place of the gravestone out of the model's joint.
// 0x18 bytes, as far as is known
class MojTombJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* a1, s32 joint); // 00388348 v00

    MojTombBase* mOwner; // 4
    sead::Vector3f mPosition; // 8
    s32 mJoint; // 14
};
