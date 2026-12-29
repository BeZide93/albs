#include "Actor/Boss/EnemyWirtBodyJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/EnemyWirtBody.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool EnemyWirtBodyJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    sead::Matrix34f jointMatrix;
    sead::Matrix34f eyelidRotation;
    f32 x;
    s32 matrixIndex = joint * 3;
    ActorModel* model = mOwner->mModel;
    if (mRootJoint != joint) {
        if (mEyeJoint != joint) {
            if (mUpperEyelidJoint != joint) {
                if (mLowerEyelidJoint != joint) return false;
                makeRotation(&eyelidRotation, mLowerEyelidAngle, 0, 0);
            } else {
                makeRotation(&eyelidRotation, mUpperEyelidAngle, 0, 0);
            }
            nn::math::MTX34Copy(&jointMatrix, (sead::Matrix34f*)model->mSkeletonState->mMatrices->m[matrixIndex]);
            multiplyMatrix(&jointMatrix, &jointMatrix, &eyelidRotation);
            copyMatrix((sead::Matrix34f*)model->mSkeletonState->mMatrices->m[matrixIndex], &jointMatrix);
            return true;
        }
        f32* eyeMatrix = &model->mSkeletonState->mMatrices->m[matrixIndex][0];
        mEyePosition.x = eyeMatrix[3];
        mEyePosition.y = eyeMatrix[7];
        mEyePosition.z = eyeMatrix[11];
    } else {
        f32* rootMatrix = &model->mSkeletonState->mMatrices->m[matrixIndex][0];
        mRootPosition.x = rootMatrix[3];
        mRootPosition.y = rootMatrix[7];
        mRootPosition.z = rootMatrix[11];
    }
    return false;
}
