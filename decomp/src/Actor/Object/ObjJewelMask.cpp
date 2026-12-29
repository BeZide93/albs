#include "Actor/Object/ObjJewelMask.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void ObjJewelMask::enterWait()
{
    playAnim(0);
    mWaitTimer.mDuration = 0x3C;
    mWaitTimer.mRate = 0.016666668f;
    mWaitTimer.mTime = 0;
}

void ObjJewelMask::enterBreak()
{
    playAnim(1);
    mFadeSpeed = 1.0f / mAnimator->mTracks->mEndFrame;
}

void ObjJewelMask::enterCrack()
{
    playMaterialAnim(0);
    mWaitTimer.mDuration = 0x1E;
    mWaitTimer.mRate = 0.033333335f;
    mWaitTimer.mTime = 0;
}

void ObjJewelMask::enterErase()
{
    mModel->setVisible(false);
    mIsDead = true;
}

void ObjJewelMask::playMaterialAnim(s32 index)
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = index;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mMaterialAnimator->play(&request);
    AnimTrack* tracks = mMaterialAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
}

void ObjJewelMask::playAnim(s32 index)
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = index;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 1.0f;
}

void ObjJewelMask::calc()
{
    sead::Vector3f vector;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    Animator* materialAnimator = mMaterialAnimator;
    if (materialAnimator) {
        materialAnimator->update();
        mMaterialAnimator->apply(mModel, 0);
    }
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 0.0f;
    mPosition.setAdd(mStartPosition, vector);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
}

void ObjJewelMask::executeWait()
{
    if (isFlagOn(0)) {
        u32 time = mWaitTimer.mTime;
        if (mWaitTimer.mDuration > time) {
            mWaitTimer.mTime = (s32)time + 1;
        } else {
            mStateMachine.change(cState_Crack);
        }
    }
}

ObjJewelMask::ObjJewelMask(ActorParam* param)
    : Actor(param)
{
    sead::Vector3f vector;
    f32 x;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mWaitTimer.mTime = 0;
    mWaitTimer.mDuration = 0;
    mWaitTimer.mRate = 1.0f;
    mFadeSpeed = 0.0f;
    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = createAnimator(2, true);
    ModelResource* modelResources = mProfile->mModelResources[0];
    for (s32 i = 0; i < 2; i++) {
        mAnimator->loadResource_00169688(i, sObjJewelMaskAnimNames[i], modelResources);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    Animator* p = new Animator(1, sEmptyString, 1);
    mMaterialAnimator = p;
    (p)->loadResource(0, sObjJewelMaskMaterialAnimNames[0], modelResources);
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 0.0f;
    mPosition.setAdd(mStartPosition, vector);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjJewelMask::enterWait, &ObjJewelMask::executeWait, NULL);
    mStateMachine.registerState(cState_Crack, "cState_Crack", &ObjJewelMask::enterCrack, &ObjJewelMask::executeCrack, NULL);
    mStateMachine.registerState(cState_Break, "cState_Break", &ObjJewelMask::enterBreak, &ObjJewelMask::executeBreak, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjJewelMask::enterErase, &ObjJewelMask::executeErase, NULL);
    if (!isFlagOn(0)) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_Erase);
    }
    mFlags |= 4;
}

ObjJewelMask::~ObjJewelMask()
{

}
