#include "Actor/Npc/NpcMilkBarMasterBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMilkBarMasterStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

// The talk asks whether the player has a bottle (branch 0) or an empty one (branch 1).
s32 NpcMilkBarMasterBase::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    if (branch == 0) {
        if (NpcBase::hasBottle()) return 0;
    } else if (branch == 1 && NpcBase::hasEmptyBottle()) {
        return 0;
    }
    return 1;
}

void NpcMilkBarMasterBase::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
}

NpcMilkBarMasterBase::NpcMilkBarMasterBase(ActorParam* param)
    : NpcMilkBarMasterStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    initAnim(3, 0, "\203\176\203\213\203\116\203\157\201\133\202\314\203\175\203\130\203\136\201\133" /* ミルクバーのマスター */, &sNpcMilkBarMasterAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcMilkBarMasterBase::enterWait, &NpcMilkBarMasterBase::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcMilkBarMasterBase::enterWalk, &NpcMilkBarMasterBase::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcMilkBarMasterBase::enterEvent, &NpcMilkBarMasterBase::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcMilkBarMasterBase::enterEventEnd, &NpcMilkBarMasterBase::executeEventEnd, &NpcMilkBarMasterBase::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcMilkBarMasterBase::enterHide, &NpcMilkBarMasterBase::executeHide, &NpcMilkBarMasterBase::exitHide);
    changeState(mFirstState, 0);
    mNpcFlags |= 16;
    updateModel();
}

bool NpcMilkBarMasterBase::updateWait(bool looksAtPlayer)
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

void NpcMilkBarMasterBase::enterWait()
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

void NpcMilkBarMasterBase::executeWait()
{
    updateWait(true);
}
