#include "Actor/Npc/NpcZoraAttendant.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorTalkerTypes.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcZoraAttendantStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Event/AreaEventTalkEpilogue.hpp"
#include "Event/FlowPlayer.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Message/MessageFlowMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays17.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "Types.hpp"

// 0 to 4: that attendant speaks. The others are for all attendants: 5 they join the talk, 6 they leave it, 7 they look at the queen, 8 no longer, 9 they turn to the player, 10 to the queen, 11 they turn round and round, 12 they start their event.
bool NpcZoraAttendant::updateTalkAction(s32 action)
{
    NpcZoraAttendant* self = this;
    ActorBase** p2;
    ActorMgr* sActorMgr4;
    ActorBase** p3;
    ActorMgr* sActorMgr5;
    ActorBase** p4;
    ActorBase* queen;
    ActorBase** p5;
    ActorMgr* sActorMgr6;
    FlowPlayer* player;
    ActorBase** p6;
    s32* p8;
    ActorMgr* sActorMgr7;
    ActorTalker* actorTalker;
    ActorMgr* sActorMgr8;
    ActorBase* turnQueen;
    ActorMgr* sActorMgr9;
    ActorBase** p12;
    ActorMgr* sActorMgr10;
    ActorBase** p13;
    ActorMgr* sActorMgr3;
    switch (action) {
    case 0: case 1: case 2: case 3: case 4:
        if (self->mTalkNumber != action) {
            ActorMgr* sActorMgr2 = sActorMgr;
            if (!sActorMgr2) return true;
            ActorBase** p = sActorMgr2->findNextActor(cActorId_NpcZoraAttendant, sActorMgr2->mTable.mActors);
            if (sActorMgr2->mTable.mEnd == p) return true;
            for (;;) {
                self = (NpcZoraAttendant*)*p;
                if (self && self->mTalkNumber == action) {
                    player = sMessageMgr->mFlowMgr->mPlayer;
                    if (player) break;
                }
                p = sActorMgr2->findNextActor(cActorId_NpcZoraAttendant, &p[1]);
                if (sActorMgr2->mTable.mEnd == p) return true;
            }
            actorTalker = &self->mTalker;
            Talker* talker = player->mMainTalker;
            player->mEventTalker = actorTalker;
            if (talker) goto L45;
        } else {
            player = sMessageMgr->mFlowMgr->mPlayer;
            if (!player) return true;
            actorTalker = &self->mTalker;
            Talker* talker2 = player->mMainTalker;
            player->mEventTalker = actorTalker;
            if (talker2) goto L45;
        }
        player->mMainTalker = actorTalker;
    L45:;
        player->mSpeaker = actorTalker;
        self->onSpeakStart();
        return true;
    case 5:
        sActorMgr3 = sActorMgr;
        if (!sActorMgr3) return true;
        p2 = sActorMgr3->findNextActor(cActorId_NpcZoraAttendant, sActorMgr3->mTable.mActors);
        if (sActorMgr3->mTable.mEnd == p2) return true;
        for (;;) {
            ActorBase* p22 = *p2;
            if (p22) {
                p22->mFlags |= 2;
                ActorBase* p23 = *p2;
                vcall<void>(p23, 0x70);
            }
            p2 = sActorMgr3->findNextActor(cActorId_NpcZoraAttendant, &p2[1]);
            if (sActorMgr3->mTable.mEnd == p2) return true;
        }
    case 6:
        sActorMgr4 = sActorMgr;
        if (!sActorMgr4) return true;
        p3 = sActorMgr4->findNextActor(cActorId_NpcZoraAttendant, sActorMgr4->mTable.mActors);
        if (sActorMgr4->mTable.mEnd == p3) return true;
        for (;;) {
            ActorBase* p32 = *p3;
            if (p32) {
                p32->mFlags &= ~2;
                ActorBase* p33 = *p3;
                vcall<void>(p33, 0x74);
            }
            p3 = sActorMgr4->findNextActor(cActorId_NpcZoraAttendant, &p3[1]);
            if (sActorMgr4->mTable.mEnd == p3) return true;
        }
    case 7:
        sActorMgr5 = sActorMgr;
        if (!sActorMgr5) return true;
        p4 = sActorMgr5->findNextActor(cActorId_NpcZoraQueenSmall, sActorMgr5->mTable.mActors);
        if (sActorMgr5->mTable.mEnd == p4) return true;
        for (;;) {
            queen = *p4;
            if (queen) break;
            p4 = sActorMgr5->findNextActor(cActorId_NpcZoraQueenSmall, &p4[1]);
            if (sActorMgr5->mTable.mEnd == p4) return true;
        }
        p5 = sActorMgr5->findNextActor(cActorId_NpcZoraAttendant, sActorMgr5->mTable.mActors);
        if (sActorMgr5->mTable.mEnd == p5) return true;
        for (;;) {
            ActorBase* p52 = *p5;
            if (p52) {
                s32 id = queen->mId;
                field<u8>(p52, 0x99C) = 1;
                field<s32>(p52, 0x998) = id;
            }
            p5 = sActorMgr5->findNextActor(cActorId_NpcZoraAttendant, &p5[1]);
            if (sActorMgr5->mTable.mEnd == p5) return true;
        }
    case 8:
        sActorMgr6 = sActorMgr;
        if (!sActorMgr6) return true;
        p6 = sActorMgr6->findNextActor(cActorId_NpcZoraAttendant, sActorMgr6->mTable.mActors);
        if (sActorMgr6->mTable.mEnd == p6) return true;
        for (;;) {
            ActorBase* p62 = *p6;
            ActorBase** p7 = &p6[1];
            if (p62) field<u8>(p62, 0x99C) = 0;
            p6 = sActorMgr6->findNextActor(cActorId_NpcZoraAttendant, p7);
            if (sActorMgr6->mTable.mEnd == p6) return true;
        }
    case 9:
        p8 = &self->mSubModel2Joint;
        if (field<u16>(p8, 0x5A) != 0) {
            if (self->mAnim == self->mTurnAnim) return false;
            goto LF4;
        }
        sActorMgr7 = sActorMgr;
        if (sActorMgr7) {
            ActorBase** p9 = sActorMgr7->findNextActor(cActorId_NpcZoraAttendant, sActorMgr7->mTable.mActors);
            while (sActorMgr7->mTable.mEnd != p9) {
                if (*p9) {
                    Actor* actor = sActorMgr7->mTable.findById(sPlayerMgr->getPlayerId());
                    if (actor) {
                        ActorBase* p92 = *p9;
                        vcall<void>(p92, 0x8C, (s32)actor, 1, (s32)p92);
                    }
                }
                p9 = sActorMgr7->findNextActor(cActorId_NpcZoraAttendant, &p9[1]);
            }
        }
        break;
    case 10:
        p8 = &self->mSubModel2Joint;
        if (field<u16>(p8, 0x5A) != 0) {
            if (self->mAnim != self->mTurnAnim) goto LF4;
            return false;
        }
        sActorMgr8 = sActorMgr;
        if (sActorMgr8) {
            ActorBase** p10 = sActorMgr8->findNextActor(cActorId_NpcZoraQueenSmall, sActorMgr8->mTable.mActors);
            if (sActorMgr8->mTable.mEnd != p10) {
                for (;;) {
                    turnQueen = *p10;
                    if (turnQueen) break;
                    p10 = sActorMgr8->findNextActor(cActorId_NpcZoraQueenSmall, &p10[1]);
                    if (sActorMgr8->mTable.mEnd == p10) goto L123;
                }
                ActorBase** p11 = sActorMgr8->findNextActor(cActorId_NpcZoraAttendant, sActorMgr8->mTable.mActors);
                while (sActorMgr8->mTable.mEnd != p11) {
                    ActorBase* p112 = *p11;
                    if (p112) vcall<void>(p112, 0x8C, (s32)turnQueen, 1);
                    p11 = sActorMgr8->findNextActor(cActorId_NpcZoraAttendant, &p11[1]);
                }
            }
        }
        break;
    case 11:
        sActorMgr9 = sActorMgr;
        if (!sActorMgr9) return true;
        p12 = sActorMgr9->findNextActor(cActorId_NpcZoraAttendant, sActorMgr9->mTable.mActors);
        if (sActorMgr9->mTable.mEnd == p12) return true;
        for (;;) {
            ActorBase* p122 = *p12;
            if (p122) ((NpcZoraAttendantStateBase*)p122)->changeState(5, 0);
            p12 = sActorMgr9->findNextActor(cActorId_NpcZoraAttendant, &p12[1]);
            if (sActorMgr9->mTable.mEnd == p12) return true;
        }
    case 12:
        sActorMgr10 = sActorMgr;
        if (!sActorMgr10) return true;
        p13 = sActorMgr10->findNextActor(cActorId_NpcZoraAttendant, sActorMgr10->mTable.mActors);
        if (sActorMgr10->mTable.mEnd == p13) return true;
        for (;;) {
            ActorBase* p132 = *p13;
            if (p132) ((NpcZoraAttendant*)p132)->startEvent();
            p13 = sActorMgr10->findNextActor(cActorId_NpcZoraAttendant, &p13[1]);
            if (sActorMgr10->mTable.mEnd == p13) return true;
        }
    default:
        return true;
    }
L123:;
    field<u16>(p8, 0x5A)++;
    return false;
LF4:;
    field<u16>(p8, 0x5A) = 0;
    return true;
}

