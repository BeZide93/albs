#pragma once

#include "Actor/JointCallback.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class H3dSkeletonState;
class MapleBase;
class MapleBroomJointCallback;
struct S_C_006E3444_4;
struct S_C_006E3444_4_4B8;
struct S_C_006E3444_4_4B8_24;

// 0x4bc bytes, as far as is known
struct S_C_006E3444_4
{
    u8 unk0[0x4b8];
    S_C_006E3444_4_4B8* unk4B8; // 4B8
};

// 0x18 bytes, as far as is known
struct S_C_006E3444_4_4B8_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006E3444_4_4B8
{
    u8 unk0[0x24];
    S_C_006E3444_4_4B8_24* unk24; // 24
};

// Keeps the place of the broom's joint, where the player sits.
// 0x14 bytes, as far as is known
class MapleBroomJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* a1, s32 joint); // 0034CC44 v00

    MapleBase* mOwner; // 4
    sead::Vector3f mPosition; // 8
};
