#include "Actor/Npc/NpcPriestGirl.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcPriestGirlStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Event/Event.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays13.hpp"
#include "Types.hpp"

bool NpcPriestGirl::updateTalkAction(s32 action)
{
    if (mKind != 0xA) return true;
    return updateSageTalkAction(action);
}

void NpcPriestGirl::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
}

void NpcPriestGirl::onEventCalc(Event* event)
{
    if (mKind == 0xA) {
        startRequestedTalk();
        return;
    }
    TalkActor::onEventCalc(event);
}

NpcPriestGirl::NpcPriestGirl(ActorParam* a1)
    : NpcPriestGirlStateBase(a1, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    mKind = 0;
    mKind = (u16)mArgs[3];
    initAnim(4, 0, "\203\126\203\130\203\136\201\133" /* シスター */, &sNpcPriestGirlAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcPriestGirl::enterWait, &NpcPriestGirl::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcPriestGirl::enterWalk, &NpcPriestGirl::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcPriestGirl::enterEvent, &NpcPriestGirl::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcPriestGirl::enterEventEnd, &NpcPriestGirl::executeEventEnd, &NpcPriestGirl::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcPriestGirl::enterHide, &NpcPriestGirl::executeHide, &NpcPriestGirl::exitHide);
    if (mKind == 0xA) {
        initSage();
        changeState(0, 0);
        mFirstState = 0;
    } else {
        changeState(mFirstState, 0);
    }
    setParam(&sNpcPriestGirlParam);
    if (mKind == 0xA) setShapeRadius(mInteractShape, 2.0f);
    updateModel();
}

NpcPriestGirl::~NpcPriestGirl()
{

}

bool NpcPriestGirl::updateWait(bool looksAtPlayer)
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
                    s32 v10 = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)v10 >> 16;
                    if ((s32)((u32)v10 >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcPriestGirl::enterWait()
{
    s32 v3;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        v3 = 0;
    } else {
        v3 = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = v3;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcPriestGirl::executeWait()
{
    updateWait(true);
}
