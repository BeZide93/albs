#pragma once

#include "Actor/Actor.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Object/ObjTriForceBraveDelegate.hpp"
#include "Camera/CameraRequest.hpp"
#include "Collision/Collider.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class Event;
class HitInfo;
class ModelResource;
class ObjTriForceBrave;
struct S_ObjTriForceBrave_41C_0;
struct S_ObjTriForceBrave_49C;
class TriForceBraveGetEvent;

// 0x50 bytes, as far as is known
struct S_ObjTriForceBrave_41C_0
{
    u8 unk0[0x4c];
    s32 unk4C; // 4C
};

// 0x4 bytes, as far as is known
struct S_ObjTriForceBrave_49C
{
    u8 unk0[0x4];
};

// The Triforce of Courage that rises in the chamber of the sages and waits at the end of the stairs.
// 0x530 bytes
class ObjTriForceBrave : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Appear = 1,
        cState_UpEndWait = 2,
        cState_UpEndAction = 3,
        cState_GetWait = 4,
        cState_GetEvent = 5,
        cState_Twinkle = 6,
    };

    SEAD_RTTI_OVERRIDE(ObjTriForceBrave, Actor);
    ObjTriForceBrave(ActorParam* param); // 003197C0
    ~ObjTriForceBrave(); // 00319F64
    virtual void init(); // 00318C60 v14
    virtual void calc(); // 003196BC v1C
    virtual void onEventCalc(Event* event); // 0031951C v28
    bool onHit(ContactInfo* contact); // 00318B98
    void enterWait(); // 00318BB4
    void playAnim(s32 anim); // 00318BBC
    void executeWait(); // 003197BC
    void enterAppear(); // 003193FC
    void executeAppear(); // 00318C78
    void enterUpEndWait(); // 00319594
    void executeUpEndWait(); // 0031939C
    void enterUpEndAction(); // 00319624
    void executeUpEndAction(); // 003194BC
    void enterGetWait(); // 00319480
    void executeGetWait(); // 003192BC
    void enterGetEvent(); // 00319510
    void executeGetEvent(); // 00319398
    void enterTwinkle(); // 00319498
    void executeTwinkle(); // 00319308
    void appear(s32 angle); // 00319628
    bool isAppearEnd(); // 003196A8
    bool onFlowEvent(s32 kind); // 00318F9C

    ModelResource* mModelResource; // 40C
    ActorModel* mModel; // 410
    Animator* mAnimator; // 414
    Animator* mMaterialAnimator; // 418
    TriForceBraveGetEvent* mGetEvent; // 41C
    HitInfo* mHitInfo; // 420
    CollisionShape* mShape; // 424
    ObjTriForceBraveDelegate mHitDelegate; // 428
    Collider mCollider; // 438
    StateMachine<ObjTriForceBrave> mStateMachine; // 49C
    s32 mSageId; // 4C0
    s32 mStepId; // 4C4
    f32 mAlpha; // 4C8
    f32 mRiseSpeed; // 4CC
    u16 mEventStep; // 4D0
    u16 mVanishFrames; // 4D2
    u16 mPlayerWaitFrames; // 4D4
    u16 mTwinkleEndFrames; // 4D6
    u16 mPlayerAnimFrames; // 4D8
    bool mIsEventWanted; // 4DA
    bool mIsStageChangeWanted; // 4DB
    bool mIsLastTurn; // 4DC
    u8 unk4DD[0x3];
    CameraRequest mCameraRequest; // 4E0
    u8 unk4E8[0x10];
    s32 unk4F8; // 4F8
    s32 unk4FC; // 4FC
    u8 unk500[0x20];
    StageLocation mNextStage; // 520
    s32 mCameraMgrId; // 52C
};

extern sead::SafeString sTriForceGetEventLabel;
