#include "Actor/Enemy/EnemyRopaJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool EnemyRopaJointCallback::onJoint(H3dSkeletonState* skeleton, s32 joint)
{
    sead::Matrix34f matrix;
    sead::Matrix34f tiltMatrix;
    sead::Quatf tiltRotation;
    sead::Vector3f axis;
    f32 x;
    s32 joint2 = mJoint;
    if (joint2 != joint || mTilt == 0) return false;
    nn::math::MTX34Copy(&matrix, &mModel->mSkeletonState->mMatrices[joint2]);
    s32 tiltDirection = mTiltDirection;
    f32* p = &sSinCosTable[((u32)tiltDirection >> 0x18) * 4];
    f32 p2 = *p;
    f32 p3 = p[1];
    axis.x = p[2] + p[3] * ((f32)(u32)(tiltDirection & 0xFFFFFF) * 5.9604645e-8f);
    axis.y = 0.0f;
    axis.z = -(p2 + p3 * ((f32)(u32)(tiltDirection & 0xFFFFFF) * 5.9604645e-8f));
    makeQuat(&tiltRotation, &axis, mTilt);
    makeRotation(&tiltMatrix, &tiltRotation);
    s32 tilt = mTilt;
    f32* p4 = &sSinCosTable[((u32)tilt >> 0x18) * 4];
    f32 p42 = *p4;
    f32 p43 = p4[1];
    s32 tiltDirection2 = mTiltDirection;
    f32* p5 = &sSinCosTable[((u32)tiltDirection2 >> 0x18) * 4];
    f32 p52 = p5[3];
    f32 p53 = p5[2];
    tiltMatrix.m[0][3] = (p42 + p43 * ((f32)(u32)(tilt & 0xFFFFFF) * 5.9604645e-8f)) * (*p5 + p5[1] * ((f32)(u32)(tiltDirection2 & 0xFFFFFF) * 5.9604645e-8f)) * 0.367f;
    tiltMatrix.m[1][3] = 0.0f;
    tiltMatrix.m[2][3] = (p42 + p43 * ((f32)(u32)(tilt & 0xFFFFFF) * 5.9604645e-8f)) * (p53 + p52 * ((f32)(u32)(tiltDirection2 & 0xFFFFFF) * 5.9604645e-8f)) * 0.367f;
    multiplyMatrix(&matrix, &matrix, &tiltMatrix);
    s32 joint3 = mJoint;
    copyMatrix(&mModel->mSkeletonState->mMatrices[joint3], &matrix);
    return true;
}
