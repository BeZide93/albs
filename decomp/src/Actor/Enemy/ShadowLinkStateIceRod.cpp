#include "Actor/Enemy/ShadowLinkStateIceRod.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Random.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void ShadowLinkStateIceRod::onDanger()
{
    if (isState(0) || isState(2) || isState(1)) {
        EnemyShadowLink* owner = mOwner;
        if (owner->mAngle == owner->mTargetAngle && mStateMachine.mTimer >= 0xA) changeState(5, 1);
    }
}

void ShadowLinkStateIceRod::init()
{
    ShadowLinkState::init();
}

bool ShadowLinkStateIceRod::changeState(s8 state, s32 isForced)
{
    bool canChange = canChangeState(state, isForced);
    if (canChange) {
        mStateMachine.change(state);
        canChange = true;
    }
    return canChange;
}

void ShadowLinkStateIceRod::executeAttack()
{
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

void ShadowLinkStateIceRod::execute()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ShadowLinkStateIceRod::resetHoldTimer()
{
    mHoldTimer = (s32)getRandom()->getU32(0xB) + 0x1E;
}

void ShadowLinkStateIceRod::playMoveAnim()
{

}

void ShadowLinkStateIceRod::playWaitAnim()
{
    EnemyShadowLink* owner = mOwner;
    if (owner->mStance == cShadowLinkStance_Brace) {
        s32 holdAnim = owner->mLinkModel.getAnimIndex(0x34);
        if (owner->mLinkModel.mLowerAnimator->mTracks->mAnim != holdAnim) mOwner->mLinkModel.playAnim(0x38, 0xA, 1);
    }
}

void ShadowLinkStateIceRod::executeApproach()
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

s32 ShadowLinkStateIceRod::preExecute()
{
    mOwner->mLinkModel.mCanLookAt = false;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    chooseNextState(0);
    return 1;
}

void ShadowLinkStateIceRod::exitAttack()
{

}

void ShadowLinkStateIceRod::enterAttack()
{
    mOwner->mWeapons.use(0);
    mOwner->mLinkModel.playAnim(0x39, 0xA, 1);
}

void ShadowLinkStateIceRod::postExecute()
{
    s8 state = mStateMachine.mState;
    if (state == 5 || state == 3 || state == 4 || mStateMachine.mTimer < 0xA || !mOwner->mAI.isPlayerInFront(0.7f) || (s32)getRandom()->getU32(0x65) > 5) return;
    changeState(5, 1);
}

void ShadowLinkStateIceRod::exitApproach()
{

}

void ShadowLinkStateIceRod::enterApproach()
{
    mWaitTime = (s32)getRandom()->getU32(0x15) + 0xA;
    chooseAttackDistance();
}

void ShadowLinkStateIceRod::start()
{
    mOwner->startBrace(0x1E, 0);
    mOwner->mLinkModel.playAnim(0x38, 0xA, 1);
    sSoundMgr->playShadowLinkSE("SE_PL_IceRod_SET", NULL);
    changeState(1, 1);
    chooseAttackDistance();
    playWaitAnim();
    mActionFrames = (s32)getRandom()->getU32(0xB) + 0x1E;
}

StateMachineBase* ShadowLinkStateIceRod::getStateMachine()
{
    return (StateMachineBase*)&mStateMachine;
}

ShadowLinkStateIceRod::ShadowLinkStateIceRod(EnemyShadowLink* owner)
    : ShadowLinkState(owner, "EnemyShadowLinkStateIceRod")
{
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    EnemyShadowLink* owner2 = mOwner;
    mEventPlayer.mModel = owner2->mLinkModel.mModel;
    mEventPlayer.mAnimator = owner2->mLinkModel.mUpperAnimator;
    mEventPlayer.unk34 = 0xB0;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(0, "cState_Wait", &ShadowLinkState::enterWait, &ShadowLinkState::executeWait, (void (ShadowLinkStateIceRod::*)(s32))&ShadowLinkState::exitWait);
    mStateMachine.registerState(cState_Approach, "cState_Approach", &ShadowLinkStateIceRod::enterApproach, &ShadowLinkStateIceRod::executeApproach, (void (ShadowLinkStateIceRod::*)(s32))&ShadowLinkStateIceRod::exitApproach);
    mStateMachine.registerState(2, "cState_Away", &ShadowLinkState::enterAway, &ShadowLinkState::executeAway, (void (ShadowLinkStateIceRod::*)(s32))&ShadowLinkState::exitAway);
    mStateMachine.registerState(3, "cState_Reaction", &ShadowLinkState::enterReaction, &ShadowLinkState::executeReaction, (void (ShadowLinkStateIceRod::*)(s32))&ShadowLinkState::exitReaction);
    mStateMachine.registerState(4, "cState_Die", &ShadowLinkState::enterDie, &ShadowLinkState::executeDie, (void (ShadowLinkStateIceRod::*)(s32))&ShadowLinkState::exitDie);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkStateIceRod::enterAttack, &ShadowLinkStateIceRod::executeAttack, (void (ShadowLinkStateIceRod::*)(s32))&ShadowLinkStateIceRod::exitAttack);
    mStateMachine.registerState(6, "cState_Piyori", &ShadowLinkState::enterPiyori, &ShadowLinkState::executePiyori, (void (ShadowLinkStateIceRod::*)(s32))&ShadowLinkState::exitPiyori);
    mStateMachine.registerState(7, "cState_TornadoPiyori", &ShadowLinkState::enterTornadoPiyori, &ShadowLinkState::executeTornadoPiyori, (void (ShadowLinkStateIceRod::*)(s32))&ShadowLinkState::exitTornadoPiyori);
    mStateMachine.registerState(8, "cState_BoomerangPull", &ShadowLinkState::enterBoomerangPull, &ShadowLinkState::executeBoomerangPull, (void (ShadowLinkStateIceRod::*)(s32))&ShadowLinkState::exitBoomerangPull);
    mStateMachine.registerState(9, "cState_EventResult", &ShadowLinkState::enterEventResult, &ShadowLinkState::executeEventResult, (void (ShadowLinkStateIceRod::*)(s32))&ShadowLinkState::exitEventResult);
}

bool ShadowLinkStateIceRod::isState(s32 state)
{
    return mStateMachine.mState == state ? 1 : 0;
}
