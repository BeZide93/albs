#include "Actor/Enemy/ShadowLinkStateHookShot.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void ShadowLinkStateHookShot::onDanger()
{
    if (isState(0) || isState(2) || isState(1)) {
        EnemyShadowLink* owner = mOwner;
        if (owner->mAngle == owner->mTargetAngle && mStateMachine.mTimer >= 0xA) changeState(5, 1);
    }
}

void ShadowLinkStateHookShot::init()
{
    ShadowLinkState::init();
}

bool ShadowLinkStateHookShot::changeState(s8 state, s32 isForced)
{
    bool isChanged = canChangeState(state, isForced);
    if (isChanged) {
        s8 state2 = mStateMachine.mState;
        if (state2 != -1) {
            StateMachine<ShadowLinkStateHookShot>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, state2 * 8) == 0) {
                s32 v3 = field<s32>(exit, state2 * 8 + 0x4);
                if ((v3 & 1) == 0 || v3 == 0) goto L24;
            }
            (mStateMachine.mOwner->*exit[state2])(state);
        }
    L24:;
        EventPlayer* events = mStateMachine.mEvents;
        s32 state3 = (u8)mStateMachine.mState;
        mStateMachine.mState = state;
        mStateMachine.mTimer = 0;
        mStateMachine.mPrevState = state3;
        if (events) {
            s8 state4 = mStateMachine.mState;
            const char* eventName = ((u32)field<s32>(this, 0x74) <= (u32)state4 ? (sead::SafeString*)field<s32>(this, 0x78) : (sead::SafeString*)(field<s32>(this, 0x78) + state4 * 0x24))->cstr();
            mStateMachine.mEvents->start(eventName);
        }
        s8 state5 = mStateMachine.mState;
        StateMachine<ShadowLinkStateHookShot>::Enter* enter = mStateMachine.mEnter;
        if (field<s32>(enter, state5 * 8) == 0) {
            s32 v8 = field<s32>(enter, state5 * 8 + 0x4);
            if ((v8 & 1) == 0 || v8 == 0) goto L55;
        }
        (mStateMachine.mOwner->*enter[state5])();
    L55:;
        isChanged = true;
    }
    return isChanged;
}

void ShadowLinkStateHookShot::executeAttack()
{
    EnemyShadowLink* owner = mOwner;
    AnimTrack* tracks = owner->mLinkModel.mUpperAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        owner->mLinkModel.playAnim(0x2C, 0xA, 1);
    }
}

void ShadowLinkStateHookShot::execute()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ShadowLinkStateHookShot::resetHoldTimer()
{
    mHoldTimer = (s32)getRandom()->getU32(0x1F) + 0x1E;
}

void ShadowLinkStateHookShot::playMoveAnim()
{

}

void ShadowLinkStateHookShot::playWaitAnim()
{
    EnemyShadowLink* owner = mOwner;
    if (owner->mStance == cShadowLinkStance_Aim) {
        s32 animIndex = owner->mLinkModel.getAnimIndex(0x2C);
        if (owner->mLinkModel.mLowerAnimator->mTracks->mAnim != animIndex) mOwner->mLinkModel.playAnim(0, 0xA, 1);
    }
}

