#include "Actor/Player/PlayerBoomerang.hpp"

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
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void PlayerBoomerang::loadModel()
{
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    ActorProfile::get(cActorId_PlayerObject);
    ModelResource* itemResources = modelResources->mItemResources[1];
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource_00169688(0, "Boomerang_Wait", itemResources);
    mAnimator->createBuffers(-1, -1, NULL);
    ModelCreateArg createArg((ModelData*)modelResources->mModels[17]);
    s32 flags = createArg.mFlags;
    createArg.mModelKind = 1;
    createArg.mFlags = flags | 1;
    mModel = createActorModel(&createArg);
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
    Animator* animator_ = mAnimator;
    s32 i = 0;
    if (animator_->mTrackNum > 0) {
        do {
            AnimTrack* tracks = animator_->mTracks;
            if ((u32)animator_->mTrackNum > (u32)i) tracks = &tracks[i];
            f32* track = &tracks->mFrame;
            if (!(1.0f >= 0.0f) && 0.0f == 0.0f) {
                f32 p22 = track[3];
                track[1] = p22;
                *track = p22;
            } else {
                track[1] = 0.0f;
                *track = 0.0f;
            }
            i++;
            track[2] = 1.0f;
            track[4] = 0.0f;
            tracks->mIsFrameSet = true;
            tracks->mIsNew = true;
        } while (animator_->mTrackNum > i);
    }
    saveColors();
}

void PlayerBoomerang::calc(PlayerObject* player)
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
