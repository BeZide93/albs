#include "Actor/Boss/EnemyJewelRockJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyJewelRock.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool EnemyJewelRockJointCallback::onJoint(H3dSkeletonState* skeleton, s32 joint)
{
    sead::Matrix34f rotation;
    sead::Matrix34f matrix;
    s32 tailYaw;
    sead::Matrix34f* matrix34f;
    s32 v2;
    s32 v3;
    nn::math::MTX34Copy(&rotation, &sZeroMatrix34);
    if (mChestJoint != joint) {
        if (mHeadJoint == joint) {
            makeRotation(&rotation, 0, mHeadYaw, 0);
            goto L23;
        }
        if (mTailJoint != joint) goto L23;
        v2 = 0;
        tailYaw = mTailYaw;
        matrix34f = &rotation;
        v3 = v2;
    } else {
        tailYaw = 0;
        matrix34f = &rotation;
        v2 = tailYaw;
        v3 = -mChestYaw;
    }
    makeRotation(matrix34f, tailYaw, v2, v3);
L23:;
    s32 v6 = joint * 3;
    ActorModel* model = mOwner->mModel;
    nn::math::MTX34Copy(&matrix, (sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v6]);
    multiplyMatrix(&matrix, &matrix, &rotation);
    copyMatrix((sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v6], &matrix);
    return false;
}
