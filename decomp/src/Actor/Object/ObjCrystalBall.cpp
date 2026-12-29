#include "Actor/Object/ObjCrystalBall.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays18.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void ObjCrystalBall::enterWait()
{
    mAnimator->mTracks->mSpeed = 0.0f;
}

void ObjCrystalBall::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
}

void ObjCrystalBall::executeWait()
{

}

ObjCrystalBall::ObjCrystalBall(ActorParam* param)
    : Actor(param)
{
    sead::Vector3f position;
    s32 id;
    f32 x;
    mModel = NULL;
    mAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mShape = createShape(0);
    mBody = new CollisionBody();
    mModelResource = mProfile->mModelResources[0];
    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = createAnimator(5, true);
    for (s32 i = 0; i < 5; i++) {
        mAnimator->loadResource(i, sObjCrystalBallMaterialAnimNames[i], mModelResource);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 0, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 0.0f;
    mAnimator->apply(mModel, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjCrystalBall::enterWait, &ObjCrystalBall::executeWait, NULL);
    mStateMachine.registerState(cState_TwinkleStart, "cState_TwinkleStart", &ObjCrystalBall::enterTwinkleStart, &ObjCrystalBall::executeTwinkleStart, NULL);
    mStateMachine.registerState(cState_Twinkle, "cState_Twinkle", &ObjCrystalBall::enterTwinkle, &ObjCrystalBall::executeTwinkle, NULL);
    mStateMachine.registerState(cState_TwinkleEnd, "cState_TwinkleEnd", &ObjCrystalBall::enterTwinkleEnd, &ObjCrystalBall::executeTwinkleEnd, NULL);
    mStateMachine.registerState(cState_TwinkleReset, "cState_TwinkleReset", &ObjCrystalBall::enterTwinkleReset, &ObjCrystalBall::executeTwinkleReset, NULL);
    mStateMachine.registerState(cState_TwinkleLow, "cState_TwinkleLow", &ObjCrystalBall::enterTwinkleLow, &ObjCrystalBall::executeTwinkleLow, NULL);
    mStateMachine.change(cState_Wait);
    position = mPosition;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &position);
    mModel->updateMatrix();
    mBody->mShape = mShape;
    id = mId;
    mBody->setOwner(&id);
    mBody->mRoom = (u16)mRoom;
    CollisionShape* shape = mShape;
    f32 x45 = position.y + 0.5f;
    shape->mPosition.x = position.x;
    shape->mPosition.y = x45;
    shape->mPosition.z = position.z;
    shape->update();
    sCollisionMgr->addStaticBody(mBody, 2);
}

ObjCrystalBall::~ObjCrystalBall()
{

}
