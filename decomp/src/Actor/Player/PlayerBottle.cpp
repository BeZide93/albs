#include "Actor/Player/PlayerBottle.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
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

void PlayerBottle::loadModel()
{
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    ActorProfile* actorProfile = ActorProfile::get(cActorId_PlayerObject);
    mContentAnimator = new Animator(1, sEmptyString, 1);
    mContentAnimator->loadResource(0, "Bottle", actorProfile->mModelResources[9]);
    mContentAnimator->createBuffers(-1, -1, NULL);
    ModelCreateArg arg((ModelData*)modelResources->mModels[20]);
    s32 flags = arg.mFlags;
    arg.mModelKind = 1;
    arg.mFlags = flags | 1;
    ActorModel* createdModel = createActorModel(&arg);
    mModel = createdModel;
    createdModel->setMeshVisible(true, 1);
    AnimRequest request(0, 0xA, false);
    mContentAnimator->play(&request);
    mContentAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mContentAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mContentAnimator->update();
    saveColors();
}

void PlayerBottle::calc(PlayerObject* player)
{
    if (mModel->mIsVisible) {
        mContentAnimator->update();
        mContentAnimator->apply(mModel, 0);
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, player->mModel->getLeftHandMatrix());
    mModel->updateMatrix();
}
