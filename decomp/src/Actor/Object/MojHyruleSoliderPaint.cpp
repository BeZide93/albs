#include "Actor/Object/MojHyruleSoliderPaint.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeFactory.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays16.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojHyruleSoliderPaint::executeAppear()
{

}

void MojHyruleSoliderPaint::executeDisappear()
{

}

void MojHyruleSoliderPaint::enterAppear()
{
    mCollisionBody.mIsEnabled = true;
}

void MojHyruleSoliderPaint::enterDisappear()
{
    mCollisionBody.mIsEnabled = false;
}

void MojHyruleSoliderPaint::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 time = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = time;
    if (events) events->update(true, (f32)(u32)time);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mStartAngleX, mAngle, &mPosition);
    mModel->updateMatrix();
    ActorModel* model2 = mModel;
    if ((u8)mStateMachine.mState != cState_Appear) {
        model2->setVisible(false);
        return;
    }
    model2->setVisible(true);
    updateShape();
}

void MojHyruleSoliderPaint::updateShape()
{
    sead::Vector3f position;
    sead::Matrix33f rotation;
    f32 x;
    makeRotationZXY((sead::Matrix33f*)((u8*)mShape + 0x64), mStartAngleX, mAngle, 0);
    s32 size = (s32)((u8*)mShape + 0x58);
    field<f32>(size, 0x0) = 1.6f;
    field<f32>(size, 0x4) = 1.0f;
    field<f32>(size, 0x8) = 1.0f;
    position.x = 0.0f;
    position.y = 0.8f;
    position.z = -0.1f;
    makeRotationXY(&rotation, mStartAngleX, mAngle);
    transformVector(&position, &rotation, &position);
    position.setAdd(position, mPosition);
    CollisionShape* shape = mShape;
    shape->mPosition = position;
    mShape->update();
}

MojHyruleSoliderPaint::MojHyruleSoliderPaint(ActorParam* param)
    : Actor(param)
{
    s32 b20b0;
    s32 ownerId;
    AnimRequest request;
    s32 v22;
    s32 v23;
    Animator* animator_;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mShape = NULL;
    mAnimator = NULL;
    mLastFrame = 0;
    mModel = createModel(1, 0, 0, true, 0, 0);
    animator_ = new Animator(1, sEmptyString, 1);
    mAnimator = animator_;
    (animator_)->loadResource(0, sMojHyruleSoliderPaintMaterialAnimNames[0], mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNum = 1;
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 0.0f;
    mLastFrame = toInt(mAnimator->mTracks->mEndFrame);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MojHyruleSoliderPaint::enterAppear, &MojHyruleSoliderPaint::executeAppear, NULL);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &MojHyruleSoliderPaint::enterDisappear, &MojHyruleSoliderPaint::executeDisappear, NULL);
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<MojHyruleSoliderPaint>::Exit* exit = mStateMachine.mExit;
        s32 v9 = field<s32>(exit, state * 8);
        if (v9 == 0) {
            s32 v10 = field<s32>(exit, state * 8 + 0x4);
            if ((v10 & 1) == 0 || v10 == 0) goto L11F;
        }
        s32 v11 = field<s32>(exit, state * 8 + 0x4);
        s32 v12 = (s32)((u8*)mStateMachine.mOwner + (v11 >> 1));
        if ((v11 & 1) != 0) v9 = field<s32>(v9, field<s32>(v12, 0x0));
        ((void (*)(s32, s32))v9)(v12, 0);
    }
L11F:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 0;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s32 v15 = field<s32>(this, 0x418);
        vcall<void>(v15, 0x8);
        mStateMachine.mEvents->start((const char*)field<s32>(v15, 0x4));
    }
    s8 state3 = mStateMachine.mState;
    StateMachine<MojHyruleSoliderPaint>::Enter* enter = mStateMachine.mEnter;
    s32 v20 = field<s32>(enter, state3 * 8);
    if (v20 == 0) {
        s32 v21 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v21 & 1) == 0 || v21 == 0) goto L15D;
    }
    v22 = field<s32>(enter, state3 * 8 + 0x4);
    v23 = (s32)((u8*)mStateMachine.mOwner + (v22 >> 1));
    if ((v22 & 1) != 0) v20 = field<s32>(v20, field<s32>(v23, 0x0));
    ((void (*)(s32))v20)(v23);
L15D:;
    b20b0 = 8;
    CollisionShape* createdShape = createCollisionShape(&b20b0);
    CollisionShapeOrientedBox* box = sead::DynamicCast<CollisionShapeOrientedBox>(createdShape);
    mShape = box;
    field<u16>(&request, 0x0) = 0x224;
    box->mAttribute = 0x224;
    updateShape();
    mCollisionBody.mShape = mShape;
    ownerId = mId;
    mCollisionBody.setOwner(&ownerId);
    mCollisionBody.mRoom = (u16)mRoom;
    mCollisionBody.mIsEnabled = true;
    sCollisionMgr->addBody(&mCollisionBody, 0);
    s32 lastFrame = mLastFrame;
    s32 frame = param->mArgs[0];
    if (frame < 0) {
        frame = 0;
    } else if (lastFrame < frame) {
        frame = lastFrame;
    }
    AnimTrack* tracks = mAnimator->mTracks;
    f32 startFrame = (f32)frame;
    if (tracks->mFrame != startFrame) {
        tracks->mFrame = startFrame;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 0.0f;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mStartAngleX, mAngle, &mPosition);
    mModel->updateMatrix();
    ActorModel* model2 = mModel;
    if ((u8)mStateMachine.mState == cState_Appear) {
        model2->setVisible(true);
        updateShape();
    } else {
        model2->setVisible(false);
    }
}

MojHyruleSoliderPaint::~MojHyruleSoliderPaint()
{

}
