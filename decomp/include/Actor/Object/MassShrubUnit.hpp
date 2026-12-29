#pragma once

#include "Actor/Object/MassBase.hpp"
#include "Actor/Object/MassShrubContactDelegate.hpp"
#include "Actor/Object/MassShrubState.hpp"
#include "Collision/HitKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorModel;
class CollisionBody;
class ConstantColorHook;
class ContactInfo;
class HitInfo;
class MassShrubUnit;
struct S_002389D0_7C;
struct S_002389D0_8C;
struct S_002389D0_8_0;
struct S_002389D0_9C;
struct S_002389D0_A0;
struct S_002389D0_CC;

// 0x3c bytes, as far as is known
struct S_002389D0_CC
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x40 bytes, as far as is known
struct S_002389D0_9C
{
    u8 unk0[0x3d];
    u8 unk3D; // 3D
    u8 unk3E[0x2];
};

// 0x40 bytes, as far as is known
struct S_002389D0_A0
{
    u8 unk0[0x3d];
    u8 unk3D; // 3D
    u8 unk3E[0x2];
};

// One shrub of a MassShrubBase.
// 0xd8 bytes, as far as is known
class MassShrubUnit
{
public:
    MassShrubUnit(); // 00239470
    bool onHit(ContactInfo* contact); // 00238988
    bool onTouch(ContactInfo* contact); // 00239330
    void updateFly(); // 002389D0
    void checkHit(HitKind* kind, sead::Vector3f* position); // 00238DD4
    bool updateShake(); // 0023934C

    MassShrubState mState; // 0
    u8 unk1[0x3];
    s32 unk4; // 4
    ActorModel* mBaseModel; // 8
    ActorModel* mTopModel; // C
    sead::Vector3f mStartPosition; // 10
    sead::Vector3f mPosition; // 1C
    sead::Vector3f mVelocity; // 28
    sead::Vector3f mDirection; // 34
    f32 mBounceSpeed; // 40
    f32 mSpeed; // 44
    f32 mFadeSpeed; // 48
    f32 mAlpha; // 4C
    s32 mTargetAngle; // 50
    s32 mAngleX; // 54
    s32 mAngleY; // 58
    s32 mAngleZ; // 5C
    s32 mRollSpeed; // 60
    s32 mTiltSpeed; // 64
    s32 mTargetTilt; // 68
    s32 mTargetTwist; // 6C
    s32 mTiltDirection; // 70
    s32 mTiltAngle; // 74
    s32 mTwistAngle; // 78
    CollisionBody* mBody; // 7C
    CollisionBody* mTouchBody; // 80
    s32 mFlyDelay; // 84
    s32 mWaitFrames; // 88
    s32 mFreezeFrames; // 8C
    s32 mFreezeFramesMax; // 90
    f32 mFreezeStep; // 94
    SwordCutCheck mSwordCheck; // 98
    ConstantColorHook* mTopColorHook; // 9C
    ConstantColorHook* mBaseColorHook; // A0
    u32 mOriginalColor; // A4
    u32 mOriginalColor2; // A8
    MassShrubContactDelegate mHitDelegate; // AC
    MassShrubContactDelegate mTouchDelegate; // BC
    HitInfo* mHitInfo; // CC
    HitInfo* mTouchInfo; // D0
    bool mRollsReversed; // D4
    bool mIsShaking; // D5
    u8 unkD6[0x2];
};

// 0x1c bytes, as far as is known
struct S_002389D0_7C
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x14 bytes, as far as is known
struct S_002389D0_8_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_002389D0_8C
{
    u8 unk0[0x4];
};
