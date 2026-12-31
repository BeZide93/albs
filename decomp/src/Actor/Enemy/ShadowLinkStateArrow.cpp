#include "Actor/Enemy/ShadowLinkStateArrow.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkMove.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Math/Vector.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Random.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void ShadowLinkStateArrow::onDanger()
{
    if (isState(0) || isState(2) || isState(1)) {
        EnemyShadowLink* owner = mOwner;
        if (owner->mAngle == owner->mTargetAngle && mStateMachine.mTimer >= 0xA) changeState(5, 1);
    }
}

void ShadowLinkStateArrow::init()
{
    ShadowLinkState::init();
}

bool ShadowLinkStateArrow::changeState(s8 state, s32 isForced)
{
    bool canChange = canChangeState(state, isForced);
    if (canChange) {
        mStateMachine.change(state);
        canChange = true;
    }
    return canChange;
}

void ShadowLinkStateArrow::executeAttack()
{
    f32 x;
    mCanChangeState = false;
    sead::Vector3f* moveInput = &mOwner->mMoveInput;
    moveInput->x = 0.0f;
    moveInput->y = 0.0f;
    moveInput->z = 0.0f;
    mOwner->mStopsMove = true;
    if ((s32)mStateMachine.mTimer < mWaitTime) {
        AnimTrack* tracks = mOwner->mLinkModel.mUpperAnimator->mTracks;
        if (tracks->mIsLoop) return;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
    }
    ShadowLinkWeapon* mainWeapon = mOwner->mWeapons.mMainWeapon;
    if (mainWeapon) mainWeapon->onPutAway();
    ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
    if (stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) {
        stateMgr->mCurrentState->returnToWait(1, 1);
        mStateMachine.change(0);
    }
}

void ShadowLinkStateArrow::execute()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ShadowLinkStateArrow::resetHoldTimer()
{
    mHoldTimer = (s32)getRandom()->getU32(0x1F) + 0x1E;
}

void ShadowLinkStateArrow::playMoveAnim()
{

}

void ShadowLinkStateArrow::playWaitAnim()
{
    EnemyShadowLink* owner = mOwner;
    if (owner->mStance == cShadowLinkStance_Aim) {
        s32 aimAnim = owner->mLinkModel.getAnimIndex(0x22);
        if (owner->mLinkModel.mLowerAnimator->mTracks->mAnim != aimAnim) mOwner->mLinkModel.playAnim(0x22, 0xA, 1);
    }
}

void ShadowLinkStateArrow::executeApproach()
{
    mOwner->walk();
}

s32 ShadowLinkStateArrow::preExecute()
{
    mOwner->mLinkModel.mCanLookAt = false;
    mCanChangeWeapon = false;
    s8 state = mStateMachine.mState;
    if (state != 5 && state != 3 && state != 4) {
        EnemyShadowLink* owner = mOwner;
        if (owner->mAngle != owner->mTargetAngle || mStateMachine.mTimer < 0xA || !owner->mAI.isPlayerInFront(0.7f) || (s32)getRandom()->getU32(0x65) > 5) {
            chooseNextState(0);
        } else {
            changeState(5, 1);
        }
    }
    return 1;
}

void ShadowLinkStateArrow::exitAttack()
{

}

void ShadowLinkStateArrow::enterAttack()
{
    f32 x;
    mOwner->mWeapons.use(0);
    mOwner->mLinkModel.playAnim(0x23, 0xA, 0);
    sead::Vector3f* moveInput = &mOwner->mMoveInput;
    moveInput->x = 0.0f;
    moveInput->y = 0.0f;
    moveInput->z = 0.0f;
    mOwner->mStopsMove = true;
    sSoundMgr->playShadowLinkSE("SE_PL_Arrow_SHOT", NULL);
    mWaitTime = (s32)getRandom()->getU32(0xB) + 0xC;
    mCanChangeState = false;
}

void ShadowLinkStateArrow::exitApproach()
{

}

