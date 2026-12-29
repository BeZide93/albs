#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjPendantDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CameraEvent;
class CollisionShape;
class Event;
class ObjPendant;
struct S_ObjPendant_424;
struct S_ObjPendant_490;
struct S_ObjPendant_4A8;
class Shadow;
class WaitEvent;

// 0x4 bytes, as far as is known
struct S_ObjPendant_424
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjPendant_4A8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjPendant_490
{
    u8 unk0[0x4];
};

// A pendant of virtue: it appears when the boss is gone, and getting it ends the dungeon.
// 0x4c8 bytes
class ObjPendant : public Actor
{
public:
    enum State {
        cState_Hide = 0,
        cState_Appear = 1,
        cState_Hold = 2,
        cState_Wait = 3,
        cState_Exist = 4,
        cState_GetDemo = 5,
        cState_Demo = 6,
        cState_DemoAppear = 7,
        cState_DemoDisappear = 8,
    };

    SEAD_RTTI_OVERRIDE(ObjPendant, Actor);
    ObjPendant(ActorParam* param); // 00144150
    ~ObjPendant(); // 001449B0
    virtual void init(); // 00143198 v14
    virtual void calc(); // 00143E80 v1C
    virtual void postCalc(s32 result); // 001432CC v20
    virtual void onEventCalc(Event* event); // 001437A0 v28
    virtual bool isInRange(); // 0014F790 v34
    void enterHide(); // 00143324
    void onGetDemoEnd(); // 001433BC
    void setKind(s32 kind); // 001433C8
    void updateModel(); // 0014362C
    void createMaterialAnimator(); // 001436A8
    void executeHide(); // 00143EFC
    void enterAppear(); // 001435B4
    void executeAppear(); // 001431A4
    void enterHold(); // 00143378
    void executeHold(); // 00143F8C
    void enterWait(); // 00143384
    void executeWait(); // 00144058
    void enterExist(); // 001433B8
    void executeExist(); // 001430A8
    void executeGetDemo(); // 001432EC
    void enterDemo(); // 001432F0
    void executeDemo(); // 00143EF8
    void enterDemoAppear(); // 00143BAC
    void executeDemoAppear(); // 00143460
    void enterDemoDisappear(); // 00143CD4
    void executeDemoDisappear(); // 00143B28
    void startDemoAppear(sead::Vector3f* target, s32 delay, s32 frames); // 00143CD8
    void startDemoDisappear(s32 delay, s32 frames, f32 height); // 00143DB0

    CollisionShape* mShape; // 40C
    u8 mHoldFrames; // 410
    bool mIsVisible; // 411
    u8 unk412; // 412
    bool mIsGetDemoOver; // 413
    u8 mEventStep; // 414
    u8 unk415[0x3];
    f32 mHalfHeight; // 418
    f32 mBaseHeight; // 41C
    s32 mFloatAngle; // 420
    StateMachine<ObjPendant> mStateMachine; // 424
    sead::Vector3f mScale; // 448
    sead::Vector3f mMoveEnd; // 454
    sead::Vector3f mMoveStart; // 460
    ActorModel* mModel; // 46C
    Animator* mAnimator; // 470
    CameraEvent* mCameraEvent; // 474
    WaitEvent* mWaitEvent; // 478
    ObjPendantDelegate mGetDemoDelegate; // 47C
    Shadow* mShadow; // 48C
    Timer mDelayTimer; // 490
    Timer mStepTimer; // 49C
    Timer mTransitionTimer; // 4A8
    Timer mSceneChangeTimer; // 4B4
    s32 mBossPlacementId; // 4C0
    bool mIsTouchEnabled; // 4C4
    u8 unk4C5[0x3];
};

extern s32 sObjPendantFloatAngleSpeed;
extern sead::SafeString sObjPendantMaterialAnimNames[1];
extern sead::Vector3f sObjPendantCameraOffset;
