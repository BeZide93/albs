#include "Actor/Object/MojQuicksandFlow.hpp"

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
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionModelTransform.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Resource/ModelResource.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojQuicksand_::postCalc(s32 result)
{
    updateModel();
    Actor::postCalc(result);
}

void MojQuicksand_::enterHide()
{
    mModel->setVisible(false);
    CollisionBody* collisionBody = mCollisionBody;
    mIsShown = false;
    if (collisionBody) collisionBody->mIsEnabled = false;
}

void MojQuicksand_::enterWait()
{
    if (mAnimator) {
        AnimRequest request(0, 0xA, false);
        if (mAnimator->playIfChanged(&request)) {
            AnimTrack* tracks = mAnimator->mTracks;
            f32 endFrame = tracks->mEndFrame;
            if (tracks->mFrame != endFrame) {
                tracks->mFrame = endFrame;
                tracks->mIsFrameSet = true;
            }
        }
    }
    CollisionBody* collisionBody = mCollisionBody;
    if (collisionBody) collisionBody->mIsEnabled = true;
    mIsShown = true;
}

void MojQuicksand_::enterAppear()
{
    Animator* animator = mAnimator;
    mIsShown = true;
    if (animator) {
        AnimRequest request(0, 0xA, false);
        mAnimator->play(&request);
        mAnimator->mTracks->mSpeed = 1.0f;
    }
    CollisionBody* collisionBody = mCollisionBody;
    if (collisionBody) collisionBody->mIsEnabled = true;
}

void MojQuicksand_::updateModel()
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    if (!mIsShown) return;
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    Animator* waitAnimator = mWaitAnimator;
    if (waitAnimator) {
        waitAnimator->update();
        mWaitAnimator->apply(mModel, 0);
    }
    mModel->updateMatrix();
}

bool MojQuicksand_::isInRange()
{
    s32 inRange = Actor::isInRange();
    ActorModel* model = mModel;
    if (model) model->setVisible(inRange != 0 && mIsShown ? 1 : 0);
    return inRange;
}

void MojQuicksand_::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void MojQuicksand_::executeHide()
{
    if (isFlagOn(0) && !isFlagOn(1)) mStateMachine.change(cState_Appear);
}

void MojQuicksand_::executeWait()
{

}

MojQuicksand_::MojQuicksand_(ActorParam* param)
    : Actor(param)
{
    s32 ownerId;
    sead::Matrix33f rotation;
    s32 path[19];
    CollisionBody* body;
    s32 length;
    s32 pathMax;
    mModel = NULL;
    mAnimator = NULL;
    mWaitAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    mIsShown = true;
    mCollisionBody = NULL;
    ActorModel* actorModel = createModel(1, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->setPriority(0x24);
    s32 actorId = getActorId();
    if (actorId != cActorId_MojQuicksandFall) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MojQuicksandFlow) {
            s32 actorId3 = getActorId();
            if (actorId3 == cActorId_MojQuicksandF3W) {
                mWaitAnimator = new Animator(1, sEmptyString, 1);
                ModelResource* modelResources = mProfile->mModelResources[0];
                new (&((sead::FixedSafeString<64>*)path)->mStringTop) sead::SafeString("Wait");
                mWaitAnimator->loadResource(0, "Wait", modelResources);
                mWaitAnimator->createBuffers(-1, -1, NULL);
                AnimRequest animRequest(0, 0xA, false);
                mWaitAnimator->play(&animRequest);
            }
        } else {
            mAnimator = new Animator(1, sEmptyString, 1);
            mAnimator->loadResource_00169688(0, "QuicksandFlow", mProfile->mModelResources[0]);
            mAnimator->createBuffers(-1, -1, NULL);
            mWaitAnimator = new Animator(1, sEmptyString, 1);
            ModelResource* modelResources2 = mProfile->mModelResources[0];
            new (&((sead::FixedSafeString<64>*)path)->mStringTop) sead::SafeString("WaitFlow");
            mWaitAnimator->loadResource(0, "WaitFlow", modelResources2);
            mWaitAnimator->createBuffers(-1, -1, NULL);
            AnimRequest animRequest(0, 0xA, false);
            mWaitAnimator->play(&animRequest);
        }
    } else {
        mWaitAnimator = new Animator(1, sEmptyString, 1);
        mWaitAnimator->loadResource(0, "WaitFall", mProfile->mModelResources[0]);
        mWaitAnimator->createBuffers(-1, -1, NULL);
        AnimRequest animRequest(0, 0xA, false);
        mWaitAnimator->play(&animRequest);
    }
    s32 actorId4 = getActorId();
    if (actorId4 != cActorId_MojQuicksandFall) {
        s32 actorId5 = getActorId();
        if (actorId5 != cActorId_MojQuicksandF3W) goto L167;
    }
    body = new CollisionBody();
    mCollisionBody = body;
    if (body) {
        new (((sead::FixedSafeString<64>*)path)) sead::FixedSafeString<64>();
        s32 actorId6 = getActorId();
        const char* stringTop = ((sead::FixedSafeString<64>*)path)->mStringTop;
        s32 v31 = actorId6;
        s32 v32 = cActorId_MojQuicksandFall;
        s32 fileName = (s32)(v31 == v32 ? (void*)"Actor/QuicksandFall.kcl" : (void*)"Actor/QuicksandF3W.kcl");
        if (v31 != v32) {
            length = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)fileName))->calcLength();
            pathMax = ((sead::FixedSafeString<64>*)path)->mBufferSize;
            if (pathMax > length) goto L135;
        } else {
            length = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)fileName))->calcLength();
            pathMax = ((sead::FixedSafeString<64>*)path)->mBufferSize;
            if (pathMax > length) goto L135;
        }
        length = pathMax - 1;
    L135:;
        memcpy((void*)stringTop, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)fileName))->cstr(), length);
        ((char*)stringTop)[length] = 0;
        mCollisionBody->loadModel((*(sead::FixedSafeString<64>*)path));
        rotation.m[0][0] = 1.0f;
        rotation.m[0][1] = 0.0f;
        rotation.m[0][2] = 0.0f;
        rotation.m[1][0] = 0.0f;
        rotation.m[1][1] = 1.0f;
        rotation.m[1][2] = 0.0f;
        rotation.m[2][0] = 0.0f;
        rotation.m[2][1] = 0.0f;
        rotation.m[2][2] = 1.0f;
        mCollisionBody->mModel->setRotation(&rotation);
        mCollisionBody->mModel->setPosition(&mPosition);
        mCollisionBody->mModel->setScale(&param->mScale);
        ownerId = mId;
        mCollisionBody->setOwner(&ownerId);
        mCollisionBody->mRoom = (u16)mRoom;
        mCollisionBody->update();
        sCollisionMgr->addBody(mCollisionBody, 3);
    }
L167:;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &MojQuicksand_::enterHide, &MojQuicksand_::executeHide, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MojQuicksand_::enterAppear, &MojQuicksand_::executeAppear, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojQuicksand_::enterWait, &MojQuicksand_::executeWait, NULL);
    s32 actorId7 = getActorId();
    if (actorId7 != cActorId_MojQuicksandF3W && mFlagNums[0] != 0 && !isFlagOn(0)) {
        mStateMachine.change(cState_Hide);
    } else {
        mStateMachine.change(cState_Wait);
    }
    updateModel();
}

MojQuicksand_::~MojQuicksand_()
{

}
