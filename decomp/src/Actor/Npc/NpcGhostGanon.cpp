#include "Actor/Npc/NpcGhostGanon.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcGhostGanonStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays13.hpp"
#include "Types.hpp"

void NpcGhostGanon::init()
{
    updateModel();
    NpcBase::init();
}

void NpcGhostGanon::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateModel();
    updateSubModel(0);
}

NpcGhostGanon::NpcGhostGanon(ActorParam* a1)
    : NpcGhostGanonStateBase(a1, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    unk98C = 0;
    unk990 = -1;
    createSubModel(0, NULL, &sNpcGhostGanonSubModelJointName, 1, 0);
    initAnim(4, 0, "\203\123\201\133\203\130\203\147\203\113\203\155\203\223" /* ゴーストガノン */, &sNpcGhostGanonAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcGhostGanon::enterWait, &NpcGhostGanon::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcGhostGanon::enterWalk, &NpcGhostGanon::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcGhostGanon::enterEvent, &NpcGhostGanon::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcGhostGanon::enterEventEnd, &NpcGhostGanon::executeEventEnd, &NpcGhostGanon::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcGhostGanon::enterHide, &NpcGhostGanon::executeHide, &NpcGhostGanon::exitHide);
    changeState(mFirstState, 0);
    setParam(&sNpcGhostGanonParam);
}

NpcGhostGanon::~NpcGhostGanon()
{

}

bool NpcGhostGanon::updateWait(bool looksAtPlayer)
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

void NpcGhostGanon::enterWait()
{
    s32 walkWaitTimer;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        walkWaitTimer = 0;
    } else {
        walkWaitTimer = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = walkWaitTimer;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcGhostGanon::executeWait()
{
    updateWait(true);
}
