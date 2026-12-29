#include "Actor/Enemy/EnemyKuChaseJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/EnemyKuChase.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool EnemyKuChaseJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    sead::Matrix34f matrix;
    sead::Matrix34f rotation;
    makeRotation(&rotation, 0, mAngle, 0);
    s32 v2 = joint * 3;
    ActorModel* model = mOwner->mModel;
    nn::math::MTX34Copy(&matrix, (sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v2]);
    multiplyMatrix(&matrix, &matrix, &rotation);
    copyMatrix((sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v2], &matrix);
    return false;
}
