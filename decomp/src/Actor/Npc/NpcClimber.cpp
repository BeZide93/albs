#include "Actor/Npc/NpcClimber.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcClimberPose.hpp"
#include "Actor/Npc/NpcClimberStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

bool NpcClimber::updateTalkAction(s32 action)
{
    bool isDone;
    if (mTalkAction != action) {
        mTalkAction = action;
        mTalkActionTimer = 0;
    }
    if (action == 0) {
        if (mTalkActionTimer == 0) {
            ActorModel* subModel = mSubModel;
            mIsSubModelHidden = false;
            if (subModel) subModel->setVisible(true);
            playAnim(9, -1);
            mPose = cClimberPose_Bottle;
            playSE(sead::SafeString("SE_Climber_DRINK"), NULL);
        }
        s32 timer = mTalkActionTimer + 1;
        mTalkActionTimer = timer;
        if ((u32)timer <= 0x3C) {
            isDone = false;
            return isDone;
        }
    } else if (action == 1) {
        if (mTalkActionTimer == 0) {
            mSubModel->setMeshVisible(false, 1);
            playAnim(0xA, -1);
        }
        mTalkActionTimer++;
        isDone = isAnimEnd();
        if (!isDone) return isDone;
        playAnim(0, -1);
    } else if (action == 2) {
        if (mTalkActionTimer == 0) playAnim(0xB, -1);
        mTalkActionTimer++;
        isDone = isAnimEnd();
        if (!isDone) return isDone;
        ActorModel* subModel2 = mSubModel;
        mIsSubModelHidden = true;
        if (subModel2) subModel2->setVisible(false);
    }
    isDone = true;
    return isDone;
}

void NpcClimber::onTalkEnd()
{
    NpcClimberStateBase::onTalkEnd();
    u8 anim = mAnim;
    if (anim == 1 || anim == 5 || anim == 7 || anim == 0xD || anim == 0xE || isAnimEnd()) playAnim(0, -1);
    if (mPose == cClimberPose_Bar) return;
    changeState(mFirstState, 0);
}

void NpcClimber::executeClimberWait()
{

}

void NpcClimber::enterClimberWait()
{

}

NpcClimber::NpcClimber(ActorParam* param)
    : NpcClimberStateBase(param, 5, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    mPose = cClimberPose_Stand;
    mTalkAction = 3;
    mTalkActionTimer = 0;
    if (isFlagOn(0)) mPose = cClimberPose_Down;
    if ((u16)param->mArgs[1] == 1) mPose = cClimberPose_Bar;
    createSubModel(0xF, &sNpcClimberSubModelAnimTable[0], NULL, 1, 0);
    initAnim(0xF, 0, "\223\157\216\122\216\322" /* 登山者 */, NULL);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcClimber::enterWait, &NpcClimber::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcClimber::enterWalk, &NpcClimber::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcClimber::enterEvent, &NpcClimber::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcClimber::enterEventEnd, &NpcClimber::executeEventEnd, &NpcClimber::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcClimber::enterHide, &NpcClimber::executeHide, &NpcClimber::exitHide);
    mStateMachine.registerState(cState_ClimberWait, "cState_ClimberWait", &NpcClimber::enterClimberWait, &NpcClimber::executeClimberWait, NULL);
    changeState(mFirstState, 0);
    s32 v8 = mNpcFlags | 0x8410;
    mNpcFlags = v8;
    if (mPose == cClimberPose_Bar) mNpcFlags = v8 & ~16 | 32;
    setParam(&sNpcClimberParam);
    ActorModel* subModel = mSubModel;
    mIsSubModelHidden = true;
    if (subModel) subModel->setVisible(false);
    updateModel();
}

NpcClimber::~NpcClimber()
{

}

void NpcClimber::playAnim(u8 anim, s32 blendFrames)
{
    NpcClimberPose pose = mPose;
    if (pose != cClimberPose_Stand) {
        if (pose == cClimberPose_Down) {
            if (anim == 0) {
                anim = 4;
            } else if (anim == 1) {
                anim = 5;
            }
        } else if (pose == cClimberPose_Bottle) {
            if (anim == 0) {
                anim = 6;
            } else if (anim == 1) {
                anim = 7;
            }
        } else if (pose == cClimberPose_Bar) {
            if (anim == 0) {
                anim = 0xC;
            } else if (anim == 1) {
                anim = 0xD;
            } else if (anim == 2) {
                anim = 0xE;
            }
        }
    }
    NpcBase::playAnim(anim, blendFrames);
}

void NpcClimber::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateModel();
    updateSubModel(0);
}

bool NpcClimber::updateWait(bool looksAtPlayer)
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

void NpcClimber::enterWait()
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

void NpcClimber::executeWait()
{
    updateWait(true);
}
