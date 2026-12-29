#include "Actor/Object/MojTombJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Object/MojTombBase.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool MojTombJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    if (mJoint == joint) {
        ActorModel* model = mOwner->mModel;
        if (model) {
            sead::Matrix34f* jointMatrix = &model->mSkeletonState->mMatrices[joint];
            mPosition.x = jointMatrix->m[0][3];
            mPosition.y = jointMatrix->m[1][3];
            mPosition.z = jointMatrix->m[2][3];
        }
    }
    return false;
}
