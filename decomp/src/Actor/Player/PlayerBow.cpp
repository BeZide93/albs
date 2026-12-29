#include "Actor/Player/PlayerBow.hpp"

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

void PlayerBow::loadModel()
{
    ModelCreateArg createArg((ModelData*)sPlayerObjectMgr->mModelResources->mModels[10]);
    createArg.mModelKind = 1;
    createArg.mFlags |= 1;
    mModel = createActorModel(&createArg);
    saveColors();
}

void PlayerBow::calc(PlayerObject* player)
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, player->mModel->getRightHandMatrix());
    mModel->updateMatrix();
}
