#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/ShadowLinkJointCallback.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class EnemyDamage;
class EnemyShadowLink;
struct S_002B5638_;
struct S_002B5638_93C;
struct S_002B5638_93C_4;
struct S_002B5638_93C_4_0;
struct S_002B6B0C;
struct S_003838A8_18;
class ShadowLinkModel;
class ShadowLinkState;

// 0xd8 bytes, as far as is known
struct S_002B5638_93C_4_0
{
    u8 unk0[0xd4];
    s32 unkD4; // D4
};

// 0x4 bytes, as far as is known
struct S_002B6B0C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002B5638_
{
    s32 unk0; // 0
};

// The model of the shadow Link with one animator for the upper and one for the lower body, and the silhouette shown behind walls.
// 0x74 bytes, as far as is known
class ShadowLinkModel
{
public:
    ShadowLinkModel(EnemyShadowLink* owner); // 003844D4
    s32 getAnimIndex(s32 anim); // 003838A8
    bool isAnim(s32 anim); // 003840A0
    void playAnim(s32 anim, s32 blendFrame, s32 isChecked); // 003842C0
    void playFootstep(); // 00383C30
    void resetAnim(s32 anim); // 00383DF8
    void updateAnim(); // 00383F14
    void setSilhouetteVisible(bool isVisible); // 00384090
    void update(); // 003840C4
    void updateLookAt(); // 003841F4
    void startBlink(u16 frames, s32 hasFlash); // 0038428C
    void updateColors(); // 003839B4
    bool isLowerFramePassed(f32 frame); // 0055A32C

    ActorHeap mUpperAnimatorHeap; // 0
    ActorHeap mLowerAnimatorHeap; // 4
    ActorHeap mSilhouetteHeap; // 8
    ActorHeap mModelHeap; // C
    EnemyShadowLink* mOwner; // 10
    ActorModel* mModel; // 14
    ActorModel* mSilhouetteModel; // 18
    Animator* mUpperAnimator; // 1C
    Animator* mLowerAnimator; // 20
    Animator* mClothesAnimator; // 24
    s32 mRootJoint; // 28
    s32 mCenterJoint; // 2C
    s32 mHeadJoint; // 30
    s32 mLeftHandJoint; // 34
    s32 mRightHandJoint; // 38
    s32 mLeftShoulderJoint; // 3C
    f32 mTiltScale; // 40
    f32 mBaseTiltScale; // 44
    f32 mPrevFrame; // 48
    u16 mBlinkTimer; // 4C
    u16 mFlashTimer; // 4E
    s32 mFlashAngle; // 50
    s32 mInvincibleFlashAngle; // 54
    bool mCanLookAt; // 58
    bool mIsSilhouetteVisible; // 59
    bool mIsVisible; // 5A
    u8 unk5B[0x1];
    ShadowLinkJointCallback mJointCallback; // 5C
    xlink::HandleELink mRunEffect; // 6C
};

