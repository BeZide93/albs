#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MojBarrierDelegate.hpp"
#include "Actor/Object/MojBarrierPhase.hpp"
#include "Collision/CollisionBody.hpp"
#include "Event/CameraEvent.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class Collider;
class CollisionShape;
class ContactInfo;
class Event;
class MojBarrier;
struct S_00135778_2C;
struct S_00135778_34;
struct S_MojBarrier_4B8;
struct S_MojBarrier_4D0;
struct S_MojBarrier_4D4;
struct S_MojBarrier_4D8;

// 0x4 bytes, as far as is known
struct S_MojBarrier_4B8
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
struct S_MojBarrier_4D0
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x10];
};

// 0x2 bytes, as far as is known
struct S_00135778_2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

// 0x18 bytes, as far as is known
struct S_MojBarrier_4D8
{
    s32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_MojBarrier_4D4
{
    s32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
};

// 0xa bytes, as far as is known
struct S_00135778_34
{
    u8 unk0[0x8];
    u16 unk8; // 8
};

// The barrier that only the right Master Sword can break.
// 0x60c bytes
class MojBarrier : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_OnHit = 1,
        cState_OnBreak = 2,
    };

    SEAD_RTTI_OVERRIDE(MojBarrier, Actor);
    MojBarrier(ActorParam* param); // 00135C24
    ~MojBarrier(); // 0013636C
    virtual void calc(); // 00135A6C v1C
    virtual void onEventCalc(Event* event); // 001359B0 v28
    virtual bool isInRange(); // 00135A64 v34
    void createAnimators(); // 0013550C
    bool onHit(ContactInfo* contact); // 00135778
    void enterWait(); // 001357FC
    void executeWait(); // 00135BA0
    void enterOnHit(); // 00135800
    void executeOnHit(); // 001354BC
    void enterOnBreak(); // 001358B4
    void executeOnBreak(); // 00135698

    HitInfo mHitInfo; // 40C
    MojBarrierDelegate mHitDelegate; // 454
    CollisionShape* mHitShape; // 464
    CollisionShape* mBodyShape; // 468
    Collider* mCollider; // 46C
    CollisionBody mBody; // 470
    StateMachine<MojBarrier> mStateMachine; // 4B8
    u8 unk4DC[0x1];
    bool mHasAppearFlag; // 4DD
    bool mHasBrokenFlag; // 4DE
    u8 unk4DF[0x1];
    s32 unk4E0; // 4E0
    s32 unk4E4; // 4E4
    f32 unk4E8; // 4E8
    ActorModel* mModel; // 4EC
    Animator* mWaitAnimator; // 4F0
    Animator* mBreakAnimator; // 4F4
    f32 unk4F8; // 4F8
    CameraEvent mEvent; // 4FC
    MojBarrierPhase mPhase; // 604
    u8 unk605[0x3];
    s32 mBreakTimer; // 608
};

extern s32 sMojBarrierCameraAngleX;
extern s32 sMojBarrierCameraAngleY;
extern sead::SafeString sMojBarrierMaterialAnimNames[2];
extern sead::Vector3f sMojBarrierModelOffset;
extern sead::Vector3f sMojBarrierCameraOffset;
