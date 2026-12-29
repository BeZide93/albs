#include "Actor/Npc/NpcGameKokkoStateBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcGameKokko.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcMoveState.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Event/TalkFlowPlayer.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

bool NpcGameKokkoStateBase::preCalc()
{
    if (!((ActorParam*)&mParamProfile)->isEraseFlagOn()) {
        if (!((ActorParam*)&mParamProfile)->isAppearFlagOn()) {
            changeState(4, 0);
        } else if ((u8)mStateMachine.mState == 4) {
            changeState(mFirstState, 0);
        }
    } else if ((mNpcFlags & 0x10000) == 0) {
        TalkFlowPlayer* flowPlayer = mTalker.mFlowPlayer;
        if (!flowPlayer || !flowPlayer->isActorInvolved(this)) {
            mIsDead = true;
            return false;
        }
        hide();
    }
    return TalkActor::preCalc();
}

void NpcGameKokkoStateBase::changeState(s32 state, u8 talkPhase)
{
    if (mStateMachine.mState != state) {
        field<u8>(this, 0x988) = talkPhase;
        s8 oldState = mStateMachine.mState;
        if (oldState != -1) {
            StateMachine<NpcGameKokko>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, oldState * 8) == 0) {
                s32 v = field<s32>(exit, oldState * 8 + 0x4);
                if ((v & 1) == 0 || v == 0) goto L1B;
            }
            (mStateMachine.mOwner->*exit[oldState])(state);
        }
    L1B:;
        ((StateMachineBase*)&mStateMachine)->setState((s8)state);
        StateMachine<NpcGameKokko>::Enter* enter = mStateMachine.mEnter;
        s8 newState = mStateMachine.mState;
        if (field<s32>(enter, newState * 8) == 0) {
            s32 v6 = field<s32>(enter, newState * 8 + 0x4);
            if ((v6 & 1) == 0 || v6 == 0) return;
        }
        (mStateMachine.mOwner->*enter[newState])();
    }
}

void NpcGameKokkoStateBase::onTalkEnd()
{
    if (mIsTalking) {
        if (mBodyState == 3 && mMoveState != cNpcMoveState_None) {
            sCollisionMgr->removeBody(mBody);
            sCollisionMgr->addStaticBody(mBody, 3);
        }
        TalkActor::onTalkEnd();
        mViewDistanceSq = mBaseViewDistanceSq;
        resetMove();
        mTalkTargetHandle = 0;
        mIsTalking = false;
        mLookTimer = 0;
        mStillTargetTimer = 0;
        if ((u8)mStateMachine.mState == 2) {
            s32 npcFlags = mNpcFlags;
            if ((npcFlags & 32) != 0 && (npcFlags & 16) == 0 && mMoveKind == cNpcMoveKind_Stand) {
                changeState(3, 0);
                return;
            }
        }
        changeState(mFirstState, 0);
    }
}

void NpcGameKokkoStateBase::startSagePose(s32 a1)
{
    s32 animName[3];
    if (((ActorParam*)&mParamProfile)->isAppearFlagOn()) {
        mEventPlayer.setVariation(a1);
        onTalkJoin();
        mFlags |= 2;
        new (((sead::SafeString*)animName)) sead::SafeString("pose:pose_loop");
        playAnimByName((*(sead::SafeString*)animName));
        if (a1 == 0) {
            u8 animNum = mAnimNum;
            mTargetAngle = mStartAngleY;
            mIsTurning = true;
            mWaitAnim = animNum;
            mTalkAnim = animNum;
        }
    }
}

s32 NpcGameKokkoStateBase::setTalkTarget(Actor* target, s32 turnsBody)
{
    sead::Vector3f toTarget;
    f32 x;
    f32* id = &mInteractOffset.z;
    if (turnsBody == 0) {
        if (!target) {
            field<u16>(id, 0x4C) = 0;
            s32 id2 = mId;
            mTalkTargetHandle = id2;
            return id2;
        }
        id = (f32*)target->mId;
    } else {
        if (!target) return (s32)id;
        id = (f32*)mMoveState;
        if ((u32)(s32)id == (u32)1) return (s32)id;
        mIsTurning = true;
        mNextAnim = -1;
        mNextTextureAnim = -1;
        mNextSubModelAnim = -1;
        mFollowingAnim = -1;
        mFollowingTextureAnim = -1;
        mFollowingSubModelAnim = -1;
        playAnim(mTurnAnim, -1);
        toTarget.setSub(target->mPosition, mPosition);
        mTargetAngle = getAngle(toTarget.x, toTarget.z);
        id = (f32*)target->mId;
    }
    mTalkTargetHandle = (s32)id;
    return (s32)id;
}

