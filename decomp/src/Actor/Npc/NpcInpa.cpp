#include "Actor/Npc/NpcInpa.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcInpaStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Event/Event.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays13.hpp"
#include "Types.hpp"

bool NpcInpa::updateTalkAction(s32 action)
{
    if (mKind != 0xA) return true;
    return updateSageTalkAction(action);
}

void NpcInpa::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateModel();
}

void NpcInpa::onEventCalc(Event* event)
{
    if (mKind == 0xA) {
        startRequestedTalk();
        return;
    }
    TalkActor::onEventCalc(event);
}

NpcInpa::NpcInpa(ActorParam* param)
    : NpcInpaStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    mKind = 0;
    mKind = (u16)mArgs[3];
    initAnim(4, 0, "\203\103\203\223\203\160" /* インパ */, &sNpcInpaAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcInpa::enterWait, &NpcInpa::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcInpa::enterWalk, &NpcInpa::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcInpa::enterEvent, &NpcInpa::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcInpa::enterEventEnd, &NpcInpa::executeEventEnd, &NpcInpa::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcInpa::enterHide, &NpcInpa::executeHide, &NpcInpa::exitHide);
    if (mKind == 0xA) {
        initSage();
        changeState(0, 0);
        mFirstState = 0;
    } else {
        changeState(mFirstState, 0);
    }
    setParam(&sNpcInpaParam);
    if (mKind == 0xA) setShapeRadius(mInteractShape, 2.0f);
    mTalkTurnSpeedMin = 0x38E38E0;
    mTalkTurnSpeedMax = 0xE38E380;
    mTurnSpeedMin = 0xB60B60;
    mTurnSpeedMax = 0x2D82D80;
    updateModel();
}

NpcInpa::~NpcInpa()
{

}

bool NpcInpa::updateWait(bool looksAtPlayer)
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
                    s32 timer = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)timer >> 16;
                    if ((s32)((u32)timer >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcInpa::enterWait()
{
    s32 walkWait;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        walkWait = 0;
    } else {
        walkWait = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = walkWait;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcInpa::executeWait()
{
    updateWait(true);
}
