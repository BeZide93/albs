#include "Actor/Object/MapleBroomJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Object/MapleBase.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool MapleBroomJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    sead::Matrix34f broomMatrix;
    f32 x;
    ActorModel* broomModel = mOwner->mBroomModel;
    if (broomModel) {
        nn::math::MTX34Copy(&broomMatrix, &broomModel->mSkeletonState->mMatrices[joint]);
        mPosition.x = broomMatrix.m[0][3];
        mPosition.y = broomMatrix.m[1][3];
        mPosition.z = broomMatrix.m[2][3];
    }
    return false;
}
