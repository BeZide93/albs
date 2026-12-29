#include "Actor/Boss/EnemyHagureBossJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyHagureBoss.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool EnemyHagureBossJointCallback::onJoint(H3dSkeletonState* skeleton, s32 joint)
{
    sead::Matrix34f translation;
    sead::Matrix34f matrix;
    sead::Matrix34f movedMatrix;
    ActorModel* model = mOwner->mModel;
    if (model) {
        s32 v = joint * 3;
        nn::math::MTX34Copy(&matrix, (sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v]);
        f32 offset = mOffset;
        translation.m[0][0] = 1.0f;
        translation.m[0][1] = 0.0f;
        translation.m[0][2] = 0.0f;
        translation.m[1][0] = 0.0f;
        translation.m[1][1] = 1.0f;
        translation.m[1][2] = 0.0f;
        translation.m[2][0] = 0.0f;
        translation.m[2][1] = 0.0f;
        translation.m[2][2] = 1.0f;
        translation.m[0][3] = offset;
        translation.m[1][3] = 0.0f;
        translation.m[2][3] = 0.0f;
        nn::math::MTX34Copy(&movedMatrix, (sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v]);
        multiplyMatrix(&movedMatrix, &movedMatrix, &translation);
        copyMatrix((sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v], &movedMatrix);
    }
    return false;
}
