#include "Actor/Player/PlayerHookShot.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/SinCos.hpp"
#include "Scene/StrTreeMapDelegate.hpp"

void PlayerHookShot::loadModel()
{
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    ActorProfile::get(cActorId_PlayerObject);
    ModelCreateArg createArg((ModelData*)modelResources->mModels[16]);
    createArg.mModelKind = 1;
    createArg.mFlags |= 1;
    mModel = createActorModel(&createArg);
    mHookMesh = mModel->findMesh("hook");
    saveColors();
}

void PlayerHookShot::calc(PlayerObject* player)
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, player->mModel->getLeftHandMatrix());
    mModel->updateMatrix();
}
