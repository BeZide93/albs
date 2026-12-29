#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Enemy/JavelinState.hpp"
#include "Actor/Enemy/ObjJavelinDelegate.hpp"
#include "Actor/Object/ObjJavelin_40C.hpp"
#include "Actor/Object/ThrowGuide.hpp"
#include "Collision/Collider.hpp"
#include "Collision/ContactListenerDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorBase;
class ActorModel;
class ActorParam;
class CollisionShape;
class ContactInfo;
class ObjJavelin;
struct S_ObjJavelin_504;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjJavelin_504
{
    u8 unk0[0x4];
};

// A javelin that an enemy throws: it sticks in what it hits, or falls off if something reflects it.
// 0x594 bytes
class ObjJavelin : public Actor, public ObjJavelin_40C
{
public:
    SEAD_RTTI_OVERRIDE(ObjJavelin, Actor);
    ObjJavelin(ActorParam* param); // 00142BE8
    ~ObjJavelin(); // 00143074
    virtual void calc(); // 00142A6C v1C
    virtual void postCalc(s32 result); // 00141FA8 v20
    virtual bool onLineContact(ContactInfo* contact); // v4C
    void changeState(JavelinState state); // 00141D9C
    void move(); // 00141FB4
    void updateModel(bool isShadowFading); // 001424F0
    bool recordHit(ContactInfo* contact); // 00142474
    static ActorBase* create(sead::Vector3f* position, s32 angle, s32 parentId, s32 modelNum); // 001428D0
    bool onMoveContact(ContactInfo* contact); // 00142978
    bool onHit(ContactInfo* contact); // 00142A90
    void throwAt(sead::Vector3f* target, sead::Matrix34f* matrix); // 00141A3C

    ContactListenerDelegate mDefaultLineDelegate; // 410
    ObjJavelinDelegate mHitDelegate; // 420
    ObjJavelinDelegate mMoveDelegate; // 430
    ThrowGuide mThrowGuide; // 440
    ContactListenerDelegate* mLineDelegate; // 48C
    ActorModel* mModel; // 490
    Shadow* mShadow; // 494
    CollisionShape* mShape; // 498
    Collider mCollider; // 49C
    JavelinState mState; // 500
    u8 unk501[0x3];
    s32 mStateTimer; // 504
    f32 mGravity; // 508
    s32 mPitch; // 50C
    s32 mRoll; // 510
    s32 mHitActorId; // 514
    sead::Vector3f mHitActorPosition; // 518
    sead::Vector3f mHitPosition; // 524
    sead::Vector3f mTipOffset; // 530
    sead::Vector3f mLineStart; // 53C
    sead::Matrix34f mThrowMatrix; // 548
    u8 unk578[0x10];
    f32 mRotationRate; // 588
    f32 mShadowRate; // 58C
    bool mIsPlayerTouched; // 590
    u8 unk591[0x3];
};

extern s32 cActorId_ObjJavelin;
extern s32 cActorId_EnemyMoriblinShooterSpear;
extern s32 sObjJavelinFallPitchMax;
extern sead::Vector3f sObjJavelinShapeOffset;
extern sead::Vector3f sObjJavelinTipOffset;
