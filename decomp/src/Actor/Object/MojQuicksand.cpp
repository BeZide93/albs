#include "Actor/Object/MojQuicksand.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapLoruleCastle.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionModelTransform.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojQuicksand::postCalc(s32 result)
{
    updateModel();
    Actor::postCalc(result);
}

void MojQuicksand::updateModel()
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    Animator* waitMaterialAnimator = mWaitMaterialAnimator;
    if (waitMaterialAnimator) {
        waitMaterialAnimator->update();
        mWaitMaterialAnimator->apply(mModel, 0);
    }
    Animator* startMaterialAnimator = mStartMaterialAnimator;
    if (startMaterialAnimator) {
        startMaterialAnimator->update();
        mStartMaterialAnimator->apply(mModel, 0);
    }
    mModel->updateMatrix();
}

void MojQuicksand::enterPreAppear()
{
    mAppearDelay.mDuration = 0xB4;
    mAppearDelay.mRate = 0.0055555557f;
    mAppearDelay.mTime = 0;
    CollisionBody* collisionBody = mCollisionBody;
    if (collisionBody) collisionBody->mIsEnabled = false;
}

bool MojQuicksand::isInRange()
{
    s32 inRange = Actor::isInRange();
    ActorModel* model = mModel;
    if (model) model->setVisible(inRange != 0 && mIsShown ? 1 : 0);
    return inRange;
}

void MojQuicksand::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

