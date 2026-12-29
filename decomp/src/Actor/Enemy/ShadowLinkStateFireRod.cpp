#include "Actor/Enemy/ShadowLinkStateFireRod.hpp"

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

void ShadowLinkStateFireRod::onDanger()
{
    if (isState(0) || isState(2) || isState(1)) {
        EnemyShadowLink* owner = mOwner;
        if (owner->mAngle == owner->mTargetAngle && mStateMachine.mTimer >= 0xA) changeState(5, 1);
    }
}

void ShadowLinkStateFireRod::init()
{
    ShadowLinkState::init();
}

bool ShadowLinkStateFireRod::changeState(s8 state, s32 isForced)
{
    bool canChange = canChangeState(state, isForced);
    if (canChange) {
        mStateMachine.change(state);
        canChange = true;
    }
    return canChange;
}

void ShadowLinkStateFireRod::executeAttack()
{
    mCanChangeState = false;
    EnemyShadowLink* owner = mOwner;
    AnimTrack* tracks = owner->mLinkModel.mUpperAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        ShadowLinkWeapon* mainWeapon = owner->mWeapons.mMainWeapon;
        if (mainWeapon) mainWeapon->onPutAway();
        mStateMachine.change(0);
        ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
        if (stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) {
            ShadowLinkState* currentState = stateMgr->mCurrentState;
            currentState->changeState(2, 1);
        }
    }
}

void ShadowLinkStateFireRod::execute()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ShadowLinkStateFireRod::resetHoldTimer()
{
    mHoldTimer = (s32)getRandom()->getU32(0xB) + 0x1E;
}

void ShadowLinkStateFireRod::playMoveAnim()
{

}

void ShadowLinkStateFireRod::playWaitAnim()
{
    EnemyShadowLink* owner = mOwner;
    if (owner->mStance == cShadowLinkStance_Brace) {
        s32 holdAnim = owner->mLinkModel.getAnimIndex(0x34);
        if (owner->mLinkModel.mLowerAnimator->mTracks->mAnim != holdAnim) mOwner->mLinkModel.playAnim(0x34, 0xA, 1);
    }
}

void ShadowLinkStateFireRod::executeApproach()
{
    mOwner->walk();
    EnemyShadowLink* owner = mOwner;
    if (owner->mAngle == owner->mTargetAngle) {
        StateMachineBase* stateMachine = getStateMachine();
        if (stateMachine->mTimer < 0xA || !mOwner->isPlayerBehindAim()) {
            if (!isInAttackRange()) {
                StateMachineBase* stateMachine7 = getStateMachine();
                if ((s32)stateMachine7->mTimer < mWaitTime) return;
                u32 random = getRandom()->getU32(0x65);
                if ((s32)random <= 0x1E) {
                    changeState(1, 1);
                    return;
                }
                if ((s32)random <= 0x5A) goto L47;
            } else {
                StateMachineBase* stateMachine13 = getStateMachine();
                if (stateMachine13->mTimer < 0xA) return;
                if ((s32)getRandom()->getU32(0x65) > 0x32) goto L47;
            }
            changeState(2, 1);
            return;
        }
    L47:;
        changeState(5, 1);
    }
}

s32 ShadowLinkStateFireRod::preExecute()
{
    s32 result;
    mOwner->mLinkModel.mCanLookAt = false;
    mCanChangeWeapon = false;
    s8 state = mStateMachine.mState;
    if (state == 5 || state == 3 || state == 4) {
        result = 1;
    } else {
        if (mStateMachine.mTimer >= 0xA && mOwner->mAI.isPlayerInFront(0.7f) && (s32)getRandom()->getU32(0x65) <= 5) returnToWait(5, 0);
        chooseNextState(0);
        result = 1;
    }
    return result;
}

void ShadowLinkStateFireRod::exitAttack()
{

}

