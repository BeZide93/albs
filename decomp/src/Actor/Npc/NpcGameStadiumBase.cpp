#include "Actor/Npc/NpcGameStadiumBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcGameStadiumStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

bool NpcGameStadiumBase::updateTalkAction(s32 action)
{
    if (action == 4) mTalker.mNumber0 = sMiniGameMgr->mRecords[3];
    return true;
}

void NpcGameStadiumBase::executeSwing()
{
    if (isAnimEnd()) ((StateMachine<NpcGameStadiumStateBase>*)&mStateMachine)->change(mFirstState);
}

s32 NpcGameStadiumBase::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    return 0;
}

void NpcGameStadiumBase::updateNpc()
{
    s32 actorId = getActorId();
    if (actorId == cActorId_NpcGameStadium && !mIsTalking && getPlayerDistanceSq() >= 9.0f && (s32)sPadMgr->mRandom.getU32(0x12C) == 0) ((StateMachine<NpcGameStadiumStateBase>*)&mStateMachine)->change(5);
    mStateMachine.execute();
    updateModel();
}

void NpcGameStadiumBase::enterSwing()
{
    playAnim(4, -1);
}

NpcGameStadiumBase::NpcGameStadiumBase(ActorParam* param, s32 firstState, s8 runAnim)
    : NpcGameStadiumStateBase(param, firstState, runAnim, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    s32 string2[2];
    s32 string[2];
    s32 actorId = getActorId();
    if (actorId != cActorId_NpcGameStadium) {
        ((sead::SafeString*)string)->mStringTop = "\203\215\203\105\203\211\203\213\203\130\203\136\203\127\203\101\203\200\211\256(\217\227\202\314\216\161)" /* ロウラルスタジアム屋(女の子) */;
        initAnim(3, 0, (*(sead::SafeString*)string), &sNpcGameStadiumGirlAnimTable[0]);
    } else {
        ((sead::SafeString*)string2)->mStringTop = "\203\215\203\105\203\211\203\213\203\130\203\136\203\127\203\101\203\200\211\256(\222\152\202\314\216\161)" /* ロウラルスタジアム屋(男の子) */;
        initAnim(6, 0, (*(sead::SafeString*)string2), &sNpcGameStadiumAnimTable[0]);
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcGameStadiumBase::enterWait, &NpcGameStadiumBase::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcGameStadiumBase::enterWalk, &NpcGameStadiumBase::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcGameStadiumBase::enterEvent, &NpcGameStadiumBase::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcGameStadiumBase::enterEventEnd, &NpcGameStadiumBase::executeEventEnd, &NpcGameStadiumBase::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcGameStadiumBase::enterHide, &NpcGameStadiumBase::executeHide, &NpcGameStadiumBase::exitHide);
    mStateMachine.registerState(cState_Swing, "cState_Swing", &NpcGameStadiumBase::enterSwing, &NpcGameStadiumBase::executeSwing, NULL);
    changeState(mFirstState, 0);
    mRunSpeed = 0.08f;
    updateModel();
}

void NpcGameStadiumBase::onTalkEnd()
{
    NpcGameStadiumStateBase::onTalkEnd();
}

bool NpcGameStadiumBase::updateWait(bool looksAtPlayer)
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

void NpcGameStadiumBase::enterWait()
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

void NpcGameStadiumBase::executeWait()
{
    updateWait(true);
}
