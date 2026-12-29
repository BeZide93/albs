#include "Actor/Player/PlayerBranch.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/SinCos.hpp"
#include "Scene/StrTreeMapDelegate.hpp"

void PlayerBranch::loadModel()
{
    ModelCreateArg arg((ModelData*)sPlayerObjectMgr->mModelResources->mModels[31]);
    arg.mModelKind = 1;
    arg.mFlags |= 1;
    mModel = createActorModel(&arg);
    saveColors();
}

void PlayerBranch::calc(PlayerObject* player)
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, player->mModel->getLeftHandMatrix());
    mModel->updateMatrix();
}