void ShadowLinkStateArrow::enterApproach()
{
    mWaitTime = (s32)getRandom()->getU32(0x15) + 0xA;
    chooseAttackDistance();
    if ((s32)getRandom()->getU32(0x65) <= 0x32) {
        mOwner->mMove = cShadowLinkMove_Toward;
        return;
    }
    EnemyShadowLink* owner = mOwner;
    owner->mMove = cShadowLinkMove_CircleInward;
    owner->chooseCircle();
}

void ShadowLinkStateArrow::chooseAttackDistance()
{
    mAttackDistance = getRandom()->getF32() * 3.4f + 2.6f;
}

void ShadowLinkStateArrow::start()
{
    mOwner->startAim(0x1E);
    mOwner->mLinkModel.playAnim(0x22, 0xA, 1);
    sSoundMgr->playShadowLinkSE("SE_PL_Arrow_SET", NULL);
    changeState(1, 1);
    chooseAttackDistance();
    mActionFrames = (s32)getRandom()->getU32(0x1F) + 0x1E;
}

StateMachineBase* ShadowLinkStateArrow::getStateMachine()
{
    return (StateMachineBase*)&mStateMachine;
}

ShadowLinkStateArrow::ShadowLinkStateArrow(EnemyShadowLink* owner)
    : ShadowLinkState(owner, "EnemyShadowLinkStateArrow")
{
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    EnemyShadowLink* owner2 = mOwner;
    mEventPlayer.mModel = owner2->mLinkModel.mModel;
    mEventPlayer.mAnimator = owner2->mLinkModel.mUpperAnimator;
    mEventPlayer.unk34 = 0xB0;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(0, "cState_Wait", &ShadowLinkState::enterWait, &ShadowLinkState::executeWait, (void (ShadowLinkStateArrow::*)(s32))&ShadowLinkState::exitWait);
    mStateMachine.registerState(cState_Approach, "cState_Approach", &ShadowLinkStateArrow::enterApproach, &ShadowLinkStateArrow::executeApproach, (void (ShadowLinkStateArrow::*)(s32))&ShadowLinkStateArrow::exitApproach);
    mStateMachine.registerState(2, "cState_Away", &ShadowLinkState::enterAway, &ShadowLinkState::executeAway, (void (ShadowLinkStateArrow::*)(s32))&ShadowLinkState::exitAway);
    mStateMachine.registerState(3, "cState_Reaction", &ShadowLinkState::enterReaction, &ShadowLinkState::executeReaction, (void (ShadowLinkStateArrow::*)(s32))&ShadowLinkState::exitReaction);
    mStateMachine.registerState(4, "cState_Die", &ShadowLinkState::enterDie, &ShadowLinkState::executeDie, (void (ShadowLinkStateArrow::*)(s32))&ShadowLinkState::exitDie);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkStateArrow::enterAttack, &ShadowLinkStateArrow::executeAttack, (void (ShadowLinkStateArrow::*)(s32))&ShadowLinkStateArrow::exitAttack);
    mStateMachine.registerState(6, "cState_Piyori", &ShadowLinkState::enterPiyori, &ShadowLinkState::executePiyori, (void (ShadowLinkStateArrow::*)(s32))&ShadowLinkState::exitPiyori);
    mStateMachine.registerState(7, "cState_TornadoPiyori", &ShadowLinkState::enterTornadoPiyori, &ShadowLinkState::executeTornadoPiyori, (void (ShadowLinkStateArrow::*)(s32))&ShadowLinkState::exitTornadoPiyori);
    mStateMachine.registerState(8, "cState_BoomerangPull", &ShadowLinkState::enterBoomerangPull, &ShadowLinkState::executeBoomerangPull, (void (ShadowLinkStateArrow::*)(s32))&ShadowLinkState::exitBoomerangPull);
    mStateMachine.registerState(9, "cState_EventResult", &ShadowLinkState::enterEventResult, &ShadowLinkState::executeEventResult, (void (ShadowLinkStateArrow::*)(s32))&ShadowLinkState::exitEventResult);
}

bool ShadowLinkStateArrow::isInAttackRange()
{
    EnemyShadowLink* owner = mOwner;
    return owner->mIsOnGround && owner->mPlayerDistance <= mAttackDistance ? 1 : 0;
}

bool ShadowLinkStateArrow::isState(s32 state)
{
    return mStateMachine.mState == state ? 1 : 0;
}
