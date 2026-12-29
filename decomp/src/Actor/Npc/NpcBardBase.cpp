#include "Actor/Npc/NpcBardBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBardStateBase.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays17.hpp"
#include "Types.hpp"

bool NpcBardBase::updateTalkAction(s32 action)
{
    signalBoth(-1, true);
    return true;
}

void NpcBardBase::executeEndBGM()
{
    s32 v = (u8)(mTalkPhase + 1);
    mTalkPhase = v;
    if (v != 0x78) return;
    mNpcFlags |= 1;
    mFirstState = 0;
    signalBoth(0, false);
}

void NpcBardBase::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    applyVelocity();
    updateModel();
}

void NpcBardBase::onTalkEnd()
{
    mIsSpeaking = false;
    NpcBardStateBase::onTalkEnd();
    if (!mPlaysAfterTalk) {
        signalBoth(mFirstState, false);
        return;
    }
    signalBoth(5, false);
}

// The signal is the state for both musicians, or -1 for playing after the talk. Only the lute player sends it unless it is forced.
void NpcBardBase::signalBoth(s32 signal, bool isForced)
{
    s32 actorIds[3];
    s32 actorId = getActorId();
    s32 cActorId_NpcBardLute2 = cActorId_NpcBardLute;
    s32 v = actorId;
    s32 isLute = v == cActorId_NpcBardLute2 ? 1 : 0;
    if ((isLute | isForced) != 0) {
        actorIds[0] = cActorId_NpcBard;
        actorIds[1] = cActorId_NpcBardLute2;
        for (s32 i = 0; (u32)i < 2; i++) {
            ActorMgr* sActorMgr2 = sActorMgr;
            ActorBase** found = sActorMgr2->findNextActor(actorIds[i], sActorMgr2->mTable.mActors);
            ActorBase* bard = *found;
            if (bard) bard->onSignal(signal);
        }
    }
}

void NpcBardBase::executePlayBGM()
{
    if (!mIsSpeaking) {
        if (mTalkPhase == 0) {
            s32 actorId = getActorId();
            if (actorId == cActorId_NpcBardLute && mPlaysAfterTalk) {
                sSoundMgr->playBardSong();
                mPlaysAfterTalk = false;
            }
            mFirstState = 7;
            mTalkPhase++;
        } else {
            s32 actorId2 = getActorId();
            if (actorId2 == cActorId_NpcBardLute && !sSoundMgr->isBgmPlayingAnyOf(64)) {
                sMapMgr->setFlag(1, 0, false);
                mFirstState = 8;
                signalBoth(8, false);
                sSoundMgr->playLocationBgm_004EB908(0x78, true);
            }
            s32 actorId3 = getActorId();
            if (actorId3 == cActorId_NpcBard) {
                s32 timer = mGestureTimer + 1;
                mGestureTimer = timer;
                if (timer >= mGestureInterval) {
                    mGestureTimer = 0;
                    mGestureInterval = (s32)sGlobalRandom->getU32(0x1F4) + 0x190;
                    playAnim(4, -1);
                }
                if (mAnim == 4 && isAnimEnd()) playAnim(3, -1);
                u8 anim = mAnim;
                if (anim != 3 && anim != 4) playAnim(3, -1);
            }
        }
    }
}

s32 NpcBardBase::onSignal(s32 signal)
{
    s32 v = signal;
    if (v == -1) signal = 1;
    if (v != -1) {
        changeState(signal, 0);
    } else {
        mPlaysAfterTalk = signal;
    }
    return 0;
}

void NpcBardBase::executePlayAnim()
{
    if (mTalkPhase == 0) {
        s32 actorId = getActorId();
        if (actorId == cActorId_NpcBard) playAnim(3, -1);
        s32 actorId2 = getActorId();
        if (actorId2 == cActorId_NpcBardLute) playAnim(2, -1);
    }
    s32 v5 = (u8)(mTalkPhase + 1);
    mTalkPhase = v5;
    if ((u32)v5 <= 0xA) return;
    signalBoth(7, false);
}

