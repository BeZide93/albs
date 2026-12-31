#include "Actor/Npc/NpcGameRace.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcGameRaceStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays17.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

void NpcGameRace::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
    updateSubModel(0);
}

void NpcGameRace::enterNormal()
{
    if (sMiniGameMgr->mKind == cMiniGameKind_Race) {
        playAnim(4, -1);
        return;
    }
    playAnim(0, -1);
}

NpcGameRace::NpcGameRace(ActorParam* param)
    : NpcGameRaceStateBase(param, 5, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    mAnimResetTimer.mTime = 0;
    mAnimResetTimer.mDuration = 0;
    mAnimResetTimer.mRate = 1.0f;
    createSubModel(5, &sNpcGameRaceSubModelAnimTable[0], &sNpcGameRaceSubModelJointName, 1, 1);
    initAnim(5, 0, "\203\156\203\103\203\211\203\213\203\214\201\133\203\130\211\256" /* ハイラルレース屋 */, &sNpcGameRaceAnimTable[0]);
    mIdleAnim = 3;
    if (sMiniGameMgr->mKind == cMiniGameKind_Race) {
        NpcBase::playAnim(4, -1);
        s32 actorId = getActorId();
        if (actorId == cActorId_NpcGameRaceStart) mNpcFlags |= 16;
    } else {
        NpcBase::playAnim(0, -1);
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcGameRace::enterWait, &NpcGameRace::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcGameRace::enterWalk, &NpcGameRace::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcGameRace::enterEvent, &NpcGameRace::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcGameRace::enterEventEnd, &NpcGameRace::executeEventEnd, &NpcGameRace::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcGameRace::enterHide, &NpcGameRace::executeHide, &NpcGameRace::exitHide);
    mStateMachine.registerState(cState_Normal, "cState_Normal", &NpcGameRace::enterNormal, &NpcGameRace::executeNormal, NULL);
    changeState(mFirstState, 0);
    updateModel();
    mNpcFlags |= 32;
}

bool NpcGameRace::updateWait(bool looksAtPlayer)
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

void NpcGameRace::enterWait()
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

void NpcGameRace::executeWait()
{
    updateWait(true);
}
