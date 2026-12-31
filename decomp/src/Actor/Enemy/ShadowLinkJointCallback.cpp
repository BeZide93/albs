#include "Actor/Enemy/ShadowLinkJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool ShadowLinkJointCallback::onJoint(H3dSkeletonState* skeletonState, s32 joint)
{
    sead::Vector3f newHandUp;
    sead::Vector3f handUp;
    sead::Vector3f up;
    sead::Vector3f newSide;
    sead::Vector3f handForward;
    sead::Vector3f turnedHeadMatrix;
    sead::Vector3f side;
    sead::Vector3f forward;
    sead::Matrix34f matrix;
    sead::Matrix34f headMatrix;
    f32 m;
    f32 x;
    s32 headJoint = mHeadJoint;
    if (headJoint == joint && mLookAngle != 0) {
        ActorModel* model = mOwner->mModel;
        nn::math::MTX34Copy(&headMatrix, &model->mSkeletonState->mMatrices[headJoint]);
        sinCos(&matrix.m[1][1], &matrix.m[1][2], mLookAngle);
        m = headMatrix.m[0][0];
        f32 m2 = headMatrix.m[1][0];
        f32 m3 = headMatrix.m[2][0];
        f32 x9 = m * 0.0f;
        f32 x10 = m2 * 0.0f;
        f32 x11 = m3 * 0.0f;
        f32 m5 = headMatrix.m[0][1];
        f32 m4 = headMatrix.m[0][2];
        f32 x12 = -matrix.m[1][1];
        f32 m6 = matrix.m[1][2];
        f32 m7 = headMatrix.m[1][1];
        f32 m8 = headMatrix.m[1][2];
        f32 m9 = headMatrix.m[2][1];
        f32 m10 = headMatrix.m[2][2];
        headMatrix.m[0][0] = m * 1.0f + m5 * 0.0f + m4 * 0.0f;
        headMatrix.m[0][1] = x9 + m5 * m6 + m4 * -x12;
        headMatrix.m[0][2] = x9 + m5 * x12 + m4 * m6;
        headMatrix.m[1][0] = m2 * 1.0f + m7 * 0.0f + m8 * 0.0f;
        headMatrix.m[1][1] = x10 + m7 * m6 + m8 * -x12;
        headMatrix.m[1][2] = x10 + m7 * x12 + m8 * m6;
        headMatrix.m[2][0] = m3 * 1.0f + m9 * 0.0f + m10 * 0.0f;
        headMatrix.m[2][1] = x11 + m9 * m6 + m10 * -x12;
        headMatrix.m[2][2] = x11 + m9 * x12 + m10 * m6;
        s32 headJoint2 = mHeadJoint;
        copyMatrix(&model->mSkeletonState->mMatrices[headJoint2], &headMatrix);
    }
    ShadowLinkModel* owner = mOwner;
    if (owner->mLeftShoulderJoint == joint && (owner->isAnim(0x1A) || mOwner->isAnim(0x1B) || mOwner->isAnim(0x16) || mOwner->isAnim(0x17) || mOwner->isAnim(0x1E) || mOwner->isAnim(0x1F) || mOwner->isAnim(32) || mOwner->isAnim(0x21) || mOwner->isAnim(0x18) || mOwner->isAnim(0x19) || mOwner->isAnim(0x76) || mOwner->isAnim(0x1C) || mOwner->isAnim(0x1D))) {
        ShadowLinkModel* owner2 = mOwner;
        s32 leftShoulderJoint = owner2->mLeftShoulderJoint;
        nn::math::MTX34Copy(&matrix, &owner2->mModel->mSkeletonState->mMatrices[leftShoulderJoint]);
        matrix.m[0][1] = 0.0f;
        matrix.m[1][1] = 1.0f;
        matrix.m[2][1] = 0.0f;
        turnedHeadMatrix.x = 0.0f;
        turnedHeadMatrix.y = 1.0f;
        turnedHeadMatrix.z = 0.0f;
        f32 m11 = matrix.m[1][0];
        f32 m12 = matrix.m[2][0];
        side.x = matrix.m[0][0];
        side.y = m11;
        side.z = m12;
        f32 m13 = matrix.m[1][2];
        f32 m14 = matrix.m[2][2];
        forward.x = matrix.m[0][2];
        forward.y = m13;
        forward.z = m14;
        turnedHeadMatrix.normalize();
        crossProduct(&forward, &side, &turnedHeadMatrix);
        forward.normalize();
        crossProduct(&newSide, &turnedHeadMatrix, &forward);
        matrix.m[0][1] = turnedHeadMatrix.x;
        matrix.m[1][1] = turnedHeadMatrix.y;
        matrix.m[2][1] = turnedHeadMatrix.z;
        matrix.m[0][0] = newSide.x;
        matrix.m[1][0] = newSide.y;
        matrix.m[2][0] = newSide.z;
        matrix.m[0][2] = forward.x;
        matrix.m[1][2] = forward.y;
        matrix.m[2][2] = forward.z;
        EnemyShadowLink* owner3 = mOwner->mOwner;
        scaleMatrix(&matrix, owner3->mModelScale.x, owner3->mModelScale.y, owner3->mModelScale.z);
        ShadowLinkModel* owner4 = mOwner;
        s32 leftShoulderJoint2 = owner4->mLeftShoulderJoint;
        copyMatrix(&owner4->mModel->mSkeletonState->mMatrices[leftShoulderJoint2], &matrix);
    }
    ShadowLinkModel* owner5 = mOwner;
    if (owner5->mLeftHandJoint == joint && (owner5->isAnim(0x1C) || mOwner->isAnim(0x1D) || mOwner->isAnim(0x1A) || mOwner->isAnim(0x1B))) {
        ShadowLinkModel* owner6 = mOwner;
        s32 leftHandJoint = owner6->mLeftHandJoint;
        nn::math::MTX34Copy(&matrix, &owner6->mModel->mSkeletonState->mMatrices[leftHandJoint]);
        matrix.m[0][2] = 0.0f;
        matrix.m[1][2] = -1.0f;
        matrix.m[2][2] = 0.0f;
        handForward.x = 0.0f;
        handForward.y = -1.0f;
        handForward.z = 0.0f;
        f32 m15 = matrix.m[1][1];
        f32 m16 = matrix.m[2][1];
        handUp.x = matrix.m[0][1];
        handUp.y = m15;
        handUp.z = m16;
        f32 m17 = matrix.m[1][0];
        f32 m18 = matrix.m[2][0];
        up.x = matrix.m[0][0];
        up.y = m17;
        up.z = m18;
        handForward.normalize();
        crossProduct(&up, &handUp, &handForward);
        up.normalize();
        crossProduct(&newHandUp, &handForward, &up);
        matrix.m[0][2] = handForward.x;
        matrix.m[1][2] = handForward.y;
        matrix.m[2][2] = handForward.z;
        matrix.m[0][1] = newHandUp.x;
        matrix.m[1][1] = newHandUp.y;
        matrix.m[2][1] = newHandUp.z;
        matrix.m[0][0] = up.x;
        matrix.m[1][0] = up.y;
        matrix.m[2][0] = up.z;
        EnemyShadowLink* owner7 = mOwner->mOwner;
        scaleMatrix(&matrix, owner7->mModelScale.x, owner7->mModelScale.y, owner7->mModelScale.z);
        ShadowLinkModel* owner8 = mOwner;
        s32 leftHandJoint2 = owner8->mLeftHandJoint;
        copyMatrix(&owner8->mModel->mSkeletonState->mMatrices[leftHandJoint2], &matrix);
    }
    return false;
}
