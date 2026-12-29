#include "Actor/Enemy/ShadowLinkStateTornadeRod.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void EnemyShadowLink::restoreModelScale()
{
    f32 scale = mModelScale.x;
    f32 newScale = scale + (1.0f - scale) * 0.05f;
    mModelScale.x = newScale;
    mModelScale.y = newScale;
    mModelScale.z = newScale;
}

void ShadowLinkStateTornadeRod::onDanger()
{

}

void ShadowLinkStateTornadeRod::init()
{
    ShadowLinkState::init();
}

void ShadowLinkStateTornadeRod::executeFloat()
{
    f32 y;
    u32 timer = mStateMachine.mTimer;
    EnemyShadowLink* owner = mOwner;
    if ((s32)timer > 4) {
        if ((s32)timer <= 0x3C) owner->mVelocity.y += 0.02f;
    } else {
        owner->mVelocity.y += 0.04f;
    }
    EnemyShadowLink* owner2 = mOwner;
    if (!owner2->mIsOnGround) {
        y = owner2->mPosition.y;
        f32 startHeight = mStartHeight;
        if (!(y <= startHeight)) {
            f32 scale = 0.25f * (y - startHeight - 0.0f) / 5.0f + 1.0f;
            owner2->mModelScale.x = scale;
            owner2->mModelScale.y = scale;
            owner2->mModelScale.z = scale;
            mOwner->mLinkModel.mTiltScale = 0.0f;
            return;
        }
    }
    owner2->mLinkModel.mTiltScale = 1.0f;
    changeState(0xB, 1);
}

bool ShadowLinkStateTornadeRod::changeState(s8 state, s32 isForced)
{
    bool canChange = canChangeState(state, isForced);
    if (canChange) {
        s8 state2 = mStateMachine.mState;
        if (state2 != -1) {
            StateMachine<ShadowLinkStateTornadeRod>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, state2 * 8) == 0) {
                s32 exitAdjust = field<s32>(exit, state2 * 8 + 0x4);
                if ((exitAdjust & 1) == 0 || exitAdjust == 0) goto L24;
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
            const char* stateName = ((u32)field<s32>(this, 0x74) <= (u32)state4 ? (sead::SafeString*)field<s32>(this, 0x78) : (sead::SafeString*)(field<s32>(this, 0x78) + state4 * 0x24))->cstr();
            mStateMachine.mEvents->start(stateName);
        }
        s8 state5 = mStateMachine.mState;
        StateMachine<ShadowLinkStateTornadeRod>::Enter* enter = mStateMachine.mEnter;
        if (field<s32>(enter, state5 * 8) == 0) {
            s32 enterAdjust = field<s32>(enter, state5 * 8 + 0x4);
            if ((enterAdjust & 1) == 0 || enterAdjust == 0) goto L55;
        }
        (mStateMachine.mOwner->*enter[state5])();
    L55:;
        canChange = true;
    }
    return canChange;
}

void ShadowLinkStateTornadeRod::executeAttack()
{
    EnemyShadowLink* owner = mOwner;
    owner->mVelocity.y += 0.04f;
    f32* framePtr = &mOwner->mLinkModel.mUpperAnimator->mTracks->mFrame;
    f32 frame = *framePtr;
    f32 prevFrame = framePtr[1];
    f32 endFrame = framePtr[3];
    if (!(prevFrame <= frame)) {
        if (!(endFrame <= prevFrame)) {
            if ((15.0f > prevFrame && 15.0f <= endFrame) || 15.0f <= frame) goto L2A;
        } else if (15.0f <= frame) {
            goto L2A;
        }
    } else if (prevFrame < 15.0f && frame >= 15.0f) {
        goto L2A;
    }
    if ((s32)mStateMachine.mTimer < 0xF) return;
L2A:;
    changeState(0xA, 1);
}

void ShadowLinkStateTornadeRod::execute()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ShadowLinkStateTornadeRod::resetHoldTimer()
{
    mHoldTimer = (s32)getRandom()->getU32(0xB) + 0x1E;
}

void ShadowLinkStateTornadeRod::playMoveAnim()
{

}

void ShadowLinkStateTornadeRod::playWaitAnim()
{

}

void ShadowLinkStateTornadeRod::executeApproach()
{

}

void ShadowLinkStateTornadeRod::exitLand()
{

}

void ShadowLinkStateTornadeRod::exitWait()
{

}

void ShadowLinkStateTornadeRod::enterLand()
{
    f32 x;
    sSoundMgr->playShadowLinkLandingSound();
    sead::Vector3f* vector3f = &mOwner->mModelScale;
    vector3f->x = 1.0f;
    vector3f->y = 1.0f;
    vector3f->z = 1.0f;
    mOwner->mLinkModel.playAnim(0x12, 0xA, 1);
}

void ShadowLinkStateTornadeRod::enterWait()
{

}

void ShadowLinkStateTornadeRod::exitFloat()
{

}

void ShadowLinkStateTornadeRod::enterFloat()
{

}

s32 ShadowLinkStateTornadeRod::preExecute()
{
    if ((u8)mStateMachine.mState != cState_Land) mOwner->mNoHitTimer = 2;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    return 1;
}

void ShadowLinkStateTornadeRod::exitAttack()
{

}

void ShadowLinkStateTornadeRod::enterAttack()
{
    f32 x;
    mOwner->mNoHitTimer = 2;
    sead::Vector3f* vector3f = &mOwner->mVelocity;
    vector3f->x = 0.0f;
    vector3f->y = 0.0f;
    vector3f->z = 0.0f;
    sead::Vector3f* vector3f2 = &mOwner->mMoveInput;
    vector3f2->x = 0.0f;
    vector3f2->y = 0.0f;
    vector3f2->z = 0.0f;
    mOwner->mStopsMove = true;
    mOwner->mWeapons.use(0);
    mOwner->mLinkModel.playAnim(0x2A, 0xA, 1);
}

