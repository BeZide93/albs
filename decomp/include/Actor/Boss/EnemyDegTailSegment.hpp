#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class Collider;
class CollisionShape;
class EnemyDegTailDelegate;
class EnemyDegTailSegment;
class EnemyParam;
struct S_0019FD08_410;
struct S_0019FD08_410_14;
struct S_0019FD08_510;
struct S_001A1364_11D4;
struct S_001A159C_11E0;

// 0x5 bytes, as far as is known
struct S_0019FD08_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0x18 bytes, as far as is known
struct S_0019FD08_410
{
    u8 unk0[0x14];
    S_0019FD08_410_14* unk14; // 14
};

// One of the four pieces behind the head.
// 0x48 bytes, as far as is known
class EnemyDegTailSegment
{
public:
    EnemyDegTailSegment(); // 001A0A5C

    sead::Vector3f mPosition; // 0
    ActorModel* mModel; // C
    Animator* mAnimator; // 10
    Animator* mMaterialAnimator; // 14
    s32 mAngle; // 18
    sead::Vector3f mScale; // 1C
    f32 mShakeSize; // 28
    f32 mShakeScale; // 2C
    u8 mShakeFrames; // 30
    bool mIsExploding; // 31
    bool mHasExploded; // 32
    u8 unk33[0x1];
    Collider* mCollider; // 34
    CollisionShape* mShape; // 38
    CollisionShape* mHitShape; // 3C
    EnemyDegTailDelegate* mCollideDelegate; // 40
    EnemyDegTailDelegate* mHitDelegate; // 44
};

// 0x20 bytes, as far as is known
struct S_0019FD08_410_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x3];
};

// 0x4 bytes, as far as is known
struct S_001A1364_11D4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001A159C_11E0
{
    u8 unk0[0x4];
};

extern s32 sEnemyDegTailRollEndAngle;
extern EnemyParam sEnemyDegTailParam;
