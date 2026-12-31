#include "Actor/Npc/NpcHilda.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcHildaStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "Types.hpp"

void NpcHilda::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateModel();
    updateSubModel(0);
}

NpcHilda::NpcHilda(ActorParam* param)
    : NpcHildaStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    s32 kind = mArgs[3];
    if ((u32)kind >= 3) {
        kind = 0;
    } else if (kind == 2) {
        mTalkAnim = 5;
        mWaitAnim = 4;
        mNpcFlags |= 0x14;
    } else if (kind != 0 && kind != 2) {
        initAnimInOwnHeap(6, 0, "\203\161\203\213\203\137" /* ヒルダ */, &sNpcHildaAnimTable[0]);
        goto L2C;
    }
    createSubModel(6, &sNpcHildaSubModelAnimTable[0], &sNpcHildaSubModelJointName, 1, 0);
    initAnimInOwnHeap(6, 0, "\203\161\203\213\203\137" /* ヒルダ */, NULL);
L2C:;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcHilda::enterWait, &NpcHilda::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcHilda::enterWalk, &NpcHilda::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcHilda::enterEvent, &NpcHilda::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcHilda::enterEventEnd, &NpcHilda::executeEventEnd, &NpcHilda::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcHilda::enterHide, &NpcHilda::executeHide, &NpcHilda::exitHide);
    changeState(mFirstState, 0);
    setParam(&sNpcHildaParam);
    if (kind == 2) {
        setShapeRadius(mBodyShape, 1.1f);
        mModel->mTiltBackRate = 0.0f;
    }
    updateModel();
}

NpcHilda::~NpcHilda()
{

}

bool NpcHilda::updateWait(bool looksAtPlayer)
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
                    s32 framesLeft = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)framesLeft >> 16;
                    if ((s32)((u32)framesLeft >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcHilda::enterWait()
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

void NpcHilda::executeWait()
{
    updateWait(true);
}
