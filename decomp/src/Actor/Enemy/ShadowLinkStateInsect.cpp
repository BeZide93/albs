#include "Actor/Enemy/ShadowLinkStateInsect.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void ShadowLinkStateInsect::onHit()
{
    mOwner->mWeapons.mInsectNet.stopSwingSE();
}

void ShadowLinkStateInsect::init()
{
    ShadowLinkState::init();
}

bool ShadowLinkStateInsect::changeState(s8 state, s32 isForced)
{
    bool isChanged = canChangeState(state, isForced);
    if (isChanged) {
        mStateMachine.change(state);
        isChanged = true;
    }
    return isChanged;
}

void ShadowLinkStateInsect::executeAttack()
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
        if (stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) stateMgr->mCurrentState->returnToWait(1, 1);
    }
}

void ShadowLinkStateInsect::execute()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 time = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = time;
    if (!events) return;
    events->update(true, (f32)(u32)time);
}

s32 ShadowLinkStateInsect::preExecute()
{
    mOwner->mLinkModel.mCanLookAt = false;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    return 1;
}

void ShadowLinkStateInsect::exitAttack()
{

}

void ShadowLinkStateInsect::enterAttack()
{
    f32 x;
    sead::Vector3f* moveInput = &mOwner->mMoveInput;
    moveInput->x = 0.0f;
    moveInput->y = 0.0f;
    moveInput->z = 0.0f;
    mOwner->mStopsMove = true;
    mOwner->mWeapons.use(0);
    mOwner->mLinkModel.playAnim(0x76, 0xA, 1);
}

void ShadowLinkStateInsect::start()
{
    mOwner->mStance = cShadowLinkStance_Normal;
    changeState(5, 1);
}

StateMachineBase* ShadowLinkStateInsect::getStateMachine()
{
    return (StateMachineBase*)&mStateMachine;
}

ShadowLinkStateInsect::ShadowLinkStateInsect(EnemyShadowLink* owner)
    : ShadowLinkState(owner, "EnemyShadowLinkStateInsect")
{
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    EnemyShadowLink* owner2 = mOwner;
    mEventPlayer.mModel = owner2->mLinkModel.mModel;
    mEventPlayer.mAnimator = owner2->mLinkModel.mUpperAnimator;
    mEventPlayer.unk34 = 0xB0;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(0, "cState_Wait", &ShadowLinkState::enterWait, &ShadowLinkState::executeWait, (void (ShadowLinkStateInsect::*)(s32))&ShadowLinkState::exitWait);
    mStateMachine.registerState(1, "cState_Approach", &ShadowLinkState::enterApproach, &ShadowLinkState::executeApproach, (void (ShadowLinkStateInsect::*)(s32))&ShadowLinkState::exitApproach);
    mStateMachine.registerState(2, "cState_Away", &ShadowLinkState::enterAway, &ShadowLinkState::executeAway, (void (ShadowLinkStateInsect::*)(s32))&ShadowLinkState::exitAway);
    mStateMachine.registerState(3, "cState_Reaction", &ShadowLinkState::enterReaction, &ShadowLinkState::executeReaction, (void (ShadowLinkStateInsect::*)(s32))&ShadowLinkState::exitReaction);
    mStateMachine.registerState(4, "cState_Die", &ShadowLinkState::enterDie, &ShadowLinkState::executeDie, (void (ShadowLinkStateInsect::*)(s32))&ShadowLinkState::exitDie);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkStateInsect::enterAttack, &ShadowLinkStateInsect::executeAttack, (void (ShadowLinkStateInsect::*)(s32))&ShadowLinkStateInsect::exitAttack);
    mStateMachine.registerState(6, "cState_Piyori", &ShadowLinkState::enterPiyori, &ShadowLinkState::executePiyori, (void (ShadowLinkStateInsect::*)(s32))&ShadowLinkState::exitPiyori);
    mStateMachine.registerState(7, "cState_TornadoPiyori", &ShadowLinkState::enterTornadoPiyori, &ShadowLinkState::executeTornadoPiyori, (void (ShadowLinkStateInsect::*)(s32))&ShadowLinkState::exitTornadoPiyori);
    mStateMachine.registerState(8, "cState_BoomerangPull", &ShadowLinkState::enterBoomerangPull, &ShadowLinkState::executeBoomerangPull, (void (ShadowLinkStateInsect::*)(s32))&ShadowLinkState::exitBoomerangPull);
    mStateMachine.registerState(9, "cState_EventResult", &ShadowLinkState::enterEventResult, &ShadowLinkState::executeEventResult, (void (ShadowLinkStateInsect::*)(s32))&ShadowLinkState::exitEventResult);
}

bool ShadowLinkStateInsect::isState(s32 state)
{
    return mStateMachine.mState == state ? 1 : 0;
}
