#include "Actor/Enemy/EnemyClioneJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyClione.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool EnemyClioneJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    if (mHeadJoint == joint) {
        sead::Matrix34f* matrix34f = &mOwner->mModel->mSkeletonState->mMatrices[joint];
        mHeadPosition.x = matrix34f->m[0][3];
        mHeadPosition.y = matrix34f->m[1][3];
        mHeadPosition.z = matrix34f->m[2][3];
    }
    return false;
}
