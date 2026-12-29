#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/EnemyZazakkuJointCallback.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool EnemyZazakkuJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    sead::Matrix34f matrix;
    sead::Matrix34f rotation;
    s32 angle = mAngle;
    if (angle != 0) {
        ActorModel* model = mModel;
        makeIdentity(&matrix);
        s32 headJoint = mHeadJoint;
        s32 jointAngle = mAngle;
        if (headJoint != joint) {
            s32 chestJoint = mChestJoint;
            if (chestJoint == joint) {
                copyMatrix(&matrix, &model->mSkeletonState->mMatrices[chestJoint]);
                jointAngle = toInt((f32)jointAngle * 0.3f);
            }
        } else {
            copyMatrix(&matrix, &model->mSkeletonState->mMatrices[headJoint]);
            jointAngle = toInt((f32)jointAngle * 0.7f);
        }
        makeRotation(&rotation, jointAngle, 0, 0);
        multiplyMatrix(&matrix, &matrix, &rotation);
        copyMatrix(&model->mSkeletonState->mMatrices[joint], &matrix);
        angle = 1;
    }
    return angle;
}
