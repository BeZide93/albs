#include "Actor/Object/MojDiary.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Collision/CollisionShape.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Save/HardModeCheck.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

bool MojDiary::updateTalkAction(s32 action)
{
    return TalkActor::updateTalkAction(action);
}

s32 MojDiary::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    return TalkActor::checkTalkBranch(a1, a2, branch);
}

s32 MojDiary::startAction(ActionInfo* info)
{
    if ((u8)mStateMachine.mState == cState_OpenWait) mStateMachine.change(cState_Open);
    return TalkActor::startAction(info);
}

void MojDiary::executeClose()
{
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_OpenWait);
    }
}

void MojDiary::onTalkEnd()
{
    mStateMachine.change(cState_Close);
    TalkActor::onTalkEnd();
}

void MojDiary::enterOpen()
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
}

void MojDiary::executeOpenWait()
{

}

void MojDiary::executeCloseWait()
{

}

void MojDiary::enterClose()
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
}

void MojDiary::enterOpenWait()
{

}

void MojDiary::enterCloseWait()
{

}

void MojDiary::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    mModel->updateMatrix();
}

void MojDiary::executeOpen()
{
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_CloseWait);
    }
}

MojDiary::MojDiary(ActorParam* param)
    : TalkActor(param, 0xC)
{
    AnimRequest request;
    mStateMachine.mOwner = NULL;
    mModelResource = NULL;
    mModel = NULL;
    mAnimator = NULL;
    if (deleteUnlessFlagged() == 0) {
        if (!sPlayerMgr->isHardMode()) {
            mIsDead = true;
        } else {
            createInteractShape(0);
            mModelResource = mProfile->mModelResources[0];
            mModel = createModel(0, 0, 0, true, 0, 0);
            mAnimator = createAnimator(2, true);
            for (s32 i = 0; i < 2; i++) {
                mAnimator->loadResource_00169688(i, sMojDiaryAnimNames[i], mModelResource);
            }
            mAnimator->createBuffers(-1, -1, NULL);
            request.mTracks = &request.mTrackBuffer[0];
            request.mTrackNumMax = 3;
            request.mBlendFrames = 0xA;
            request.mKeepsPrevMoving = false;
            request.mTrackBuffer[0].mAnim = 0;
            request.mTrackNum = 1;
            request.mTrackBuffer[0].mStartFrame = 0.0f;
            request.mTrackBuffer[0].mSpeed = 1.0f;
            request.mTrackBuffer[0].mEndFrame = -1.0f;
            request.mTrackBuffer[0].mWeight = 1.0f;
            request.mTrackBuffer[0].mLoops = -1;
            mAnimator->play(&request);
            registerInteractCollider();
            mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
            mEventPlayer.mStateNum = 4;
            mStateMachine.initialize(this, 4);
            mStateMachine.registerState(cState_OpenWait, "cState_OpenWait", &MojDiary::enterOpenWait, &MojDiary::executeOpenWait, NULL);
            mStateMachine.registerState(cState_Open, "cState_Open", &MojDiary::enterOpen, &MojDiary::executeOpen, NULL);
            mStateMachine.registerState(cState_CloseWait, "cState_CloseWait", &MojDiary::enterCloseWait, &MojDiary::executeCloseWait, NULL);
            mStateMachine.registerState(cState_Close, "cState_Close", &MojDiary::enterClose, &MojDiary::executeClose, NULL);
            mStateMachine.change(cState_OpenWait);
            ActorModel* model = mModel;
            model->mFlags |= 0x40000000;
            makeMatrixY(&model->mMatrix, mAngle, &mPosition);
            mModel->updateMatrix();
            CollisionShape* interactShape = mInteractShape;
            interactShape->mPosition = mPosition;
        }
    }
}

MojDiary::~MojDiary()
{

}

s32 MojDiary::getAction(ActionInfo* info)
{
    return (u8)mStateMachine.mState == cState_OpenWait ? 0xC : 0;
}
