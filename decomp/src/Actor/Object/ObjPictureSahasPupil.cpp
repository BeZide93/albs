#include "Actor/Object/ObjPictureSahasPupil.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcMedium.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays18.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_007279A8;

void ObjPictureSahasPupil::executeDisplay()
{

}

void ObjPictureSahasPupil::executePutAway()
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L2C;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L2C;
        }
        mStateMachine.change(cState_Hide);
    }
L2C:;
    mModel->updateMatrix();
}

void ObjPictureSahasPupil::enterHide()
{
    mModel->setVisible(false);
}

void ObjPictureSahasPupil::enterMove()
{
    AnimRequest request(2, 0x37, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 0.0f;
    Actor* actor = sActorMgr->mTable.findById(mTargetId);
    s32 angle = data_007279A8;
    NpcMedium* npcMedium = sead::DynamicCast<NpcMedium>(actor);
    if (npcMedium) {
        mTargetPosition = npcMedium->mPosition;
        angle = npcMedium->mAngle;
        mTargetAngle = angle;
    }
}

void ObjPictureSahasPupil::enterDisplay()
{
    AnimTrack* tracks = mMaterialAnimator->mTracks;
    f32 endFrame = tracks->mEndFrame;
    if (tracks->mFrame != endFrame) {
        tracks->mFrame = endFrame;
        tracks->mIsFrameSet = true;
    }
}

void ObjPictureSahasPupil::enterPutAway()
{
    mAnimator->mTracks->mSpeed = 0.0f;
}

void ObjPictureSahasPupil::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void ObjPictureSahasPupil::executeHide()
{

}

void ObjPictureSahasPupil::executeMove()
{
    sead::Vector3f step;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f target;
    sead::Vector3f toTarget;
    s32 framesLeft = 0x2D - mStateMachine.mTimer;
    if (framesLeft <= 0) {
        framesLeft = 0;
        mStateMachine.change(cState_PutAway);
    }
    target = mTargetPosition;
    toTarget.setSub(target, mPosition);
    vector = toTarget;
    step.setMul(vector, 1.0f / (f32)(framesLeft <= 1 ? 1 : framesLeft));
    vector2 = step;
    mPosition.setAdd(mPosition, vector2);
    approachIn(&mAngle, mTargetAngle, framesLeft);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

ObjPictureSahasPupil::ObjPictureSahasPupil(ActorParam* param)
    : Actor(param)
{
    f32 x;
    ObjPictureSahasPupil* objPictureSahasPupil;
    mStateMachine.mOwner = NULL;
    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mTargetId = 0;
    mTargetPosition.x = 0.0f;
    mTargetPosition.y = 0.0f;
    mTargetPosition.z = 0.0f;
    mTargetAngle = 0;
    mIsMaterialAnimPlaying = false;
    mIsFloatEnd = false;
    if (mModel) {
        ModelResource* modelResources = mProfile->mModelResources[0];
        Animator* p = new Animator(3, sEmptyString, 1);
        void* p2 = p;
        s32 v3 = 0;
        if ((u32)(s32)p2 != (u32)v3) {
            p2 = modelResources;
            v3 = 0;
        }
        mAnimator = p;
        if ((u32)(s32)p2 != (u32)v3) {
            for (s32 i = 0; i < 3; i++) {
                mAnimator->loadResource_00169688(i, sObjPictureSahasPupilAnimNames[i], modelResources);
            }
            mAnimator->createBuffers(-1, -1, NULL);
            AnimRequest request(0, 0, false);
            mAnimator->play(&request);
            Animator* p3 = new Animator(1, sEmptyString, 1);
            void* p4 = p3;
            s32 v11 = 0;
            if ((u32)(s32)p4 != (u32)v11) {
                p4 = modelResources;
                v11 = 0;
            }
            mMaterialAnimator = p3;
            if ((u32)(s32)p4 != (u32)v11) {
                (p3)->loadResource(0, sObjPictureSahasPupilMaterialAnimNames[0], modelResources);
                mMaterialAnimator->createBuffers(-1, -1, NULL);
                AnimRequest request2(0, 0, false);
                mMaterialAnimator->play(&request2);
                mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
                mEventPlayer.mStateNum = 5;
                mStateMachine.initialize(this, 5);
                mStateMachine.registerState(cState_Display, "cState_Display", &ObjPictureSahasPupil::enterDisplay, &ObjPictureSahasPupil::executeDisplay, NULL);
                mStateMachine.registerState(cState_Hide, "cState_Hide", &ObjPictureSahasPupil::enterHide, &ObjPictureSahasPupil::executeHide, NULL);
                mStateMachine.registerState(cState_Float, "cState_Float", &ObjPictureSahasPupil::enterFloat, &ObjPictureSahasPupil::executeFloat, NULL);
                mStateMachine.registerState(cState_Move, "cState_Move", &ObjPictureSahasPupil::enterMove, &ObjPictureSahasPupil::executeMove, NULL);
                mStateMachine.registerState(cState_PutAway, "cState_PutAway", &ObjPictureSahasPupil::enterPutAway, &ObjPictureSahasPupil::executePutAway, NULL);
                mFlags |= 2;
                if ((u16)param->mArgs[1] == 0) {
                    mStateMachine.change(cState_Display);
                } else {
                    mStateMachine.change(cState_Hide);
                }
                ActorModel* model = mModel;
                model->mFlags |= 0x40000000;
                makeMatrixY(&model->mMatrix, mAngle, &mPosition);
                ActorModel* model2 = mModel;
                model2->mFlags |= 0x40000000;
                copyMatrix(&mMatrix, &model2->mMatrix);
                mMaterialAnimator->apply(mModel, 0);
                mAnimator->apply(mModel, 0);
                mModel->updateMatrix();
            } else {
                mIsDead = true;
            }
            objPictureSahasPupil = this;
            return;
        }
    }
    objPictureSahasPupil = this;
    mIsDead = true;
}

ObjPictureSahasPupil::~ObjPictureSahasPupil()
{

}
