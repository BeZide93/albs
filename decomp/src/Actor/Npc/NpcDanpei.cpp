#include "Actor/Npc/NpcDanpei.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcDanpeiStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void NpcDanpei::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
}

void NpcDanpei::executeFearEnemy()
{
    updateFear();
}

// The actor's links are pairs of enemies: it is afraid while flag 0 of a pair's first one is on and that of its second one is not.
void NpcDanpei::updateFear()
{
    u16 fearCheckTimer = mFearCheckTimer;
    if (fearCheckTimer != 0) {
        mFearCheckTimer = fearCheckTimer - 1;
        return;
    }
    mFearCheckTimer = 0x64;
    s32 isAfraid = 0;
    s32 index = isAfraid;
    if (mLinkCount > 0) {
        do {
            s16 enemyId = mLinks[index * 3];
            if (enemyId > 0) {
                ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(enemyId, 0);
                if ((index & 1) == 0) {
                    isAfraid = 0;
                    if (actorBase && actorBase->mFlagNums[0] != 0 && actorBase->isFlagOn(0)) isAfraid = 1;
                } else if (isAfraid != 0 && (!actorBase || (actorBase->mFlagNums[0] != 0 && actorBase->isFlagOn(0)))) {
                    isAfraid = 0;
                }
            }
            if ((isAfraid & index) != 0) break;
            index++;
        } while (mLinkCount > index);
        if (isAfraid != 0) {
            mWaitAnim = 6;
            mTalkAnim = 7;
            playAnim(6, -1);
            return;
        }
    }
    mWaitAnim = 0;
    mTalkAnim = 1;
    playAnim(0, -1);
}

void NpcDanpei::enterFearEnemy()
{
    playAnim(mWaitAnim, -1);
}

s32 NpcDanpei::getHomeAngle()
{
    return mWaitAnim == 5 ? mHomeAngle : mStartAngleY;
}

NpcDanpei::NpcDanpei(ActorParam* param)
    : NpcDanpeiStateBase(param, 0, 4, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    mHomeAngle = 0;
    mFearCheckTimer = 0;
    s32 v = (u8)(u16)mArgs[2];
    mKind = v;
    if ((u32)v >= 4) mKind = 0;
    initAnim(8, 0, "\203\137\203\223\203\171\203\103\201\151\214\365\201\152" /* ダンペイ（光） */, &sNpcDanpeiAnimTable[0]);
    if (mKind == 1) {
        mTalkAnim = 7;
        mWaitAnim = 5;
        NpcBase::playAnim(5, 0);
        mNpcFlags = mNpcFlags & ~1 | 32;
    }
    if (isFlagOn(0) && !isFlagOn(1)) {
        if ((u16)mArgs[3] != 0) {
            mWaitAnim = 6;
        } else {
            mWaitAnim = 5;
            mNpcFlags = mNpcFlags & ~1 | 32;
        }
        mTalkAnim = 7;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcDanpei::enterWait, &NpcDanpei::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcDanpei::enterWalk, &NpcDanpei::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcDanpei::enterEvent, &NpcDanpei::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcDanpei::enterEventEnd, &NpcDanpei::executeEventEnd, &NpcDanpei::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcDanpei::enterHide, &NpcDanpei::executeHide, &NpcDanpei::exitHide);
    mStateMachine.registerState(cState_FearEnemy, "cState_FearEnemy", &NpcDanpei::enterFearEnemy, &NpcDanpei::executeFearEnemy, NULL);
    if (mKind == 2) {
        mFirstState = 5;
        changeState(5, 0);
    } else {
        changeState(mFirstState, 0);
    }
    setParam(&sNpcDanpeiParam);
    mRunSpeed = 0.08f;
    updateModel();
    u8 kind = mKind;
    if (kind == 1 || kind == 3) {
        mNpcFlags |= 0x10000;
        if (!((ActorParam*)&mParamProfile)->isAppearFlagOn() || ((ActorParam*)&mParamProfile)->isEraseFlagOn()) mIsDead = true;
    }
}

NpcDanpei::~NpcDanpei()
{

}

void NpcDanpei::onTalkEnd()
{
    if ((u16)mArgs[2] != 1) {
        if (isFlagOn(0) && !isFlagOn(1)) {
            if ((u16)mArgs[3] != 0) {
                mWaitAnim = 6;
            } else {
                mWaitAnim = 5;
                mNpcFlags = mNpcFlags & ~1 | 32;
            }
            mTalkAnim = 7;
        } else {
            mWaitAnim = 0;
            mTalkAnim = 1;
            mNpcFlags = mNpcFlags & ~32 | 1;
        }
    }
    if (mKind == 3 && ((ActorParam*)&mParamProfile)->isEraseFlagOn()) {
        mHomeAngle = (s32)(s32)0x80000000;
        mWaitAnim = 5;
        mTalkAnim = 7;
        mNpcFlags = mNpcFlags & ~1 | 32;
    }
    NpcDanpeiStateBase::onTalkEnd();
}

bool NpcDanpei::updateWait(bool looksAtPlayer)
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

void NpcDanpei::enterWait()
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

void NpcDanpei::onSpeakStart()
{
    mHomeAngle = mAngle;
    NpcDanpeiStateBase::onSpeakStart();
}

void NpcDanpei::executeWait()
{
    updateWait(true);
}