void ShadowLinkStateHookShot::executeApproach()
{
    mOwner->walk();
    EnemyShadowLink* owner = mOwner;
    if (owner->mAngle == owner->mTargetAngle) {
        StateMachineBase* stateMachine = getStateMachine();
        if (stateMachine->mTimer < 0xA || !mOwner->isPlayerBehindAim()) {
            if (!isInAttackRange()) {
                StateMachineBase* stateMachine7 = getStateMachine();
                if ((s32)stateMachine7->mTimer < mWaitTime) return;
                u32 roll = getRandom()->getU32(0x65);
                if ((s32)roll <= 0x1E) {
                    changeState(1, 1);
                    return;
                }
                if ((s32)roll <= 0x5A) goto L47;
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

void ShadowLinkStateHookShot::exitPull()
{

}

void ShadowLinkStateHookShot::enterPull()
{
    mOwner->mNoHitTimer = 2;
    mOwner->mLinkModel.playAnim(0x2E, 0xA, 1);
}

s32 ShadowLinkStateHookShot::preExecute()
{
    mOwner->mLinkModel.mCanLookAt = false;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    chooseNextState(0);
    return 1;
}

void ShadowLinkStateHookShot::exitAttack()
{
    Actor* actor = sActorMgr->mTable.findById(mOwner->mWeapons.mHookShot.mHookShotId);
    ObjHookShot* objHookShot = sead::DynamicCast<ObjHookShot>(actor);
    if (!objHookShot) return;
    objHookShot->cancel();
}

void ShadowLinkStateHookShot::enterAttack()
{
    f32 x;
    mOwner->mWeapons.use(0);
    mOwner->mLinkModel.playAnim(0x2D, 0xA, 1);
    sead::Vector3f* vector3f = &mOwner->mMoveInput;
    vector3f->x = 0.0f;
    vector3f->y = 0.0f;
    vector3f->z = 0.0f;
    mOwner->mStopsMove = true;
    sSoundMgr->playShadowLinkSE("SE_PL_HookShot_SHOT", NULL);
}

// Now and then shoots at a player who stands in front of it.
void ShadowLinkStateHookShot::postExecute()
{
    if ((!isState(0) && !isState(2) && !isState(1)) || mStateMachine.mTimer < 0xA || !mOwner->mAI.isPlayerInFront(0.7f) || (s32)getRandom()->getU32(0x65) > 5) return;
    changeState(5, 1);
}

void ShadowLinkStateHookShot::exitApproach()
{

}

void ShadowLinkStateHookShot::enterApproach()
{
    mWaitTime = (s32)getRandom()->getU32(0x15) + 0xA;
    chooseAttackDistance();
}

void ShadowLinkStateHookShot::chooseAttackDistance()
{
    mAttackDistance = getRandom()->getF32() * 3.4f + 2.6f;
}

void ShadowLinkStateHookShot::start()
{
    EnemyShadowLink* owner = mOwner;
    owner->mFlags |= 2;
    mOwner->startAim(0x1E);
    mOwner->mLinkModel.playAnim(0x2C, 0xA, 1);
    changeState(1, 1);
    chooseAttackDistance();
    mActionFrames = (s32)getRandom()->getU32(0x1F) + 0x1E;
}

void ShadowLinkStateHookShot::end()
{
    EnemyShadowLink* owner = mOwner;
    s32 v = owner->mFlags & ~2;
    owner->mFlags = v;
    mOwner->mFlags = v | 8;
}

StateMachineBase* ShadowLinkStateHookShot::getStateMachine()
{
    return (StateMachineBase*)&mStateMachine;
}

void ShadowLinkStateHookShot::executePull()
{
    mOwner->mNoHitTimer = 2;
}

ShadowLinkStateHookShot::ShadowLinkStateHookShot(EnemyShadowLink* owner)
    : ShadowLinkState(owner, "EnemyShadowLinkStateHookShot")
{
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    EnemyShadowLink* owner2 = mOwner;
    mEventPlayer.mModel = owner2->mLinkModel.mModel;
    mEventPlayer.mAnimator = owner2->mLinkModel.mUpperAnimator;
    mEventPlayer.unk34 = 0xB0;
    mStateMachine.initialize(this, 11);
    mStateMachine.registerState(0, "cState_Wait", &ShadowLinkState::enterWait, &ShadowLinkState::executeWait, (void (ShadowLinkStateHookShot::*)(s32))&ShadowLinkState::exitWait);
    mStateMachine.registerState(cState_Approach, "cState_Approach", &ShadowLinkStateHookShot::enterApproach, &ShadowLinkStateHookShot::executeApproach, (void (ShadowLinkStateHookShot::*)(s32))&ShadowLinkStateHookShot::exitApproach);
    mStateMachine.registerState(2, "cState_Away", &ShadowLinkState::enterAway, &ShadowLinkState::executeAway, (void (ShadowLinkStateHookShot::*)(s32))&ShadowLinkState::exitAway);
    mStateMachine.registerState(3, "cState_Reaction", &ShadowLinkState::enterReaction, &ShadowLinkState::executeReaction, (void (ShadowLinkStateHookShot::*)(s32))&ShadowLinkState::exitReaction);
    mStateMachine.registerState(4, "cState_Die", &ShadowLinkState::enterDie, &ShadowLinkState::executeDie, (void (ShadowLinkStateHookShot::*)(s32))&ShadowLinkState::exitDie);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkStateHookShot::enterAttack, &ShadowLinkStateHookShot::executeAttack, (void (ShadowLinkStateHookShot::*)(s32))&ShadowLinkStateHookShot::exitAttack);
    mStateMachine.registerState(6, "cState_Piyori", &ShadowLinkState::enterPiyori, &ShadowLinkState::executePiyori, (void (ShadowLinkStateHookShot::*)(s32))&ShadowLinkState::exitPiyori);
    mStateMachine.registerState(7, "cState_TornadoPiyori", &ShadowLinkState::enterTornadoPiyori, &ShadowLinkState::executeTornadoPiyori, (void (ShadowLinkStateHookShot::*)(s32))&ShadowLinkState::exitTornadoPiyori);
    mStateMachine.registerState(8, "cState_BoomerangPull", &ShadowLinkState::enterBoomerangPull, &ShadowLinkState::executeBoomerangPull, (void (ShadowLinkStateHookShot::*)(s32))&ShadowLinkState::exitBoomerangPull);
    mStateMachine.registerState(9, "cState_EventResult", &ShadowLinkState::enterEventResult, &ShadowLinkState::executeEventResult, (void (ShadowLinkStateHookShot::*)(s32))&ShadowLinkState::exitEventResult);
    mStateMachine.registerState(cState_Pull, "cState_Pull", &ShadowLinkStateHookShot::enterPull, &ShadowLinkStateHookShot::executePull, (void (ShadowLinkStateHookShot::*)(s32))&ShadowLinkStateHookShot::exitPull);
}

bool ShadowLinkStateHookShot::isInAttackRange()
{
    EnemyShadowLink* owner = mOwner;
    return owner->mIsOnGround && owner->mPlayerDistance <= mAttackDistance ? 1 : 0;
}

bool ShadowLinkStateHookShot::isState(s32 state)
{
    return mStateMachine.mState == state ? 1 : 0;
}
