#include "Actor/Enemy/EnemyLynelJointCallback.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/EnemyLynel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool EnemyLynelJointCallback::onJoint(H3dSkeletonState* a1, s32 joint)
{
    sead::Matrix34f matrix;
    sead::Matrix34f rotation;
    ActorModel* model = mOwner->mModel;
    if (model && mAngle != 0) {
        makeIdentity(&matrix);
        s32 headJoint = mHeadJoint;
        s32 angle = mAngle;
        s32 angleX = unk18;
        if (headJoint != joint) {
            s32 chestJoint = mChestJoint;
            if (chestJoint != joint) {
                s32 v4 = field<s32>(this, 0x10);
                if (v4 == joint) copyMatrix(&matrix, &model->mSkeletonState->mMatrices[v4]);
            } else {
                copyMatrix(&matrix, &model->mSkeletonState->mMatrices[chestJoint]);
                angle = toInt((f32)angle * 0.3f);
            }
        } else {
            copyMatrix(&matrix, &model->mSkeletonState->mMatrices[headJoint]);
            angle = toInt((f32)angle * 0.7f);
        }
        makeRotation(&rotation, angleX, angle, 0);
        multiplyMatrix(&matrix, &matrix, &rotation);
        copyMatrix(&model->mSkeletonState->mMatrices[joint], &matrix);
    }
    return false;
}
