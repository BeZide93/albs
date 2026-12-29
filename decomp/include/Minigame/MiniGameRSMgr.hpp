#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Player/PlayerModelJointCallback.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Spring.hpp"
#include "Math/Vector.hpp"
#include "Minigame/MiniGameRSActionDelegate.hpp"
#include "Minigame/MiniGameRSBranchDelegate.hpp"
#include "Minigame/MiniGameRSContactDelegate.hpp"
#include "Minigame/MiniGameRSState.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CameraParam;
class CollisionShape;
class ContactInfo;
class Event;
class MiniGameRSMgr;
struct S_MiniGameRSMgr_464;
struct S_MiniGameRSMgr_470;
struct S_MiniGameRSMgr_474;
struct S_MiniGameRSMgr_478;
struct S_MiniGameRSMgr_480;
struct S_MiniGameRSMgr_4B8;
struct S_MiniGameRSMgr_4B8_0;
class TalkEvent;
class WaitEvent;

// 0x4 bytes, as far as is known
struct S_MiniGameRSMgr_474
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MiniGameRSMgr_480
{
    u8 unk0[0x4];
};

// 0x4c bytes, as far as is known
struct S_MiniGameRSMgr_4B8_0
{
    u8 unk0[0x48];
    s32 unk48; // 48
};

// 0x4 bytes, as far as is known
struct S_MiniGameRSMgr_470
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MiniGameRSMgr_478
{
    u8 unk0[0x4];
};

// 0x2bc bytes, as far as is known
struct S_MiniGameRSMgr_4B8
{
    S_MiniGameRSMgr_4B8_0* unk0; // 0
    u8 unk4[0x2b0];
    s32 unk2B4; // 2B4
    s32 unk2B8; // 2B8
};

// 0x4 bytes, as far as is known
struct S_MiniGameRSMgr_464
{
    u8 unk0[0x4];
};

// The pitching Octorok of Octoball Derby, which also runs the game: it shoots up to 30 balls, some of them fast.
// 0x4e4 bytes
class MiniGameRSMgr : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MiniGameRSMgr, Actor);
    MiniGameRSMgr(ActorParam* param); // 0023B2F0
    ~MiniGameRSMgr(); // 0023B74C
    virtual void calc(); // 0023AA54 v1C
    virtual void onEventCalc(Event* event); // 0023A79C v28
    virtual bool isInRange(); // 0023A980 v34
    virtual bool calcOutOfRange(); // 0023A794 v38
    bool updateAction(s32 action); // 00239E38
    void changeState(MiniGameRSState state); // 00239E98
    s32 evaluateBranch(s32 branchNum, s32 branch); // 0023A204
    bool onBallContact(ContactInfo* contact); // 0023A384
    void updateModel(); // 0023A5E0
    void onPotBreak(); // 0023B228
    void onSwing(); // 0023A988
    static void notifyPotBreak(); // 0023A9A8
    static void notifyLostBall(); // 00239D90
    static void notifyMiss(); // 0023A524

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    Spring mScaleSpring; // 414
    SpringVector3f mCameraTarget; // 41C
    sead::Vector3f mTargetUp; // 434
    sead::Vector3f mHitDirection; // 440
    SpringVector3f mUp; // 44C
    s32 mHitFrames; // 464
    s32 mHitBallId; // 468
    MiniGameRSState mState; // 46C
    u8 unk46D[0x3];
    s32 mStateFrames; // 470
    s32 mShotNum; // 474
    s32 mPotStreak; // 478
    s32 mMissNum; // 47C
    s32 mFastShotNum; // 480
    bool mHasSwung; // 484
    bool mHasSwungInGame; // 485
    u8 unk486[0x2];
    s32 mCameraRequest[2]; // 488
    xlink::HandleELink mEffect; // 490
    CollisionShape* mShape; // 498
    MiniGameRSContactDelegate mOwnContactDelegate; // 49C
    sead::SafeString mEndLabel; // 4AC
    WaitEvent* mWaitEvent; // 4B4
    TalkEvent* mTalkEvent; // 4B8
    bool mIsEventPending; // 4BC
    bool mIsTalkPending; // 4BD
    u8 unk4BE[0x2];
    MiniGameRSActionDelegate mActionDelegate; // 4C0
    MiniGameRSBranchDelegate mBranchDelegate; // 4D0
    bool mIsRestartRequested; // 4E0
    bool mIsExitRequested; // 4E1
    u8 unk4E2; // 4E2
    u8 unk4E3[0x1];
};

extern s32 cActorId_MiniGameRSObj;
extern s32 cActorId_MiniGameRSPeace;
extern s32 cActorId_MiniGameRSCrowly;
extern sead::SafeString sMiniGameRSMgrAnimNames[3];
extern sead::Vector3f sMiniGameRSPeaceOffset;
extern sead::Vector3f sMiniGameRSPeaceOffset2;
extern sead::Vector3f sMiniGameRSCrowlyOffset;
extern sead::Vector3f sMiniGameRSCameraOffset;
extern CameraParam sMiniGameRSCameraParam;
