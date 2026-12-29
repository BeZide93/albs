#include "Actor/Enemy/ShadowLinkStateHammer.hpp"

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
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Random.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void ShadowLinkStateHammer::onDanger()
{
    if ((!isState(0) && !isState(2) && !isState(1)) || mStateMachine.mTimer < 0xA) return;
    changeState(5, 1);
}

void ShadowLinkStateHammer::init()
{
    ShadowLinkState::init();
}

bool ShadowLinkStateHammer::changeState(s8 state, s32 isForced)
{
    bool canChange = canChangeState(state, isForced);
    if (canChange) {
        mStateMachine.change(state);
        canChange = true;
    }
    return canChange;
}

void ShadowLinkStateHammer::executeAttack()
{
    mCanChangeState = false;
    EnemyShadowLink* owner = mOwner;
    Animator* upperAnimator = owner->mLinkModel.mUpperAnimator;
    AnimTrack* tracks = upperAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L34;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L34;
        }
        ShadowLinkWeapon* mainWeapon = owner->mWeapons.mMainWeapon;
        if (mainWeapon) mainWeapon->onPutAway();
        mStateMachine.change(0);
        ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
        if (!stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) return;
        stateMgr->mCurrentState->returnToWait(1, 1);
        return;
    }
L34:;
    f32* track = &upperAnimator->mTracks->mFrame;
    f32 frame = *track;
    f32 prevFrame = track[1];
    f32 endFrame = track[3];
    if (!(prevFrame <= frame)) {
        if (!(endFrame <= prevFrame)) {
            if ((!(20.0f > prevFrame) || !(20.0f <= endFrame)) && !(20.0f <= frame)) return;
        } else if (!(20.0f <= frame)) {
            return;
        }
    } else if (!(prevFrame < 20.0f) || !(frame >= 20.0f)) {
        return;
    }
    SoundMgr* sSoundMgr2 = sSoundMgr;
    if (owner->mWeapons.mHammer.mLevel < 2) {
        sSoundMgr2->playShadowLinkSE("SE_PL_Hammer_HIT_GROUND", NULL);
        return;
    }
    sSoundMgr2->playShadowLinkSE("SE_PL_Hammer_HIT_GROUND_Lv2", NULL);
    return;
}

void ShadowLinkStateHammer::execute()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ShadowLinkStateHammer::resetHoldTimer()
{
    mHoldTimer = (s32)getRandom()->getU32(0xB) + 0x1E;
}

void ShadowLinkStateHammer::playMoveAnim()
{

}

void ShadowLinkStateHammer::playWaitAnim()
{
    if (!mOwner->mLinkModel.isAnim(0x25)) {
        EnemyShadowLink* owner = mOwner;
        if (owner->mStance == cShadowLinkStance_Brace) {
            s32 holdAnim = owner->mLinkModel.getAnimIndex(0x24);
            if (owner->mLinkModel.mLowerAnimator->mTracks->mAnim != holdAnim) mOwner->mLinkModel.playAnim(0x24, 0xA, 1);
        }
    }
}

void ShadowLinkStateHammer::executeApproach()
{
    mOwner->walk();
}

s32 ShadowLinkStateHammer::preExecute()
{
    mOwner->mLinkModel.mCanLookAt = false;
    mCanChangeWeapon = false;
    s8 state = mStateMachine.mState;
    if (state == 5 || state == 3 || state == 4) return 1;
    chooseNextState(0);
    return 1;
}

void ShadowLinkStateHammer::exitAttack()
{

}

void ShadowLinkStateHammer::enterAttack()
{
    f32 x;
    mCanChangeState = false;
    sead::Vector3f* moveInput = &mOwner->mMoveInput;
    moveInput->x = 0.0f;
    moveInput->y = 0.0f;
    moveInput->z = 0.0f;
    mOwner->mStopsMove = true;
    mOwner->mWeapons.use(0);
    mOwner->mLinkModel.playAnim(0x25, 0xA, 1);
}

void ShadowLinkStateHammer::exitApproach()
{

}

void ShadowLinkStateHammer::enterApproach()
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

void ShadowLinkStateHammer::start()
{
    mOwner->startBrace(0x1E, 0);
    mOwner->mLinkModel.playAnim(0x24, 0xA, 1);
    sSoundMgr->playShadowLinkSE("SE_PL_Hammer_SET", NULL);
    changeState(1, 1);
    chooseAttackDistance();
    mUnusedFrames = (s32)getRandom()->getU32(0xB) + 0x1E;
}

StateMachineBase* ShadowLinkStateHammer::getStateMachine()
{
    return (StateMachineBase*)&mStateMachine;
}

ShadowLinkStateHammer::ShadowLinkStateHammer(EnemyShadowLink* owner)
    : ShadowLinkState(owner, "EnemyShadowLinkStateHammer")
{
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    EnemyShadowLink* owner2 = mOwner;
    mEventPlayer.mModel = owner2->mLinkModel.mModel;
    mEventPlayer.mAnimator = owner2->mLinkModel.mUpperAnimator;
    mEventPlayer.unk34 = 0xB0;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(0, "cState_Wait", &ShadowLinkState::enterWait, &ShadowLinkState::executeWait, (void (ShadowLinkStateHammer::*)(s32))&ShadowLinkState::exitWait);
    mStateMachine.registerState(cState_Approach, "cState_Approach", &ShadowLinkStateHammer::enterApproach, &ShadowLinkStateHammer::executeApproach, (void (ShadowLinkStateHammer::*)(s32))&ShadowLinkStateHammer::exitApproach);
    mStateMachine.registerState(2, "cState_Away", &ShadowLinkState::enterAway, &ShadowLinkState::executeAway, (void (ShadowLinkStateHammer::*)(s32))&ShadowLinkState::exitAway);
    mStateMachine.registerState(3, "cState_Reaction", &ShadowLinkState::enterReaction, &ShadowLinkState::executeReaction, (void (ShadowLinkStateHammer::*)(s32))&ShadowLinkState::exitReaction);
    mStateMachine.registerState(4, "cState_Die", &ShadowLinkState::enterDie, &ShadowLinkState::executeDie, (void (ShadowLinkStateHammer::*)(s32))&ShadowLinkState::exitDie);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkStateHammer::enterAttack, &ShadowLinkStateHammer::executeAttack, (void (ShadowLinkStateHammer::*)(s32))&ShadowLinkStateHammer::exitAttack);
    mStateMachine.registerState(6, "cState_Piyori", &ShadowLinkState::enterPiyori, &ShadowLinkState::executePiyori, (void (ShadowLinkStateHammer::*)(s32))&ShadowLinkState::exitPiyori);
    mStateMachine.registerState(7, "cState_TornadoPiyori", &ShadowLinkState::enterTornadoPiyori, &ShadowLinkState::executeTornadoPiyori, (void (ShadowLinkStateHammer::*)(s32))&ShadowLinkState::exitTornadoPiyori);
    mStateMachine.registerState(8, "cState_BoomerangPull", &ShadowLinkState::enterBoomerangPull, &ShadowLinkState::executeBoomerangPull, (void (ShadowLinkStateHammer::*)(s32))&ShadowLinkState::exitBoomerangPull);
    mStateMachine.registerState(9, "cState_EventResult", &ShadowLinkState::enterEventResult, &ShadowLinkState::executeEventResult, (void (ShadowLinkStateHammer::*)(s32))&ShadowLinkState::exitEventResult);
}

bool ShadowLinkStateHammer::isState(s32 state)
{
    return mStateMachine.mState == state ? 1 : 0;
}
