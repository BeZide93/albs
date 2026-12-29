#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/ArrowReaction.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjArrowDelegate.hpp"
#include "Actor/Object/ObjArrow_40C.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/ContactListenerDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionShapeCapsule;
class ContactInfo;
class EasedValue;
class ObjArrow;
struct S_004E23AC;
struct S_004E2668;
struct S_ObjArrow_420;
struct S_ObjArrow_4E4;
struct S_ObjArrow_514;
class Shadow;

// 0x1c bytes, as far as is known
class EasedValue
{
public:
    f32 mFrom; // 0
    f32 mTo; // 4
    f32 mStep; // 8
    f32 mProgress; // C
    f32 mValue; // 10
    s32 unk14; // 14
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_ObjArrow_420
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_004E2668
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_ObjArrow_514
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_004E23AC
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_ObjArrow_4E4
{
    u8 unk0[0x4];
};

// An arrow in flight, stuck in something, falling after it bounced off, or sliding out of a wall that shoots.
// 0x55c bytes
class ObjArrow : public Actor, public ObjArrow_40C
{
public:
    enum State {
        cState_Wait = 0,
        cState_Move = 1,
        cState_EraseMove = 2,
        cState_EraseStick = 3,
        cState_Stick = 4,
        cState_Fall = 5,
        cState_EraseFall = 6,
    };

    SEAD_RTTI_OVERRIDE(ObjArrow, Actor);
    ObjArrow(ActorParam* param); // 004E3780
    ~ObjArrow(); // 004E412C
    virtual void calc(); // 004E2F64 v1C
    virtual bool isInRange(); // 004E2390 v34
    virtual bool onContact(ContactInfo* contact); // 004E2964 v4C
    bool onMaterialContact(ContactInfo* contact); // 004E1798
    void updateShape(sead::Vector3f* position); // 004E1EB4
    void updateModel(); // 004E2030
    void react(bool* isBlocked, ArrowReaction reaction, ContactInfo* contact); // 004E23AC
    void startReflect(sead::Vector3f* normal); // 004E2668
    void enterWait(); // 004E1B24
    void executeWait(); // 004E369C
    void enterMove(); // 004E19C8
    void executeMove(); // 004E350C
    void enterEraseMove(); // 004E2224
    void executeEraseMove(); // 004E1FCC
    void enterEraseStick(); // 004E224C
    void executeEraseStick(); // 004E1D6C
    void enterStick(); // 004E1C2C
    void executeStick(); // 004E16E4
    void enterFall(); // 004E18A0
    void executeFall(); // 004E33B8
    void enterEraseFall(); // 004E21AC
    void executeEraseFall(); // 004E1B94
    static void shoot(sead::Vector3f* position, s32 angle, s16 kind, s32 ownerId, f32 speed, s16 model); // 004E2880
    void updateStickVibration(); // 004E1DDC
    void updateFall(); // 004E25B8
    void checkCollision(); // 004E2D30
    bool onHit(ContactInfo* contact); // 004E31DC

    ContactListenerDelegate mListenerDelegate; // 410
    StateMachine<ObjArrow> mStateMachine; // 420
    ObjArrowDelegate mHitDelegate; // 444
    ActorModel* mModel; // 454
    Shadow* mShadow; // 458
    CollisionShapeCapsule* mShape; // 45C
    Collider mCollider; // 460
    s32 mHitActorId; // 4C4
    sead::Vector3f mHitActorPosition; // 4C8
    sead::Vector3f mStickPosition; // 4D4
    bool mIsSpinReversed; // 4E0
    u8 unk4E1[0x3];
    Timer mFallTimer; // 4E4
    sead::Vector3f mAcceleration; // 4F0
    xlink::HandleELink mHitEffect; // 4FC
    f32 mSpinSpeed; // 504
    f32 mModelOffsetZ; // 508
    s32 mStickAngle; // 50C
    EasedValue* mPushOut; // 510
    Timer mEraseTimer; // 514
    sead::Vector3f mWaitPosition; // 520
    bool mHasHitEffect; // 52C
    u8 unk52D[0x3];
    sead::Vector3f mShapeSize; // 530
    bool mWasInLava; // 53C
    bool mIsInLava; // 53D
    u8 unk53E[0x2];
    sead::Vector3f mLavaNormal; // 540
    sead::Vector3f mLavaPosition; // 54C
    bool mSkipsCollision; // 558
    u8 unk559[0x3];
};

extern s32 cActorId_MojDoorKey;
extern s32 cActorId_MojSignboard;
extern s32 cActorId_MassHammerStopLight;
extern s32 cActorId_MassHammerStopDark;
