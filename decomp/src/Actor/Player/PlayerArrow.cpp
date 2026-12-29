#include "Actor/Player/PlayerArrow.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Resource/H3dHeader.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void PlayerArrow::loadModel()
{
    ModelCreateArg arg((ModelData*)sPlayerObjectMgr->mModelResources->mModels[11]);
    arg.mModelKind = 1;
    arg.mFlags |= 1;
    mModel = createActorModel(&arg);
    mArrowJoint = mBow->mModel->findJoint("Arrow_pos");
    saveColors();
}

void PlayerArrow::calc(PlayerObject* player)
{
    sead::Vector3f arrowPosition;
    sead::Matrix34f arrowMatrix;
    f32 x;
    s32 arrowJoint = mArrowJoint;
    sead::Matrix34f* jointMatrix = &mBow->mModel->mSkeletonState->mMatrices[arrowJoint];
    arrowPosition.x = jointMatrix->m[0][3];
    arrowPosition.y = jointMatrix->m[1][3];
    arrowPosition.z = jointMatrix->m[2][3];
    arrowPosition.y = player->mPosition.y + 0.5f;
    makeMatrixY(&arrowMatrix, player->mAngle, &arrowPosition);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, &arrowMatrix);
    mModel->updateMatrix();
    mPosition.x = arrowMatrix.m[0][3];
    mPosition.y = arrowMatrix.m[1][3];
    mPosition.z = arrowMatrix.m[2][3];
}
