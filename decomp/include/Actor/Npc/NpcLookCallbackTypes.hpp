#pragma once

#include "Actor/JointCallback.hpp"
#include "Types.hpp"

class H3dSkeletonState;
class NpcBase;
class NpcLookCallback;
struct S_C_006DC864_4;
struct S_C_006DC864_4_7A0;
struct S_C_006DC864_4_7A0_24;

// 0x8b0 bytes, as far as is known
struct S_C_006DC864_4
{
    u8 unk0[0x7a0];
    S_C_006DC864_4_7A0* unk7A0; // 7A0
    u8 unk7A4[0x108];
    s32 unk8AC; // 8AC
};

// 0x18 bytes, as far as is known
struct S_C_006DC864_4_7A0_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006DC864_4_7A0
{
    u8 unk0[0x24];
    S_C_006DC864_4_7A0_24* unk24; // 24
};

// Turns the head and the upper body of an NPC toward what it looks at while the matrices of its model are made.
// 0x1c bytes, as far as is known
class NpcLookCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* skeleton, s32 joint); // 002CB758 v00

    NpcBase* mOwner; // 4
    s32 mHeadJoint; // 8
    s32 mSpineJoint; // C
    s32 mHeadPitch; // 10
    s32 mHeadYaw; // 14
    s32 mSpineYaw; // 18
};
