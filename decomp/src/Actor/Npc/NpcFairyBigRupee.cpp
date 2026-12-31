#include "Actor/Npc/NpcFairyBigRupee.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Item/ObjFairyKind.hpp"
#include "Actor/Npc/FairyRupeeAction.hpp"
#include "Actor/Npc/NpcFairyBigRupeeStateBase.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraRequest.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/FlowPlayer.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/PinParts.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void PlayerMgr::addFairyRupees(s32 num)
{
    mPlayer->mItems.addFairyRupees(num);
}

bool NpcFairyBigRupee::updateAppear()
{
    AnimTrack* tracks = mExtraAnimator->mTracks;
    s32 framesLeft = toInt(tracks->mEndFrame - tracks->mFrame);
    if (framesLeft <= 1) framesLeft = 1;
    f32 alpha = mAlpha;
    f32 newAlpha = alpha + (1.0f - alpha) * (1.0f / (f32)framesLeft);
    mAlpha = newAlpha;
    mModel->mAlpha = newAlpha;
    AnimTrack* tracks2 = mExtraAnimator->mTracks;
    if (!tracks2->mIsLoop) {
        if (!(tracks2->mSpeed >= 0.0f)) {
            if (!(tracks2->mFrame <= 0.0f)) return false;
        } else if (tracks2->mFrame != tracks2->mEndFrame) {
            return false;
        }
        mTalkAnim = 1;
        playAnim(1, -1);
        return true;
    }
    return false;
}

// It is a quarter of its size from 250 rupees, half from 500, three quarters from 1000 and whole from 2000; false below 250.
bool NpcFairyBigRupee::startAppear()
{
    AnimRequest request;
    f32 scale;
    s32 isShown;
    s32 fairyRupeeNum = sPlayerMgr->getFairyRupeeNum();
    if ((u32)fairyRupeeNum < 0x7D0) {
        if ((u32)fairyRupeeNum < 0x3E8) {
            if ((u32)fairyRupeeNum < 0x1F4) {
                if ((u32)fairyRupeeNum < 0xFA) {
                    scale = 0.0f;
                } else {
                    mEventPlayer.setVariation(0);
                    scale = 0.25f;
                }
            } else {
                mEventPlayer.setVariation(1);
                scale = 0.5f;
            }
        } else {
            mEventPlayer.setVariation(2);
            scale = 0.75f;
        }
    } else {
        mEventPlayer.setVariation(3);
        scale = 1.0f;
    }
    if (scale == 0.0f) {
        isShown = 0;
    } else {
        show(true);
        mScale = scale;
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        model->mScale.x = scale;
        model->mScale.y = scale;
        model->mScale.z = scale;
        mTalkAnim = 0;
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = 0;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = 0;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mExtraAnimator->play(&request);
        Animator* extraAnimator = mExtraAnimator;
        s32 i = 0;
        if (extraAnimator->mTrackNum > 0) {
            do {
                AnimTrack* tracks = extraAnimator->mTracks;
                if ((u32)extraAnimator->mTrackNum > (u32)i) tracks = &tracks[i];
                f32* frames = &tracks->mFrame;
                if (!(1.0f >= 0.0f) && 0.0f == 0.0f) {
                    f32 endFrame = frames[3];
                    frames[1] = endFrame;
                    *frames = endFrame;
                } else {
                    frames[1] = 0.0f;
                    *frames = 0.0f;
                }
                i++;
                frames[2] = 1.0f;
                frames[4] = 0.0f;
                tracks->mIsFrameSet = true;
                tracks->mIsNew = true;
            } while (extraAnimator->mTrackNum > i);
        }
        mExtraAnimator->apply(mModel, 0);
        mModel->mAlpha = 0.0f;
        mAlpha = 0.0f;
        mIsCameraMoving = true;
        FlowPlayer* flowPlayer = mTalkEvent.getFlowPlayer();
        flowPlayer->startCamera(&mPosition, 0, &flowPlayer->mCameraRequest);
        isShown = 1;
    }
    return isShown;
}

