#include "Actor/Object/ObjTriForce.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/Event.hpp"
#include "Field/Course.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

s32 ObjTriForce::startAction(ActionInfo* info)
{
    mIsTouched = true;
    return getAction(info);
}

void ObjTriForce::onEventCalc(Event* event)
{
    s32 location[3];
    if (mIsTouched) {
        ((StageLocation*)location)->mCourse = cCourse_Demo;
        ((StageLocation*)location)->mStage = 8;
        ((StageLocation*)location)->mEntrance = 0;
        ((StageLocation*)location)->mHasEntrance = true;
        if (sStageMgr->requestChange(((StageLocation*)location), cFaderKind_Loading, false)) mIsTouched = false;
    }
}

void ObjTriForce::enterWait()
{
    playAnim(0);
}

void ObjTriForce::playAnim(s32 anim)
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = anim;
    request.mBlendFrames = 0xA;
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

void ObjTriForce::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    Animator* subAnimator = mSubAnimator;
    if (subAnimator) {
        subAnimator->update();
        mSubAnimator->apply(mModel, 0);
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
}

void ObjTriForce::executeWait()
{

}

ObjTriForce::ObjTriForce(ActorParam* param)
    : InteractActor(param), mShadow(createShadow(0)), mShape(createShape(1))
{
    s32 args[2];
    s32 ownerId;
    f32 x;
    s32 v22;
    s32 v23;
    f32 y;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mSubAnimator = NULL;
    mIsTouched = false;
    mPosition.y += 1.0f;
    field<s32>(args, 0x0) = 1;
    mModel = createModel(1, 0, 0, field<s32>(args, 0x0), 0, 0);
    Animator* animator = createAnimator(1, true);
    mAnimator = animator;
    animator->loadResource_00169688(0, sObjTriForceAnimNames[0], mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 1;
    mStateMachine.initialize(this, 1);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjTriForce::enterWait, &ObjTriForce::executeWait, NULL);
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<ObjTriForce>::Exit* exit = mStateMachine.mExit;
        s32 v9 = field<s32>(exit, state * 8);
        if (v9 == 0) {
            s32 v10 = field<s32>(exit, state * 8 + 0x4);
            if ((v10 & 1) == 0 || v10 == 0) goto LCF;
        }
        s32 v11 = field<s32>(exit, state * 8 + 0x4);
        s32 v12 = (s32)((u8*)mStateMachine.mOwner + (v11 >> 1));
        if ((v11 & 1) != 0) v9 = field<s32>(v9, field<s32>(v12, 0x0));
        ((void (*)(s32, s32))v9)(v12, 0);
    }
LCF:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 0;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s32 v15 = field<s32>(this, 0x484);
        vcall<void>(v15, 0x8);
        mStateMachine.mEvents->start((const char*)field<s32>(v15, 0x4));
    }
    s8 state3 = mStateMachine.mState;
    StateMachine<ObjTriForce>::Enter* enter = mStateMachine.mEnter;
    s32 v20 = field<s32>(enter, state3 * 8);
    if (v20 == 0) {
        s32 v21 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v21 & 1) == 0 || v21 == 0) goto LF9;
    }
    v22 = field<s32>(enter, state3 * 8 + 0x4);
    v23 = (s32)((u8*)mStateMachine.mOwner + (v22 >> 1));
    if ((v22 & 1) != 0) v20 = field<s32>(v20, field<s32>(v23, 0x0));
    ((void (*)(s32))v20)(v23);
LF9:;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
    createInteractShape(0);
    registerInteractCollider();
    CollisionShape* interactShape = mInteractShape;
    field<f32>(interactShape, 0x58) = 2.5f;
    field<f32>(interactShape, 0x5C) = 2.0f;
    field<f32>(interactShape, 0x60) = 2.0f;
    f32 shapeZ = mPosition.z + 1.2f;
    sead::Vector3f* vector3f = &mInteractShape->mPosition;
    copy<2>(vector3f, &mPosition);
    vector3f->z = shapeZ;
    interactShape->update();
    s32 v38 = (s32)((u8*)mShape + 0x58);
    field<f32>(v38, 0x0) = 2.0f;
    field<f32>(v38, 0x4) = 2.0f;
    field<f32>(v38, 0x8) = 0.8f;
    CollisionShape* shape = mShape;
    f32 x62 = mPosition.x;
    y = mPosition.y;
    shape->mPosition.z = mPosition.z;
    shape->mPosition.x = x62;
    shape->mPosition.y = y;
    mShape->update();
    CollisionShape* shape2 = mShape;
    field<u16>(args, 0x0) = 0xA4;
    shape2->mAttribute = 0xA4;
    mBody.mShape = mShape;
    ownerId = mId;
    mBody.setOwner(&ownerId);
    mBody.mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(&mBody, 2);
    registerEventReceiver();
}

ObjTriForce::~ObjTriForce()
{

}

s32 ObjTriForce::getAction(ActionInfo* info)
{
    return 0x11;
}
