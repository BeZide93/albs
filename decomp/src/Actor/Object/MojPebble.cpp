#include "Actor/Object/MojPebble.hpp"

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
#include "Math/MakeMatrixY.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojPebble::enterWait()
{
    playAnim(0, 0.0f, 1.0f);
}

void MojPebble::playAnim(s32 anim, f32 frame, f32 speed)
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
    if (tracks->mFrame != frame) {
        tracks->mFrame = frame;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = speed;
}

void MojPebble::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    Animator* animator = mAnimator;
    if (!animator) return;
    animator->update();
    mAnimator->apply(mModel, 0);
}

void MojPebble::executeWait()
{

}

MojPebble::MojPebble(ActorParam* param)
    : Actor(param), mShape(createShape(0))
{
    s32 b48[1];
    s32 b28;
    s32 v27;
    s32 v28;
    Animator* p2;
    mModel = NULL;
    mAnimator = NULL;
    mStateMachine.mOwner = NULL;
    field<s32>(b48, 0x0) = 0;
    mModel = createModel(1, 0, 0, true, 0, field<s32>(b48, 0x0));
    p2 = new Animator(1, sEmptyString, 1);
    mAnimator = p2;
    (p2)->loadResource(0, sMojPebbleLightMaterialAnimNames[0], mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    mShape->mPosition = mPosition;
    mShape->update();
    CollisionShape* shape = mShape;
    field<u16>(b48, 0x0) = 0xA4;
    shape->mAttribute = 0xA4;
    mBody.mShape = mShape;
    b28 = mId;
    mBody.setOwner(&b28);
    mBody.mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(&mBody, 2);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 1;
    mStateMachine.initialize(this, 1);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojPebble::enterWait, &MojPebble::executeWait, NULL);
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<MojPebble>::Exit* exit = mStateMachine.mExit;
        s32 v14 = field<s32>(exit, state * 8);
        if (v14 == 0) {
            s32 v15 = field<s32>(exit, state * 8 + 0x4);
            if ((v15 & 1) == 0 || v15 == 0) goto LEC;
        }
        s32 v16 = field<s32>(exit, state * 8 + 0x4);
        s32 v17 = (s32)((u8*)mStateMachine.mOwner + (v16 >> 1));
        if ((v16 & 1) != 0) v14 = field<s32>(v14, field<s32>(v17, 0x0));
        ((void (*)(s32, s32))v14)(v17, 0);
    }
LEC:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 0;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s32 v20 = field<s32>(this, 0x420);
        vcall<void>(v20, 0x8);
        mStateMachine.mEvents->start((const char*)field<s32>(v20, 0x4));
    }
    s8 state3 = mStateMachine.mState;
    StateMachine<MojPebble>::Enter* enter = mStateMachine.mEnter;
    s32 v25 = field<s32>(enter, state3 * 8);
    if (v25 == 0) {
        s32 v26 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v26 & 1) == 0 || v26 == 0) goto L117;
    }
    v27 = field<s32>(enter, state3 * 8 + 0x4);
    v28 = (s32)((u8*)mStateMachine.mOwner + (v27 >> 1));
    if ((v27 & 1) != 0) v25 = field<s32>(v25, field<s32>(v28, 0x0));
    ((void (*)(s32))v25)(v28);
L117:;
    Animator* animator7 = mAnimator;
    if (animator7) {
        animator7->update();
        mAnimator->apply(mModel, 0);
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
}

MojPebble::~MojPebble()
{

}