// 0x8 bytes, as far as is known
struct S_002B5638_93C
{
    u8 unk0[0x4];
    S_002B5638_93C_4* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002B5638_93C_4
{
    S_002B5638_93C_4_0* unk0; // 0
};

// 0x168 bytes, as far as is known
struct S_003838A8_18
{
    u8 unk0[0x164];
    s32 unk164; // 164
};

// What Shadow Link does while it holds one of its weapons. Each weapon has a class of its own that adds states from 10 on.
// 0x6c bytes, as far as is known
class ShadowLinkState : public EventPlayerHost
{
public:
    ShadowLinkState(EnemyShadowLink* a1, const char* a2); // 003B1828
    virtual sead::SafeString* getEventPlayerName(); // 0055F3C4 v24
    virtual void enterWait(); // 003B0F7C v5C
    virtual void executeWait(); // 003B1740 v60
    virtual void exitWait(); // 003B0EF4 v64
    virtual void enterAway(); // 003B0EF8 v68
    virtual void executeAway(); // 002B6FCC v6C
    virtual void exitAway(); // 002B75EC v70
    virtual void enterReaction(); // 003B1420 v74
    virtual void executeReaction(); // 003B1048 v78
    virtual void exitReaction(); // 003B13D4 v7C
    virtual void enterDie(); // 003B0D08 v80
    virtual void executeDie(); // 003B173C v84
    virtual void exitDie(); // 003B0D04 v88
    virtual void enterApproach(); // 003B13D8 v8C
    virtual void executeApproach(); // 003B0EEC v90
    virtual void exitApproach(); // 003B13D0 v94
    virtual void enterAttack(); // 003B1184 v98
    virtual void executeAttack(); // 003B0A28 v9C
    virtual void exitAttack(); // 003B117C vA0
    virtual void enterPiyori(); // 003B11CC vA4
    virtual void executePiyori(); // 003B0A2C vA8
    virtual void exitPiyori(); // 003B1180 vAC
    virtual void enterTornadoPiyori(); // 003B15AC vB0
    virtual void executeTornadoPiyori(); // 003B148C vB4
    virtual void exitTornadoPiyori(); // 003B154C vB8
    virtual void enterBoomerangPull(); // 003B1550 vBC
    virtual void executeBoomerangPull(); // 003B1488 vC0
    virtual void exitBoomerangPull(); // 003B1548 vC4
    virtual void enterEventResult(); // 003B14E0 vC8
    virtual void executeEventResult(); // 003B13CC vCC
    virtual void exitEventResult(); // 003B14DC vD0
    virtual StateMachineBase* getStateMachine() = 0; // vD4
    virtual void start() {} // never called: not in the game, vD8
    virtual void init(); // 003B09F8 vDC
    virtual void end(); // 003B1734 vE0
    virtual void update(); // 003B1608 vE4
    virtual void postUpdate(); // 003B0C24 vE8
    virtual void execute() = 0; // vEC
    virtual void postExecute(); // 003B122C vF0
    virtual s32 preExecute(); // 003B1108 vF4
    virtual void chooseNextState(u16 braceFrames); // 003B0A30 vF8
    virtual void playWaitAnim(); // 003B0DE0 vFC
    virtual void playMoveAnim(); // 003B0D94 v100
    virtual bool isState(s32 state) = 0; // v104
    virtual void dropItem(); // 003B1228 v108
    virtual void changeAfterHold(); // 003B1490 v10C
    virtual void onDanger(); // 003B09F0 v110
    virtual bool reactToSwordBeam(); // 003B10F0 v114
    virtual s32 vf118() { return 0; } // never called: not in the game, v118
    virtual void onBeeNear(); // 003B09E4 v11C
    virtual void startEventResult(); // 003B104C v120
    virtual void onHit(); // 003B1738 v124
    virtual bool canRespawn(); // 0055F43C v128
    virtual void resetHoldTimer(); // 003B0C28 v12C
    virtual void chooseAttackDistance(); // 003B1494 v130
    virtual bool isInAttackRange(); // 0055F390 v134
    virtual bool changeState(s8 state, s32 isForced) = 0; // v138
    virtual bool canChangeState(s32 state, s32 isForced); // 0055F308 v13C
    bool returnToWait(s8 state, s32 isForced); // 003B147C
    void startReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 003B1230

    EventPlayer mEventPlayer; // 4
    s32 unk44; // 44
    EnemyShadowLink* mOwner; // 48
    s32 mWaitTime; // 4C
    f32 mAttackDistance; // 50
    s32 mCutCount; // 54
    s32 mCutNum; // 58
    u16 mStep; // 5C
    s16 mHoldTimer; // 5E
    s16 mActionFrames; // 60
    bool mCanChangeWeapon; // 62
    bool mCanChangeState; // 63
    sead::SafeString mEventPlayerName; // 64
};

sead::PtrArrayImpl* getActorArray(s32 id); // 0019B504
void func_00383E8C(ShadowLinkModel* a0); // 00383E8C
s32 func_00384478(ActorHeap* a0); // 00384478

extern s32 cActorId_MojBlockBound;
extern s32 cActorId_EnemyDeviland;
extern s32 data_00727898;
extern sead::PtrArrayImpl* sActorArrays[640];
