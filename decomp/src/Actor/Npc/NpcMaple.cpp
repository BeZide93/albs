#include "Actor/Npc/NpcMaple.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMapleKind.hpp"
#include "Actor/Npc/NpcMapleStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcMoveState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/RailWalker.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Event/Event.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

bool RailWalker::getPointPosition(sead::Vector3f* outPosition)
{
    Rail* rail = mRail;
    if (rail) {
        s32 point = (s8)mPoint;
        if (point >= 0) {
            RailPoint** p = rail->mPoints.ptrs();
            if (p && (u32)rail->mPoints.mPtrNum > (u32)point) {
                RailPoint* railPoint = p[point];
                if (railPoint) {
                    f32 x = railPoint->mPosition.x;
                    f32 y = railPoint->mPosition.y;
                    outPosition->z = railPoint->mPosition.z;
                    outPosition->x = x;
                    outPosition->y = y;
                    return true;
                }
            }
        }
    }
    return false;
}

// The arguments of a point are for the way that starts there.
s32 RailWalker::getPrevPointArg(s32 index)
{
    s32 args;
    Rail* rail = mRail;
    if (rail) {
        s32 prevPoint = (s8)mPrevPoint;
        if (prevPoint >= 0) {
            RailPoint** p = rail->mPoints.ptrs();
            if (p && (u32)rail->mPoints.mPtrNum > (u32)prevPoint) {
                RailPoint* p2 = p[prevPoint];
                if (p2) {
                    args = p2->mArgs[index];
                    return args;
                }
            }
        }
    }
    args = 0;
    return args;
}

bool NpcMaple::updateTalkAction(s32 action)
{
    s32 v3;
    s32 nextState;
    NpcMapleKind kind = mKind;
    if (kind == cNpcMapleKind_Appear) {
        switch (action) {
        case 0:
            if ((u8)mStateMachine.mState == cState_EvAppearFlyThrough) goto L38;
            changeState(6, 0);
            goto L38;
        case 1:
            if ((u8)mStateMachine.mState != cState_EvAppearFlyThrough) goto L38;
            v3 = 0;
            nextState = 7;
            break;
        case 2:
            if ((u8)mStateMachine.mState == cState_EvAppearFlyLeaveStart) goto L38;
            v3 = 0;
            nextState = 9;
            break;
        case 3:
            if ((u8)mStateMachine.mState == cState_EvAppearFlyLeaveWait) goto L38;
            v3 = 0;
            nextState = 0xA;
            break;
        case 4:
            if ((u8)mStateMachine.mState == cState_EvAppearFlyLeaveEnd) goto L38;
            v3 = 0;
            nextState = 0xB;
            break;
        default:
            goto L38;
        }
        changeState(nextState, v3);
    L38:;
        if (mDoneAction == action) return true;
    } else {
        if (kind == cNpcMapleKind_Sage) return updateSageTalkAction(action);
        if (action == 0) {
            ActorModel* subModel = mSubModel;
            mIsSubModelHidden = false;
            if (subModel) subModel->setVisible(true);
            mWalkAnim = 4;
            mWalkSpeed = 0.3f;
            mNpcFlags |= 0x100;
            mEventPlayer.setVariation(0);
            changeState(0xC, 0);
            return true;
        }
        if (action != 1) return true;
        s32 flyFrames = (u16)(mFlyFrames + 1);
        mFlyFrames = flyFrames;
        if ((u32)flyFrames >= 0x8C) return true;
    }
    return false;
}

void NpcMaple::init()
{
    if (mKind != cNpcMapleKind_Pot) {
        ActorModel* subModel = mSubModel;
        mIsSubModelHidden = true;
        if (subModel) subModel->setVisible(false);
    }
    updateModel();
    NpcBase::init();
}

void NpcMaple::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateModel();
    updateSubModel(0);
}

void NpcMaple::onTalkEnd()
{
    if (mKind != cNpcMapleKind_Pot) {
        ActorModel* subModel = mSubModel;
        mIsSubModelHidden = true;
        if (subModel) subModel->setVisible(false);
    }
    mNpcFlags &= ~0x100;
    mWalkAnim = 3;
    mWalkSpeed = 0.05f;
    NpcMapleStateBase::onTalkEnd();
}

