#include "Actor/Player/PlayerFrescoJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool PlayerFrescoJointCallback::onJoint(H3dSkeletonState* skeleton, s32 joint)
{
    sead::Matrix34f jointMatrix;
    sead::Matrix34f rotation;
    f32 x;
    s32 joint2 = mJoint;
    if (joint2 == joint) {
        PlayerFresco* fresco = mFresco;
        u8 modelIndex = fresco->mModelIndex;
        ActorModel* model = fresco->mModels[modelIndex].mModel;
        if (model) {
            nn::math::MTX34Copy(&jointMatrix, &model->mSkeletonState->mMatrices[joint2]);
            makeRotation(&rotation, 0, 0, mFresco->mKandelaarAngle);
            multiplyMatrix(&jointMatrix, &jointMatrix, &rotation);
            s32 joint3 = mJoint;
            copyMatrix(&model->mSkeletonState->mMatrices[joint3], &jointMatrix);
            PlayerFresco* fresco2 = mFresco;
            fresco2->mKandelaarPosition.x = jointMatrix.m[0][3];
            fresco2->mKandelaarPosition.y = jointMatrix.m[1][3];
            fresco2->mKandelaarPosition.z = jointMatrix.m[2][3];
        }
    }
    return false;
}
