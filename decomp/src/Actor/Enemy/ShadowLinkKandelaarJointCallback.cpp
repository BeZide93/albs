#include "Actor/Enemy/ShadowLinkKandelaarJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/ShadowLinkKandelaar.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool ShadowLinkKandelaarJointCallback::onJoint(H3dSkeletonState* skeletonState, s32 joint)
{
    sead::Matrix34f matrix;
    sead::Matrix34f rotation;
    f32 x;
    s32 joint2 = mJoint;
    if (joint2 == joint) {
        nn::math::MTX34Copy(&matrix, &mOwner->mModel->mSkeletonState->mMatrices[joint2]);
        makeRotation(&rotation, mOwner->mSwing.mAngle, 0, 0);
        multiplyMatrix(&matrix, &matrix, &rotation);
        s32 joint3 = mJoint;
        copyMatrix(&mOwner->mModel->mSkeletonState->mMatrices[joint3], &matrix);
        ShadowLinkKandelaar* owner = mOwner;
        owner->mJointPosition.x = matrix.m[0][3];
        owner->mJointPosition.y = matrix.m[1][3];
        owner->mJointPosition.z = matrix.m[2][3];
    }
    return false;
}
