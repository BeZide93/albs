#include "Actor/Enemy/ShadowLinkFruit.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyMgr.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkBoomerang.hpp"
#include "Actor/Enemy/ShadowLinkBottle.hpp"
#include "Actor/Enemy/ShadowLinkBow.hpp"
#include "Actor/Enemy/ShadowLinkFireRod.hpp"
#include "Actor/Enemy/ShadowLinkHammer.hpp"
#include "Actor/Enemy/ShadowLinkHookShot.hpp"
#include "Actor/Enemy/ShadowLinkIceRod.hpp"
#include "Actor/Enemy/ShadowLinkInsectNet.hpp"
#include "Actor/Enemy/ShadowLinkSandRod.hpp"
#include "Actor/Enemy/ShadowLinkShield.hpp"
#include "Actor/Enemy/ShadowLinkSword.hpp"
#include "Actor/Enemy/ShadowLinkTornadeRod.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/Enemy/ShadowLinkWeaponsFar.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/SinCos.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Used by the fruit that stops everybody.
void PlayerMgr::damageWithDizziness(s32 damage)
{
    mStateMgr->damageWithDizziness(damage);
}

void ShadowLinkFruit::loadModel()
{
    s32 arg[15];
    sead::Heap* oldHeap;
    sead::Heap* heap = unk8.mHeap;
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    if (!heap) {
        oldHeap = (sead::Heap*)1;
    } else {
        oldHeap = sHeapMgr->setCurrentHeap(heap);
    }
    H3dModel* models = modelResources->mModels[24];
    new (((ModelCreateArg*)arg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)arg)->mModelData = (ModelData*)models;
    ((ModelCreateArg*)arg)->mSource = NULL;
    new (&((ModelCreateArg*)arg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)arg)->mSharesMaterials = true;
    ((ModelCreateArg*)arg)->unk1D = 0;
    ((ModelCreateArg*)arg)->mSkeletonState = NULL;
    ((ModelCreateArg*)arg)->mMaterialStates = NULL;
    ((ModelCreateArg*)arg)->mCommandHeap = NULL;
    ((ModelCreateArg*)arg)->unk2C = 0;
    ((ModelCreateArg*)arg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)arg)->unk28 = 0;
    ((ModelCreateArg*)arg)->unk39 = 0xC4;
    ((ModelCreateArg*)arg)->mModelKind = 1;
    ((ModelCreateArg*)arg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)arg));
    mStopFruitModel = actorModel;
    setModelLighting(actorModel, 1);
    H3dModel* models2 = modelResources->mModels[23];
    new (((ModelCreateArg*)arg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)arg)->mModelData = (ModelData*)models2;
    ((ModelCreateArg*)arg)->mSource = NULL;
    new (&((ModelCreateArg*)arg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)arg)->mSharesMaterials = true;
    ((ModelCreateArg*)arg)->unk1D = 0;
    ((ModelCreateArg*)arg)->mSkeletonState = NULL;
    ((ModelCreateArg*)arg)->mMaterialStates = NULL;
    ((ModelCreateArg*)arg)->mCommandHeap = NULL;
    ((ModelCreateArg*)arg)->unk2C = 0;
    ((ModelCreateArg*)arg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)arg)->unk28 = 0;
    ((ModelCreateArg*)arg)->unk39 = 0xC4;
    ((ModelCreateArg*)arg)->mModelKind = 1;
    ((ModelCreateArg*)arg)->mFlags = 1;
    ActorModel* actorModel2 = createActorModel(((ModelCreateArg*)arg));
    mEscapeFruitModel = actorModel2;
    setModelLighting(actorModel2, 1);
    mStopFruitModel->mTiltBackRate = 0.0f;
    mEscapeFruitModel->mTiltBackRate = 0.0f;
    ActorModel* stopFruitModel = mStopFruitModel;
    stopFruitModel->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 leftHandJoint = owner->mLinkModel.mLeftHandJoint;
    copyMatrix(&stopFruitModel->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint]);
    stopFruitModel->updateMatrix();
    ActorModel* escapeFruitModel = mEscapeFruitModel;
    escapeFruitModel->mFlags |= 0x40000000;
    EnemyShadowLink* owner2 = mOwner;
    s32 leftHandJoint2 = owner2->mLinkModel.mLeftHandJoint;
    copyMatrix(&escapeFruitModel->mMatrix, &owner2->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint2]);
    escapeFruitModel->updateMatrix();
    mStopFruitModel->setVisible(false);
    mEscapeFruitModel->setVisible(false);
    mStateMachine.change(cState_Wait);
    sead::Heap* heap3 = oldHeap;
    if ((u32)(s32)oldHeap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap3);
}