void ShadowLinkStateTornadeRod::exitApproach()
{

}

void ShadowLinkStateTornadeRod::enterApproach()
{

}

void ShadowLinkStateTornadeRod::start()
{
    f32 x;
    mStartHeight = mOwner->mPosition.y;
    sead::Vector3f* vector3f = &mOwner->mVelocity;
    vector3f->x = 0.0f;
    vector3f->y = 0.0f;
    vector3f->z = 0.0f;
    mOwner->mStance = cShadowLinkStance_Normal;
    changeState(5, 1);
}

StateMachineBase* ShadowLinkStateTornadeRod::getStateMachine()
{
    return (StateMachineBase*)&mStateMachine;
}

void ShadowLinkStateTornadeRod::executeLand()
{
    mOwner->restoreModelScale();
    EnemyShadowLink* owner = mOwner;
    AnimTrack* tracks = owner->mLinkModel.mUpperAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        ShadowLinkStateMgr* stateMgr = owner->mStateMgr;
        if (stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) stateMgr->mCurrentState->returnToWait(1, 1);
    }
}

void ShadowLinkStateTornadeRod::executeWait()
{

}

ShadowLinkStateTornadeRod::ShadowLinkStateTornadeRod(EnemyShadowLink* owner)
    : ShadowLinkState(owner, "EnemyShadowLinkStateTornadoRod")
{
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    EnemyShadowLink* owner2 = mOwner;
    mEventPlayer.mModel = owner2->mLinkModel.mModel;
    mEventPlayer.mAnimator = owner2->mLinkModel.mUpperAnimator;
    mEventPlayer.unk34 = 0xB0;
    mStateMachine.initialize(this, 12);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkStateTornadeRod::enterWait, &ShadowLinkStateTornadeRod::executeWait, (void (ShadowLinkStateTornadeRod::*)(s32))&ShadowLinkStateTornadeRod::exitWait);
    mStateMachine.registerState(cState_Approach, "cState_Approach", &ShadowLinkStateTornadeRod::enterApproach, &ShadowLinkStateTornadeRod::executeApproach, (void (ShadowLinkStateTornadeRod::*)(s32))&ShadowLinkStateTornadeRod::exitApproach);
    mStateMachine.registerState(2, "cState_Away", &ShadowLinkState::enterAway, &ShadowLinkState::executeAway, (void (ShadowLinkStateTornadeRod::*)(s32))&ShadowLinkState::exitAway);
    mStateMachine.registerState(3, "cState_Reaction", &ShadowLinkState::enterReaction, &ShadowLinkState::executeReaction, (void (ShadowLinkStateTornadeRod::*)(s32))&ShadowLinkState::exitReaction);
    mStateMachine.registerState(4, "cState_Die", &ShadowLinkState::enterDie, &ShadowLinkState::executeDie, (void (ShadowLinkStateTornadeRod::*)(s32))&ShadowLinkState::exitDie);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkStateTornadeRod::enterAttack, &ShadowLinkStateTornadeRod::executeAttack, (void (ShadowLinkStateTornadeRod::*)(s32))&ShadowLinkStateTornadeRod::exitAttack);
    mStateMachine.registerState(6, "cState_Piyori", &ShadowLinkState::enterPiyori, &ShadowLinkState::executePiyori, (void (ShadowLinkStateTornadeRod::*)(s32))&ShadowLinkState::exitPiyori);
    mStateMachine.registerState(7, "cState_TornadoPiyori", &ShadowLinkState::enterTornadoPiyori, &ShadowLinkState::executeTornadoPiyori, (void (ShadowLinkStateTornadeRod::*)(s32))&ShadowLinkState::exitTornadoPiyori);
    mStateMachine.registerState(8, "cState_BoomerangPull", &ShadowLinkState::enterBoomerangPull, &ShadowLinkState::executeBoomerangPull, (void (ShadowLinkStateTornadeRod::*)(s32))&ShadowLinkState::exitBoomerangPull);
    mStateMachine.registerState(9, "cState_EventResult", &ShadowLinkState::enterEventResult, &ShadowLinkState::executeEventResult, (void (ShadowLinkStateTornadeRod::*)(s32))&ShadowLinkState::exitEventResult);
    mStateMachine.registerState(cState_Float, "cState_Float", &ShadowLinkStateTornadeRod::enterFloat, &ShadowLinkStateTornadeRod::executeFloat, (void (ShadowLinkStateTornadeRod::*)(s32))&ShadowLinkStateTornadeRod::exitFloat);
    mStateMachine.registerState(cState_Land, "cState_Land", &ShadowLinkStateTornadeRod::enterLand, &ShadowLinkStateTornadeRod::executeLand, (void (ShadowLinkStateTornadeRod::*)(s32))&ShadowLinkStateTornadeRod::exitLand);
}

s32 SoundMgr::playShadowLinkLandingSound()
{
    s32 result;
    EnemyShadowLink* shadowLink = mShadowLink;
    if (shadowLink) {
        sead::FixedSafeString<64> soundName("SE_PL_LANDING");
        addShadowLinkMaterialToName(soundName);
        if (!mShadowLink) {
            result = 0;
        } else {
            SoundHandle handleBuffer;
            handleBuffer.setPlayerId(0x4000008);
            result = mShadowLink->playSE(soundName, &handleBuffer);
        }
        shadowLink = (EnemyShadowLink*)result;
    }
    return (s32)shadowLink;
}

bool ShadowLinkStateTornadeRod::isState(s32 state)
{
    return mStateMachine.mState == state ? 1 : 0;
}
