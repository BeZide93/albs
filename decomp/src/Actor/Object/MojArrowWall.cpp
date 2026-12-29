#include "Actor/Object/MojArrowWall.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_0069C844;
extern s32 data_0069C848;
extern u8 data_0069C854[];

void MojArrowWall::executeWaitShot()
{
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_PrepareShot);
}

void MojArrowWall::playAnim()
{
    AnimRequest request;
    request.mTrackNum = 0;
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
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 1.0f;
}

void MojArrowWall::executeVibration()
{
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_WaitShot);
}

void MojArrowWall::executePrepareShot()
{
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        if (!mIsSwitched) {
            if (mFlagNums[0] != 0) {
                bool isOn = isFlagOn(0);
                if (isOn) return;
                if (mIsSwitched) goto L1C;
            }
            mAnimDelay.mDuration = 0x3C;
            mAnimDelay.mRate = 0.016666668f;
            mAnimDelay.mTime = 0;
            ObjArrow::shoot(&mPosition, mAngle, 3, 0, 0.14f, -1);
            goto L37;
        }
    L1C:;
        playAnim();
        ObjArrow::shoot(&mPosition, mAngle, 2, 0, 0.14f, -1);
    L37:;
        mStateMachine.change(mIsSwitched ? 3 : 2);
    }
}

void MojArrowWall::enterWaitShot()
{
    mStateTimer.mDuration = 0x5A;
    mStateTimer.mRate = 0.011111111f;
    mStateTimer.mTime = 0;
}

void MojArrowWall::executeWaitSwitchOn()
{
    if (isFlagOn(0) && !mWasFlagOn) mStateMachine.change(cState_PrepareShot);
}

void MojArrowWall::enterVibration()
{
    mStateTimer.mDuration = 0xA;
    mStateTimer.mRate = 0.1f;
    mStateTimer.mTime = 0;
}

void MojArrowWall::enterPrepareShot()
{
    mStateTimer.mDuration = 0xA;
    mStateTimer.mRate = 0.1f;
    mStateTimer.mTime = 0;
}

void MojArrowWall::enterWaitSwitchOn()
{

}

void MojArrowWall::calc()
{
    f32 x;
    checkHitInRoom(mHitShape, NULL, 0x1008, (ContactDelegate*)&mHitFilter, NULL);
    mStateMachine.execute();
    u32 duration = mAnimDelay.mDuration;
    u32 time = mAnimDelay.mTime;
    if (time < duration) {
        mAnimDelay.mTime = (s32)time + 1;
        if ((s32)time + 1 >= duration) playAnim();
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    mWasFlagOn = isFlagOn(0);
}

MojArrowWall::MojArrowWall(ActorParam* param)
    : Actor(param)
{
    sead::Vector3f vector3;
    AnimRequest animRequest;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 b3c;
    f32 x;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mStateTimer.mTime = 0;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 1.0f;
    mAnimDelay.mTime = 0;
    mAnimDelay.mDuration = 0;
    mAnimDelay.mRate = 1.0f;
    mIsSwitched = false;
    mWasFlagOn = false;
    mCollisionBody = new CollisionBody();
    mBodyShape = createShape(0);
    mHitShape = createShape(0);
    mHitFilter.mOwner = NULL;
    copy<2>((void*)mHitFilter.mFunction, (void*)data_0069C854);
    mModel = createModel(0, 0, 0, true, 0, 0);
    mAnimator = new Animator(1, "\225\307\202\251\202\347\226\356" /* 壁から矢 */, 1);
    mAnimator->loadResource_00169688(0, "ArrowWall", mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTrackNum = 0;
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    mAnimator->mTracks->mSpeed = 0.0f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    s32 args = (u16)param->mArgs[0];
    if (args != 0) args = 1;
    mIsSwitched = args;
    mWasFlagOn = false;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_WaitShot, "cState_WaitShot", &MojArrowWall::enterWaitShot, &MojArrowWall::executeWaitShot, NULL);
    mStateMachine.registerState(cState_PrepareShot, "cState_PrepareShot", &MojArrowWall::enterPrepareShot, &MojArrowWall::executePrepareShot, NULL);
    mStateMachine.registerState(cState_Vibration, "cState_Vibration", &MojArrowWall::enterVibration, &MojArrowWall::executeVibration, NULL);
    mStateMachine.registerState(cState_WaitSwitchOn, "cState_WaitSwitchOn", &MojArrowWall::enterWaitSwitchOn, &MojArrowWall::executeWaitSwitchOn, NULL);
    if (!mIsSwitched) {
        mStateMachine.change(cState_WaitShot);
    } else {
        mWasFlagOn = isFlagOn(0);
        mStateMachine.change(cState_WaitSwitchOn);
    }
    vector3 = mPosition;
    f32 shapeHalfSize3 = getShapeHalfSize(0, 1);
    vector3.y -= shapeHalfSize3;
    mHitShape->mAttribute = 0xE4;
    CollisionShape* hitShape = mHitShape;
    hitShape->mPosition = vector3;
    mHitShape->update();
    s32 v26 = data_0069C844;
    s32 v27 = data_0069C848;
    mHitFilter.mOwner = this;
    mHitFilter.mFunction[0] = v26;
    mHitFilter.mFunction[1] = v27;
    mBodyShape->mAttribute = 0x224;
    vector2 = *&sead::Vector3f::zero;
    moveByAngle(&vector2, mAngle, 0.25f);
    CollisionShape* bodyShape = mBodyShape;
    vector.setAdd(vector3, vector2);
    bodyShape->mPosition = vector;
    mBodyShape->update();
    mCollisionBody->mShape = mBodyShape;
    mCollisionBody->update();
    b3c = mId;
    mCollisionBody->setOwner(&b3c);
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(mCollisionBody, 2);
}

MojArrowWall::~MojArrowWall()
{

}
