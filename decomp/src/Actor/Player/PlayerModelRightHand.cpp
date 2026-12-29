#include "Actor/ActorModel.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

sead::Matrix34f* PlayerModel::getRightHandMatrix()
{
    s32 rightHandJoint = mRightHandJoint;
    return &mModel->mSkeletonState->mMatrices[rightHandJoint];
}
