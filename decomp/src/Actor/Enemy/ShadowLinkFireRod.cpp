#include "Actor/Enemy/ShadowLinkFireRod.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjFireBall.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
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

void ObjFireBall::setShotByShadowLink()
{
    sCollisionMgr->removeCollider(&mCollider);
    sCollisionMgr->addCollider(&mCollider, 3);
    mCollider.mAttr.unk12 = 0x1F00;
    mCollider.mContactDelegate = (ContactDelegate*)&mAttackDelegate;
    sCollisionMgr->removeCollider(&mLowCollider);
    sCollisionMgr->addCollider(&mLowCollider, 3);
    mLowCollider.mAttr.unk12 = 0x1F00;
    mLowCollider.mContactDelegate = (ContactDelegate*)&mAttackDelegate;
    CollisionShape* shape = mCollider.mShape;
    shape->mFlags |= 0x40000;
    CollisionShape* shape2 = mLowCollider.mShape;
    shape2->mFlags |= 0x40000;
}

void ShadowLinkFireRod::loadModel()
{
    s32 modelCreateArg[15];
    sead::Heap* oldHeap;
    sead::Heap* heap = unk8.mHeap;
    if (!heap) {
        oldHeap = (sead::Heap*)1;
    } else {
        oldHeap = sHeapMgr->setCurrentHeap(heap);
    }
    ModelData* itemModel = sPlayerObjectMgr->mModelResources->getItemModel(5, (u8)mLevel, 0);
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = itemModel;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelCreateArg));
    mModel = actorModel;
    setModelLighting(actorModel, 1);
    mModel->mTiltBackRate = 0.0f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 leftHandJoint = owner->mLinkModel.mLeftHandJoint;
    copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint]);
    mModel->updateMatrix();
    if (mCanShoot && mIsShootingWanted) {
        mCanShoot = false;
        EnemyShadowLink* owner2 = mOwner;
        ObjFireBall* objFireBall = ObjFireBall::create(&owner2->mPosition, &owner2->mVelocity, owner2->mAngle, mLevel > 1 ? 1 : 0, owner2->mId);
        if (objFireBall) objFireBall->setShotByShadowLink();
    }
    mStateMachine.change(cState_Wait);
    sead::Heap* heap3 = oldHeap;
    if ((u32)(s32)oldHeap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap3);
}

void ShadowLinkFireRod::onPutAway()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkFireRod::executeAttack()
{
    if (bits(mOwner->mLinkModel.mUpperAnimator->mTracks->mFrame) + (s32)(s32)0xC0000000 == 0x1200000) mIsShootingWanted = true;
}

void ShadowLinkFireRod::updateModel()
{
    copyVisibility(mModel);
    copyColors(mModel);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 joint = owner->mLinkModel.mLeftHandJoint;
    copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[joint]);
    mModel->updateMatrix();
    if (mCanShoot && mIsShootingWanted) {
        mCanShoot = false;
        EnemyShadowLink* owner2 = mOwner;
        ObjFireBall* objFireBall = ObjFireBall::create(&owner2->mPosition, &owner2->mVelocity, owner2->mAngle, mLevel > 1 ? 1 : 0, owner2->mId);
        if (objFireBall) objFireBall->setShotByShadowLink();
    }
}

void ShadowLinkFireRod::enterWait()
{
    mCanShoot = true;
    mIsShootingWanted = false;
}

void ShadowLinkFireRod::exitAttack(s32 next)
{

}

void ShadowLinkFireRod::enterAttack()
{

}

void ShadowLinkFireRod::setModelVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
}

void ShadowLinkFireRod::update()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void ShadowLinkFireRod::onTakeOut()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkFireRod::use(s16 action)
{
    mStateMachine.change(cState_Attack);
}

void ShadowLinkFireRod::executeWait()
{

}

ShadowLinkFireRod::ShadowLinkFireRod(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    mModel = NULL;
    mIsShootingWanted = false;
    mCanShoot = false;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkFireRod::enterWait, &ShadowLinkFireRod::executeWait, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkFireRod::enterAttack, &ShadowLinkFireRod::executeAttack, &ShadowLinkFireRod::exitAttack);
    mStateMachine.change(cState_Wait);
}
