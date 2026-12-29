#include "Actor/Npc/NpcCommander.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcCommanderStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "Types.hpp"

bool NpcCommander::updateTalkAction(s32 action)
{
    if (action == 0) {
        AnimTrack* tracks = mExtraAnimator->mTracks;
        if (tracks->mFrame != 1.0f) {
            tracks->mFrame = 1.0f;
            tracks->mIsFrameSet = true;
        }
        updateExtraAnim();
        mWaitAnim = 2;
        mTalkAnim = 5;
        mWalkAnim = 3;
        mTurnAnim = 4;
    }
    return true;
}

void NpcCommander::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
}

NpcCommander::NpcCommander(ActorParam* param)
    : NpcCommanderStateBase(param, 0, -1, &sNpcCommanderModelInfo)
{
    s16 kind = mArgs[3];
    createExtraAnimator(1, &sNpcCommanderExtraAnimNames[0], 1, 1.0f);
    mExtraAnimator->mTracks->mSpeed = 0.0f;
    initAnim(6, 0, "\225\272\216\155\221\340\222\267" /* 兵士隊長 */, &sNpcCommanderAnimTable[0]);
    if (kind != 1) {
        mWaitAnim = 2;
        mTalkAnim = 5;
        mWalkAnim = 3;
        mTurnAnim = 4;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcCommander::enterWait, &NpcCommander::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcCommander::enterWalk, &NpcCommander::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcCommander::enterEvent, &NpcCommander::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcCommander::enterEventEnd, &NpcCommander::executeEventEnd, &NpcCommander::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcCommander::enterHide, &NpcCommander::executeHide, &NpcCommander::exitHide);
    changeState(mFirstState, 0);
    setParam(&sNpcCommanderParam);
    if (kind == 1) {
        AnimTrack* tracks = mExtraAnimator->mTracks;
        if (tracks->mFrame != 2.0f) {
            tracks->mFrame = 2.0f;
            tracks->mIsFrameSet = true;
        }
        updateExtraAnim();
    }
    updateModel();
}

NpcCommander::~NpcCommander()
{

}

bool NpcCommander::updateWait(bool looksAtPlayer)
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

void NpcCommander::enterWait()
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

void NpcCommander::executeWait()
{
    updateWait(true);
}
