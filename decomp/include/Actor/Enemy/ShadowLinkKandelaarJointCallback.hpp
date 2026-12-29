#pragma once

#include "Actor/JointCallback.hpp"
#include "Types.hpp"

class H3dSkeletonState;
struct S_C_006EF838_4;
struct S_C_006EF838_4_40;
struct S_C_006EF838_4_40_24;
class ShadowLinkKandelaar;
class ShadowLinkKandelaarJointCallback;

// 0x64 bytes, as far as is known
struct S_C_006EF838_4
{
    u8 unk0[0x40];
    S_C_006EF838_4_40* unk40; // 40
    u8 unk44[0xc];
    s32 unk50; // 50
    u8 unk54[0x4];
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
};

// 0x28 bytes, as far as is known
struct S_C_006EF838_4_40
{
    u8 unk0[0x24];
    S_C_006EF838_4_40_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_C_006EF838_4_40_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0xc bytes, as far as is known
class ShadowLinkKandelaarJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* skeletonState, s32 joint); // 003AFE34 v00

    ShadowLinkKandelaar* mOwner; // 4
    s32 mJoint; // 8
};
