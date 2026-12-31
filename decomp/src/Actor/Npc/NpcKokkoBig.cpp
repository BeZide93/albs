#include "Actor/Npc/NpcKokkoBig.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcKokkoBigStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/CompareText.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays15.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "Types.hpp"

bool NpcKokkoBig::updateTalkAction(s32 action)
{
    s32 nextStep;
    s32 isDone;
    if (action == 0) {
        s32 healStep = mHealStep;
        if (healStep == 0) {
            if (mTalkPhase == 0) return false;
            nextStep = 1;
        } else {
            if (healStep == 1) {
                playAnim(3, -1);
                AnimRequest request(0, 0, false);
                mExtraAnimator->play(&request);
                mExtraAnimator->setFrame(0.0f, 1.0f);
                mExtraAnimator->apply(mModel, 0);
                mHealStep++;
                return false;
            }
            if (healStep != 2) {
                if (healStep != 3) return false;
                s32 healTimer = mHealTimer + 1;
                mHealTimer = healTimer;
                if (healTimer < 0x1E || !sPlayerMgr->addLife(4, 1)) return false;
                playAnim(0, -1);
                isDone = 1;
                return isDone;
            }
            if (!isAnimEnd()) return false;
            mHealTimer = 0;
            nextStep = mHealStep + 1;
        }
        mHealStep = nextStep;
        return false;
    }
    isDone = 1;
    return isDone;
}

void NpcKokkoBig::init()
{
    if (!mIsDead) {
        TalkActor::init();
        if (mBodyState == 0) {
            if (mMoveKind == cNpcMoveKind_Stand) {
                registerStaticBody();
            } else {
                registerMovingBody();
            }
        }
        if ((mNpcFlags & 64) == 0) {
            mShadow = createShadow(0);
            updateShadow(0);
        }
    }
}

bool NpcKokkoBig::playAnimByName(const sead::SafeString& name)
{
    if (!NpcBase::playAnimByName(name)) return false;
    if (name.isEqual("dance")) {
        AnimRequest request(0, 0, false);
        mExtraAnimator->play(&request);
        mExtraAnimator->setFrame(0.0f, 1.0f);
    } else {
        mExtraAnimator->setFrame(0.0f, 1.0f);
        updateExtraAnim();
        AnimRequest request(-1, 10, false);
        mExtraAnimator->setRequest(&request);
    }
    return true;
}

void NpcKokkoBig::playAnim(u8 anim, s32 blendFrames)
{
    NpcBase::playAnim(anim, blendFrames);
    if (anim == 3) {
        AnimRequest request(0, 0, false);
        mExtraAnimator->play(&request);
        mExtraAnimator->setFrame(0.0f, 1.0f);
        return;
    }
    mExtraAnimator->setFrame(0.0f, 1.0f);
    updateExtraAnim();
    Animator* extraAnimator = mExtraAnimator;
    AnimRequest request2(-1, 0xA, false);
    extraAnimator->setRequest(&request2);
}

void NpcKokkoBig::onSpeakStart()
{
    NpcKokkoBigStateBase::onSpeakStart();
    mHealStep = 0;
}

NpcKokkoBig::NpcKokkoBig(ActorParam* param)
    : NpcKokkoBigStateBase(param, 0, -1, &sNpcKokkoBigModelInfo)
{
    mHealStep = 0;
    mHealTimer = 0;
    createExtraAnimator(1, &sNpcKokkoBigExtraAnimNames[0], 1, 0.0f);
    initAnim(4, 0, "\203\122\203\142\203\122\224\360\202\257\203\112\203\223\203\130\203\147\222\102\220\254NPC" /* コッコ避けカンスト達成NPC */, &sNpcKokkoBigAnimTable[0]);
    mNpcFlags |= 0x404;
    mMoveKind = cNpcMoveKind_Stand;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcKokkoBig::enterWait, &NpcKokkoBig::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcKokkoBig::enterWalk, &NpcKokkoBig::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcKokkoBig::enterEvent, &NpcKokkoBig::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcKokkoBig::enterEventEnd, &NpcKokkoBig::executeEventEnd, &NpcKokkoBig::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcKokkoBig::enterHide, &NpcKokkoBig::executeHide, &NpcKokkoBig::exitHide);
    changeState(mFirstState, 0);
    setParam(&sNpcKokkoBigParam);
    Animator* extraAnimator = mExtraAnimator;
    AnimRequest request(-1, 0xA, false);
    extraAnimator->setRequest(&request);
    updateModel();
    updateExtraAnim();
}

NpcKokkoBig::~NpcKokkoBig()
{

}

void NpcBase::registerStaticBody()
{
    s32 newState;
    u8 bodyState = mBodyState;
    if (bodyState == 0) {
        sCollisionMgr->addStaticBody(mBody, 3);
        newState = 3;
    } else {
        if (bodyState != 1) return;
        newState = 2;
    }
    mBodyState = newState;
}

void NpcKokkoBig::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
    updateExtraAnim();
}

bool NpcKokkoBig::updateWait(bool looksAtPlayer)
{
    if (looksAtPlayer) makePlayerLook();
    if (mMoveKind == cNpcMoveKind_Stand) {
        u8 idleAnim = mIdleAnim;
        if (idleAnim != 0xFF) {
            if (mAnim != idleAnim) {
                if (!isInView(Actor::getPlayerPosition(), (s32)(s32)0x80000000, mAngle, 3.0f, 5.5f)) {
                    u16 idleAnimTimer = mIdleAnimTimer;
                    if (idleAnimTimer != 0) {
                        mIdleAnimTimer = idleAnimTimer - 1;
                    } else {
                        if (mAnimator->mTracks->mIsLoop) mIdleAnimTimer = sPadMgr->mRandom.getU32(2);
                        playAnim(mIdleAnim, -1);
                    }
                }
            } else {
                Animator* animator = mAnimator;
                if (!animator->mTracks->mIsLoop) {
                    if (!isAnimEnd()) return true;
                } else if (animator->mTracks->mLoopNum <= mIdleAnimTimer) {
                    return true;
                }
                mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
                playAnim(mWaitAnim, -1);
            }
        }
    } else if (!isPlayerInFront()) {
        u16 waitDelay = mWaitDelay;
        if (waitDelay != 0) {
            mWaitDelay = waitDelay - 1;
        } else {
            if (!mWaitsBeforeWalk) {
                mWalkWaitTimer = 0;
            } else {
                u16 walkWaitTimer = mWalkWaitTimer;
                if (walkWaitTimer != 0) {
                    s32 timerBits = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)timerBits >> 16;
                    if ((s32)((u32)timerBits >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcKokkoBig::enterWait()
{
    s32 waitFrames;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        waitFrames = 0;
    } else {
        waitFrames = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = waitFrames;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcKokkoBig::executeWait()
{
    updateWait(true);
}
