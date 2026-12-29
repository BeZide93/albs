#include "Actor/Player/PlayerShield.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/SinCos.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void PlayerShield::loadModel()
{
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    ModelCreateArg arg((ModelData*)modelResources->mModels[13]);
    s32 flags = arg.mFlags;
    arg.mModelKind = 1;
    arg.mFlags = flags | 1;
    mLevelModels[0] = createActorModel(&arg);
    ModelCreateArg arg2((ModelData*)modelResources->mModels[14]);
    s32 flags2 = arg2.mFlags;
    arg2.mModelKind = 1;
    arg2.mFlags = flags2 | 1;
    mLevelModels[1] = createActorModel(&arg2);
    mModel = mLevelModels[0];
    saveColors();
}

void PlayerShield::calc(PlayerObject* player)
{
    f32 x;
    s32 level = mItems->mLevels[1];
    for (s32 i = 2; (u32)i <= 5; i++) {
        s32 levelIndex = i - 2;
        if (level != i) {
            ActorModel* otherModel = mLevelModels[levelIndex];
            if (otherModel) otherModel->setVisible(false);
        }
    }
    ActorModel* shownModel = mLevelModels[((u32)(level - 2) <= 3 ? level - 2 : 0)];
    mModel = shownModel;
    shownModel->mFlags |= 0x40000000;
    copyMatrix(&shownModel->mMatrix, player->mModel->getRightHandMatrix());
    ActorModel* model = mModel;
    f32 value = player->mStateMgr->mModelEffect.mSpring.mValue;
    u32 flags = model->mFlags;
    model->mScale.x = value;
    model->mFlags = flags | 0x40000000;
    model->mScale.y = value;
    model->mScale.z = value;
    mModel->updateMatrix();
}