MojQuicksand::MojQuicksand(ActorParam* param)
    : Actor(param)
{
    s32 bf0[47];
    s32 v31;
    void* p6;
    s32 v34;
    s32 v35;
    mModel = NULL;
    mAnimator = NULL;
    mWaitMaterialAnimator = NULL;
    mStartMaterialAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mAppearDelay.mDuration = 0xFFFF;
    mAppearDelay.mRate = 0.000015259022f;
    mAppearDelay.mTime = 0;
    mIsShown = true;
    mCollisionBody = NULL;
    field<s32>(bf0, 0x0) = 1;
    field<s32>(bf0, 0x4) = 0;
    field<s32>(bf0, 0x8) = 0;
    ActorModel* actorModel = createModel(1, 0, 0, field<s32>(bf0, 0x0), field<s32>(bf0, 0x4), field<s32>(bf0, 0x8));
    mModel = actorModel;
    actorModel->setPriority(0x24);
    mAnimator = new Animator(1, sEmptyString, 1);
    s32 actorId = getActorId();
    if (actorId != cActorId_MojQuicksand) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MojQuicksandF3S) {
            s32 actorId3 = getActorId();
            if (actorId3 == cActorId_MojQuicksandBoss) {
                ModelResource* modelResources = mProfile->mModelResources[0];
                field<s32>(bf0, 0xC) = (s32)"QuicksandBoss";
                mAnimator->loadResource_00169688(0, "QuicksandBoss", modelResources);
            }
        } else {
            ModelResource* modelResources2 = mProfile->mModelResources[0];
            field<s32>(bf0, 0xC) = (s32)"QuicksandF3S";
            mAnimator->loadResource_00169688(0, "QuicksandF3S", modelResources2);
        }
    } else {
        ModelResource* modelResources3 = mProfile->mModelResources[0];
        field<s32>(bf0, 0xC) = (s32)"Quicksand";
        mAnimator->loadResource_00169688(0, "Quicksand", modelResources3);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    s32 actorId4 = getActorId();
    if (actorId4 != cActorId_MojQuicksandBoss) {
        mWaitMaterialAnimator = new Animator(1, sEmptyString, 1);
        mWaitMaterialAnimator->loadResource(0, "Wait", mProfile->mModelResources[0]);
        mWaitMaterialAnimator->createBuffers(-1, -1, NULL);
        new ((void*)((s32)bf0 + 0x60)) AnimRequest(0, 0xA, false);
        mWaitMaterialAnimator->play((AnimRequest*)((s32)bf0 + 0x60));
        mStartMaterialAnimator = new Animator(1, sEmptyString, 1);
        ModelResource* modelResources4 = mProfile->mModelResources[0];
        field<s32>(bf0, 0xC) = (s32)"Start";
        mStartMaterialAnimator->loadResource(0, "Start", modelResources4);
        mStartMaterialAnimator->createBuffers(-1, -1, NULL);
    } else {
        mStartMaterialAnimator = new Animator(1, sEmptyString, 1);
        mStartMaterialAnimator->loadResource(0, "QuicksandBoss", mProfile->mModelResources[0]);
        mStartMaterialAnimator->createBuffers(-1, -1, NULL);
    }
    s32 actorId5 = getActorId();
    if (actorId5 != cActorId_MojQuicksandBoss) {
        CollisionBody* p5 = new CollisionBody();
        mCollisionBody = p5;
        if (p5) {
            field<u16>(p5, 0x2C) = (u16)mRoom;
            field<s32>(bf0, 0x4) = (s32)bf0 + 0xC;
            field<s32>(bf0, 0x8) = 64;
            field<u8>(bf0, 0x4B) = 0;
            field<u8>(bf0, 0xC) = 0;
            field<s32>(bf0, 0x0) = (s32)data_006F5C98;
            s32 actorId6 = getActorId();
            if (actorId6 != cActorId_MojQuicksand) {
                s32 actorId7 = getActorId();
                if (actorId7 != cActorId_MojQuicksandF3S) goto L14A;
                new ((void*)((s32)bf0 + 0x68)) sead::SafeString("Actor/QuicksandF3S.kcl");
                v31 = (s32)bf0 + 0x68;
                p6 = (void*)field<s32>(bf0, 0x4);
                ((void (*)(s32))data_006F5990)(v31);
                v34 = sead::SafeString::calcLength((const char*)field<s32>(bf0, 0x6C));
                v35 = field<s32>(bf0, 0x8);
                if (v35 > v34) goto L141;
            } else {
                new ((void*)((s32)bf0 + 0x68)) sead::SafeString("Actor/Quicksand.kcl");
                v31 = (s32)bf0 + 0x68;
                p6 = (void*)field<s32>(bf0, 0x4);
                ((void (*)(s32))data_006F5990)(v31);
                v34 = sead::SafeString::calcLength((const char*)field<s32>(bf0, 0x6C));
                v35 = field<s32>(bf0, 0x8);
                if (v35 > v34) goto L141;
            }
            v34 = v35 - 1;
        L141:;
            ((void (*)(s32))field<s32>(field<s32>(bf0, 0x68), 0x8))(v31);
            memcpy(p6, (void*)field<s32>(bf0, 0x6C), v34);
            field<u8>(p6, v34) = 0;
        L14A:;
            mCollisionBody->loadModel(*(sead::SafeString*)bf0);
            field<f32>(bf0, 0x60) = 1.0f;
            field<f32>(bf0, 0x64) = 0.0f;
            field<f32>(bf0, 0x68) = 0.0f;
            field<f32>(bf0, 0x6C) = 0.0f;
            field<f32>(bf0, 0x70) = 1.0f;
            field<f32>(bf0, 0x74) = 0.0f;
            field<f32>(bf0, 0x78) = 0.0f;
            field<f32>(bf0, 0x7C) = 0.0f;
            field<f32>(bf0, 0x80) = 1.0f;
            mCollisionBody->mModel->setRotation((sead::Matrix33f*)((s32)bf0 + 0x60));
            mCollisionBody->mModel->setPosition(&mPosition);
            mCollisionBody->mModel->setScale(&param->mScale);
            field<s32>(bf0, 0x4C) = mId;
            mCollisionBody->setOwner((s32*)((s32)bf0 + 0x4C));
            mCollisionBody->mRoom = (u16)mRoom;
            mCollisionBody->update();
            sCollisionMgr->addBody(mCollisionBody, 3);
        }
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &MojQuicksand::enterHide, &MojQuicksand::executeHide, NULL);
    mStateMachine.registerState(cState_PreAppear, "cState_PreAppear", &MojQuicksand::enterPreAppear, &MojQuicksand::executePreAppear, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MojQuicksand::enterAppear, &MojQuicksand::executeAppear, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojQuicksand::enterWait, &MojQuicksand::executeWait, NULL);
    if (mFlagNums[0] != 0 && !isFlagOn(0)) {
        mStateMachine.change(cState_Hide);
    } else {
        mStateMachine.change(cState_Wait);
    }
    updateModel();
}

MojQuicksand::~MojQuicksand()
{

}
