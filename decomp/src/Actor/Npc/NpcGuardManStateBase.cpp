#include "Actor/Npc/NpcGuardManStateBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcGuardMan.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcMoveState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Event/TalkFlowPlayer.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Field/RailWalkResult.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

bool NpcGuardManStateBase::preCalc()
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

void NpcGuardManStateBase::changeState(s32 state, u8 talkPhase)
{
    StateMachine<NpcGuardMan>* state2 = (StateMachine<NpcGuardMan>*)mStateMachine.mState;
    if ((u32)(s32)state2 != (u32)state) {
        mTalkPhase = talkPhase;
        s8 oldState = mStateMachine.mState;
        if (oldState != -1) {
            StateMachine<NpcGuardMan>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, oldState * 8) == 0) {
                s32 v = field<s32>(exit, oldState * 8 + 0x4);
                if ((v & 1) == 0 || v == 0) goto L1B;
            }
            (mStateMachine.mOwner->*exit[oldState])(state);
        }
    L1B:;
        ((StateMachineBase*)&mStateMachine)->setState((s8)state);
        state2 = &mStateMachine;
        StateMachine<NpcGuardMan>::Enter* enter = mStateMachine.mEnter;
        s8 newState = state2->mState;
        if (field<s32>(enter, newState * 8) == 0) {
            s32 v6 = field<s32>(enter, newState * 8 + 0x4);
            if ((v6 & 1) == 0 || v6 == 0) return;
        }
        (state2->mOwner->*enter[newState])();
    }
}

void NpcGuardManStateBase::onTalkEnd()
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

bool NpcGuardMan::updateWait(bool looksAtPlayer)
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

void NpcGuardManStateBase::startSagePose(s32 a1)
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

void NpcGuardMan::executeEventEnd()
{
    if (chaseRate(&mAngle, mTargetAngle, 0x2D82D8, 0x7FFFFFFF, 0.1f)) changeState(mFirstState, 0);
}

void NpcGuardMan::exitHide(s32 next)
{
    mEventPlayer.unk3D = 1;
    show(true);
    mIsUpdateStopped = false;
}

void NpcGuardMan::enterHide()
{
    mIsUpdateStopped = true;
    hide();
    playAnim(mWaitAnim, -1);
    mEventPlayer.unk3D = 0;
    onEnterWait();
}

void NpcGuardMan::enterWait()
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

void NpcGuardMan::enterWalk()
{
    s32 blendFrames;
    s32 anim;
    if (mMoveKind == cNpcMoveKind_Run) {
        anim = mRunAnim;
        if (anim >= 4) {
            blendFrames = -1;
            goto L11;
        }
    }
    blendFrames = -1;
    anim = 3;
L11:;
    playAnim(anim, blendFrames);
    mWalkWaitTimer = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    initRailWalker(false, false, mMoveKind == cNpcMoveKind_WalkRandomly ? 1 : 0, mAnim == mRunAnim ? mRunSpeed : mWalkSpeed, false, mAngle, &mPosition);
    onEnterWait();
}

s32 NpcGuardManStateBase::setTalkTarget(Actor* target, s32 turnsBody)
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

void NpcGuardMan::enterEvent()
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

void NpcGuardManStateBase::endSagePose()
{
    if (!((ActorParam*)&mParamProfile)->isAppearFlagOn()) return;
    onTalkEnd();
}

void NpcGuardMan::exitEventEnd(s32 next)
{

}

void NpcGuardMan::enterEventEnd()
{
    mTargetAngle = getHomeAngle();
    if (mTurnsBackAfterTalk) playAnim(mTurnAnim, -1);
    onEnterWait();
}

void NpcGuardManStateBase::onSpeakEnd()
{
    mTalkPhase = 2;
    if (mMoveState == cNpcMoveState_OnRail || mIsTurning) return;
    playAnim(mWaitAnim, -1);
}

void NpcGuardManStateBase::onTalkJoin()
{
    bool isTalking = ((ActorParam*)&mParamProfile)->isAppearFlagOn();
    if (isTalking) {
        isTalking = ((ActorParam*)&mParamProfile)->isEraseFlagOn();
        if (!isTalking) {
            isTalking = mIsTalking;
            if (!isTalking) {
                mViewDistanceSq = -1.0f;
                resetMove();
                mTurnsBackAfterTalk = true;
                changeState(2, 2);
            }
        }
    }
}

void NpcGuardManStateBase::onSpeakStart()
{
    if ((u8)mStateMachine.mState == 2) {
        mTalkPhase = 1;
        if (!mIsTurning) playAnim(mTalkAnim, -1);
    } else {
        mViewDistanceSq = -1.0f;
        resetMove();
        mTurnsBackAfterTalk = true;
        changeState(2, 0);
    }
}

void NpcGuardMan::executeHide()
{

}

void NpcGuardMan::executeWait()
{
    updateWait(true);
}

void NpcGuardMan::executeWalk()
{
    Rail* rail = mRail;
    if (rail) {
        if (mWaitsBeforeWalk) {
            u16 walkWaitTimer = mWalkWaitTimer;
            if (walkWaitTimer != 0) mWalkWaitTimer = walkWaitTimer - 1;
        }
        s32 railPoint = (s8)mRailPoint;
        RailWalkResult result = walkRail(&mPosition, &mAngle, &mRailPoint, mSpeed, rail);
        RailWalkResult v3 = result;
        s32 v4 = 2;
        if (v3 != v4) {
            v3 = result;
            v4 = 4;
        }
        if (v3 == v4) {
            Rail* rail2 = mRail;
            RailPoint** p = rail2->mPoints.ptrs();
            if (p && (u32)rail2->mPoints.mPtrNum > (u32)railPoint) {
                RailPoint* point = p[railPoint];
                if (point) {
                    s32 waitFrames = point->mArgs[2];
                    if (waitFrames > 0) {
                        mWalkWaitTimer = 0;
                        mWaitDelay = waitFrames;
                        goto L3B;
                    }
                    if (waitFrames == -1) {
                        mSpeed = 0.0f;
                        mWalkWaitTimer = 0;
                        mMoveKind = cNpcMoveKind_Stand;
                        goto L3B;
                    }
                }
            }
        }
        if (mWalkWaitTimer != 0 && !isPlayerInFront()) {
            if (mWaitsBeforeWalk && !mRail->mIsClosed) {
                if (result == cRailWalkResult_AtEnd) goto L59;
                if (result == cRailWalkResult_NearEnd) {
                    chaseRate(&mSpeed, 0.01f, 0.1f, 0.001f, 3.40282347e38f);
                    return;
                }
            }
            accelerate();
            return;
        }
    L3B:;
        if (!chaseRate(&mSpeed, 0.0f, 0.1f, 0.001f, 3.40282347e38f)) return;
    L59:;
        changeState(mFirstState, 0);
    }
}

NpcGuardManStateBase::NpcGuardManStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model)
    : NpcBase(param, runAnim, model)
{
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    mFirstState = firstState;
}
