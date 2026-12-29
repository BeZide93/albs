#include "Actor/Enemy/ShadowLinkHintGlasses.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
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
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ShadowLinkHintGlasses::loadModel()
{
    s32 createArg[15];
    sead::Heap* prevHeap;
    sead::Heap* heap = unk8.mHeap;
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    if (!heap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(heap);
    }
    H3dModel* models = modelResources->mModels[22];
    new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mModelData = (ModelData*)models;
    ((ModelCreateArg*)createArg)->mSource = NULL;
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->unk1D = 0;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ((ModelCreateArg*)createArg)->mModelKind = 1;
    ((ModelCreateArg*)createArg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)createArg));
    mModel = actorModel;
    setModelLighting(actorModel, 1);
    mModel->mTiltBackRate = 0.0f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 headJoint = owner->mLinkModel.mHeadJoint;
    copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[headJoint]);
    mModel->updateMatrix();
    mStateMachine.change(cState_Wait);
    sead::Heap* heap3 = prevHeap;
    if ((u32)(s32)prevHeap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap3);
}

void ShadowLinkHintGlasses::onPutAway()
{

}

void ShadowLinkHintGlasses::updateModel()
{
    mModel->setVisible(mIsUsed);
    if (!mIsUsed) return;
    copyVisibility(mModel);
    copyColors(mModel);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 headJoint = owner->mLinkModel.mHeadJoint;
    copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[headJoint]);
    mModel->updateMatrix();
}

void ShadowLinkHintGlasses::enterWait()
{

}

void ShadowLinkHintGlasses::setModelVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
}

void ShadowLinkHintGlasses::update()
{
    if (mIsUsed) {
        s32 framesLeft = (s16)((u16)mTimer - 1);
        mTimer = framesLeft;
        if (framesLeft <= 0) mIsUsed = false;
        mStateMachine.execute();
    }
}

void ShadowLinkHintGlasses::onTakeOut()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkHintGlasses::use(s16 action)
{
    mIsUsed = true;
    mTimer = (s32)getRandom()->getU32(0x1B9) + 0x3C;
}

void ShadowLinkHintGlasses::executeWait()
{

}

ShadowLinkHintGlasses::ShadowLinkHintGlasses(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    mModel = NULL;
    mTimer = 0;
    mIsUsed = false;
    mStateMachine.initialize(this, 1);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkHintGlasses::enterWait, &ShadowLinkHintGlasses::executeWait, NULL);
    mStateMachine.change(cState_Wait);
}