void ShadowLinkStateFireRod::enterAttack()
{
    f32 x;
    mCanChangeState = false;
    sead::Vector3f* moveInput = &mOwner->mMoveInput;
    moveInput->x = 0.0f;
    moveInput->y = 0.0f;
    moveInput->z = 0.0f;
    mOwner->mStopsMove = true;
    mOwner->mWeapons.use(0);
    mOwner->mLinkModel.playAnim(0x35, 0xA, 1);
}

void ShadowLinkStateFireRod::exitApproach()
{

}

void ShadowLinkStateFireRod::enterApproach()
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

void ShadowLinkStateFireRod::start()
{
    mOwner->startBrace(0x1E, 0);
    mOwner->mLinkModel.playAnim(0x34, 0xA, 1);
    sSoundMgr->playShadowLinkSE("SE_PL_FireRod_SET", NULL);
    changeState(1, 1);
    chooseAttackDistance();
    playWaitAnim();
    mActionFrames = (s32)getRandom()->getU32(0xB) + 0x1E;
}

StateMachineBase* ShadowLinkStateFireRod::getStateMachine()
{
    return (StateMachineBase*)&mStateMachine;
}

ShadowLinkStateFireRod::ShadowLinkStateFireRod(EnemyShadowLink* owner)
    : ShadowLinkState(owner, "EnemyShadowLinkStateFireRod")
{
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    EnemyShadowLink* owner2 = mOwner;
    mEventPlayer.mModel = owner2->mLinkModel.mModel;
    mEventPlayer.mAnimator = owner2->mLinkModel.mUpperAnimator;
    mEventPlayer.unk34 = 0xB0;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(0, "cState_Wait", &ShadowLinkState::enterWait, &ShadowLinkState::executeWait, (void (ShadowLinkStateFireRod::*)(s32))&ShadowLinkState::exitWait);
    mStateMachine.registerState(cState_Approach, "cState_Approach", &ShadowLinkStateFireRod::enterApproach, &ShadowLinkStateFireRod::executeApproach, (void (ShadowLinkStateFireRod::*)(s32))&ShadowLinkStateFireRod::exitApproach);
    mStateMachine.registerState(2, "cState_Away", &ShadowLinkState::enterAway, &ShadowLinkState::executeAway, (void (ShadowLinkStateFireRod::*)(s32))&ShadowLinkState::exitAway);
    mStateMachine.registerState(3, "cState_Reaction", &ShadowLinkState::enterReaction, &ShadowLinkState::executeReaction, (void (ShadowLinkStateFireRod::*)(s32))&ShadowLinkState::exitReaction);
    mStateMachine.registerState(4, "cState_Die", &ShadowLinkState::enterDie, &ShadowLinkState::executeDie, (void (ShadowLinkStateFireRod::*)(s32))&ShadowLinkState::exitDie);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkStateFireRod::enterAttack, &ShadowLinkStateFireRod::executeAttack, (void (ShadowLinkStateFireRod::*)(s32))&ShadowLinkStateFireRod::exitAttack);
    mStateMachine.registerState(6, "cState_Piyori", &ShadowLinkState::enterPiyori, &ShadowLinkState::executePiyori, (void (ShadowLinkStateFireRod::*)(s32))&ShadowLinkState::exitPiyori);
    mStateMachine.registerState(7, "cState_TornadoPiyori", &ShadowLinkState::enterTornadoPiyori, &ShadowLinkState::executeTornadoPiyori, (void (ShadowLinkStateFireRod::*)(s32))&ShadowLinkState::exitTornadoPiyori);
    mStateMachine.registerState(8, "cState_BoomerangPull", &ShadowLinkState::enterBoomerangPull, &ShadowLinkState::executeBoomerangPull, (void (ShadowLinkStateFireRod::*)(s32))&ShadowLinkState::exitBoomerangPull);
    mStateMachine.registerState(9, "cState_EventResult", &ShadowLinkState::enterEventResult, &ShadowLinkState::executeEventResult, (void (ShadowLinkStateFireRod::*)(s32))&ShadowLinkState::exitEventResult);
}

bool ShadowLinkStateFireRod::isState(s32 state)
{
    return mStateMachine.mState == state ? 1 : 0;
}
