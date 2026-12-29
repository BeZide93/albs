#pragma once

#include "Actor/Object/MassBase.hpp"
#include "Actor/Object/MassGrassContactDelegate.hpp"
#include "Actor/Object/MassGrassState.hpp"
#include "Actor/Object/MassGrassTouchDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorModel;
class CollisionBody;
class CollisionShape;
class ConstantColorHook;
class ContactInfo;
class HitInfo;
class MassGrassUnit;
struct S_00235B30_;
class TextureHook;

// 0x4 bytes, as far as is known
struct S_00235B30_
{
    s32 unk0; // 0
};

// One tuft of a MassGrassBase.
// 0x104 bytes, as far as is known
class MassGrassUnit
{
public:
    MassGrassUnit(); // 00235DC8
    bool onArrowContact(ContactInfo* contact); // 00235AC0
    void onTouch(s32* actorId, bool isTouching); // 00235B30
    bool onActorContact(ContactInfo* contact); // 00235D50
    bool onHit(ContactInfo* contact); // 00235D88

    MassGrassState mState; // 0
    u8 unk1[0x3];
    s32 unk4; // 4
    ActorModel* mModel; // 8
    ActorModel* mHoleModel; // C
    ConstantColorHook* mColorHook; // 10
    TextureHook* mTextureHook; // 14
    TextureHook* mFrozenTextureHook; // 18
    CollisionShape* mShape; // 1C
    Collider mCollider; // 20
    HitInfo* mHitInfo; // 84
    CollisionBody* mBody; // 88
    MassGrassContactDelegate mHitDelegate; // 8C
    MassGrassContactDelegate mActorDelegate; // 9C
    MassGrassContactDelegate mArrowDelegate; // AC
    MassGrassTouchDelegate mTouchDelegate; // BC
    SwordCutCheck mSwordCheck; // CC
    s32 mTiltDirection; // D0
    s32 mTwistAngle; // D4
    s32 mTiltAngle; // D8
    s32 mTargetTwist; // DC
    s32 mTargetTilt; // E0
    s32 mTiltSpeed; // E4
    u16 mWaitFrames; // E8
    u8 mVariation; // EA
    u8 unkEB[0x1];
    s32 mFreezeFrames; // EC
    s32 mFreezeFramesMax; // F0
    f32 mFreezeStep; // F4
    u32 mOriginalColor; // F8
    u32 mOriginalColor2; // FC
    bool mIsSwaying; // 100
    bool mHidesNoEnemy; // 101
    bool mIsActorTouching; // 102
    bool mIsBombed; // 103
};

void spawnGrassEnemy(sead::Vector3f* position, s32 kind); // 002F8F5C

extern s32 cActorId_MassGrass;
extern s32 cActorId_MassGrassDark;
extern s32 cActorId_MassLawnLight;
extern s32 cActorId_MassLawnDark;
extern s32 sGrassEnemyActorIds[14];