void NpcZoraAttendant::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    if (mLooksAtTarget) getLookTargetFrom(&mLookTargetId);
    updateModel();
}

bool NpcZoraAttendant::playAnimByName(const sead::SafeString& name)
{
    s32 v2 = NpcBase::playAnimByName(name);
    if (mAnim == 5) {
        u32 v3 = sPadMgr->mRandom.getU32(toInt(mAnimator->mTracks->mEndFrame));
        AnimTrack* tracks = mAnimator->mTracks;
        f32 startFrame = (f32)(s32)v3;
        if (tracks->mFrame != startFrame) {
            tracks->mFrame = startFrame;
            tracks->mIsFrameSet = true;
        }
    }
    return v2;
}

void NpcZoraAttendant::executeTurnAction()
{
    s32 framesLeft;
    u16 spinFrames = mSpinFrames;
    if (spinFrames != 0) {
        framesLeft = spinFrames - 1;
    } else {
        mSpinSpeed = (s32)sPadMgr->mRandom.getU32(0xB60B60) + 0xB60B60;
        framesLeft = (s32)sPadMgr->mRandom.getU32(0xC8) + 0xC8;
    }
    mSpinFrames = framesLeft;
    mAngle = mSpinSpeed + mAngle;
}

void NpcZoraAttendant::playAnim(u8 anim, s32 blendFrames)
{
    s32 v = anim;
    if (v == 0) {
        if (!isFlagOn(0)) v = 5;
    } else if (v == 1 && !isFlagOn(0)) {
        v = 6;
    }
    NpcBase::playAnim(v, blendFrames);
}

