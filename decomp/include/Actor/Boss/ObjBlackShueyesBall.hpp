#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Boss/BlackShueyesBallEffect.hpp"
#include "Actor/Boss/ObjBlackShueyesBallDelegate.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class EnemyBlackShueyes;
class Shadow;

// 0x4a8 bytes
class ObjBlackShueyesBall : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(ObjBlackShueyesBall, Actor);
    ObjBlackShueyesBall(ActorParam* param); // 0037591C
    ~ObjBlackShueyesBall(); // 00375C3C
    virtual void calc(); // 003754D8 v1C
    bool onHit(ContactInfo* contact); // 00374EF4
    void startShot(); // 00375314
    bool onAttackContact(ContactInfo* contact); // 003758F4
    void setEffect(BlackShueyesBallEffect kind); // 00374FA0
    void startWarp(bool isShrinking, s32 frames); // 00375288
    void shoot(s32 delay); // 003752C4
    void returnToRing(); // 003752F8
    static void create(s16 index, EnemyBlackShueyes* boss, bool isMain, bool isReappearing); // 00375430

    StateMachine<ObjBlackShueyesBall> mStateMachine; // 40C
    ObjBlackShueyesBallDelegate mAttackDelegate; // 430
    ObjBlackShueyesBallDelegate mHitDelegate; // 440
    Collider* mCollider; // 450
    CollisionShape* mShape; // 454
    ActorModel* mModel; // 458
    Shadow* mShadow; // 45C
    sead::Vector3f mShotTarget; // 460
    sead::Vector3f mShotStart; // 46C
    xlink::HandleELink mWaitEffect; // 478
    xlink::HandleELink mAttackEffect; // 480
    xlink::HandleELink mTriangleEffect; // 488
    f32 mScaleRate; // 490
    s32 mShotDelay; // 494
    s32 mWarpTimer; // 498
    s32 mWarpFrames; // 49C
    BlackShueyesBallEffect mEffectKind; // 4A0
    bool mIsShot; // 4A1
    bool mIsReturning; // 4A2
    bool mIsShrinking; // 4A3
    bool mReturnsToRing; // 4A4
    bool mIsNew; // 4A5
    u8 unk4A6[0x2];
};
