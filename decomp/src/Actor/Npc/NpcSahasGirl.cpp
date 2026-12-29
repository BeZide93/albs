#include "Actor/Npc/NpcSahasGirl.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcSahasGirlStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Event/Event.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "Types.hpp"

bool NpcSahasGirl::updateTalkAction(s32 action)
{
    if (mKind != 0xA) return true;
    return updateSageTalkAction(action);
}

void NpcSahasGirl::updateNpc()
{
    f32 newY;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    if ((u16)mArgs[1] == 1) {
        f32 y = mPosition.y;
        f32 targetY = mTargetY;
        if (targetY != y) {
            if (targetY - y > 0.03f) {
                newY = y + 0.03f;
            } else {
                if (!(targetY - y < -0.03f)) {
                    mPosition.y = targetY;
                    goto L34;
                }
                newY = y - 0.03f;
            }
            mPosition.y = newY;
        }
    L34:;
        if (!mIsHidden && mPlaysBindSound) playSE2(sead::SafeString("SE_Medium_MAGIC_BIND_SahasGirl"), NULL);
    }
    applyVelocity();
    updateModel();
    if ((u16)mArgs[1] != 1 && mKind != 1) return;
    updateSubModel(0);
}

void NpcSahasGirl::onEventCalc(Event* event)
{
    if (mKind == 0xA) {
        startRequestedTalk();
        return;
    }
    TalkActor::onEventCalc(event);
}

NpcSahasGirl::NpcSahasGirl(ActorParam* param)
    : NpcSahasGirlStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    mTargetY = param->mPosition.y;
    mKind = 0;
    mPlaysBindSound = false;
    s32 v = (u8)(u16)mArgs[3];
    mKind = v;
    if (v == 1) {
        mWaitAnim = 5;
        mTalkAnim = 6;
        mTurnAnim = 7;
        mWalkAnim = 8;
    }
    if ((u16)mArgs[1] == 1 || mKind == 1) {
        createSubModelInOwnHeap(9, &sNpcSahasGirlSubModelAnimTable[0], &sNpcSahasGirlSubModelName, 1, 0);
        initAnimInOwnHeap(9, 2, "NPC\203\211\203\116\203\140\203\203" /* NPCラクチャ */, NULL);
    } else {
        initAnimInOwnHeap(5, 1, "NPC\203\211\203\116\203\140\203\203" /* NPCラクチャ */, &sNpcSahasGirlAnimTable[0]);
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcSahasGirl::enterWait, &NpcSahasGirl::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcSahasGirl::enterWalk, &NpcSahasGirl::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcSahasGirl::enterEvent, &NpcSahasGirl::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcSahasGirl::enterEventEnd, &NpcSahasGirl::executeEventEnd, &NpcSahasGirl::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcSahasGirl::enterHide, &NpcSahasGirl::executeHide, &NpcSahasGirl::exitHide);
    if (mKind == 0xA) {
        initSage();
        changeState(0, 0);
        mFirstState = 0;
    } else {
        changeState(mFirstState, 0);
    }
    if ((u16)param->mArgs[1] == 1) {
        mWaitAnim = 4;
        NpcBase::playAnim(4, 0);
    }
    setParam(&sNpcSahasGirlParam);
    if (mKind == 0xA) setShapeRadius(mInteractShape, 2.0f);
    mTurnSpeedMin = 0xB60B60;
    mTurnSpeedMax = 0x2D82D80;
}

NpcSahasGirl::~NpcSahasGirl()
{

}

void NpcSahasGirl::init()
{
    updateModel();
    NpcBase::init();
}

bool NpcSahasGirl::updateWait(bool looksAtPlayer)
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

void NpcSahasGirl::enterWait()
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

void NpcSahasGirl::executeWait()
{
    updateWait(true);
}
