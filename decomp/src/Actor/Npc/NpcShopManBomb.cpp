#include "Actor/Npc/NpcShopManBomb.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaChangeBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcShopManBombStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjBombL.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Event/Event.hpp"
#include "Field/MapMgrAnim.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_006A0050[];

bool NpcShopManBomb::preCalc()
{
    ActorMgr* actorMgr = sActorMgr;
    ActorBase** it = actorMgr->mTable.mActors;
    ActorBase** end = actorMgr->mTable.mEnd;
    while (it != end) {
        ActorBase* exit = *it;
        if (exit) {
            exit = sead::DynamicCast<AreaChangeBase>(exit);
            if (exit && bits(exit->mFloatArg) == 0x3F800000) field<s32>(exit, 0x41C) = (s32)&mExitDelegate;
        }
        it = &it[1];
    }
    return NpcShopManBombStateBase::preCalc();
}

void NpcShopManBomb::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateModel();
}

// The ways out of the area ask this when the player touches them: a big bomb that follows the player must not leave.
bool NpcShopManBomb::blocksExit()
{
    ActorMgr* actorMgr = sActorMgr;
    ActorBase** it = actorMgr->findNextActor(cActorId_ObjBombL, actorMgr->mTable.mActors);
    ActorBase** end = sActorMgr->mTable.mEnd;
    if (it != end) {
        for (;;) {
            ActorBase* bomb = *it;
            if (bomb && field<u8>(bomb, 0x488) == 4) break;
            it = sActorMgr->findNextActor(cActorId_ObjBombL, &it[1]);
            if (it == end) return false;
        }
        mIsExitTried = true;
        return true;
    }
    return false;
}

void NpcShopManBomb::onEventCalc(Event* event)
{
    sead::SafeString* label;
    f32 x;
    if (!mIsExitTried) {
        TalkActor::onEventCalc(event);
        return;
    }
    mIsExitTried = false;
    if (!sMapMgr) return;
    if (getFieldStage(getFieldScreen(mPosition.x, mPosition.z)) == 0x17) {
        label = &sBigBombDomeLabel;
    } else {
        label = &sBigBombDarkDomeLabel;
    }
    startTalk(label);
}

NpcShopManBomb::NpcShopManBomb(ActorParam* param)
    : NpcShopManBombStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    copy<2>((void*)mExitDelegate.mFunction, (void*)data_006A0050);
    mExitDelegate.mOwner = this;
    mIsExitTried = false;
    initAnim(4, 0, "\203\157\203\116\203\137\203\223\211\256" /* バクダン屋 */, &sNpcShopManBombAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcShopManBomb::enterWait, &NpcShopManBomb::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcShopManBomb::enterWalk, &NpcShopManBomb::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcShopManBomb::enterEvent, &NpcShopManBomb::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcShopManBomb::enterEventEnd, &NpcShopManBomb::executeEventEnd, &NpcShopManBomb::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcShopManBomb::enterHide, &NpcShopManBomb::executeHide, &NpcShopManBomb::exitHide);
    changeState(mFirstState, 0);
    setParam(&sNpcShopManBombParam);
    updateModel();
}

NpcShopManBomb::~NpcShopManBomb()
{
    ActorMgr* actorMgr = sActorMgr;
    ActorBase** it = actorMgr->mTable.mActors;
    ActorBase** end = actorMgr->mTable.mEnd;
    while (it != end) {
        ActorBase* exit = *it;
        if (exit) {
            exit = sead::DynamicCast<AreaChangeBase>(exit);
            if (exit && bits(exit->mFloatArg) == 0x3F800000) field<s32>(exit, 0x41C) = 0;
        }
        it = &it[1];
    }
}

bool NpcShopManBomb::updateWait(bool looksAtPlayer)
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

void NpcShopManBomb::enterWait()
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

void NpcShopManBomb::executeWait()
{
    updateWait(true);
}
