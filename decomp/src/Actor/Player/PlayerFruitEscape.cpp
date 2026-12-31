#include "Actor/Player/PlayerFruitEscape.hpp"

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

void PlayerFruitEscape::loadModel()
{
    ModelCreateArg createArg((ModelData*)sPlayerObjectMgr->mModelResources->mModels[23]);
    createArg.mModelKind = 1;
    createArg.mFlags |= 1;
    ActorModel* actorModel = createActorModel(&createArg);
    mModel = actorModel;
    actorModel->mFlags |= 0x80000;
    saveColors();
}

void PlayerFruitEscape::calc(PlayerObject* player)
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, player->mModel->getLeftHandMatrix());
    mModel->updateMatrix();
}
