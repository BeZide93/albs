#include "Actor/Object/ObjBowOfLight.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcZelda.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void ObjBowOfLight::enterWait()
{
    mModel->setVisible(false);
}

void ObjBowOfLight::enterAppear()
{
    ActorMgr* actorMgr = sActorMgr;
    ActorBase** slot = actorMgr->findNextActor(cActorId_ObjPictureZelda, actorMgr->mTable.mActors);
    ActorBase* picture = *slot;
    if (picture) {
        mPictureAngleX = picture->mStartAngleX;
        mPictureAngleY = (*slot)->mStartAngleY;
        mPictureAngleZ = (*slot)->mStartAngleZ;
    }
    mModel->setVisible(true);
    mAppearTimer = 0;
}

void ObjBowOfLight::calc()
{
    sead::Vector3f vector2;
    s32 b34[3];
    sead::Vector3f vector;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    vector.setMul(sead::Vector3f::ones, 0.5f);
    vector2 = vector;
    s32 v6 = mPictureAngleX + sObjBowOfLightAngleOffset[0];
    s32 v7 = mPictureAngleY + sObjBowOfLightAngleOffset[1];
    b34[2] = mPictureAngleZ + sObjBowOfLightAngleOffset[2];
    b34[0] = v6;
    b34[1] = v7;
    makeMatrixXYZ(&model->mMatrix, &vector2, (s32*)b34, &mPosition);
    mModel->updateMatrix();
}

void ObjBowOfLight::executeWait()
{

}

ObjBowOfLight::ObjBowOfLight(ActorParam* param)
    : Actor(param)
{
    sead::Vector3f vector;
    mModelResource = NULL;
    mModel = NULL;
    mStateMachine.mOwner = NULL;
    mAppearTimer = 0;
    mPictureAngleX = 0;
    mPictureAngleY = 0;
    mPictureAngleZ = 0;
    mModelResource = mProfile->mModelResources[0];
    mModel = createModel(0, 0, 0, true, 0, 0);
    vector = mPosition;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &vector);
    mModel->updateMatrix();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjBowOfLight::enterWait, &ObjBowOfLight::executeWait, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &ObjBowOfLight::enterAppear, &ObjBowOfLight::executeAppear, NULL);
    mStateMachine.change(cState_Wait);
    mFlags |= 2;
    mModel->setVisible(false);
}

ObjBowOfLight::~ObjBowOfLight()
{

}

void makeMatrixXYZ(sead::Matrix34f* out, sead::Vector3f* scale, s32* angles, sead::Vector3f* position)
{
    f32 sinCosValues[9];
    f32 x;
    sinCos(&sinCosValues[6], (f32*)sinCosValues, *angles);
    sinCos(&sinCosValues[7], &sinCosValues[1], angles[1]);
    sinCos(&sinCosValues[8], &sinCosValues[2], angles[2]);
    f32 sinCosValues2 = sinCosValues[0];
    f32 x13 = scale->x;
    f32 scaleY = scale->y;
    f32 scaleZ = scale->z;
    f32 sinCosValues3 = sinCosValues[6];
    f32 sinY = sinCosValues[7];
    f32 sinZ = sinCosValues[8];
    f32 cosY = sinCosValues[1];
    f32 cosZ = sinCosValues[2];
    out->m[0][0] = cosY * cosZ * x13;
    out->m[1][0] = cosY * sinZ * x13;
    out->m[2][0] = -(x13 * sinY);
    out->m[0][1] = scaleY * (sinCosValues3 * sinY * cosZ - sinCosValues2 * sinZ);
    out->m[1][1] = scaleY * (sinCosValues2 * cosZ + sinCosValues3 * sinY * sinZ);
    out->m[2][1] = sinCosValues3 * cosY * scaleY;
    out->m[0][2] = (sinCosValues3 * sinZ + sinCosValues2 * cosZ * sinY) * scaleZ;
    out->m[1][2] = (sinY * (sinCosValues2 * sinZ) - sinCosValues3 * cosZ) * scaleZ;
    out->m[2][2] = sinCosValues2 * cosY * scaleZ;
    out->m[0][3] = position->x;
    out->m[1][3] = position->y;
    out->m[2][3] = position->z;
}