void NpcZoraAttendant::enterTurnAction()
{
    mSpinSpeed = (s32)sPadMgr->mRandom.getU32(0xB60B60) + 0xB60B60;
    mSpinFrames = (s32)sPadMgr->mRandom.getU32(0xC8) + 0xC8;
}

NpcZoraAttendant::NpcZoraAttendant(ActorParam* param)
    : NpcZoraAttendantStateBase(param, 0, 3, &sNpcZoraAttendantModel)
{
    unk98C = 0;
    mSpinSpeed = 0;
    mSpinFrames = 0;
    mLookTargetId = 0;
    mLooksAtTarget = false;
    mTalkNumber = (u16)mArgs[3];
    s32 args = mArgs[2];
    s32 args2 = (u16)mArgs[1];
    if ((u32)args >= 3) args = 0;
    if (args2 == 1) mNpcFlags |= 2;
    createExtraAnimator(1, &sNpcZoraAttendantExtraAnimNames[0], 0, (f32)(u32)args);
    initAnim(7, 0, "\203\135\201\133\203\211\202\314\225\164\223\131\202\242" /* ゾーラの付添い */, &sNpcZoraAttendantAnimTable[0]);
    updateModel();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcZoraAttendant::enterWait, &NpcZoraAttendant::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcZoraAttendant::enterWalk, &NpcZoraAttendant::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcZoraAttendant::enterEvent, &NpcZoraAttendant::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcZoraAttendant::enterEventEnd, &NpcZoraAttendant::executeEventEnd, &NpcZoraAttendant::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcZoraAttendant::enterHide, &NpcZoraAttendant::executeHide, &NpcZoraAttendant::exitHide);
    mStateMachine.registerState(cState_TurnAction, "cState_TurnAction", &NpcZoraAttendant::enterTurnAction, &NpcZoraAttendant::executeTurnAction, NULL);
    changeState(mFirstState, 0);
    setParam(&sNpcZoraAttendantParam);
    mRunSpeed = 0.1f;
}

NpcZoraAttendant::~NpcZoraAttendant()
{

}

void NpcBase::getLookTargetFrom(s32* handle)
{
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        sActorMgr2 = (ActorMgr*)sActorMgr2->mTable.findById(*handle);
        ActorMgr* actorMgr = sActorMgr2;
        if (actorMgr) {
            sActorMgr2 = (ActorMgr*)vcall<s32>(actorMgr, 0x0, (s32)NpcBase::getRuntimeTypeInfoStatic());
            if (sActorMgr2) sActorMgr2 = actorMgr;
            if (!sActorMgr2) {
                TalkActor* talkActor = sead::DynamicCast<TalkActor>((ActorBase*)actorMgr);
                sActorMgr2 = (ActorMgr*)talkActor;
                if (!sActorMgr2) return;
            }
            vcall<void>(sActorMgr2, 0x60, (s32)&mLookTarget);
        }
    }
}

void NpcZoraAttendant::onTalkEnd()
{
    mLooksAtTarget = false;
    NpcZoraAttendantStateBase::onTalkEnd();
}

bool NpcZoraAttendant::updateWait(bool looksAtPlayer)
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

void NpcZoraAttendant::enterWait()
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

void NpcZoraAttendant::startEvent()
{
    changeState(2, 1);
}

void NpcZoraAttendant::executeWait()
{
    updateWait(true);
}
