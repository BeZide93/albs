#include "Actor/Player/PlayerFin.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void PlayerFin::loadModel()
{
    ModelCreateArg createArg((ModelData*)sPlayerObjectMgr->mModelResources->mModels[(mIsRight ? 0x19 : 0x1A)]);
    createArg.mModelKind = 1;
    createArg.mFlags |= 1;
    mModel = createActorModel(&createArg);
    saveColors();
}

void PlayerFin::calc(PlayerObject* player)
{
    sead::Matrix34f* legMatrix;
    PlayerModel* model = player->mModel;
    if (!mIsRight) {
        legMatrix = model->getLeftLegMatrix();
    } else {
        legMatrix = model->getRightLegMatrix();
    }
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    copyMatrix(&model2->mMatrix, legMatrix);
    mModel->updateMatrix();
}

sead::Matrix34f* PlayerModel::getLeftLegMatrix()
{
    s32 leftLegJoint = mLeftLegJoint;
    return &mModel->mSkeletonState->mMatrices[leftLegJoint];
}

sead::Matrix34f* PlayerModel::getLeftHandMatrix()
{
    s32 leftHandJoint = mLeftHandJoint;
    return &mModel->mSkeletonState->mMatrices[leftHandJoint];
}

sead::Matrix34f* PlayerModel::getRightLegMatrix()
{
    s32 rightLegJoint = mRightLegJoint;
    return &mModel->mSkeletonState->mMatrices[rightLegJoint];
}
