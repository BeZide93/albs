#include "Actor/Object/MojSwitchTongue.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/PullSwitchBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays18.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

bool MojSwitchTongue::canPull()
{
    return !mIsLocked ? 1 : 0;
}

void MojSwitchTongue::enterMove()
{
    playSE(sead::SafeString("SE_SwitchPull_PULL_START"), NULL);
    mHasPlayedEnd = false;
}

void MojSwitchTongue::enterWait()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void MojSwitchTongue::updateModel()
{
    sead::Vector3f move;
    f32 x;
    getMove(&move);
    mAnimator->mTracks->mSpeed = move.z * 90.0f;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
}

bool MojSwitchTongue::onPullEnd()
{
    f32 x;
    if ((u8)mStateMachine.mState != cState_Move || (mHandlePosition.x == mEndPosition.x && mHandlePosition.z == mEndPosition.z) || isNearEnd()) return false;
    mStateMachine.change(cState_Reverse);
    return true;
}

void MojSwitchTongue::createCollisionBodies()
{
    s32 b201c;
    s32 b20;
    s32 b1c[1];
    f32 x;
    CollisionShape* shape = createShape(1);
    mShape = (CollisionShapeOrientedBox*)shape;
    field<f32>(shape, 0x64) = 1.0f;
    field<f32>(shape, 0x68) = 0.0f;
    field<f32>(shape, 0x6C) = 0.0f;
    field<f32>(shape, 0x70) = 0.0f;
    field<f32>(shape, 0x74) = 1.0f;
    field<f32>(shape, 0x78) = 0.0f;
    field<f32>(shape, 0x7C) = 0.0f;
    field<f32>(shape, 0x80) = 0.0f;
    field<f32>(shape, 0x84) = 1.0f;
    f32 z = mPosition.z;
    f32 shapeY = mPosition.y + 0.5f;
    shape->mPosition.x = mPosition.x;
    shape->mPosition.y = shapeY;
    shape->mPosition.z = z;
    mCollisionBody = new CollisionBody();
    field<u16>(b1c, 0x0) = 0xE4;
    shape->mAttribute = 0xE4;
    shape->mFlags |= 128;
    mCollisionBody->mShape = mShape;
    b20 = mId;
    mCollisionBody->setOwner(&b20);
    mCollisionBody->update();
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mCollisionBody, 0);
    CollisionBody* handleBody = new CollisionBody();
    mHandleBody = handleBody;
    field<s32>(handleBody, 0x18) = (s32)mInteractShape;
    b201c = mId;
    mHandleBody->setOwner(&b201c);
    mInteractShape->mAttribute = 0xE4;
    CollisionShape* interactShape = mInteractShape;
    interactShape->mFlags |= 128;
    mHandleBody->update();
    mHandleBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mHandleBody, 0);
}

void MojSwitchTongue::enterReverse()
{

}

void MojSwitchTongue::calc()
{
    sead::Vector3f handlePosition;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    getHandlePosition(&handlePosition);
    f32 shapeY = handlePosition.y + 0.5f;
    CollisionShape* interactShape = mInteractShape;
    interactShape->mPosition.x = handlePosition.x;
    interactShape->mPosition.y = shapeY;
    interactShape->mPosition.z = handlePosition.z;
    updateModel();
    mCollisionBody->update();
    mHandleBody->update();
}

void MojSwitchTongue::executeEnd()
{

}

void MojSwitchTongue::executeMove()
{
    f32 x;
    setPullSpeed(0.008f);
    moveForward();
    if (isNearEnd() && mFlagNums[0] != 0) {
        if (!mHasPlayedEnd) {
            playSE(sead::SafeString("SE_SwitchPull_PULL_END"), NULL);
            mHasPlayedEnd = true;
        }
        sPlayerMgr->stopPullAnim();
        setFlag(0, true);
    }
    if (mHandlePosition.x != mEndPosition.x || mHandlePosition.z != mEndPosition.z) {
        playSE2(sead::SafeString("SE_SwitchPull_PULL"), NULL);
        return;
    }
    mStateMachine.change(cState_End);
}

void MojSwitchTongue::executeWait()
{
    if (PullSwitchBase::isPullStarting() && isHeldByPlayer() && canPull()) mStateMachine.change(cState_Move);
}

MojSwitchTongue::MojSwitchTongue(ActorParam* param)
    : PullSwitchBase(param)
{
    AnimRequest animRequest;
    f32 x;
    Animator* p2;
    mModel = NULL;
    mAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mCollisionBody = NULL;
    mHandleBody = NULL;
    mShape = NULL;
    mIsLocked = false;
    mHasPlayedEnd = false;
    mModel = createModel(0, 0, 0, true, 0, 0);
    p2 = new Animator(1, sEmptyString, 1);
    mAnimator = p2;
    (p2)->loadResource_00169688(0, sMojSwitchTongueAnimNames[0], mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mTrackNumMax = 3;
    animRequest.mTrackNum = 1;
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    mAnimator->mTracks->mSpeed = 0.0f;
    mAnimator->apply(mModel, 0);
    createInteractShape(0);
    registerInteractCollider();
    createCollisionBodies();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojSwitchTongue::enterWait, &MojSwitchTongue::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &MojSwitchTongue::enterMove, &MojSwitchTongue::executeMove, NULL);
    mStateMachine.registerState(cState_Reverse, "cState_Reverse", &MojSwitchTongue::enterReverse, &MojSwitchTongue::executeReverse, NULL);
    mStateMachine.registerState(cState_End, "cState_End", NULL, &MojSwitchTongue::executeEnd, NULL);
    mStateMachine.change(cState_Wait);
    updateModel();
    setup(0, mPosition.x, mPosition.y, mPosition.z, 1.0f, 0.008f);
    if (param->mFlagNums[0] != 0 && isFlagOn(0)) {
        AnimTrack* tracks = mAnimator->mTracks;
        f32 endFrame = tracks->mEndFrame;
        if (tracks->mFrame != endFrame) {
            tracks->mFrame = endFrame;
            tracks->mIsFrameSet = true;
        }
        mAnimator->update();
        mAnimator->apply(mModel, 0);
        moveToEnd();
    }
    if ((u16)param->mArgs[0] != 0) {
        mIsLocked = true;
    } else {
        mIsLocked = false;
    }
}

MojSwitchTongue::~MojSwitchTongue()
{

}
