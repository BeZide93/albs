#include "Actor/Enemy/EnemyPoeJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/EnemyPoe.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool EnemyPoeJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    sead::Matrix34f matrix;
    sead::Matrix34f rotation;
    s32 v;
    if (mEyeJoint != joint) {
        v = 0;
    } else {
        makeRotation(&rotation, 0, mAngle, 0);
        s32 v3 = joint * 3;
        ActorModel* model = mOwner->mModel;
        nn::math::MTX34Copy(&matrix, (sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v3]);
        multiplyMatrix(&matrix, &matrix, &rotation);
        copyMatrix((sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v3], &matrix);
        v = 0;
    }
    return v;
}
