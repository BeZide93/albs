#include "Actor/Object/MojCloud.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/VectorMath.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojCloud::executeAppear()
{
    AnimRequest request;
    if (mFlagNums[0] != 0 && isFlagOn(0)) {
        mAnimator->mTracks->mSpeed = 1.0f;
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
        playSE(sead::SafeString("SE_Cloud_DISAPPEAR"), NULL);
        mStateMachine.change(cState_Disappear);
    }
}

void MojCloud::executeDisappear()
{

}

void MojCloud::enterAppear()
{

}

void MojCloud::enterDisappear()
{

}

void MojCloud::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mStartAngleX, mAngle, &mPosition);
    mMaterialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

MojCloud::MojCloud(ActorParam* param)
    : Actor(param)
{
    AnimRequest request;
    Animator* newAnimator;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    unk434 = 0;
    mMaterialAnimator = NULL;
    mAnimator = NULL;
    mModel = createModel(1, 0, 0, true, 0, 0);
    Animator* materialAnimator = new Animator(1, sEmptyString, 1);
    mMaterialAnimator = materialAnimator;
    (materialAnimator)->loadResource(0, sMojCloudMaterialAnimNames[0], mProfile->mModelResources[0]);
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mMaterialAnimator->play(&request);
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
    newAnimator = new Animator(1, sEmptyString, 1);
    mAnimator = newAnimator;
    (newAnimator)->loadResource_00169688(0, sMojCloudAnimNames[0], mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNumMax = 3;
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 0.0f;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MojCloud::enterAppear, &MojCloud::executeAppear, NULL);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &MojCloud::enterDisappear, &MojCloud::executeDisappear, NULL);
    mStateMachine.change(cState_Appear);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mStartAngleX, mAngle, &mPosition);
    mMaterialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    mViewDistanceSq = -1.0f;
    mModel->mBoundRadius = 100.0f;
    mFlags |= 2;
}

MojCloud::~MojCloud()
{

}
