#pragma once

#include "Actor/JointCallback.hpp"
#include "Types.hpp"

class H3dSkeletonState;
struct S_C_006EAC34_4;
struct S_C_006EAC34_4_10;
struct S_C_006EAC34_4_14;
struct S_C_006EAC34_4_14_24;
class ShadowLinkJointCallback;
class ShadowLinkModel;

// 0x40 bytes, as far as is known
struct S_C_006EAC34_4
{
    u8 unk0[0x10];
    S_C_006EAC34_4_10* unk10; // 10
    S_C_006EAC34_4_14* unk14; // 14
    u8 unk18[0x1c];
    s32 unk34; // 34
    u8 unk38[0x4];
    s32 unk3C; // 3C
};

// 0x18 bytes, as far as is known
struct S_C_006EAC34_4_14_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_C_006EAC34_4_14
{
    u8 unk0[0x24];
    S_C_006EAC34_4_14_24* unk24; // 24
};

// 0x4f0 bytes, as far as is known
struct S_C_006EAC34_4_10
{
    u8 unk0[0x4e4];
    f32 unk4E4; // 4E4
    f32 unk4E8; // 4E8
    f32 unk4EC; // 4EC
};

// Turns the head to the player and keeps the hand and shoulder upright in some animations.
// 0x10 bytes, as far as is known
class ShadowLinkJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* skeletonState, s32 joint); // 003C3594 v00

    ShadowLinkModel* mOwner; // 4
    s32 mHeadJoint; // 8
    s32 mLookAngle; // C
};
