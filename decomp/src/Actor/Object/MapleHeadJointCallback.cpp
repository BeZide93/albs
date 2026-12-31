#include "Actor/Object/MapleHeadJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Object/MapleBase.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool MapleHeadJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    sead::Matrix34f matrix3;
    sead::Matrix34f matrix2;
    sead::Matrix34f matrix;
    ActorModel* model = mOwner->mModel;
    if (model) {
        s32 v = joint * 3;
        nn::math::MTX34Copy(&matrix2, (sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v]);
        makeIdentity(&matrix2);
        s32 angle = mAngle;
        copyMatrix(&matrix3, (sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v]);
        makeRotation(&matrix, 0, angle, 0);
        multiplyMatrix(&matrix3, &matrix3, &matrix);
        copyMatrix((sead::Matrix34f*)model->mSkeletonState->mMatrices->m[v], &matrix3);
    }
    return false;
}
