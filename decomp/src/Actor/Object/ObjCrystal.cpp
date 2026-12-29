#include "Actor/Object/ObjCrystal.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void ObjCrystal::calc()
{
    sead::Vector3f position;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    position = mPosition;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &position);
    mModel->updateMatrix();
    mAnimator->update();
    mAnimator->apply(mModel, 0);
}

void ObjCrystal::executeWait()
{

}

ObjCrystal::ObjCrystal(ActorParam* param)
    : Actor(param)
{
    AnimRequest animRequest;
    sead::Vector3f position;
    mModelResource = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mAppearDelay = 0;
    mModelResource = mProfile->mModelResources[0];
    mModel = createModel(0, 0, 0, true, 0, 0);
    mAnimator = createAnimator(1, true);
    mAnimator->loadResource_00169688(0, "Crystal", mModelResource);
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    mAnimator->mTracks->mSpeed = 0.0f;
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    position = mPosition;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &position);
    mModel->updateMatrix();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjCrystal::enterWait, &ObjCrystal::executeWait, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &ObjCrystal::enterAppear, &ObjCrystal::executeAppear, NULL);
    mStateMachine.change(cState_Wait);
    mViewDistanceSq = -1.0f;
    mFlags |= 2;
}

ObjCrystal::~ObjCrystal()
{

}

void ObjCrystal::enterWait()
{
    mModel->setVisible(false);
}
