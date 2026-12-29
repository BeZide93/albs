#pragma once

#include "Actor/JointCallback.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorModel;
class H3dSkeletonState;
class ObjSquirrelJointCallback;
struct S_C_006E98F8_4;
struct S_C_006E98F8_4_24;

// 0x18 bytes, as far as is known
struct S_C_006E98F8_4_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006E98F8_4
{
    u8 unk0[0x24];
    S_C_006E98F8_4_24* unk24; // 24
};

// Turns the head and the body where the squirrel is looking in a battle. The two joints that would follow the head are never set.
// 0x38 bytes, as far as is known
class ObjSquirrelJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* a1, s32 joint); // 003B4FAC v00

    ActorModel* mModel; // 4
    s32 mHeadJoint; // 8
    s32 mBodyJoint; // C
    s32 mAngle; // 10
    s32 mFollowJoint; // 14
    s32 mFollowJoint2; // 18
    u8 unk1C[0x4];
    sead::Vector3f mHeadPosition; // 20
    sead::Vector3f mFollowPosition; // 2C
};
