#include "Actor/Enemy/EnemyTektightJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/EnemyTektight.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool EnemyTektightJointCallback::onJoint(H3dSkeletonState* skeleton, s32 joint)
{
    sead::Matrix34f matrix;
    sead::Matrix34f rotation;
    s32 v;
    if (mJoint != joint) {
        v = 0;
    } else {
        makeRotation(&rotation, mAngle, 0, 0);
        s32 v3 = joint * 3;
        ActorModel* model = mOwner->mModel;
        nn::math::MTX34Copy(&matrix, (sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v3]);
        multiplyMatrix(&matrix, &matrix, &rotation);
        copyMatrix((sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v3], &matrix);
        v = 0;
    }
    return v;
}
