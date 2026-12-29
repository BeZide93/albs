#include "Actor/Object/MojWaterExitJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Object/MojWaterExit.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool MojWaterExitJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    if (mJoint == joint) {
        ActorModel* model = mOwner->mModel;
        if (model) {
            sead::Matrix34f* jointMatrix = &model->mSkeletonState->mMatrices[joint];
            mJointPosition.x = jointMatrix->m[0][3];
            mJointPosition.y = jointMatrix->m[1][3];
            mJointPosition.z = jointMatrix->m[2][3];
        }
    }
    return false;
}
