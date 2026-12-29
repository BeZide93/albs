#include "Actor/Player/PlayerSword.hpp"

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
#include "Types.hpp"

void PlayerSword::loadModel()
{
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    ModelCreateArg arg((ModelData*)modelResources->mModels[3]);
    s32 flags = arg.mFlags;
    arg.mModelKind = 1;
    arg.mFlags = flags | 1;
    mModels[0] = createActorModel(&arg);
    ModelCreateArg arg2((ModelData*)modelResources->mModels[4]);
    s32 flags2 = arg2.mFlags;
    arg2.mModelKind = 1;
    arg2.mFlags = flags2 | 1;
    mModels[1] = createActorModel(&arg2);
    ModelCreateArg arg3((ModelData*)modelResources->mModels[5]);
    s32 flags3 = arg3.mFlags;
    arg3.mModelKind = 1;
    arg3.mFlags = flags3 | 1;
    mModels[2] = createActorModel(&arg3);
    ModelCreateArg arg4((ModelData*)modelResources->mModels[6]);
    s32 flags4 = arg4.mFlags;
    arg4.mModelKind = 1;
    arg4.mFlags = flags4 | 1;
    mModels[3] = createActorModel(&arg4);
    s32 swordKind = mItems->getSwordKind();
    if (swordKind == 4) swordKind = 0;
    mModel = mModels[swordKind];
    saveColors();
}

void PlayerSword::calc(PlayerObject* player)
{
    for (s32 i = 0; i < 4; i++) {
        if (mItems->getSwordKind() != i) mModels[i]->setVisible(false);
    }
    if (mItems->getSwordKind() == 4) return;
    s32 swordKind = mItems->getSwordKind();
    ActorModel* models = mModels[swordKind];
    mModel = models;
    models->mFlags |= 0x40000000;
    copyMatrix(&models->mMatrix, player->mModel->getLeftHandMatrix());
    mModel->updateMatrix();
}