// The talk goes different ways depending on what the fairy has got so far.
s32 NpcFairyBigRupee::checkTalkBranch(s32 a1, s32 a2, s32 rupeeNum)
{
    s32 hasEnough;
    if ((u32)sPlayerMgr->getFairyRupeeNum() >= (u32)rupeeNum) {
        hasEnough = 1;
    } else {
        hasEnough = 0;
    }
    return hasEnough;
}

void NpcFairyBigRupee::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    if (mIsCameraMoving == 1) mTalkEvent.getFlowPlayer()->moveCamera(&mPosition);
    updateExtraAnim();
    updateModel();
}

void NpcFairyBigRupee::enterHide()
{
    s32 angle;
    angle = 0;
    for (s32 count = 0; count < 4; count++) {
        ObjFairy::spawn(&mPosition, &angle, cObjFairyKind_Hover, -1);
    }
}

void NpcFairyBigRupee::executeCheckPlayer()
{
    s32 angleDiff;
    NpcFairyBigRupee* canStartTalk = (NpcFairyBigRupee*)sEventMgr->isFlagOn(0x3B4);
    if (!canStartTalk) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 distanceBits = playerPosition->z - (mPosition.z + 2.5f);
        if (!(distanceBits > 0.0f)) distanceBits = -distanceBits;
        if (distanceBits < 0.5f) {
            f32 distanceX = playerPosition->x - mPosition.x;
            if (!(distanceX > 0.0f)) distanceX = -distanceX;
            distanceBits = distanceX;
            if (distanceBits < 1.0f) {
                canStartTalk = (NpcFairyBigRupee*)mCanStartTalk;
                if ((u32)(s32)canStartTalk != (u32)1) return;
                s32 playerAngle = *sPlayerMgr->mPlayerAngle;
                angleDiff = playerAngle - getAngleTo(Actor::getPlayerPosition(), &mPosition, *sPlayerMgr->mPlayerAngle);
                canStartTalk = (NpcFairyBigRupee*)absAngle(&angleDiff);
                if ((u32)(s32)canStartTalk >= (u32)sNpcFairyBigRupeeTalkAngle) return;
                canStartTalk = this;
                mCanStartTalk = false;
                canStartTalk->requestTalk();
                return;
            }
        }
        mCanStartTalk = true;
    }
}

