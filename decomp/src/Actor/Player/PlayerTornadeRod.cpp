#include "Actor/Player/PlayerTornadeRod.hpp"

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
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/SinCos.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void PlayerTornadeRod::loadModel()
{
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    ActorProfile::get(cActorId_PlayerObject);
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource_00169688(0, "Tornado_Attack", modelResources->mItemResources[8]);
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
    ModelCreateArg arg((ModelData*)modelResources->mModels[15]);
    arg.mModelKind = 1;
    arg.mFlags |= 1;
    mModel = createActorModel(&arg);
    saveColors();
}

void PlayerTornadeRod::calc(PlayerObject* player)
{
    if (mModel->mIsVisible && !mIsShown) {
        mAnimator->update();
        mAnimator->apply(mModel, 0);
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, player->mModel->getLeftHandMatrix());
    mModel->updateMatrix();
}
