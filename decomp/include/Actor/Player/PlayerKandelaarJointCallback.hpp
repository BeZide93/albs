#pragma once

#include "Actor/JointCallback.hpp"
#include "Types.hpp"

class H3dSkeletonState;
class PlayerKandelaar;
class PlayerKandelaarJointCallback;
struct S_C_006EF844_4;
struct S_C_006EF844_4_4;
struct S_C_006EF844_4_4_24;

// 0x48 bytes, as far as is known
struct S_C_006EF844_4
{
    u8 unk0[0x4];
    S_C_006EF844_4_4* unk4; // 4
    u8 unk8[0x2c];
    s32 unk34; // 34
    u8 unk38[0x4];
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
};

// 0x28 bytes, as far as is known
struct S_C_006EF844_4_4
{
    u8 unk0[0x24];
    S_C_006EF844_4_4_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_C_006EF844_4_4_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0xc bytes, as far as is known
class PlayerKandelaarJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* skeletonState, s32 joint); // 003B5790 v00

    PlayerKandelaar* mOwner; // 4
    s32 mJoint; // 8
};
