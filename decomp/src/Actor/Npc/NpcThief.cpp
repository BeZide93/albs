#include "Actor/Npc/NpcThief.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcThiefKind.hpp"
#include "Actor/Npc/NpcThiefStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/RailWalkResult.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemLevel.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void NpcBase::snapToGround(f32 startOffset, f32 endOffset)
{
    s32 query[11];
    s32 start[3];
    s32 end[3];
    sead::Vector3f push;
    f32 x;
    if (startOffset <= endOffset) return;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<s32>(query, 0x20) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    s32 y = bits(mPosition.y);
    s32 z = bits(mPosition.z);
    field<s32>(start, 0x0) = bits(mPosition.x);
    field<s32>(start, 0x4) = y;
    field<s32>(start, 0x8) = z;
    field<f32>(start, 0x4) = flt(y) + startOffset;
    field<s32>(query, 0x20) = (s32)start;
    x = mPosition.y + endOffset;
    mPosition.y = x;
    s32 z2 = bits(mPosition.z);
    field<s32>(end, 0x0) = bits(mPosition.x);
    field<f32>(end, 0x4) = x;
    field<s32>(end, 0x8) = z2;
    field<s32>(query, 0x1C) = (s32)end;
    push = *&sead::Vector3f::zero;
    field<s32>(query, 0x0) = (s32)&push;
    field<s32>(query, 0x14) = 7;
    if (sCollisionMgr->checkLine((SweepQuery*)query, 3)) mPosition.y += field<f32>(field<s32>(query, 0x0), 0x4);
}

bool NpcThief::updateTalkAction(s32 action)
{
    s32 effect[2];
    sead::Vector3f vector;
    sead::Vector3f toPlayer;
    s32 isDone;
    NpcThiefKind kind = mKind;
    if (kind == cNpcThiefKind_Escape) {
        if (action == 0) {
            if (mTalkActionStep == 0) {
                mStepBackPosition = mPosition;
                toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
                vector = toPlayer;
                moveByAngle(&mStepBackPosition, angleOf(vector), -0.5f);
                mTalkActionStep++;
            }
            s32 isTurned = turnToPlayer(0.4f, 35791392.0f, 95443720.0f);
            isDone = chaseRate(&mPosition, mStepBackPosition, 0.35f, 0.02f, 3.40282347e38f) & isTurned;
            if (isDone == 0) return isDone;
        } else if (action == 1) {
            Animator* animator = mAnimator;
            if (animator) animator->mTracks->mSpeed = 2.0f;
        }
    } else if (kind == cNpcThiefKind_Splash && action == 0) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Splash");
    }
    isDone = 1;
    mTalkActionStep = 0;
    return isDone;
}

void NpcThief::executeEscape()
{
    accelerate();
    RailWalkResult railState = walkRail(&mPosition, &mAngle, &mEscapeRailPoint, mSpeed, mEscapeRail);
    if (railState != cRailWalkResult_OnWay) {
        mRailWalker.mMaxTurn = 0x40000000;
        mRailWalker.mMinTurn = 0x38E38E3;
        if (railState == cRailWalkResult_AtEnd) goto L1D;
    }
    if (!isFarFromCamera(&mPosition, false)) return;
L1D:;
    changeState(9, 0);
}

void NpcThief::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    applyVelocity();
    if ((u32)(mStateMachine.mState - 6) <= 2) snapToGround(1.0f, -0.25f);
    updateModel();
}

NpcThief::NpcThief(ActorParam* param)
    : NpcThiefStateBase(param, 0, 5, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    f32 x;
    mEscapeRail = NULL;
    unk990 = 0.0f;
    unk994 = 0.0f;
    unk998 = 0.0f;
    mStepBackPosition.x = 0.0f;
    mStepBackPosition.y = 0.0f;
    mStepBackPosition.z = 0.0f;
    unk9A8 = 0;
    unk9AC = 0;
    unk9B0 = 0.0f;
    unk9B4 = 0.0f;
    unk9B8 = 0;
    mHideFrames = 0;
    unk9BD = 0;
    unk9BE = 0;
    unk9BF = 0;
    unk9C0 = 0xFF;
    mEscapeRailPoint = 0;
    mHasStartedEscape = false;
    mIsChaseOn = false;
    s32 kind = (u8)(u16)mArgs[3];
    mKind = (NpcThiefKind)kind;
    if ((u32)kind >= 3) {
        mKind = cNpcThiefKind_Normal;
    } else {
        if (kind == 1 || kind == 2) mNpcFlags |= 0x200;
        if (kind == 1) {
            mMoveKind = cNpcMoveKind_Stand;
            s32 i = 0;
            mPosition = mStartPosition;
            do {
                mEscapeRails[safeIndex(i, 3)] = param->mRails[i * 2];
                s16* p = &mEscapeRails[safeIndex(i, 3)];
                i++;
                if (*p < 0) mKind = cNpcThiefKind_Normal;
            } while (i < 3);
        }
    }
    initAnim(0xB, 0, "\223\220\221\257" /* 盗賊 */, &sNpcThiefAnimTable[0]);
    registerMovingBody();
    updateModel();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcThief::enterWait, &NpcThief::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcThief::enterWalk, &NpcThief::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcThief::enterEvent, &NpcThief::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcThief::enterEventEnd, &NpcThief::executeEventEnd, &NpcThief::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcThief::enterHide, &NpcThief::executeHide, &NpcThief::exitHide);
    mStateMachine.registerState(cState_EscapeWait, "cState_EscapeWait", &NpcThief::enterEscapeWait, &NpcThief::executeEscapeWait, NULL);
    mStateMachine.registerState(cState_GoRail, "cState_GoRail", &NpcThief::enterGoRail, &NpcThief::executeGoRail, NULL);
    mStateMachine.registerState(cState_Escape, "cState_Escape", &NpcThief::enterEscape, &NpcThief::executeEscape, NULL);
    mStateMachine.registerState(cState_EscapeSurprise, "cState_EscapeSurprise", &NpcThief::enterEscapeSurprise, &NpcThief::executeEscapeSurprise, &NpcThief::exitEscapeSurprise);
    mStateMachine.registerState(cState_EscapeHide, "cState_EscapeHide", &NpcThief::enterEscapeHide, &NpcThief::executeEscapeHide, NULL);
    if (mKind == cNpcThiefKind_Escape && (u32)sPlayerMgr->getItemLevel(32) < 2) {
        bool isActive = isFlagOn(0);
        if (isActive) mIsChaseOn = true;
        mNpcFlags &= ~8;
        mFirstState = 5;
        changeState(5, 0);
    } else {
        changeState(mFirstState, 0);
    }
    setParam(&sNpcThiefParam);
    mRunSpeed = 0.2f;
    mNpcFlags |= 0x100;
}

NpcThief::~NpcThief()
{

}

bool NpcThief::updateWait(bool looksAtPlayer)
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

void NpcThief::enterWait()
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

void NpcThief::executeWait()
{
    updateWait(true);
}
