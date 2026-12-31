#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Npc/NpcMedium.hpp"
#include "Actor/Object/ObjPictureZelda.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Acos.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Resource/H3dHeader.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

void ObjPictureZelda::executeCarry()
{
    Actor* actor = sActorMgr->mTable.findById(mTargetId);
    NpcMedium* yuga = sead::DynamicCast<NpcMedium>(actor);
    if (!yuga) {
        mIsDead = true;
        return;
    }
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    s32 leftHandJoint = (s16)yuga->mLeftHandJoint;
    copyMatrix(&model->mMatrix, &yuga->mModel->mSkeletonState->mMatrices[leftHandJoint]);
    mModel->updateMatrix();
}

void ObjPictureZelda::executeFlash()
{

}

void ObjPictureZelda::executeFloat()
{
    s32 angle = mStateMachine.mTimer * sObjPictureZeldaFloatPhaseSpeed;
    f32* sinEntry = &sSinCosTable[((u32)angle >> 0x18) * 4];
    mPosition.y = mPosition.y + (*sinEntry + sinEntry[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * 0.005f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mTiltAngle, mAngle, &mPosition);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

void ObjPictureZelda::executeAppear()
{
    sead::Matrix33f newRotation;
    sead::Quatf to;
    sead::Matrix33f baseRotation;
    sead::Quatf from;
    sead::Quatf rotation;
    sead::Matrix33f handRotation;
    s32 isNegated;
    Actor* actor = sActorMgr->mTable.findById(mTargetId);
    Actor* yuga = actor;
    if (!sead::IsDerivedFrom<NpcMedium>(actor)) yuga = NULL;
    if (!yuga) return;
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer < 0x1E) {
        ActorModel* model4 = mModel;
        model4->mFlags |= 0x40000000;
        copyMatrix(&model4->mMatrix, &mBaseMatrix);
        mModel->updateMatrix();
        return;
    }
    f32 x = 1.0f;
    if (!mIsAttached) {
        x = ((f32)(s32)((s32)timer - 0x1E) - 0.0f) / 60.0f;
        if (x > 1.0f) x = 1.0f;
        if ((s32)((s32)timer - 0x1E) >= 0x50) mIsAttached = true;
    }
    ActorModel* model = mModel;
    f32 scale = 1.0f - x * 0.15f;
    model->mFlags |= 0x40000000;
    model->mScale.x = scale;
    model->mScale.y = scale;
    model->mScale.z = scale;
    if (!mIsAttached) {
        mPosition = mStartPosition;
        s16 handJoint = field<s16>(yuga, 0xA06);
        s32 handMatrix = field<s32>(field<s32>(field<s32>(yuga, 0x7A0), 0x24), 0x14) + handJoint * 0x30;
        f32 x3 = field<f32>(handMatrix, 0x1C);
        f32 x4 = field<f32>(handMatrix, 0x2C);
        chaseRate(&mPosition.x, field<f32>(handMatrix, 0xC), x, 0.01f, 3.40282347e38f);
        chaseRate(&mPosition.y, x3, x * x * (x * x), 0.001f, 3.40282347e38f);
        f32 x9 = 1.0f - x;
        f32 x10 = x9 * x9 * (x9 * x9);
        chaseRate(&mPosition.z, x4, 1.0f - x10 * x10, 0.01f, 3.40282347e38f);
        copyRotation(&baseRotation, &mBaseMatrix);
        s16 handJoint2 = field<s16>(yuga, 0xA06);
        copyRotation(&handRotation, (sead::Matrix34f*)(field<s32>(field<s32>(field<s32>(yuga, 0x7A0), 0x24), 0x14) + handJoint2 * 0x30));
        makeQuat(&from, &baseRotation);
        makeQuat(&to, &handRotation);
        f32 cosAngle = from.x * to.x + from.y * to.y + from.z * to.z + from.w * to.w;
        if (cosAngle > 1.0f) {
            cosAngle = 1.0f;
        } else if (cosAngle < -1.0f) {
            cosAngle = -1.0f;
        }
        if (cosAngle < 0.0f) {
            cosAngle = -cosAngle;
            isNegated = 1;
        } else {
            isNegated = 0;
        }
        f32 angle = acosF(cosAngle);
        f32 sinAngle = sinF(angle);
        f32 absSin = sinAngle;
        if (!(sinAngle > 0.0f)) absSin = -absSin;
        if (absSin >= 1.1920929e-7f) {
            f32 inverseSin = 1.0f / sinAngle;
            x9 = sinF(angle - x * angle) * inverseSin;
            x = sinF(x * angle) * inverseSin;
        }
        f32 x46 = to.x;
        f32 x47 = from.x * x9;
        if (isNegated != 0) x = -x;
        rotation.x = x47 + x * x46;
        rotation.y = from.y * x9 + x * to.y;
        rotation.z = from.z * x9 + x * to.z;
        rotation.w = from.w * x9 + x * to.w;
        makeMatrix(&newRotation, &rotation);
        ActorModel* model2 = mModel;
        model2->mFlags |= 0x40000000;
        makeMatrix(&model2->mMatrix, &newRotation, &mPosition);
    } else {
        ActorModel* model3 = mModel;
        model3->mFlags |= 0x40000000;
        s16 handJoint3 = field<s16>(yuga, 0xA06);
        copyMatrix(&model3->mMatrix, (sead::Matrix34f*)(field<s32>(field<s32>(field<s32>(yuga, 0x7A0), 0x24), 0x14) + handJoint3 * 0x30));
    }
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

void ObjPictureZelda::executeRevert()
{

}
