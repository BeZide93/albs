#include "Actor/Enemy/EnemySubModelPosition.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyHockBockBullet.hpp"
#include "Actor/Enemy/EnemyJointModel.hpp"
#include "Actor/Enemy/EnemySubModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 sEnemySubModelOwnerPositionGuard;
extern sead::Vector3f sEnemySubModelOwnerPosition;

sead::Vector3f* EnemySubModel::getOwnerPosition()
{
    f32 x;
    if ((sEnemySubModelOwnerPositionGuard & 1) == 0 && __cxa_guard_acquire(&sEnemySubModelOwnerPositionGuard) != 0) *&sEnemySubModelOwnerPosition = *&sead::Vector3f::zero;
    ActorModel* model = mOwner->mModel;
    if (model) {
        model->mFlags |= 0x40000000;
        sEnemySubModelOwnerPosition.x = model->mMatrix.m[0][3];
        sEnemySubModelOwnerPosition.y = model->mMatrix.m[1][3];
        sEnemySubModelOwnerPosition.z = model->mMatrix.m[2][3];
    }
    return &sEnemySubModelOwnerPosition;
}

void EnemyJointModel::update(sead::Vector3f* position, s32* angleY, s32* angleX)
{
    ActorModel* model = mModel;
    sead::Vector3f* matrixPosition = position;
    if (model) {
        if (!matrixPosition) {
            if (mJoint >= 0) {
                ActorModel* ownerModel = mOwner->mModel;
                if (ownerModel) {
                    model->mFlags |= 0x40000000;
                    s32 joint = mJoint;
                    copyMatrix(&model->mMatrix, &ownerModel->mSkeletonState->mMatrices[joint]);
                }
            }
        } else {
            s32* yaw = angleY;
            if (yaw) position = (sead::Vector3f*)*angleX;
            u32 flags = model->mFlags;
            if (yaw) {
                angleY = (s32*)*angleY;
            } else {
                position = NULL;
            }
            model->mFlags = flags | 0x40000000;
            makeMatrix(&model->mMatrix, (s32)position, (s32)angleY, matrixPosition);
        }
    }
    if (mIsShown) {
        if ((mOwner->mReaction->mFlags & 1) == 0) {
            Animator* animator = mAnimator;
            if (animator) {
                animator->update();
                mAnimator->apply(mModel, 0);
            }
            Animator* materialAnimator = mMaterialAnimator;
            if (materialAnimator) {
                materialAnimator->update();
                mMaterialAnimator->apply(mModel, 0);
            }
        }
        ActorModel* shownModel = mModel;
        if (shownModel) {
            if (mFollowsOwnerScale) {
                ActorModel* ownerModel2 = mOwner->mModel;
                if (ownerModel2) {
                    shownModel->mFlags |= 0x40000000;
                    shownModel->mScale = ownerModel2->mScale;
                }
            }
            mModel->updateMatrix();
        }
    }
}
