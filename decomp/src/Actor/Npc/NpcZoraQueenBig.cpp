#include "Actor/Npc/NpcZoraQueenBig.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcZoraQueenBigStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

bool NpcZoraQueenBig::updateTalkAction(s32 action)
{
    AnimRequest request;
    if (action == 1) {
        playAnim(2, -1);
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = 0;
        request.mKeepsPrevMoving = false;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mAnim = 0;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mFishAnimator->play(&request);
    } else if (action == 2) {
        AnimTrack* tracks = mAnimator->mTracks;
        if (!tracks->mIsLoop) {
            f32 frame = tracks->mFrame;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(frame <= 0.0f)) return false;
            } else if (frame != tracks->mEndFrame) {
                return false;
            }
            mFishModel->setVisible(false);
            playAnim(5, -1);
            mTalkAnim = 5;
            return true;
        }
        return false;
    }
    return true;
}

void NpcZoraQueenBig::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    applyVelocity();
    updateModel();
    Animator* animator = mAnimator;
    s32 anim = animator->mTracks->mAnim;
    if (anim == 2) {
        f32* p = &animator->mTracks->mFrame;
        f32 p2 = *p;
        f32 p3 = p[1];
        f32 p4 = p[3];
        if (!(p3 <= p2)) {
            if (!(p4 <= p3)) {
                if ((!(25.0f > p3) || !(25.0f <= p4)) && !(25.0f <= p2)) goto L62;
            } else if (!(25.0f <= p2)) {
                goto L62;
            }
        } else if (!(p3 < 25.0f) || !(p2 >= 25.0f)) {
            goto L62;
        }
        mFishModel->setVisible(true);
    L62:;
        ActorModel* fishModel = mFishModel;
        sead::Matrix34f* matrix34f = &mModel->mMatrix;
        fishModel->mFlags |= 0x40000000;
        copyMatrix(&fishModel->mMatrix, matrix34f);
        mFishAnimator->update();
        mFishAnimator->apply(mFishModel, 0);
        mFishModel->updateMatrix();
        return;
    }
    if (anim == 3) {
        Shadow* shadow = mShadow;
        if (shadow) {
            f32* p5 = &animator->mTracks->mFrame;
            f32 p52 = *p5;
            f32 p53 = p5[1];
            f32 p54 = p5[3];
            if (!(p53 <= p52)) {
                if (!(p54 <= p53)) {
                    if ((!(166.0f > p53) || !(166.0f <= p54)) && !(166.0f <= p52)) goto L87;
                } else if (!(166.0f <= p52)) {
                    goto L87;
                }
            } else if (!(p53 < 166.0f) || !(p52 >= 166.0f)) {
                goto L87;
            }
            shadow->setVisible(false);
        }
    L87:;
        if (mWaitAnim != 0 || mTalkAnim != 1) {
            mWaitAnim = 0;
            mTalkAnim = 1;
        }
        AnimTrack* tracks = mAnimator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) return;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                return;
            }
            mModel->setVisible(false);
            hide();
        }
    }
}

void NpcZoraQueenBig::enterIdle()
{
    if (mIsHidden) {
        playAnim(0, -1);
        return;
    }
    if (!isFlagOn(0)) {
        playAnim(4, -1);
        return;
    }
    playAnim(5, -1);
}

void NpcZoraQueenBig::onSpeakEnd()
{
    NpcZoraQueenBigStateBase::onSpeakEnd();
    playAnim(mTalkAnim, -1);
}

void NpcZoraQueenBig::executeIdle()
{
    if (!mIsHidden && isFlagOn(0)) {
        Animator* animator = mAnimator;
        AnimTrack* tracks = animator->mTracks;
        f32 endFrame = tracks->mEndFrame;
        f32 frame = tracks->mFrame;
        f32 prevFrame = tracks->mPrevFrame;
        if (!(prevFrame <= frame)) {
            if (!(endFrame <= prevFrame)) {
                if ((!(endFrame > prevFrame) || !(endFrame <= endFrame)) && (!(endFrame >= 0.0f) || !(endFrame <= frame))) return;
            } else if (!(endFrame >= 0.0f) || !(endFrame <= frame)) {
                return;
            }
        } else if (!(prevFrame < endFrame) || !(frame >= endFrame)) {
            return;
        }
        if (animator->mTracks->mAnim != 5 && sPadMgr->mRandom.getU32(0x64) >= 0x4B) {
            playAnim(5, -1);
            return;
        }
        playAnim(0, -1);
    }
}

NpcZoraQueenBig::NpcZoraQueenBig(ActorParam* param)
    : NpcZoraQueenBigStateBase(param, 5, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    AnimRequest animRequest;
    f32 x;
    mFishModel = createModel(0, 1, 0, false, 0, 0);
    mFishAnimator = NULL;
    if (sEventMgr->isFlagOn(0x144)) {
        mIsDead = true;
    } else {
        initAnimInOwnHeap(6, 6, "\203\135\201\133\203\211\217\227\211\244(\221\345)" /* ゾーラ女王(大) */, &sNpcZoraQueenBigAnimTable[0]);
        if (!isFlagOn(0)) {
            NpcBase::playAnim(4, 0);
            mTalkAnim = 4;
        } else {
            NpcBase::playAnim(5, 0);
            mTalkAnim = 5;
        }
        updateModel();
        mFishAnimator = createAnimator(1, false);
        mFishAnimator->loadResource_00169688(0, "eat", mProfile->mModelResources[1]);
        mFishAnimator->bind(0, mFishModel);
        mFishAnimator->createBuffers(-1, -1, NULL);
        animRequest.mTracks = &animRequest.mTrackBuffer[0];
        animRequest.mTrackNumMax = 3;
        animRequest.mBlendFrames = 0;
        animRequest.mKeepsPrevMoving = false;
        animRequest.mTrackBuffer[0].mAnim = 0;
        animRequest.mTrackNum = 1;
        animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
        animRequest.mTrackBuffer[0].mWeight = 1.0f;
        animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
        animRequest.mTrackBuffer[0].mSpeed = 1.0f;
        animRequest.mTrackBuffer[0].mLoops = -1;
        mFishAnimator->play(&animRequest);
        mFishModel->setVisible(false);
        mFishModel->mTiltBackRate = mModel->mTiltBackRate;
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 6;
        mStateMachine.initialize(this, 6);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcZoraQueenBig::enterWait, &NpcZoraQueenBig::executeWait, NULL);
        mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcZoraQueenBig::enterWalk, &NpcZoraQueenBig::executeWalk, NULL);
        mStateMachine.registerState(cState_Event, "cState_Event", &NpcZoraQueenBig::enterEvent, &NpcZoraQueenBig::executeEvent, NULL);
        mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcZoraQueenBig::enterEventEnd, &NpcZoraQueenBig::executeEventEnd, &NpcZoraQueenBig::exitEventEnd);
        mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcZoraQueenBig::enterHide, &NpcZoraQueenBig::executeHide, &NpcZoraQueenBig::exitHide);
        mStateMachine.registerState(cState_Idle, "cState_Idle", &NpcZoraQueenBig::enterIdle, &NpcZoraQueenBig::executeIdle, NULL);
        changeState(5, 0);
        setParam(&sNpcZoraQueenBigParam);
        mInteractOffset.x = 0.0f;
        mInteractOffset.y = 0.0f;
        mInteractOffset.z = 2.5f;
        mNpcFlags |= 0x12;
    }
}

NpcZoraQueenBig::~NpcZoraQueenBig()
{

}
