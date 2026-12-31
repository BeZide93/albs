#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjFireBallDelegate.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class CollisionShape;
class ContactInfo;
class ObjFireBall;
struct S_0018B874;
struct S_ObjFireBall_528;

// 0x4 bytes, as far as is known
struct S_ObjFireBall_528
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0018B874
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// The ball of fire from the fire rod of the player or of Shadow Link; it flies in an arc and becomes a pillar of fire where it lands.
// 0x5ac bytes
class ObjFireBall : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(ObjFireBall, Actor);
    ObjFireBall(ActorParam* param); // 0018C3C4
    ~ObjFireBall(); // 0018C890
    virtual void calc(); // 0018BD10 v1C
    virtual sead::Vector3f* getScale(); // v4C
    void updateCollision(); // 0018B064
    void updatePosition(); // 0018B58C
    bool onMoveContact(ContactInfo* contact); // 0018B9A4
    void burst(); // 0018BC14
    bool onAttackContact(ContactInfo* contact); // 0018C220
    bool onGroundContact(ContactInfo* contact); // 0018C300
    bool onBelowContact(ContactInfo* contact); // 0018C364
    bool onHit(ContactInfo* contact); // 0018C388
    void breakApart(); // 0018B718
    void setShotByShadowLink(); // 0018AFD4
    static ObjFireBall* create(sead::Vector3f* position, sead::Vector3f* velocity, s32 angle, s16 isLv2, s32 ownerId); // 0018B874

    CollisionShape* mShape; // 40C
    Collider mCollider; // 410
    CollisionShape* mLowShape; // 474
    Collider mLowCollider; // 478
    s32 mSpinAngle; // 4DC
    sead::Vector3f mScale; // 4E0
    bool mIsLv2; // 4EC
    bool mIsFalling; // 4ED
    bool mHitsWall; // 4EE
    bool mHitsWater; // 4EF
    bool mHitsLava; // 4F0
    bool mHasLanded; // 4F1
    bool mGrazesWall; // 4F2
    bool mIsAboveWater; // 4F3
    sead::Vector3f mLavaNormal; // 4F4
    sead::Vector3f mLavaPosition; // 500
    s32 mOwnerId; // 50C
    FallMotion mFallMotion; // 510
    f32 mShotHeight; // 524
    s32 mFrames; // 528
    sead::Vector3f mShotPosition; // 52C
    bool mHasLowCollider; // 538
    bool mBurstsLater; // 539
    bool mIsBlocked; // 53A
    s8 mSlopeFrames; // 53B
    s8 mStillFrames; // 53C
    u8 unk53D[0x1];
    s16 mVerticalFrames; // 53E
    ObjFireBallDelegate mHitDelegate; // 540
    ObjFireBallDelegate mAttackDelegate; // 550
    HitInfo mHitInfo; // 560
    s32 mLight; // 5A8
};

extern s32 cActorId_MojIceCube;
