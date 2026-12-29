#include "Actor/Player/PlayerKandelaar.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/H3dPose.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/AngleTables.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void PlayerKandelaar::loadModel()
{
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    ActorProfile::get(cActorId_PlayerObject);
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource_00169688(0, "Kandelaar_Attack", modelResources->mItemResources[9]);
    mAnimator->createBuffers(-1, -1, NULL);
    ModelCreateArg createArg((ModelData*)modelResources->mModels[18]);
    createArg.mModelKind = 1;
    createArg.mFlags |= 1;
    ActorModel* actorModel = createActorModel(&createArg);
    mModel = actorModel;
    H3dSkeletonState* skeletonState = actorModel->mSkeletonState;
    s32 rotationJoint = mModel->findJoint("Rot_jnt");
    H3dBoneTransform* transform = &skeletonState->mTransforms[rotationJoint];
    transform->mFlags |= 16;
    mModel->mJointCallback = &mJointCallback;
    s32 joint = mModel->findJoint("Rot_jnt");
    mJoint = joint;
    mJointCallback.mJoint = joint;
    AnimRequest request(-1, 0xA, false);
    request.mBlendFrames = 0;
    mAnimator->setRequest(&request);
    ActorModel* model = mModel;
    resetPose(model->mModelData->mModel, model->mSkeletonState);
    saveColors();
}

void PlayerKandelaar::endSwing()
{
    AnimRequest request(-1, 0xA, false);
    request.mBlendFrames = 0;
    mAnimator->setRequest(&request);
    ActorModel* model = mModel;
    resetPose(model->mModelData->mModel, model->mSkeletonState);
}

void PlayerKandelaar::calc(PlayerObject* player)
{
    sead::Vector3f localMove;
    sead::Vector3f move;
    s32 targetAngle;
    s32 angle;
    sead::Matrix34f* parentMatrix;
    f32 x;
    if (mModel->mIsVisible && !mIsShown) {
        mAnimator->update();
        mAnimator->apply(mModel, 0);
    } else {
        mSwing.mAngle = 0;
        mSwing.mVelocity = 0;
    }
    H3dBoneTransform* transform = &mModel->mSkeletonState->mTransforms[mJoint];
    transform->mFlags |= 16;
    mModel->mJointCallback = &mJointCallback;
    mPrevJointPosition = mJointPosition;
    PlayerModel* model = player->mModel;
    if (!mIsSwinging) {
        parentMatrix = model->getCenterMatrix();
    } else {
        parentMatrix = model->getRightHandMatrix();
    }
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    copyMatrix(&model2->mMatrix, parentMatrix);
    mModel->updateMatrix();
    if (mModel->mIsVisible) {
        move.setSub(mJointPosition, mPrevJointPosition);
        localMove = move;
        rotateY(&localMove, -player->mAngle);
        if ((u16)player->mStateMgr->mState == 1) {
            f32 prevVelocityX = mPrevVelocity.x;
            f32 prevVelocityY = mPrevVelocity.y;
            f32 prevVelocityZ = mPrevVelocity.z;
            f32 velocityY = player->mVelocity.y;
            f32 velocityZ = player->mVelocity.z;
            f32 velocityX = player->mVelocity.x;
            f32 speedDiff = __builtin_sqrtf(prevVelocityX * prevVelocityX + prevVelocityY * prevVelocityY + prevVelocityZ * prevVelocityZ) - __builtin_sqrtf(velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ);
            if (-0.01f <= speedDiff && 0.01f >= speedDiff) localMove.y *= 5.0f;
        }
        f32 downMove = localMove.y + 0.2f;
        f32 sideMove = localMove.z;
        if (downMove == 0.0f && sideMove == 0.0f) {
            angle = 0;
        } else if (!(downMove >= 0.0f)) {
            if (!(sideMove >= 0.0f)) {
                if (!(downMove <= sideMove)) {
                    angle = (s32)(s32)0xC0000000 - atanTable(downMove / sideMove);
                } else {
                    angle = atanTable(sideMove / downMove) + (s32)(s32)0x80000000;
                }
            } else if (!(-downMove >= sideMove)) {
                angle = atanTable(-downMove / sideMove) + 0x40000000;
            } else {
                angle = (s32)(s32)0x80000000 - atanTable(sideMove / -downMove);
            }
        } else if (!(sideMove >= 0.0f)) {
            if (!(downMove >= -sideMove)) {
                angle = atanTable(downMove / -sideMove) + (s32)(s32)0xC0000000;
            } else {
                angle = -atanTable(-sideMove / downMove);
            }
        } else if (!(downMove >= sideMove)) {
            angle = 0x40000000 - atanTable(downMove / sideMove);
        } else {
            angle = atanTable(sideMove / downMove);
        }
        targetAngle = angle;
        mSwing.update(&targetAngle, 0.1f, 0.85f);
    }
    mPrevVelocity = player->mVelocity;
}
