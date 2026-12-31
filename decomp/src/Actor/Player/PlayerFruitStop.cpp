#include "Actor/Player/PlayerFruitStop.hpp"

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

void PlayerFruitStop::loadModel()
{
    ModelCreateArg createArg((ModelData*)sPlayerObjectMgr->mModelResources->mModels[24]);
    createArg.mModelKind = 1;
    createArg.mFlags |= 1;
    ActorModel* actorModel = createActorModel(&createArg);
    mModel = actorModel;
    actorModel->mFlags |= 0x80000;
    saveColors();
}

void PlayerFruitStop::calc(PlayerObject* player)
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, player->mModel->getLeftHandMatrix());
    mModel->updateMatrix();
}
