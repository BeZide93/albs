#include "Actor/Enemy/EnemyJointModel.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemySubModel.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void EnemySubModel::playMaterialAnim(s32 anim, s32 blendFrames)
{
    AnimRequest request;
    if (mMaterialAnimator) {
        s32 animBlend = mOwner->getAnimBlend(blendFrames);
        request.mTrackNum = 0;
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mTrackNum = 1;
        request.mBlendFrames = animBlend;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = anim;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mMaterialAnimator->play(&request);
    }
}

void EnemySubModel::playAnim(s32 anim, s32 blendFrames)
{
    AnimRequest request;
    if (mAnimator) {
        s32 animBlend = mOwner->getAnimBlend(blendFrames);
        request.mTrackNum = 0;
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mTrackNum = 1;
        request.mBlendFrames = animBlend;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = anim;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&request);
    }
}

EnemyJointModel::EnemyJointModel(EnemyBase* owner, const sead::SafeString& jointName, s32 resourceIndex, const sead::SafeString& modelName, sead::SafeString* animNames, s32 animNum, sead::SafeString* materialAnimNames, s32 materialAnimNum, u8 partFlags)
    : EnemySubModel(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mOwner = owner;
    mModelResource = owner->mProfile->mModelResources[resourceIndex];
    mModel = NULL;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mFollowsOwnerScale = false;
    mIsShown = false;
    createModel(resourceIndex, mOwner->mProfile->mModelResources[resourceIndex]->findModelIndex(modelName), animNum, 0.0f, materialAnimNum, partFlags);
    mNode.mPrev = NULL;
    mJoint = -1;
    mNode.mNext = NULL;
    ActorModel* model = mOwner->mModel;
    if (model) mJoint = model->findJoint(jointName);
    if (animNum != 0 && animNames) {
        for (s32 i = 0; (u32)i < (u32)animNum; i++) {
            Animator* animator = mAnimator;
            sead::SafeString* animName = &animNames[i];
            if (animator) {
                animator->loadResource_00169688(i, *animName, mModelResource);
                mAnimator->bind(i, mModel);
            }
        }
        Animator* animator2 = mAnimator;
        if (animator2) animator2->createBuffers(-1, -1, NULL);
        playAnim(0, 0);
    }
    if (materialAnimNum != 0 && materialAnimNames) {
        for (s32 j = 0; (u32)j < (u32)materialAnimNum; j++) {
            Animator* materialAnimator = mMaterialAnimator;
            sead::SafeString* materialAnimName = &materialAnimNames[j];
            if (materialAnimator) {
                materialAnimator->loadResource(j, *materialAnimName, mModelResource);
                mMaterialAnimator->bind(j, mModel);
            }
        }
        Animator* materialAnimator2 = mMaterialAnimator;
        if (materialAnimator2) materialAnimator2->createBuffers(-1, -1, NULL);
        playMaterialAnim(0, 0);
    }
    EnemyBase* owner2 = mOwner;
    owner2->mJointModels.mStartEnd.insertFront((sead::ListNode*)((u8*)this + owner2->mJointModels.mOffset));
    owner2->mJointModels.mCount++;
}

EnemyJointModel::EnemyJointModel(EnemyBase* owner, const sead::SafeString& jointName, s32 resourceIndex, s32 modelIndex, sead::SafeString* animNames, s32 animNum, sead::SafeString* materialAnimNames, s32 materialAnimNum, u8 partFlags)
    : EnemySubModel(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mOwner = owner;
    mModel = NULL;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mFollowsOwnerScale = false;
    mIsShown = false;
    createModel(resourceIndex, modelIndex, animNum, 0.0f, materialAnimNum, partFlags);
    mNode.mPrev = NULL;
    mNode.mNext = NULL;
    mJoint = 0;
    ActorModel* model = mOwner->mModel;
    if (model) mJoint = model->findJoint(jointName);
    if (animNum != 0 && animNames) {
        for (s32 i = 0; (u32)i < (u32)animNum; i++) {
            Animator* animator = mAnimator;
            sead::SafeString* animName = &animNames[i];
            if (animator) {
                animator->loadResource_00169688(i, *animName, mModelResource);
                mAnimator->bind(i, mModel);
            }
        }
        Animator* animator2 = mAnimator;
        if (animator2) animator2->createBuffers(-1, -1, NULL);
        playAnim(0, 0);
    }
    if (materialAnimNum != 0 && materialAnimNames) {
        for (s32 j = 0; (u32)j < (u32)materialAnimNum; j++) {
            Animator* materialAnimator = mMaterialAnimator;
            sead::SafeString* materialAnimName = &materialAnimNames[j];
            if (materialAnimator) {
                materialAnimator->loadResource(j, *materialAnimName, mModelResource);
                mMaterialAnimator->bind(j, mModel);
            }
        }
        Animator* materialAnimator2 = mMaterialAnimator;
        if (materialAnimator2) materialAnimator2->createBuffers(-1, -1, NULL);
        playMaterialAnim(0, 0);
    }
    EnemyBase* owner2 = mOwner;
    owner2->mJointModels.mStartEnd.insertFront((sead::ListNode*)((u8*)this + owner2->mJointModels.mOffset));
    owner2->mJointModels.mCount++;
}

EnemyJointModel::~EnemyJointModel()
{

}

s32 EnemyBase::getAnimBlend(s32 blendFrames)
{
    return blendFrames < 0 ? mAnimBlend : blendFrames;
}
