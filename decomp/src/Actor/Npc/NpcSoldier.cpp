#include "Actor/Npc/NpcSoldier.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcSoldierKind.hpp"
#include "Actor/Npc/NpcSoldierStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void NpcSoldier::enterWait()
{
    startWait(true);
    mNpcFlags |= 8;
}

void NpcSoldier::enterClean()
{
    mNpcFlags |= 0x1A;
    mTalkAnim = 6;
    mFirstState = 8;
    playAnim(6, -1);
}

void NpcSoldier::enterCutTurn()
{
    mNpcFlags &= ~9;
    playAnim(5, -1);
}

void NpcSoldier::enterCutWait()
{
    mCutWaitTimer.mDuration = 0x14;
    mCutWaitTimer.mRate = 0.05f;
    mCutWaitTimer.mTime = 0;
    playAnim(0, -1);
}

void NpcSoldier::executeCut()
{
    if (!isAnimEnd()) return;
    if (!isPlayerInRange(2.5f, 0.0f)) {
        changeState(7, 0);
        return;
    }
    mNpcFlags |= 1;
    mFirstState = 0;
    changeState(0, 0);
}

void NpcSoldier::executeWait()
{
    updateWait(true);
    if (mKind == cSoldierKind_Wait || isPlayerInRange(3.0f, 0.0f) || !isLookingAhead()) return;
    s32 kind = mKind;
    if (kind != 0) kind = kind == 1 ? 5 : (kind == 2 ? 6 : (kind != 3 ? mFirstState : 8));
    changeState(kind, 0);
}

NpcSoldier::NpcSoldier(ActorParam* param)
    : NpcSoldierStateBase(param, 0, -1, &sNpcSoldierModelInfo)
{
    mKind = cSoldierKind_Wait;
    f32 x = 1.0f;
    mCutWaitTimer.mTime = 0;
    mCutWaitTimer.mDuration = 0;
    mCutWaitTimer.mRate = x;
    unk998 = 0;
    s32 v = (u8)(u16)param->mArgs[1];
    mKind = (NpcSoldierKind)v;
    if (v != 3) x = 0.0f;
    createExtraAnimator(1, &sNpcSoldierExtraAnimNames[0], 0, x);
    initAnim(7, 0, "NPC\225\272\216\155" /* NPC兵士 */, &sNpcSoldierAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcSoldier::enterWait, &NpcSoldier::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcSoldier::enterWalk, &NpcSoldier::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcSoldier::enterEvent, &NpcSoldier::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcSoldier::enterEventEnd, &NpcSoldier::executeEventEnd, &NpcSoldier::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcSoldier::enterHide, &NpcSoldier::executeHide, &NpcSoldier::exitHide);
    mStateMachine.registerState(cState_Cut, "cState_Cut", &NpcSoldier::enterCut, &NpcSoldier::executeCut, NULL);
    mStateMachine.registerState(cState_CutTurn, "cState_CutTurn", &NpcSoldier::enterCutTurn, &NpcSoldier::executeCutTurn, NULL);
    mStateMachine.registerState(cState_CutWait, "cState_CutWait", &NpcSoldier::enterCutWait, &NpcSoldier::executeCutWait, NULL);
    mStateMachine.registerState(cState_Clean, "cState_Clean", &NpcSoldier::enterClean, &NpcSoldier::executeClean, NULL);
    s32 kind = mKind;
    if (kind != 0) kind = kind == 1 ? 5 : (kind == 2 ? 6 : (kind != 3 ? mFirstState : 8));
    changeState(kind, 0);
    setParam(&sNpcSoldierParam);
    updateModel();
    mNpcFlags |= 32;
    if ((u16)param->mArgs[2] == 1) mFlags |= 2;
    followRootJoint();
}

NpcSoldier::~NpcSoldier()
{

}

void NpcSoldier::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    applyVelocity();
    updateModel();
}

bool NpcBase::isLookingAhead()
{
    return mHeadYaw != 0 || mSpineYaw != 0 ? 0 : 1;
}

bool NpcSoldier::updateWait(bool looksAtPlayer)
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

void NpcSoldier::startWait(bool playsAnim)
{
    s32 waitFrames;
    mSpeed = 0.0f;
    if (playsAnim) playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        waitFrames = 0;
    } else {
        waitFrames = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = waitFrames;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
}
