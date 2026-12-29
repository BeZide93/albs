#include "Actor/Npc/NpcTreasureHunter.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcTreasureHunterStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

void NpcTreasureHunter::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 time = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = time;
    if (events) events->update(true, (f32)(u32)time);
    applyVelocity();
    updateModel();
}

void NpcTreasureHunter::enterMain()
{

}

void NpcTreasureHunter::initAnims()
{
    s32 actorId = getActorId();
    if (actorId == cActorId_NpcTreasureHunterLight) {
        initAnim(4, 0, "NPC\203\147\203\214\203\127\203\203\201\133\203\156\203\223\203\136\201\133(\214\365)" /* NPCトレジャーハンター(光) */, &sNpcTreasureHunterLightAnimTable[0]);
        mIdleAnim = 3;
    }
    s32 actorId2 = getActorId();
    if (actorId2 == cActorId_NpcTreasureHunterDark) {
        initAnim(4, 0, "NPC\203\147\203\214\203\127\203\203\201\133\203\156\203\223\203\136\201\133(\210\305)" /* NPCトレジャーハンター(闇) */, &sNpcTreasureHunterDarkAnimTable[0]);
        mIdleAnim = 3;
    }
    s32 actorId3 = getActorId();
    if (actorId3 == cActorId_NpcTreasureHunterGrave) initAnim(3, 0, "NPC\203\147\203\214\203\127\203\203\201\133\203\156\203\223\203\136\201\133(\202\250\225\346)" /* NPCトレジャーハンター(お墓) */, &sNpcTreasureHunterGraveAnimTable[0]);
}

void NpcTreasureHunter::executeMain()
{

}

NpcTreasureHunter::NpcTreasureHunter(ActorParam* param)
    : NpcTreasureHunterStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    if (isFlagOn(0)) {
        mIsDead = true;
    } else {
        initAnims();
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 6;
        mStateMachine.initialize(this, 6);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcTreasureHunter::enterWait, &NpcTreasureHunter::executeWait, NULL);
        mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcTreasureHunter::enterWalk, &NpcTreasureHunter::executeWalk, NULL);
        mStateMachine.registerState(cState_Event, "cState_Event", &NpcTreasureHunter::enterEvent, &NpcTreasureHunter::executeEvent, NULL);
        mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcTreasureHunter::enterEventEnd, &NpcTreasureHunter::executeEventEnd, &NpcTreasureHunter::exitEventEnd);
        mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcTreasureHunter::enterHide, &NpcTreasureHunter::executeHide, &NpcTreasureHunter::exitHide);
        mStateMachine.registerState(cState_Main, "cState_Main", &NpcTreasureHunter::enterMain, &NpcTreasureHunter::executeMain, NULL);
        changeState(mFirstState, 0);
        s32 actorId = getActorId();
        if (actorId == cActorId_NpcTreasureHunterLight) setParam(&sNpcTreasureHunterLightParam);
        s32 actorId2 = getActorId();
        if (actorId2 == cActorId_NpcTreasureHunterDark) setParam(&sNpcTreasureHunterDarkParam);
        s32 actorId3 = getActorId();
        if (actorId3 == cActorId_NpcTreasureHunterGrave) setParam(&sNpcTreasureHunterGraveParam);
        mNpcFlags |= 32;
        updateModel();
    }
}

NpcTreasureHunter::~NpcTreasureHunter()
{

}

bool NpcTreasureHunter::updateWait(bool looksAtPlayer)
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
                    s32 nextTime = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)nextTime >> 16;
                    if ((s32)((u32)nextTime >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcTreasureHunter::enterWait()
{
    s32 waitTime;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        waitTime = 0;
    } else {
        waitTime = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = waitTime;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcTreasureHunter::executeWait()
{
    updateWait(true);
}
