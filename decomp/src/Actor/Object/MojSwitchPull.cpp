#include "Actor/Object/MojSwitchPull.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/PullSwitchBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays18.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojSwitchPull::enterWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    setup(0, mPosition.x, mPosition.y, mPosition.z, 1.0f, 0.008f);
}

void MojSwitchPull::updateModel()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    getMove(&vector3);
    mAnimator->mTracks->mSpeed = vector3.z * 15.0f;
    getHandleOffset(&vector);
    vector2.setAdd(vector, mPosition);
    vector4 = vector2;
    mHandleShadow->setPosition(&vector4);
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

bool MojSwitchPull::onPullEnd()
{
    f32 x;
    if ((u8)mStateMachine.mState != cState_Move || (mHandlePosition.x == mEndPosition.x && mHandlePosition.z == mEndPosition.z) || isNearEnd()) return false;
    mStateMachine.change(cState_Reverse);
    return true;
}

void MojSwitchPull::createBodies()
{
    s32 buffer2;
    s32 buffer;
    f32 x;
    CollisionShape* baseShape = createShape(1);
    mBaseShape = baseShape;
    field<f32>(baseShape, 0x64) = 1.0f;
    field<f32>(baseShape, 0x68) = 0.0f;
    field<f32>(baseShape, 0x6C) = 0.0f;
    field<f32>(baseShape, 0x70) = 0.0f;
    field<f32>(baseShape, 0x74) = 1.0f;
    field<f32>(baseShape, 0x78) = 0.0f;
    field<f32>(baseShape, 0x7C) = 0.0f;
    field<f32>(baseShape, 0x80) = 0.0f;
    field<f32>(baseShape, 0x84) = 1.0f;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    baseShape->mPosition.x = mPosition.x;
    baseShape->mPosition.y = y + 0.5f;
    baseShape->mPosition.z = z + -0.8f;
    mBaseBody = new CollisionBody();
    baseShape->mAttribute = 0xE0;
    baseShape->mFlags |= 128;
    mBaseBody->mShape = mBaseShape;
    buffer = mId;
    mBaseBody->setOwner(&buffer);
    mBaseBody->update();
    mBaseBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mBaseBody, 3);
    CollisionBody* handleBody = new CollisionBody();
    mHandleBody = handleBody;
    field<s32>(handleBody, 0x18) = (s32)mInteractShape;
    buffer2 = mId;
    mHandleBody->setOwner(&buffer2);
    mInteractShape->mAttribute = 0xE0;
    CollisionShape* interactShape = mInteractShape;
    interactShape->mFlags |= 128;
    mHandleBody->update();
    mHandleBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mHandleBody, 3);
}

void MojSwitchPull::enterReverse()
{

}

void MojSwitchPull::calc()
{
    sead::Vector3f handlePosition;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    getHandlePosition(&handlePosition);
    f32 x6 = handlePosition.y + 0.5f;
    f32 x7 = handlePosition.z + -0.4f;
    CollisionShape* interactShape = mInteractShape;
    interactShape->mPosition.x = handlePosition.x;
    interactShape->mPosition.y = x6;
    interactShape->mPosition.z = x7;
    updateModel();
    mBaseBody->update();
    mHandleBody->update();
    mShadow->setPosition(&mPosition);
}

void MojSwitchPull::executeEnd()
{

}

void MojSwitchPull::executeMove()
{
    f32 x;
    setPullSpeed(0.008f);
    moveForward();
    if (isNearEnd() && mFlagNums[0] != 0) {
        sPlayerMgr->stopPullAnim();
        if (!mIsEndSoundPlayed) {
            playSE(sead::SafeString("SE_SwitchPull_PULL_END"), NULL);
            mIsEndSoundPlayed = true;
        }
        setFlag(0, true);
    }
    if (mHandlePosition.x != mEndPosition.x || mHandlePosition.z != mEndPosition.z) {
        playSE2(sead::SafeString("SE_SwitchPull_PULL"), NULL);
        return;
    }
    mStateMachine.change(cState_End);
}

void MojSwitchPull::executeWait()
{
    if (PullSwitchBase::isPullStarting() && isHeldByPlayer()) mStateMachine.change(cState_Move);
}

MojSwitchPull::MojSwitchPull(ActorParam* param)
    : PullSwitchBase(param), mShadow(createShadow(0)), mHandleShadow(createShadow(1))
{
    AnimRequest animRequest;
    f32 x;
    mModel = NULL;
    mAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mBaseBody = NULL;
    mHandleBody = NULL;
    mBaseShape = NULL;
    mIsEndSoundPlayed = false;
    mModel = createModel(0, 0, 0, true, 0, 0);
    Animator* p = new Animator(1, sEmptyString, 1);
    mAnimator = p;
    (p)->loadResource_00169688(0, sMojSwitchPullAnimNames[0], mProfile->mModelResources[0]);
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
    createBodies();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojSwitchPull::enterWait, &MojSwitchPull::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &MojSwitchPull::enterMove, &MojSwitchPull::executeMove, NULL);
    mStateMachine.registerState(cState_Reverse, "cState_Reverse", &MojSwitchPull::enterReverse, &MojSwitchPull::executeReverse, NULL);
    mStateMachine.registerState(cState_End, "cState_End", NULL, &MojSwitchPull::executeEnd, NULL);
    mStateMachine.change(cState_Wait);
    setup(0, mPosition.x, mPosition.y, mPosition.z, 1.0f, 0.008f);
    mShadow->setPosition(&mPosition);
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
    updateModel();
}

MojSwitchPull::~MojSwitchPull()
{

}

void PullSwitchBase::getHandleOffset(sead::Vector3f* out)
{
    out->setSub(mHandlePosition, mHandleStartPosition);
}

// At most four frames of its present speed are left.
bool PullSwitchBase::isNearEnd()
{
    s32 result;
    f32 handleX = mHandlePosition.x;
    f32 endX = mEndPosition.x;
    if (handleX != endX || mHandlePosition.z != mEndPosition.z) {
        f32 x3 = endX - handleX;
        f32 speedX = mVelocity.x;
        if (!(x3 > 0.0f)) x3 = -x3;
        if (!(speedX > 0.0f)) speedX = -speedX;
        if (x3 <= speedX * 4.0f) {
            f32 distanceZ = mEndPosition.z - mHandlePosition.z;
            f32 speedZ = mVelocity.z;
            if (!(distanceZ > 0.0f)) distanceZ = -distanceZ;
            if (!(speedZ > 0.0f)) speedZ = -speedZ;
            if (distanceZ <= speedZ * 4.0f) {
                result = 1;
                return result;
            }
        }
    }
    result = 0;
    return result;
}
