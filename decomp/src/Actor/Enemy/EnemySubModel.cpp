#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemySubModel.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemySubModel::createModel(s32 resourceIndex, s32 modelIndex, s32 animNum, f32 alpha, s32 materialAnimNum, u8 partFlags)
{
    s32 string2[2];
    s32 string[2];
    ActorProfile* profile = mOwner->mProfile;
    if (profile) {
        mModel = createActorModel(profile, 1, resourceIndex, modelIndex, 0, 0);
        mModelResource = profile->mModelResources[resourceIndex];
        if (animNum != 0) {
            void* animator_ = operator new(0xA8);
            if (!animator_) {
                mAnimator = (Animator*)animator_;
            } else {
                new (((sead::SafeString*)string)) sead::SafeString(sEmptyString.cstr());
                new (animator_) Animator(animNum, (*(sead::SafeString*)string), 1);
                mAnimator = (Animator*)animator_;
            }
        }
        if (materialAnimNum != 0) {
            void* materialAnimator = operator new(0xA8);
            if (!materialAnimator) {
                mMaterialAnimator = (Animator*)materialAnimator;
            } else {
                new (((sead::SafeString*)string2)) sead::SafeString(sEmptyString.cstr());
                new (materialAnimator) Animator(materialAnimNum, (*(sead::SafeString*)string2), 1);
                mMaterialAnimator = (Animator*)materialAnimator;
            }
        }
        if (mFollowsOwnerScale) {
            ActorModel* model = mModel;
            if (model) {
                ActorModel* ownerModel = mOwner->mModel;
                if (ownerModel) {
                    model->mFlags |= 0x40000000;
                    model->mScale = ownerModel->mScale;
                }
            }
        }
        mOwner->addModel(mModel, partFlags, alpha);
        mIsShown = true;
    }
}

EnemySubModel::EnemySubModel(EnemyBase* owner, s32 resourceIndex, const sead::SafeString& modelName, f32 alpha, s32 animNum, s32 materialAnimNum, u8 partFlags, bool followsOwnerScale)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mOwner = owner;
    ModelResource* modelResources = owner->mProfile->mModelResources[resourceIndex];
    mModel = NULL;
    mModelResource = modelResources;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mFollowsOwnerScale = followsOwnerScale;
    mIsShown = false;
    createModel(resourceIndex, mOwner->mProfile->mModelResources[resourceIndex]->findModelIndex(modelName), animNum, alpha, materialAnimNum, partFlags);
}
