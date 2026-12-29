#include "Actor/Npc/NpcGameOctorok.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcGameOctorokStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void NpcGameOctorok::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
}

void NpcGameOctorok::executeMiniGameState()
{

}

void NpcGameOctorok::initJoints()
{
    mHeadJoint = mModel->findJoint("head");
    mSpineJoint = mModel->findJoint("chest");
}

void NpcGameOctorok::enterMiniGameState()
{
    playAnim(0, -1);
}

NpcGameOctorok::NpcGameOctorok(ActorParam* param)
    : NpcGameOctorokStateBase(param, 5, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    initAnim(4, 0, "NPC\203\111\203\116\203\136\203\215\203\142\203\116" /* NPCオクタロック */, &sNpcGameOctorokAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcGameOctorok::enterWait, &NpcGameOctorok::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcGameOctorok::enterWalk, &NpcGameOctorok::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcGameOctorok::enterEvent, &NpcGameOctorok::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcGameOctorok::enterEventEnd, &NpcGameOctorok::executeEventEnd, &NpcGameOctorok::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcGameOctorok::enterHide, &NpcGameOctorok::executeHide, &NpcGameOctorok::exitHide);
    mStateMachine.registerState(cState_MiniGameState, "cState_MiniGameState", &NpcGameOctorok::enterMiniGameState, &NpcGameOctorok::executeMiniGameState, NULL);
    changeState(mFirstState, 0);
    setParam(&sNpcGameOctorokParam);
    updateModel();
}

NpcGameOctorok::~NpcGameOctorok()
{

}

bool NpcGameOctorok::updateWait(bool looksAtPlayer)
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
                    s32 timeLeft = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)timeLeft >> 16;
                    if ((s32)((u32)timeLeft >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcGameOctorok::enterWait()
{
    s32 walkWaitTime;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        walkWaitTime = 0;
    } else {
        walkWaitTime = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = walkWaitTime;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcGameOctorok::executeWait()
{
    updateWait(true);
}
