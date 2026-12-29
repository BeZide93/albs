#include "Actor/Npc/NpcFairyBig.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcFairyBigStateBase.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

// Action 0 heals (the light reaches the player after 60 frames), action 1 fades out.
bool NpcFairyBig::updateTalkAction(s32 action)
{
    sead::Vector3f vector;
    sead::Vector3f step2;
    sead::Vector3f stepXY;
    s32 effect[2];
    sead::Vector3f playerPos;
    sead::Vector3f toPlayer;
    f32 x;
    if (action == 0) {
        s32 timer = (u16)(mTalkActionTimer + 1);
        mTalkActionTimer = timer;
        if (timer == 1) {
            if (!mEventPlayer.mEffects) {
                mRemedyEffect.mEvent = NULL;
                mRemedyEffect.mId = 0;
            } else {
                xlink::EventELink* event = mRemedyEffect.mEvent;
                if (event && event->mId == mRemedyEffect.mId) event->fade();
                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Remedy");
                mRemedyEffect = (*(xlink::HandleELink*)effect);
            }
            playAnim(3, -1);
            playSE(sead::SafeString("SE_FairyBig_CURE"), NULL);
            u16* p = &sMenuMgr->mFlags;
            *p &= ~0x103;
        }
        if (mTalkActionTimer == 0x3C) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (sPlayerMgr2) {
                sPlayerMgr2->addLife(0x50, 1);
                sSoundMgr->playSystemSE("SE_PL_RECOVER_FAIRY_BIG", NULL);
            }
        }
        if (mRemedyEffect.mEvent) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            s32 framesLeft = 0x3C - mTalkActionTimer;
            if (framesLeft <= 1) framesLeft = 1;
            f32 y = playerPosition->y;
            f32 z = playerPosition->z;
            playerPos.x = playerPosition->x;
            playerPos.y = y;
            playerPos.z = z;
            toPlayer.setSub(playerPos, mRemedyPosition);
            vector = toPlayer;
            stepXY.setMul(vector, 1.0f / (f32)framesLeft);
            f32 y2 = stepXY.y;
            f32 z2 = stepXY.z;
            step2.x = stepXY.x;
            step2.y = y2;
            step2.z = z2;
            mRemedyPosition.setAdd(mRemedyPosition, step2);
            xlink::EventELink* event2 = mRemedyEffect.mEvent;
            if (event2 && event2->mId == mRemedyEffect.mId) event2->setPosition(&mRemedyPosition);
        }
        xlink::EventELink* event3 = mRemedyEffect.mEvent;
        if (event3 && event3->mId == mRemedyEffect.mId) {
            s32 flags = event3->mFlags;
            if ((flags & 4) != 0 || (flags & 64) != 0) return false;
            nw::eft::EmitterSet* emitterSet = event3->mEffect.mEmitterSet;
            if (emitterSet && event3->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) return false;
        }
        if (mTalkActionTimer < 0x3C) return false;
        mIsDisappearing = false;
    } else if (action == 1) {
        if (!mIsDisappearing) {
            mIsDisappearing = true;
            playAnim(4, -1);
            mExtraAnimator->mTracks->mSpeed = 1.0f;
            mTalkActionTimer = 0;
            mFadeTimer = 0;
            s32 fadeFrames = toUInt(mAnimator->mTracks->mEndFrame - 10.0f);
            mFadeFrames = fadeFrames;
            mDisappearFrames = fadeFrames + 0x50;
            playSE(sead::SafeString("SE_FairyBig_DISAPPEAR"), NULL);
        }
        s32 actionTimer = (u16)(mTalkActionTimer + 1);
        mTalkActionTimer = actionTimer;
        if ((u32)actionTimer < 0xA) return false;
        s32 fadeTimer = (u16)(mFadeTimer + 1);
        s32 fadeFramesLeft = mFadeFrames - fadeTimer;
        if (fadeFramesLeft < 0) fadeFramesLeft = 0;
        if (fadeFramesLeft <= 1) fadeFramesLeft = 1;
        mFadeTimer = fadeTimer;
        f32 alpha = mAlpha;
        f32 newAlpha = alpha + (0.0f - alpha) * (1.0f / (f32)fadeFramesLeft);
        mAlpha = newAlpha;
        mModel->mAlpha = newAlpha;
        if (mFadeTimer < mDisappearFrames) return false;
    }
    return true;
}

void NpcFairyBig::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateExtraAnim();
    updateModel();
}

void NpcFairyBig::executeEventEnd()
{
    mIsDead = true;
}

void NpcFairyBig::executeCheckPlayer()
{
    if (!isPlayerInRange(2.0f, 0.0f)) return;
    requestTalk();
}

void NpcFairyBig::enterEventEnd()
{

}

void NpcFairyBig::enterCheckPlayer()
{
    playAnim(0, -1);
}

void NpcFairyBig::onSpeakStart()
{
    NpcFairyBigStateBase::onSpeakStart();
    mRemedyPosition = mPosition;
    mRemedyPosition.y += mHeadHeight;
    mTalkActionTimer = 0;
}

NpcFairyBig::NpcFairyBig(ActorParam* param)
    : NpcFairyBigStateBase(param, 0, -1, &sNpcFairyBigModelInfo)
{
    unk98C = 0;
    mRemedyEffect.mEvent = NULL;
    mRemedyPosition.x = 0.0f;
    mRemedyPosition.y = 0.0f;
    mRemedyPosition.z = 0.0f;
    mAlpha = 1.0f;
    mFadeFrames = 0;
    mDisappearFrames = 0;
    mFadeTimer = 0;
    mTalkActionTimer = 0;
    mIsDisappearing = false;
    createExtraAnimator(1, &sNpcFairyBigExtraAnimNames[0], 1, 0.0f);
    mExtraAnimator->mTracks->mSpeed = 0.0f;
    initAnim(5, 0, "\221\345\227\144\220\270" /* 大妖精 */, &sNpcFairyBigAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcFairyBig::enterWait, &NpcFairyBig::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcFairyBig::enterWalk, &NpcFairyBig::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcFairyBig::enterEvent, &NpcFairyBig::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcFairyBig::enterEventEnd, &NpcFairyBig::executeEventEnd, NULL);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcFairyBig::enterHide, &NpcFairyBig::executeHide, &NpcFairyBig::exitHide);
    mStateMachine.registerState(cState_CheckPlayer, "cState_CheckPlayer", &NpcFairyBig::enterCheckPlayer, &NpcFairyBig::executeCheckPlayer, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcFairyBig::enterEventEnd, &NpcFairyBig::executeEventEnd, NULL);    // a second time, as in the game
    changeState(5, 0);
    mFirstState = 6;
    setParam(&sNpcFairyBigParam);
    updateModel();
    mNpcFlags = mNpcFlags & ~8 | 64;
}

NpcFairyBig::~NpcFairyBig()
{

}

bool NpcFairyBig::updateWait(bool looksAtPlayer)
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

void NpcFairyBig::enterWait()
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

void NpcFairyBig::executeWait()
{
    updateWait(true);
}