void NpcGameKokko::enterEvent()
{
    sead::Vector3f lookPosition;
    sead::Vector3f toPlayer;
    s32 turn;
    f32 x;
    f32 y;
    s32 blendFrames;
    s32 playAnimFunc;
    u8 turnAnim;
    if (((mNpcFlags & 16) != 0 || mMoveState == cNpcMoveState_OnRail) && mTalkPhase == 0) mTalkPhase = 1;
    u8 talkPhase = mTalkPhase;
    if (talkPhase == 0) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        x = playerPosition->x;
        y = playerPosition->y;
        lookPosition.z = playerPosition->z;
        lookPosition.x = x;
        lookPosition.y = y;
        toPlayer.setSub(lookPosition, mPosition);
        mTargetAngle = getAngle(toPlayer.x, toPlayer.z);
        mLookTarget = lookPosition;
        mLookTarget.y += 1.0f;
        turn = mTargetAngle - mAngle;
        s32 angleDiff = absAngle(&turn);
        s32 maxAngle = (mNpcFlags & 1) != 0 ? 0x15555555 : 0x71C71C7;
        if ((u32)angleDiff <= (u32)maxAngle) {
            mTurnsBackAfterTalk = false;
            goto L68;
        }
        blendFrames = -1;
        playAnimFunc = field<s32>(field<s32>(this, 0x0), 0xAC);
        turnAnim = mTurnAnim;
    } else {
        if (talkPhase != 1) {
            if (talkPhase != 2) goto L68;
            if (&mTalker) {
                Talker* talkTarget = mTalker.mTalkTarget;
                if (talkTarget && talkTarget != &mTalker && talkTarget->getActor()) {
                    Talker* talkTarget2 = mTalker.mTalkTarget;
                    if (talkTarget2 && talkTarget2 != &mTalker && talkTarget2->getActor()) talkTarget2->getPosition(&mLookTarget);
                }
            }
            playAnim(mWaitAnim, -1);
            goto L68;
        }
        turnAnim = mTalkAnim;
        blendFrames = -1;
        playAnimFunc = field<s32>(field<s32>(this, 0x0), 0xAC);
    }
    ((void (*)(s32, s32, s32))playAnimFunc)((s32)this, turnAnim, blendFrames);
L68:;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsTalking = true;
    onEnterWait();
}

void NpcGameKokkoStateBase::endSagePose()
{
    if (!((ActorParam*)&mParamProfile)->isAppearFlagOn()) return;
    onTalkEnd();
}

void NpcGameKokko::exitEventEnd(s32 next)
{

}

void NpcGameKokko::enterEventEnd()
{
    mTargetAngle = getHomeAngle();
    if (mTurnsBackAfterTalk) playAnim(mTurnAnim, -1);
    onEnterWait();
}

void NpcGameKokkoStateBase::onSpeakEnd()
{
    field<u8>(this, 0x988) = 2;
    if (mMoveState == cNpcMoveState_OnRail || mIsTurning) return;
    playAnim(mWaitAnim, -1);
}

void NpcGameKokkoStateBase::onTalkJoin()
{
    if (((ActorParam*)&mParamProfile)->isAppearFlagOn() && !((ActorParam*)&mParamProfile)->isEraseFlagOn() && !mIsTalking) {
        mViewDistanceSq = -1.0f;
        resetMove();
        mTurnsBackAfterTalk = true;
        changeState(2, 2);
    }
}

void NpcGameKokkoStateBase::onSpeakStart()
{
    if ((u8)mStateMachine.mState == 2) {
        field<u8>(this, 0x988) = 1;
        if (!mIsTurning) playAnim(mTalkAnim, -1);
    } else {
        mViewDistanceSq = -1.0f;
        resetMove();
        mTurnsBackAfterTalk = true;
        changeState(2, 0);
    }
}

NpcGameKokkoStateBase::NpcGameKokkoStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model)
    : NpcBase(param, runAnim, model)
{
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    mFirstState = firstState;
}
