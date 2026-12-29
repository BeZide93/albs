#include "Actor/Boss/EnemyMediumGanonJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool EnemyMediumGanonJointCallback::onJoint(H3dSkeletonState* skeleton, s32 joint)
{
    sead::Matrix34f matrix;
    sead::Matrix34f rotation;
    sead::Matrix34f armMatrix;
    sead::Matrix34f armRotation;
    s32 headJoint = mHeadJoint;
    s32 matrixRow = joint * 3;
    if (headJoint != joint && mChestJoint != joint) {
        s32 armJoint = mArmJoint;
        if (armJoint == joint) {
            ActorModel* model = mModel;
            copyMatrix(&armMatrix, &model->mSkeletonState->mMatrices[armJoint]);
            makeRotation(&armRotation, 0, mArmAngle, 0);
            multiplyMatrix(&armMatrix, &armMatrix, &armRotation);
            copyMatrix((sead::Matrix34f*)model->mSkeletonState->mMatrices->m[matrixRow], &armMatrix);
            return true;
        }
    } else {
        s32 angle = mAngle;
        if (angle != 0) {
            ActorModel* model2 = mModel;
            if (headJoint != joint) {
                s32 chestJoint = mChestJoint;
                if (chestJoint == joint) {
                    copyMatrix(&matrix, &model2->mSkeletonState->mMatrices[chestJoint]);
                    angle = toInt((1.0f - mHeadRate) * (f32)angle);
                }
            } else {
                copyMatrix(&matrix, &model2->mSkeletonState->mMatrices[headJoint]);
                angle = toInt(mHeadRate * (f32)angle);
            }
            makeRotation(&rotation, 0, angle, 0);
            multiplyMatrix(&matrix, &matrix, &rotation);
            copyMatrix((sead::Matrix34f*)model2->mSkeletonState->mMatrices->m[matrixRow], &matrix);
            return true;
        }
    }
    return false;
}
