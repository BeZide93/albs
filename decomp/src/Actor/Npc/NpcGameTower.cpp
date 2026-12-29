#include "Actor/Npc/NpcGameTower.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcGameTowerStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "Types.hpp"

void MiniGameMgr::recordTower(s32 kind)
{
    s32 minutes;
    s32 record;
    s32 v = 6;
    if (kind != v) v = 7;
    if (kind == v) {
        if ((mRecordFlags & lsl(1, kind)) == 0) goto L1A;
    } else {
        if (kind != 8) return;
        if ((mRecordFlagsHigh & 1) == 0) goto L1A;
    }
    minutes = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)mLastTime)) >> 32) >> 5;
    record = (u32)kind < 9 ? mRecords[kind] : 0;
    if ((u32)minutes >= (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)record)) >> 32) >> 5) return;
L1A:;
    s32 lastTime = mLastTime;
    if ((u32)kind < 9) {
        mRecords[kind] = lastTime;
        if ((u32)kind <= 7) {
            mRecordFlags |= lsl(1, kind);
        } else {
            mRecordFlagsHigh = mRecordFlagsHigh | lsl(1, kind - 8);
        }
    }
    mIsNewRecord = true;
}

bool NpcGameTower::updateTalkAction(s32 action)
{
    s32 towerSecondsPart;
    MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
    switch (action) {
    case 0:
        mTalker.mNumber0 = sMiniGameMgr2->getTowerRecordMinutesPart(6);
        towerSecondsPart = sMiniGameMgr->getTowerRecordSecondsPart(6);
        goto L44;
    case 1:
        mTalker.mNumber0 = sMiniGameMgr2->getTowerRecordMinutesPart(7);
        mTalker.mNumber1 = sMiniGameMgr->getTowerRecordSecondsPart(7);
        return true;
    case 2:
        mTalker.mNumber0 = sMiniGameMgr2->getTowerRecordMinutesPart(8);
        mTalker.mNumber1 = sMiniGameMgr->getTowerRecordSecondsPart(8);
        return true;
    case 3:
        sMiniGameMgr2->recordTower(6);
        break;
    case 4:
        if (0 == 0) sMiniGameMgr2->recordTower(7);
        break;
    case 5:
        if (0 == 0) sMiniGameMgr2->recordTower(8);
        break;
    default:
        return true;
    }
    mTalker.mNumber0 = sMiniGameMgr->getTowerMinutesPart();
    towerSecondsPart = sMiniGameMgr->getTowerSecondsPart();
L44:;
    mTalker.mNumber1 = towerSecondsPart;
    return true;
}

s32 NpcGameTower::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    bool hasRecord;
    MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
    switch (branch) {
    case 0: case 1: case 2:
        if (sMiniGameMgr2->mIsNewRecord) goto LF;
        break;
    case 3:
        hasRecord = sMiniGameMgr2->hasRecord(6);
        if (!hasRecord) return hasRecord;
        break;
    case 4:
        hasRecord = sMiniGameMgr2->hasRecord(7);
        if (!hasRecord) return hasRecord;
        break;
    case 5:
        hasRecord = sMiniGameMgr2->hasRecord(8);
        if (!hasRecord) return hasRecord;
        break;
    default:
        goto LF;
    }
    return 1;
LF:;
    hasRecord = false;
    return hasRecord;
}

void NpcGameTower::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateModel();
}

void NpcGameTower::executeMiniGameState()
{

}

void NpcGameTower::enterMiniGameState()
{

}

NpcGameTower::NpcGameTower(ActorParam* a1)
    : NpcGameTowerStateBase(a1, 5, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    initAnim(3, 0, "\223\107\202\314\223\203\211\256" /* 敵の塔屋 */, &sNpcGameTowerAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcGameTower::enterWait, &NpcGameTower::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcGameTower::enterWalk, &NpcGameTower::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcGameTower::enterEvent, &NpcGameTower::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcGameTower::enterEventEnd, &NpcGameTower::executeEventEnd, &NpcGameTower::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcGameTower::enterHide, &NpcGameTower::executeHide, &NpcGameTower::exitHide);
    mStateMachine.registerState(cState_MiniGameState, "cState_MiniGameState", &NpcGameTower::enterMiniGameState, &NpcGameTower::executeMiniGameState, NULL);
    changeState(mFirstState, 0);
    setParam(&sNpcGameTowerParam);
    updateModel();
}

NpcGameTower::~NpcGameTower()
{

}

s32 MiniGameMgr::getTowerRecordMinutesPart(s32 kind)
{
    return (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)toUInt((f32)(u32)((u32)kind < 9 ? mRecords[kind] : 0) * 0.016666668f))) >> 32) >> 5;
}

s32 MiniGameMgr::getTowerRecordSecondsPart(s32 kind)
{
    s32 v = toUInt((f32)(u32)((u32)kind < 9 ? mRecords[kind] : 0) * 0.016666668f);
    s32 v2 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)v)) >> 32) >> 5;
    return v + (v2 - (v2 << 4) << 2);
}

s32 MiniGameMgr::getTowerMinutesPart()
{
    return (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)toUInt((f32)(u32)mLastTime * 0.016666668f))) >> 32) >> 5;
}

s32 MiniGameMgr::getTowerSecondsPart()
{
    s32 v = toUInt((f32)(u32)mLastTime * 0.016666668f);
    s32 v2 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)v)) >> 32) >> 5;
    return v + (v2 - (v2 << 4) << 2);
}

void NpcGameTower::onTalkEnd()
{
    NpcGameTowerStateBase::onTalkEnd();
}

bool NpcGameTower::updateWait(bool looksAtPlayer)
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
                    s32 walkWait = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)walkWait >> 16;
                    if ((s32)((u32)walkWait >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcGameTower::enterWait()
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

void NpcGameTower::onSpeakStart()
{
    NpcGameTowerStateBase::onSpeakStart();
}

void NpcGameTower::executeWait()
{
    updateWait(true);
}