void ShadowLinkFruit::onPutAway()
{

}

void ShadowLinkFruit::updateModel()
{
    copyVisibility(mIsEscapeFruit == 1 ? mEscapeFruitModel : mStopFruitModel);
    copyColors(mIsEscapeFruit == 1 ? mEscapeFruitModel : mStopFruitModel);
    ActorModel* actorModel = mIsEscapeFruit == 1 ? mEscapeFruitModel : mStopFruitModel;
    actorModel->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 leftHandJoint = owner->mLinkModel.mLeftHandJoint;
    copyMatrix(&actorModel->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint]);
    actorModel->updateMatrix();
}

void ShadowLinkFruit::enterWait()
{

}

void ShadowLinkWeapons::hideModels()
{
    mSword.ShadowLinkSword::setModelVisible(false);
    mShield.ShadowLinkShield::setModelVisible(false);
    mBow.ShadowLinkBow::setModelVisible(false);
    mBoomerang.ShadowLinkBoomerang::setModelVisible(false);
    mFireRod.ShadowLinkFireRod::setModelVisible(false);
    mIceRod.ShadowLinkIceRod::setModelVisible(false);
    mSandRod.ShadowLinkSandRod::setModelVisible(false);
    mTornadeRod.ShadowLinkTornadeRod::setModelVisible(false);
    mHammer.ShadowLinkHammer::setModelVisible(false);
    mHookShot.ShadowLinkHookShot::setModelVisible(false);
    mInsectNet.ShadowLinkInsectNet::setModelVisible(false);
    mBottle.ShadowLinkBottle::setModelVisible(false);
    mFruit.ShadowLinkFruit::setModelVisible(false);
}

void ShadowLinkFruit::setModelVisible(bool isVisible)
{
    (mIsEscapeFruit == 1 ? mEscapeFruitModel : mStopFruitModel)->setVisible(isVisible);
}

void ShadowLinkFruit::update()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void ShadowLinkFruit::onTakeOut()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkFruit::use(s16 action)
{
    ShadowLinkMgr* shadowLinkMgr = sShadowLinkMgr;
    if (mIsEscapeFruit != 0) {
        shadowLinkMgr->useItem(cShadowLinkItem_EscapeFruit);
        mOwner->mWeapons.removeItem(cShadowLinkItem_EscapeFruit);
        return;
    }
    shadowLinkMgr->useItem(cShadowLinkItem_StopFruit);
    mOwner->mWeapons.removeItem(cShadowLinkItem_StopFruit);
    sPlayerMgr->damageWithDizziness(0);
    sEnemyMgr->useDalian(mOwner);
}

void ShadowLinkFruit::executeWait()
{

}

ShadowLinkFruit::ShadowLinkFruit(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    mStopFruitModel = NULL;
    mEscapeFruitModel = NULL;
    mIsEscapeFruit = 0;
    mStateMachine.initialize(this, 1);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkFruit::enterWait, &ShadowLinkFruit::executeWait, NULL);
    mStateMachine.change(cState_Wait);
}

void ShadowLinkWeapons::removeItem(ShadowLinkItem item)
{
    if (mItemX == item) {
        mItemX = cShadowLinkItem_None;
    } else if (mItemY == item) {
        mItemY = cShadowLinkItem_None;
    }
}
