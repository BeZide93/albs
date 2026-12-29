#include "Actor/Enemy/EnemyStalfosJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyStalfos.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool EnemyStalfosJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    sead::Matrix34f matrix;
    f32 sin;
    s32 cos[2];
    s32 headJoint = mHeadJoint;
    if (headJoint == joint && mAngle != 0) {
        ActorModel* model = mOwner->mModel;
        nn::math::MTX34Copy(&matrix, &model->mSkeletonState->mMatrices[headJoint]);
        sinCos(&sin, (f32*)cos, mAngle);
        f32 cosValue = field<f32>(cos, 0x0);
        f32 m = matrix.m[0][0];
        f32 sinValue = sin;
        f32 m2 = matrix.m[1][0];
        f32 m3 = matrix.m[2][0];
        f32 m4 = matrix.m[0][1];
        f32 m5 = matrix.m[0][2];
        f32 m6 = matrix.m[1][1];
        f32 m7 = matrix.m[1][2];
        f32 m8 = matrix.m[2][1];
        f32 m9 = matrix.m[2][2];
        matrix.m[0][0] = m * cosValue + m4 * 0.0f + m5 * -sinValue;
        matrix.m[0][1] = m * 0.0f + m4 * 1.0f + m5 * 0.0f;
        matrix.m[0][2] = m * sinValue + m4 * 0.0f + m5 * cosValue;
        matrix.m[1][0] = m2 * cosValue + m6 * 0.0f + m7 * -sinValue;
        matrix.m[2][0] = m3 * cosValue + m8 * 0.0f + m9 * -sinValue;
        matrix.m[2][1] = m3 * 0.0f + m8 * 1.0f + m9 * 0.0f;
        matrix.m[2][2] = m3 * sinValue + m8 * 0.0f + m9 * cosValue;
        matrix.m[1][1] = m2 * 0.0f + m6 * 1.0f + m7 * 0.0f;
        matrix.m[1][2] = m2 * sinValue + m6 * 0.0f + m7 * cosValue;
        s32 headJoint2 = mHeadJoint;
        copyMatrix(&model->mSkeletonState->mMatrices[headJoint2], &matrix);
    }
    return false;
}