void NpcFairyBigRupee::startAction(FairyRupeeAction action)
{
    AnimRequest request;
    s32 healLife;
    u16* menuFlags;
    Animator* extraAnimator;
    if (mAction != action) {
        switch (action) {
        case cFairyRupeeAction_Heal:
            if (mHealLife <= 0) goto LAA;
            if (!mEventPlayer.mEffects) {
                mCureEffect.mEvent = NULL;
                mCureEffect.mId = 0;
            } else {
                xlink::EventELink* event = mCureEffect.mEvent;
                if (event && event->mId == mCureEffect.mId) event->fade();
                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&request.mTracks, mEventPlayer.mEffects, "Remedy");
                s32 anim = request.mTrackBuffer[0].mAnim;
                mCureEffect.mEvent = (xlink::EventELink*)request.mTracks;
                mCureEffect.mId = anim;
            }
            playAnim(2, -1);
            playSE(sead::SafeString("SE_FairyBig_CURE"), NULL);
            mIsCameraMoving = false;
            mTalkEvent.getFlowPlayer()->mCameraRequest.~CameraRequest();
            menuFlags = &sMenuMgr->mFlags;
            *menuFlags &= ~0x103;
            goto LAA;
        case cFairyRupeeAction_Disappear:
            if (mIsHidden) goto LAA;
            playAnim(3, -1);
            request.mTrackNumMax = 3;
            request.mTracks = &request.mTrackBuffer[0];
            request.mBlendFrames = 0;
            request.mKeepsPrevMoving = false;
            request.mTrackNum = 1;
            request.mTrackBuffer[0].mAnim = 1;
            request.mTrackBuffer[0].mStartFrame = 0.0f;
            request.mTrackBuffer[0].mSpeed = 1.0f;
            request.mTrackBuffer[0].mEndFrame = -1.0f;
            request.mTrackBuffer[0].mWeight = 1.0f;
            request.mTrackBuffer[0].mLoops = -1;
            mExtraAnimator->play(&request);
            extraAnimator = mExtraAnimator;
            for (s32 i = 0; extraAnimator->mTrackNum > i; i++) {
                AnimTrack* tracks = extraAnimator->mTracks;
                if ((u32)extraAnimator->mTrackNum > (u32)i) tracks = &tracks[i];
                f32* frames = &tracks->mFrame;
                if (!(1.0f >= 0.0f) && 0.0f == 0.0f) {
                    f32 endFrame = frames[3];
                    frames[1] = endFrame;
                    *frames = endFrame;
                } else {
                    frames[1] = 0.0f;
                    *frames = 0.0f;
                }
                frames[2] = 1.0f;
                frames[4] = 0.0f;
                tracks->mIsFrameSet = true;
                tracks->mIsNew = true;
            }
            mExtraAnimator->apply(mModel, 0);
            mAlpha = 1.0f;
            playSE(sead::SafeString("SE_FairyBig_DISAPPEAR"), NULL);
            goto LAA;
        case cFairyRupeeAction_SetHeal1:
            healLife = 4;
            break;
        case cFairyRupeeAction_SetHeal3:
            healLife = 0xC;
            break;
        case cFairyRupeeAction_SetHeal5:
            healLife = 0x14;
            break;
        case cFairyRupeeAction_SetHeal8:
            healLife = 32;
            break;
        case cFairyRupeeAction_SetHealAll:
            mHealLife = 0x50;
            goto LAA;
        case 2: default:
            goto LAA;
        }
        mHealLife = healLife;
    LAA:;
        mAction = action;
        mActionFrames = 0;
        mPayStep = 0;
    }
}

bool NpcFairyBigRupee::updateTalkAction(s32 action)
{
    if (mAction != action) startAction((FairyRupeeAction)(s8)action);
    return updateAction();
}

