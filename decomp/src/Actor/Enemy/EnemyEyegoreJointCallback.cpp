#include "Actor/Enemy/EnemyEyegoreJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/EnemyEyegore.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool EnemyEyegoreJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    sead::Matrix34f rotation;
    sead::Matrix34f matrix;
    s32 isUpdated;
    if (mChestJoint != joint) {
        isUpdated = 0;
    } else {
        s32 axis = mAxis;
        ActorModel* model = mOwner->mModel;
        if (axis == 0) {
            makeRotation(&rotation, mAngle, 0, 0);
        } else if (axis == 1) {
            makeRotation(&rotation, 0, mAngle, 0);
        } else if (axis == 2) {
            makeRotation(&rotation, 0, 0, mAngle);
        }
        s32 row = joint * 3;
        nn::math::MTX34Copy(&matrix, (sead::Matrix34f*)model->mSkeletonState->mMatrices->m[row]);
        multiplyMatrix(&matrix, &matrix, &rotation);
        copyMatrix((sead::Matrix34f*)model->mSkeletonState->mMatrices->m[row], &matrix);
        isUpdated = 1;
    }
    return isUpdated;
}