void NpcBardBase::executePlaySetup()
{
    s32 fadeFrames;
    s32 actorId = getActorId();
    if (actorId == cActorId_NpcBardLute) {
        if (mTalkPhase == 0) {
            if (sSoundMgr->isBgmPlayingAnyOf(64)) {
                fadeFrames = 0x1E;
            } else {
                fadeFrames = 0x3C;
            }
            sSoundMgr->stopBgm(fadeFrames);
            sSoundMgr->prepareBardSong();
            mSetupFrames = fadeFrames + 0x32;
        }
        s32 phase = (u8)(mTalkPhase + 1);
        mTalkPhase = phase;
        if (mSetupFrames < phase) signalBoth(6, false);
    }
}

void NpcBardBase::enterEndBGM()
{
    mTalkPhase = 0;
}

void NpcBardBase::playAnim(u8 anim, s32 blendFrames)
{
    NpcBase::playAnim(anim, blendFrames);
}

void NpcBardBase::enterPlayBGM()
{
    s32 actorId = getActorId();
    if (actorId == cActorId_NpcBard) {
        mGestureTimer = 0;
        mGestureInterval = (s32)sGlobalRandom->getU32(0x1F4) + 0x190;
    }
    s32 actorId2 = getActorId();
    if (actorId2 == cActorId_NpcBard) playAnim(3, -1);
    s32 actorId3 = getActorId();
    if (actorId3 != cActorId_NpcBardLute) return;
    playAnim(2, -1);
}

void NpcBardBase::enterPlayAnim()
{

}

void NpcBardBase::enterPlaySetup()
{
    mNpcFlags &= ~1;
}

NpcBardBase::NpcBardBase(ActorParam* param)
    : NpcBardStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    mSetupFrames = 0;
    mPlaysAfterTalk = false;
    mGestureInterval = 0;
    mGestureTimer = 0;
    unk99C = 0;
    mIsSpeaking = false;
    s32 actorId = getActorId();
    if (actorId == cActorId_NpcBard) initAnim(5, 0, "NPC\213\341\227\126\216\215\220\154(\217\143\223\112)" /* NPC吟遊詩人(縦笛) */, &sNpcBardAnimTable[0]);
    s32 actorId2 = getActorId();
    if (actorId2 == cActorId_NpcBardLute) initAnim(3, 0, "NPC\213\341\227\126\216\215\220\154(\203\212\203\205\201\133\203\147)" /* NPC吟遊詩人(リュート) */, &sNpcBardLuteAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcBardBase::enterWait, &NpcBardBase::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcBardBase::enterWalk, &NpcBardBase::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcBardBase::enterEvent, &NpcBardBase::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcBardBase::enterEventEnd, &NpcBardBase::executeEventEnd, &NpcBardBase::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcBardBase::enterHide, &NpcBardBase::executeHide, &NpcBardBase::exitHide);
    mStateMachine.registerState(cState_PlaySetup, "cState_PlaySetup", &NpcBardBase::enterPlaySetup, &NpcBardBase::executePlaySetup, NULL);
    mStateMachine.registerState(cState_PlayAnim, "cState_PlayAnim", &NpcBardBase::enterPlayAnim, &NpcBardBase::executePlayAnim, NULL);
    mStateMachine.registerState(cState_PlayBGM, "cState_PlayBGM", &NpcBardBase::enterPlayBGM, &NpcBardBase::executePlayBGM, NULL);
    mStateMachine.registerState(cState_EndBGM, "cState_EndBGM", &NpcBardBase::enterEndBGM, &NpcBardBase::executeEndBGM, NULL);
    changeState(mFirstState, 0);
    s32 actorId3 = getActorId();
    if (actorId3 == cActorId_NpcBard) setParam(&sNpcBardParam);
    s32 actorId4 = getActorId();
    if (actorId4 == cActorId_NpcBardLute) setParam(&sNpcBardLuteParam);
    mNpcFlags |= 16;
    updateModel();
}

void NpcBardBase::onSpeakStart()
{
    mIsSpeaking = true;
    unk99C = getActorId();
    TalkActor::onSpeakStart();
}

void SoundMgr::playBardSong()
{
    mBgmMgr->playBardSong();
}

void SoundMgr::prepareBardSong()
{
    mBgmMgr->prepareBardSong();
}

bool NpcBardBase::updateWait(bool looksAtPlayer)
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

void NpcBardBase::enterWait()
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

void NpcBardBase::executeWait()
{
    updateWait(true);
}
