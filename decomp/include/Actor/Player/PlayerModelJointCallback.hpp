#pragma once

#include "Actor/JointCallback.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class H3dSkeletonState;
class PlayerModel;
class PlayerModelJointCallback;
struct S_C_006E5940_4;
struct S_C_006E5940_4_10;
struct S_C_006E5940_4_10_24;
struct S_C_006E5940_4_13C;
class SpringVector3f;

// A position that swings to its target like a spring.
// 0x18 bytes, as far as is known
class SpringVector3f
{
public:
    f32 update(sead::Vector3f* target, f32 rate, f32 damping); // 0014D7F4
    bool updateUntilStill(sead::Vector3f* target, f32 rate, f32 damping, f32 stopSpeed); // 0014D8A4

    sead::Vector3f mValue; // 0
    sead::Vector3f mVelocity; // C
};

// 0xf4 bytes, as far as is known
struct S_C_006E5940_4
{
    u8 unk0[0x10];
    S_C_006E5940_4_10* unk10; // 10
    u8 unk14[0x3e];
    s16 unk52; // 52
    u8 unk54[0x30];
    s32 unk84; // 84
    s32 unk88; // 88
    u8 unk8C[0x4];
    s32 unk90; // 90
    u8 unk94[0x4];
    s32 unk98; // 98
    u8 unk9C[0x20];
    sead::Vector3f unkBC; // BC
    u8 unkC8[0x2];
    u8 unkCA; // CA
    u8 unkCB; // CB
    u8 unkCC[0x1];
    u8 unkCD; // CD
    u8 unkCE[0x2];
    sead::Vector3f unkD0; // D0
    SpringVector3f unkDC; // DC
};

// 0x28 bytes, as far as is known
struct S_C_006E5940_4_10
{
    u8 unk0[0x24];
    S_C_006E5940_4_10_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_C_006E5940_4_10_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0xc bytes, as far as is known
struct S_C_006E5940_4_13C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// Turns the player's head and upper body toward what the player looks at, joint by joint, while the model is animated.
// 0x8 bytes, as far as is known
class PlayerModelJointCallback : public JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* skeletonState, s32 joint); // 003790A0 v00

    PlayerModel* mPlayerModel; // 4
};