bool NpcFairyBigRupee::updateAction()
{
    s32 vectors[16];
    s32 isHidden;
    u8 payStep;
    f32 x;
    s32 y;
    ActorBase** nextFairy;
    s32 z;
    s32 fairyNum = 3;
    s32 actionFrames = mActionFrames + 1;
    mActionFrames = actionFrames;
    FairyRupeeAction action = mAction;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (action != cFairyRupeeAction_Pay50) {
        if (action >= cFairyRupeeAction_Pay50) {
            if (action == cFairyRupeeAction_Pay200) {
                u8 payStep2 = mPayStep;
                if (payStep2 != 0) {
                    if (payStep2 == 1) {
                        sPlayerMgr2->addFairyRupees(0xC8);
                        sPlayerMgr->addRupees(-0xC8);
                        goto L19A;
                    }
                    if (payStep2 == 2) {
                        if ((u32)actionFrames <= 0x5A) return false;
                        goto L1A9;
                    }
                    if (payStep2 == 3) return updateAppear();
                    return false;
                }
                s32 j = 0;
                for (;;) {
                    copy<3>(vectors, &mPosition);
                    f32 x22 = mRandom.getF32();
                    field<f32>(vectors, 0x0) = x22 * 4.0f + -2.0f + field<f32>(vectors, 0x0);
                    ((sead::Vector3f*)vectors)->setSub(*(sead::Vector3f*)vectors, *Actor::getPlayerPosition());
                    field<f32>(vectors, 0x4) = 0.0f;
                    f32 x27 = mRandom.getF32();
                    f32 x28 = field<f32>(vectors, 0x0);
                    f32 x29 = field<f32>(vectors, 0x4);
                    f32 x30 = field<f32>(vectors, 0x8);
                    ((sead::Vector3f*)vectors)->setMul(*(sead::Vector3f*)vectors, (x27 * 0.029999997f + 0.05f) / __builtin_sqrtf(x28 * x28 + x29 * x29 + x30 * x30));
                    field<f32>(vectors, 0x4) = 0.3f;
                    sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
                    s32 x34 = bits(playerPosition2->x);
                    s32 y2 = bits(playerPosition2->y);
                    field<s32>(vectors, 0x24) = bits(playerPosition2->z);
                    field<s32>(vectors, 0x1C) = x34;
                    field<s32>(vectors, 0x20) = y2;
                    field<f32>(vectors, 0x20) = 1.0f;
                    spawnRupee((sead::Vector3f*)((s32)vectors + 0x1C), 2, 8, (sead::Vector3f*)vectors, -1);
                    j++;
                    if (j >= 0xA) goto L19A;
                }
            }
            if (action == cFairyRupeeAction_RemoveFairies) {
                ActorMgr* sActorMgr2 = sActorMgr;
                ActorBase** end = sActorMgr2->mTable.mEnd;
                ActorBase** firstFairy = sActorMgr2->findNextActor(cActorId_ObjFairy, sActorMgr2->mTable.mActors);
                ActorBase** fairy = firstFairy;
                if (firstFairy != end) {
                    do {
                        (*fairy)->mIsDead = true;
                        nextFairy = sActorMgr->findNextActor(cActorId_ObjFairy, fairy);
                        fairy = nextFairy;
                    } while (nextFairy != end);
                }
            }
        } else if (action == cFairyRupeeAction_Heal) {
            s8 healLife = mHealLife;
            if (healLife != 0) {
                if (actionFrames == 0x3C) {
                    sPlayerMgr2->addLife(healLife, 1);
                    sSoundMgr->playSystemSE("SE_PL_RECOVER_FAIRY_BIG", NULL);
                }
                if (mCureEffect.mEvent) {
                    sead::Vector3f* playerPosition3 = Actor::getPlayerPosition();
                    s32 x63 = bits(playerPosition3->x);
                    s32 y3 = bits(playerPosition3->y);
                    z = bits(playerPosition3->z);
                    s32 framesLeft = 0x3C - mActionFrames;
                    if (framesLeft <= 1) framesLeft = 1;
                    field<s32>(vectors, 0x24) = x63;
                    field<s32>(vectors, 0x28) = y3;
                    field<s32>(vectors, 0x2C) = z;
                    ((sead::Vector3f*)((s32)vectors + 0x30))->setSub(*(sead::Vector3f*)((s32)vectors + 0x24), mCureEffectPosition);
                    copy<3>((void*)((s32)vectors + 0xC), (void*)((s32)vectors + 0x30));
                    ((sead::Vector3f*)((s32)vectors + 0x30))->setMul(*(sead::Vector3f*)((s32)vectors + 0xC), 1.0f / (f32)framesLeft);
                    copy<3>(vectors, (void*)((s32)vectors + 0x30));
                    mCureEffectPosition.setAdd(mCureEffectPosition, *(sead::Vector3f*)vectors);
                    xlink::EventELink* event = mCureEffect.mEvent;
                    if (event && event->mId == mCureEffect.mId) event->setPosition(&mCureEffectPosition);
                }
                xlink::EventELink* event2 = mCureEffect.mEvent;
                if (event2 && event2->mId == mCureEffect.mId) {
                    s32 flags = event2->mFlags;
                    if ((flags & 4) != 0 || (flags & 64) != 0) return false;
                    nw::eft::EmitterSet* emitterSet = event2->mEffect.mEmitterSet;
                    if (emitterSet && event2->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) return false;
                }
                if ((u32)mActionFrames < 0x3C) return false;
            }
        } else if (action == cFairyRupeeAction_Disappear) {
            isHidden = mIsHidden;
            if (isHidden == 1) return isHidden;
            Animator* animator = mAnimator;
            f32 frame = animator->mTracks->mFrame;
            if (frame >= 10.0f) {
                s32 fadeFramesLeft = toInt(animator->mTracks->mEndFrame - frame);
                if (fadeFramesLeft <= 1) fadeFramesLeft = 1;
                f32 alpha = mAlpha;
                f32 newAlpha = alpha + (0.0f - alpha) * (1.0f / (f32)fadeFramesLeft);
                mAlpha = newAlpha;
                mModel->mAlpha = newAlpha;
            }
            AnimTrack* tracks = mAnimator->mTracks;
            if (tracks->mIsLoop) return false;
            f32 frame2 = tracks->mFrame;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(frame2 <= 0.0f)) return false;
            } else if (frame2 != tracks->mEndFrame) {
                return false;
            }
            xlink::EventELink* event3 = mCureEffect.mEvent;
            if (event3 && event3->mId == mCureEffect.mId) {
                s32 flags2 = event3->mFlags;
                if ((flags2 & 4) != 0 || (flags2 & 64) != 0) return false;
                nw::eft::EmitterSet* emitterSet2 = event3->mEffect.mEmitterSet;
                if (emitterSet2 && event3->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) return false;
            }
            hide();
            s32 fairyCount = sActorMgr->countActors(cActorId_ObjFairy);
            s32 fairyRupeeNum = sPlayerMgr->getFairyRupeeNum();
            if ((u32)fairyRupeeNum >= 0xBB8) {
                fairyNum = 5;
            } else if ((u32)fairyRupeeNum >= 0x7D0) {
                fairyNum = 4;
            } else if ((u32)fairyRupeeNum < 0x3E8) {
                fairyNum = (u32)fairyRupeeNum >= 0x1F4 ? 2 : ((u32)fairyRupeeNum >= 0xFA ? 1 : 0);
            }
            field<s32>(vectors, 0x4) = 0;
            while ((u32)fairyCount < (u32)fairyNum) {
                ObjFairy::spawn(&mPosition, (s32*)((s32)vectors + 4), cObjFairyKind_Hover, -1);
                fairyCount++;
            }
        }
        return true;
    }
    payStep = mPayStep;
    if (payStep == 0) {
        for (s32 i = 0; i < 0xA; i++) {
            copy<3>(vectors, &mPosition);
            x = mRandom.getF32();
            field<f32>(vectors, 0x0) = x * 4.0f + -2.0f + field<f32>(vectors, 0x0);
            ((sead::Vector3f*)vectors)->setSub(*(sead::Vector3f*)vectors, *Actor::getPlayerPosition());
            field<f32>(vectors, 0x4) = 0.0f;
            f32 x6 = mRandom.getF32();
            f32 x7 = field<f32>(vectors, 0x0);
            f32 x8 = field<f32>(vectors, 0x4);
            f32 x9 = field<f32>(vectors, 0x8);
            ((sead::Vector3f*)vectors)->setMul(*(sead::Vector3f*)vectors, (x6 * 0.029999997f + 0.05f) / __builtin_sqrtf(x7 * x7 + x8 * x8 + x9 * x9));
            field<f32>(vectors, 0x4) = 0.3f;
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            s32 x13 = bits(playerPosition->x);
            y = bits(playerPosition->y);
            field<s32>(vectors, 0x24) = bits(playerPosition->z);
            field<s32>(vectors, 0x1C) = x13;
            field<s32>(vectors, 0x20) = y;
            field<f32>(vectors, 0x20) = 1.0f;
            spawnRupee((sead::Vector3f*)((s32)vectors + 0x1C), 1, 8, (sead::Vector3f*)vectors, -1);
        }
    } else {
        if (payStep != 1) {
            if (payStep == 2) {
                if ((u32)actionFrames > 0x5A) goto L1A9;
                return false;
            }
            if (payStep == 3) return updateAppear();
            return false;
        }
        sPlayerMgr2->addFairyRupees(0x32);
        sPlayerMgr->addRupees(-0x32);
    }
