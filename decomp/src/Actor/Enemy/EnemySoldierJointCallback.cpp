#include "Actor/Enemy/EnemySoldierJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool EnemySoldierJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    sead::Matrix34f matrix;
    sead::Matrix34f rotation;
    if (mAngle != 0) {
        ActorModel* model = mOwner->mModel;
        if (model) {
            makeIdentity(&matrix);
            s32 headJoint = mHeadJoint;
            s32 angle = mAngle;
            if (headJoint != joint) {
                s32 chestJoint = mChestJoint;
                if (chestJoint == joint) {
                    copyMatrix(&matrix, &model->mSkeletonState->mMatrices[chestJoint]);
                    angle = toInt((f32)angle * 0.3f);
                }
            } else {
                copyMatrix(&matrix, &model->mSkeletonState->mMatrices[headJoint]);
                angle = toInt((f32)angle * 0.7f);
            }
            makeRotation(&rotation, angle, 0, 0);
            multiplyMatrix(&matrix, &matrix, &rotation);
            copyMatrix(&model->mSkeletonState->mMatrices[joint], &matrix);
            return true;
        }
    }
    return false;
}
