#include "Actor/Enemy/EnemySalamanderJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/EnemySalamander.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

bool EnemySalamanderJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    sead::Matrix34f rotation;
    sead::Matrix34f matrix;
    s32 result;
    if (mTail1Joint != joint) {
        if (mTail2Joint != joint) {
            if (mHipJoint != joint) {
                result = 0;
                return result;
            }
            makeRotation(&rotation, 0, 0, mHipAngle);
        } else {
            makeRotation(&rotation, 0, 0, mTail2Angle);
        }
    } else {
        makeRotation(&rotation, 0, 0, mTail1Angle);
    }
    s32 matrixRow = joint * 3;
    ActorModel* model = mOwner->mModel;
    nn::math::MTX34Copy(&matrix, (sead::Matrix34f*)model->mSkeletonState->mMatrices->m[matrixRow]);
    multiplyMatrix(&matrix, &matrix, &rotation);
    copyMatrix((sead::Matrix34f*)model->mSkeletonState->mMatrices->m[matrixRow], &matrix);
    result = 0;
    return result;
}