L19A:;
    mPayStep++;
    return false;
L1A9:;
    mPayStep = fairyNum;
    isHidden = startAppear() ^ 1;
    return isHidden;
}

void NpcFairyBigRupee::enterCheckPlayer()
{
    playAnim(0, -1);
}

void NpcFairyBigRupee::onSpeakStart()
{
    NpcFairyBigRupeeStateBase::onSpeakStart();
    mHealLife = 0;
    mStartRupeeNum = sPlayerMgr->getFairyRupeeNum();
    mAction = (FairyRupeeAction)255;
    mActionFrames = 0;
    mCureEffectPosition = mPosition;
    mCureEffectPosition.y += mHeadHeight;
}

void NpcFairyBigRupee::executeHide()
{

}

NpcFairyBigRupee::NpcFairyBigRupee(ActorParam* param)
    : NpcFairyBigRupeeStateBase(param, 5, -1, &sNpcFairyBigRupeeModelInfo)
{
    mCureEffect.mEvent = NULL;
    mRandom.init();
    mAlpha = 0.0f;
    mStartRupeeNum = 0;
    mHealLife = 0;
    mAction = (FairyRupeeAction)255;
    mPayStep = 0;
    mCanStartTalk = true;
    mIsCameraMoving = false;
    unk9C0 = 0;
    createExtraAnimator(2, &sNpcFairyBigRupeeExtraAnimNames[0], 1, 0.0f);
    mExtraAnimator->mTracks->mSpeed = 0.0f;
    initAnim(4, 0, "\203\213\203\163\201\133\221\345\227\144\220\270" /* ルピー大妖精 */, &sNpcFairyBigRupeeAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcFairyBigRupee::enterWait, &NpcFairyBigRupee::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcFairyBigRupee::enterWalk, &NpcFairyBigRupee::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcFairyBigRupee::enterEvent, &NpcFairyBigRupee::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcFairyBigRupee::enterEventEnd, &NpcFairyBigRupee::executeEventEnd, &NpcFairyBigRupee::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcFairyBigRupee::enterHide, &NpcFairyBigRupee::executeHide, &NpcFairyBigRupee::exitHide);
    mStateMachine.registerState(cState_CheckPlayer, "cState_CheckPlayer", &NpcFairyBigRupee::enterCheckPlayer, &NpcFairyBigRupee::executeCheckPlayer, NULL);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcFairyBigRupee::enterHide, &NpcFairyBigRupee::executeHide, NULL);    // a second time, as in the game
    if (sEventMgr->isFlagOn(0x3B4)) mFirstState = 6;
    changeState(mFirstState, 0);
    EventPlayerArg arg(Actor::getEventPlayerName()->cstr(), this);
    arg.mVariation = 0;
    createEventPlayerFromArg(&arg, NULL);
    setParam(&sNpcFairyBigRupeeParam);
    hide();
    updateModel();
    mNpcFlags = mNpcFlags & ~8 | 64;
}

NpcFairyBigRupee::~NpcFairyBigRupee()
{

}

s32 PlayerMgr::getFairyRupeeNum()
{
    return mPlayer->mItems.mFairyRupeeNum;
}

bool NpcFairyBigRupee::updateWait(bool looksAtPlayer)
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
                    s32 nextTimer = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)nextTimer >> 16;
                    if ((s32)((u32)nextTimer >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcFairyBigRupee::enterWait()
{
    s32 waitTimer;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        waitTimer = 0;
    } else {
        waitTimer = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = waitTimer;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcFairyBigRupee::executeWait()
{
    updateWait(true);
}