// At first she is put on the line through the rail's two ends, 25.4 m from the last one.
void NpcMaple::executeFlyThrough()
{
    s32 b50[13];
    RailPoint* lastPoint;
    f32 y;
    f32 x;
    NpcMoveState moveState = mMoveState;
    if (moveState == cNpcMoveState_OnRail) mFlyFrames++;
    NpcMoveState v = (NpcMoveState)mIsStartPlaced;
    s32 v2 = 0;
    if (v == v2) {
        v = moveState;
        v2 = 1;
    }
    if (v == v2) {
        Rail* rail = mRailWalker.mRail;
        mIsStartPlaced = true;
        if (rail) {
            RailPoint** p = rail->mPoints.ptrs();
            RailPoint* firstPoint = p && rail->mPoints.mPtrNum != 0 ? *p : NULL;
            if (p) {
                s32 ptrNum = rail->mPoints.mPtrNum;
                if ((u32)ptrNum > (u32)(ptrNum - 1)) {
                    lastPoint = p[ptrNum - 1];
                    goto L23;
                }
            }
            lastPoint = NULL;
        L23:;
            if (firstPoint && lastPoint) {
                ((sead::Vector3f*)((s32)b50 + 0x28))->setSub(firstPoint->mPosition, lastPoint->mPosition);
                s32 v3 = field<s32>(b50, 0x30);
                field<s32>(b50, 0x1C) = field<s32>(b50, 0x28);
                field<s32>(b50, 0x24) = v3;
                field<f32>(b50, 0x20) = 0.0f;
                ((sead::Vector3f*)((s32)b50 + 0x1C))->normalize();
                ((sead::Vector3f*)((s32)b50 + 0x28))->setMul(*(sead::Vector3f*)((s32)b50 + 0x1C), 25.4f);
                copy<3>((void*)((s32)b50 + 4), (void*)((s32)b50 + 0x28));
                ((sead::Vector3f*)((s32)b50 + 0x28))->setAdd(lastPoint->mPosition, *(sead::Vector3f*)((s32)b50 + 4));
                f32 startX = field<f32>(b50, 0x28);
                f32 startZ = field<f32>(b50, 0x30);
                y = firstPoint->mPosition.y;
                mPrevPosition.x = startX;
                mPrevPosition.y = y;
                mPrevPosition.z = startZ;
                mPosition.x = startX;
                mPosition.y = y;
                mPosition.z = startZ;
            }
            mRailWalker.mPoint = 1;
            mRailWalker.mPrevPoint = 0;
        }
    }
    if (!mHasFlownThrough && mMoveState == cNpcMoveState_AtRailEnd) {
        mEventPlayer.setVariation(1);
        mHasFlownThrough = true;
    }
    updateMove(false);
    s32 prevPointArg = mRailWalker.getPrevPointArg(3);
    if (prevPointArg == 1 || mMoveState != cNpcMoveState_OnRail) {
        copy<3>(b50, &mPosition);
        mRailWalker.getPointPosition((sead::Vector3f*)b50);
        f32 offsetX = field<f32>(b50, 0x0) - mPosition.x;
        f32 offsetZ = field<f32>(b50, 0x8) - mPosition.z;
        if (offsetX * offsetX + offsetZ * offsetZ < 36.0f) {
            chaseRate(&mSpeed, 0.05f, 0.015f, 0.01f, 3.40282347e38f);
            s32 bobAngle = mBobAngle + 0xB60B60;
            mBobAngle = bobAngle;
            f32* sinCos = &sSinCosTable[((u32)bobAngle >> 0x18) * 4];
            f32 bob = (*sinCos + sinCos[1] * ((f32)(u32)(bobAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.016f;
            mBob = bob;
            mPosition.y += bob;
            goto L8F;
        }
    }
    accelerate();
L8F:;
    playNextAnim();
}

void NpcMaple::executeEvAppearInit()
{

}

void NpcMaple::onEventCalc(Event* event)
{
    if (mKind == cNpcMapleKind_Sage) {
        startRequestedTalk();
        return;
    }
    TalkActor::onEventCalc(event);
}

NpcMaple::NpcMaple(ActorParam* param)
    : NpcMapleStateBase(param, 0, -1, &sNpcMapleModelInfo)
{
    f32 x;
    unk98C.mHeap = NULL;
    unk990 = 0;
    unk994 = 0;
    unk998 = 0;
    mFlyTarget.x = 0.0f;
    mFlyTarget.y = 0.0f;
    mFlyTarget.z = 0.0f;
    mBobAngle = 0;
    mBob = 0.0f;
    mFlyHeight = 0.0f;
    mSavedMaxHeadYaw = 0;
    unk9B8 = 0;
    mDoneAction = 0xFF;
    mHasFlownThrough = false;
    mIsStartPlaced = false;
    s32 v = (u8)(u16)mArgs[3];
    mKind = (NpcMapleKind)v;
    if (v == 2) {
        createSubModelInOwnHeap(5, &sNpcMaplePotSubModelAnimTable[0], NULL, 2, 0);
        initAnimInOwnHeap(5, 0, "\203\201\203\103\203\166\203\213" /* メイプル */, NULL);
    } else {
        createSubModelInOwnHeap(9, &sNpcMapleSubModelAnimTable[0], NULL, 1, 0);
        initAnimInOwnHeap(9, 0, "\203\201\203\103\203\166\203\213" /* メイプル */, NULL);
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xD;
    mStateMachine.initialize(this, 13);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcMaple::enterWait, &NpcMaple::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcMaple::enterWalk, &NpcMaple::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcMaple::enterEvent, &NpcMaple::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcMaple::enterEventEnd, &NpcMaple::executeEventEnd, &NpcMaple::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcMaple::enterHide, &NpcMaple::executeHide, &NpcMaple::exitHide);
    mStateMachine.registerState(cState_EvAppearInit, "cState_EvAppearInit", &NpcMaple::enterEvAppearInit, &NpcMaple::executeEvAppearInit, &NpcMaple::exitEvAppearInit);
    mStateMachine.registerState(cState_EvAppearFlyThrough, "cState_EvAppearFlyThrough", &NpcMaple::enterEvAppearFlyThrough, &NpcMaple::executeEvAppearFlyThrough, NULL);
    mStateMachine.registerState(cState_EvAppearFlyReturn, "cState_EvAppearFlyReturn", &NpcMaple::enterEvAppearFlyReturn, &NpcMaple::executeEvAppearFlyReturn, NULL);
    mStateMachine.registerState(cState_EvAppearFlyWait, "cState_EvAppearFlyWait", &NpcMaple::enterEvAppearFlyWait, &NpcMaple::executeEvAppearFlyWait, &NpcMaple::exitEvAppearFlyWait);
    mStateMachine.registerState(cState_EvAppearFlyLeaveStart, "cState_EvAppearFlyLeaveStart", &NpcMaple::enterEvAppearFlyLeaveStart, &NpcMaple::executeEvAppearFlyLeaveStart, NULL);
    mStateMachine.registerState(cState_EvAppearFlyLeaveWait, "cState_EvAppearFlyLeaveWait", &NpcMaple::enterEvAppearFlyLeaveWait, &NpcMaple::executeEvAppearFlyLeaveWait, NULL);
    mStateMachine.registerState(cState_EvAppearFlyLeaveEnd, "cState_EvAppearFlyLeaveEnd", &NpcMaple::enterEvAppearFlyLeaveEnd, &NpcMaple::executeEvAppearFlyLeaveEnd, NULL);
    mStateMachine.registerState(cState_FlyThrough, "cState_FlyThrough", &NpcMaple::enterFlyThrough, &NpcMaple::executeFlyThrough, NULL);
    NpcMapleKind kind = mKind;
    if (kind == cNpcMapleKind_Appear) {
        registerMovingBody();
        mTalkAnim = 6;
        mWaitAnim = 5;
        mTurnAnim = 5;
        mFirstState = 5;
        changeState(5, 0);
    } else {
        if (kind == cNpcMapleKind_Pot) {
            mNpcFlags &= ~1;
            mWaitAnim = 4;
        } else if (kind == cNpcMapleKind_Sage) {
            initSage();
            changeState(0, 0);
            mFirstState = 0;
            goto L1D4;
        }
        changeState(mFirstState, 0);
    }
L1D4:;
    setParam(&sNpcMapleParam);
    if (mKind == cNpcMapleKind_Sage) setShapeRadius(mInteractShape, 2.0f);
}

NpcMaple::~NpcMaple()
{

}

bool NpcMaple::updateWait(bool looksAtPlayer)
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

void NpcMaple::enterWait()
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

void NpcMaple::onTalkJoin()
{
    NpcMapleStateBase::onTalkJoin();
}

void NpcMaple::executeWait()
{
    updateWait(true);
}
