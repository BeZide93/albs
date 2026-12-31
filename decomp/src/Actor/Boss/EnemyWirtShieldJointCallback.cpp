#include "Actor/Boss/EnemyWirtShieldJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyWirtShield.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/SinCos.hpp"
#include "Types.hpp"

bool EnemyWirtShieldJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    s32 result;
    ActorModel* model = mOwner->mModel;
    if (mRootJoint != joint) {
        result = 0;
    } else {
        copyMatrix(&mRootMatrix, &model->mSkeletonState->mMatrices[joint]);
        result = 0;
    }
    return result;
}
