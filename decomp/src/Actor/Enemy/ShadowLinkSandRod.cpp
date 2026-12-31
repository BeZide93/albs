#include "Actor/Enemy/ShadowLinkSandRod.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjSandRod.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/SinCos.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ShadowLinkSandRod::loadModel()
{
    s32 arg[15];
    sead::Heap* prevHeap;
    sead::Heap* heap = unk8.mHeap;
    if (!heap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(heap);
    }
    ModelData* itemModel = sPlayerObjectMgr->mModelResources->getItemModel(6, (u8)mLevel, 0);
    new (((ModelCreateArg*)arg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)arg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)arg)->mModelData = itemModel;
    ((ModelCreateArg*)arg)->mSource = NULL;
    ((ModelCreateArg*)arg)->mSharesMaterials = true;
    ((ModelCreateArg*)arg)->unk1D = 0;
    ((ModelCreateArg*)arg)->mCommandHeap = NULL;
    ((ModelCreateArg*)arg)->mSkeletonState = NULL;
    ((ModelCreateArg*)arg)->mMaterialStates = NULL;
    ((ModelCreateArg*)arg)->unk2C = 0;
    ((ModelCreateArg*)arg)->unk39 = 0xC4;
    ((ModelCreateArg*)arg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)arg)->unk28 = 0;
    ((ModelCreateArg*)arg)->mModelKind = 1;
    ((ModelCreateArg*)arg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)arg));
    mModel = actorModel;
    setModelLighting(actorModel, 1);
    mModel->mTiltBackRate = 0.0f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 leftHandJoint = owner->mLinkModel.mLeftHandJoint;
    copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint]);
    mModel->updateMatrix();
    mStateMachine.change(cState_Wait);
    sead::Heap* heap3 = prevHeap;
    if ((u32)(s32)prevHeap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap3);
}

void ShadowLinkSandRod::onPutAway()
{
    Actor* actor = sActorMgr->mTable.findById(mSandRodId);
    ObjSandRod* objSandRod = sead::DynamicCast<ObjSandRod>(actor);
    if (objSandRod) objSandRod->cancel();
    mStateMachine.change(cState_Wait);
}

void ShadowLinkSandRod::executeAttack()
{
    if (bits(mOwner->mLinkModel.mUpperAnimator->mTracks->mFrame) + (s32)(s32)0xC0000000 != 0x1200000) return;
    Actor* actor = sActorMgr->mTable.findById(mSandRodId);
    ObjSandRod* objSandRod = sead::DynamicCast<ObjSandRod>(actor);
    if (!objSandRod) return;
    objSandRod->createPillars();
}

void ShadowLinkSandRod::updateModel()
{
    copyVisibility(mModel);
    copyColors(mModel);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 leftHandJoint = owner->mLinkModel.mLeftHandJoint;
    copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint]);
    mModel->updateMatrix();
}

void ShadowLinkSandRod::enterWait()
{
    unk3C = 1;
}

void ShadowLinkSandRod::exitAttack(s32 next)
{

}

void ShadowLinkSandRod::enterAttack()
{

}

void ShadowLinkSandRod::setModelVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
}

void ShadowLinkSandRod::update()
{
    if (!mHasCreated) {
        EnemyShadowLink* owner = mOwner;
        s32 targetAngle = owner->mTargetAngle;
        if (owner->mAngle == targetAngle) {
            mSandRodId = ObjSandRod::create(owner->mId, &owner->mPosition, targetAngle, mSandRodId, mLevel >= 2 ? 1 : 0);
            mHasCreated = true;
        }
    }
    mStateMachine.execute();
}

void ShadowLinkSandRod::onTakeOut()
{
    mHasCreated = false;
    mStateMachine.change(cState_Wait);
}

void ShadowLinkSandRod::use(s16 action)
{
    mStateMachine.change(cState_Attack);
}

void ShadowLinkSandRod::executeWait()
{

}

ShadowLinkSandRod::ShadowLinkSandRod(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    mModel = NULL;
    mSandRodId = 0;
    unk3C = 0;
    mHasCreated = false;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkSandRod::enterWait, &ShadowLinkSandRod::executeWait, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkSandRod::enterAttack, &ShadowLinkSandRod::executeAttack, &ShadowLinkSandRod::exitAttack);
    mStateMachine.change(cState_Wait);
}
