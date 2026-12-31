#include "Actor/Enemy/ShadowLinkStateBoomerang.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkMove.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Random.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void ShadowLinkStateBoomerang::onDanger()
{
    if ((!isState(0) && !isState(2) && !isState(1)) || mStateMachine.mTimer < 0x1E) return;
    changeState(5, 1);
}

void ShadowLinkStateBoomerang::init()
{
    ShadowLinkState::init();
}

bool ShadowLinkStateBoomerang::changeState(s8 state, s32 isForced)
{
    bool isChanged = canChangeState(state, isForced);
    if (isChanged) {
        mStateMachine.change(state);
        isChanged = true;
    }
    return isChanged;
}

void ShadowLinkStateBoomerang::executeAttack()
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

void ShadowLinkStateBoomerang::execute()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ShadowLinkStateBoomerang::resetHoldTimer()
{
    mHoldTimer = (s32)getRandom()->getU32(0x5B) + 0x1E;
}

void ShadowLinkStateBoomerang::playMoveAnim()
{

}

void ShadowLinkStateBoomerang::playWaitAnim()
{
    EnemyShadowLink* owner = mOwner;
    if (owner->mStance == cShadowLinkStance_Brace) {
        s32 animIndex = owner->mLinkModel.getAnimIndex(0x32);
        if (owner->mLinkModel.mLowerAnimator->mTracks->mAnim != animIndex) mOwner->mLinkModel.playAnim(0x32, 0xA, 1);
    }
}

void ShadowLinkStateBoomerang::executeApproach()
{
    mOwner->walk();
}

s32 ShadowLinkStateBoomerang::preExecute()
{
    mOwner->mLinkModel.mCanLookAt = false;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    return 1;
}

void ShadowLinkStateBoomerang::exitAttack()
{

}

void ShadowLinkStateBoomerang::enterAttack()
{
    EnemyShadowLink* owner = mOwner;
    s32 angleTo = getAngleTo(&owner->mPosition, sPlayerMgr->mPlayerPosition, owner->mAngle);
    owner->mAngle = angleTo;
    owner->mMoveAngle = angleTo;
    mOwner->mWeapons.use(0);
    mOwner->mLinkModel.playAnim(0x33, 0xA, 1);
    sSoundMgr->playShadowLinkSE("SE_PL_Boomerang_SHOT", NULL);
}

void ShadowLinkStateBoomerang::postExecute()
{
    s8 state = mStateMachine.mState;
    if (state == 5 || state == 3 || state == 4 || mStateMachine.mTimer < 0xA) return;
    changeState(5, 1);
}

void ShadowLinkStateBoomerang::exitApproach()
{

}

void ShadowLinkStateBoomerang::enterApproach()
{
    mOwner->mMove = cShadowLinkMove_Toward;
}

void ShadowLinkStateBoomerang::chooseAttackDistance()
{
    mAttackDistance = getRandom()->getF32() * 3.4f + 2.6f;
}

void ShadowLinkStateBoomerang::start()
{
    mOwner->mStance = cShadowLinkStance_Normal;
    mOwner->mLinkModel.playAnim(0x32, 0xA, 1);
    changeState(1, 1);
    playWaitAnim();
}

StateMachineBase* ShadowLinkStateBoomerang::getStateMachine()
{
    return (StateMachineBase*)&mStateMachine;
}

ShadowLinkStateBoomerang::ShadowLinkStateBoomerang(EnemyShadowLink* owner)
    : ShadowLinkState(owner, "EnemyShadowLinkStateBoomerang")
{
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    EnemyShadowLink* owner2 = mOwner;
    mEventPlayer.mModel = owner2->mLinkModel.mModel;
    mEventPlayer.mAnimator = owner2->mLinkModel.mUpperAnimator;
    mEventPlayer.unk34 = 0xB0;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(0, "cState_Wait", &ShadowLinkState::enterWait, &ShadowLinkState::executeWait, (void (ShadowLinkStateBoomerang::*)(s32))&ShadowLinkState::exitWait);
    mStateMachine.registerState(cState_Approach, "cState_Approach", &ShadowLinkStateBoomerang::enterApproach, &ShadowLinkStateBoomerang::executeApproach, (void (ShadowLinkStateBoomerang::*)(s32))&ShadowLinkStateBoomerang::exitApproach);
    mStateMachine.registerState(2, "cState_Away", &ShadowLinkState::enterAway, &ShadowLinkState::executeAway, (void (ShadowLinkStateBoomerang::*)(s32))&ShadowLinkState::exitAway);
    mStateMachine.registerState(3, "cState_Reaction", &ShadowLinkState::enterReaction, &ShadowLinkState::executeReaction, (void (ShadowLinkStateBoomerang::*)(s32))&ShadowLinkState::exitReaction);
    mStateMachine.registerState(4, "cState_Die", &ShadowLinkState::enterDie, &ShadowLinkState::executeDie, (void (ShadowLinkStateBoomerang::*)(s32))&ShadowLinkState::exitDie);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkStateBoomerang::enterAttack, &ShadowLinkStateBoomerang::executeAttack, (void (ShadowLinkStateBoomerang::*)(s32))&ShadowLinkStateBoomerang::exitAttack);
    mStateMachine.registerState(6, "cState_Piyori", &ShadowLinkState::enterPiyori, &ShadowLinkState::executePiyori, (void (ShadowLinkStateBoomerang::*)(s32))&ShadowLinkState::exitPiyori);
    mStateMachine.registerState(7, "cState_TornadoPiyori", &ShadowLinkState::enterTornadoPiyori, &ShadowLinkState::executeTornadoPiyori, (void (ShadowLinkStateBoomerang::*)(s32))&ShadowLinkState::exitTornadoPiyori);
    mStateMachine.registerState(8, "cState_BoomerangPull", &ShadowLinkState::enterBoomerangPull, &ShadowLinkState::executeBoomerangPull, (void (ShadowLinkStateBoomerang::*)(s32))&ShadowLinkState::exitBoomerangPull);
    mStateMachine.registerState(9, "cState_EventResult", &ShadowLinkState::enterEventResult, &ShadowLinkState::executeEventResult, (void (ShadowLinkStateBoomerang::*)(s32))&ShadowLinkState::exitEventResult);
}

bool ShadowLinkStateBoomerang::isInAttackRange()
{
    EnemyShadowLink* owner = mOwner;
    return owner->mIsOnGround && owner->mPlayerDistance <= mAttackDistance ? 1 : 0;
}

bool ShadowLinkStateBoomerang::isState(s32 state)
{
    return mStateMachine.mState == state ? 1 : 0;
}
