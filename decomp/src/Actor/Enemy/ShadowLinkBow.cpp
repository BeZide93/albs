#include "Actor/Enemy/ShadowLinkBow.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersAreaPlayerStateCheck.hpp"
#include "Types.hpp"

void ShadowLinkBow::loadModel()
{
    s32 arg[16];
    sead::Heap* prevHeap;
    sead::Heap* modelHeap = unk8.mHeap;
    if (!modelHeap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(modelHeap);
    }
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    field<s32>(arg, 0x3C) = (s32)modelResources;
    ModelData* itemModel = modelResources->getItemModel(2, (u8)mLevel, 0);
    new (arg) sead::SafeString((const char*)data_006C57E0);
    field<s32>(arg, 0x10) = (s32)itemModel;
    field<s32>(arg, 0x14) = 0;
    new ((void*)((s32)arg + 8)) sead::SafeString((const char*)data_006C57E0);
    field<u8>(arg, 0x38) = 1;
    field<u8>(arg, 0x1D) = 0;
    field<s32>(arg, 0x30) = 0;
    field<s32>(arg, 0x34) = 0;
    field<s32>(arg, 0x24) = 0;
    field<s32>(arg, 0x2C) = 0;
    field<s32>(arg, 0x20) = 0;
    field<s32>(arg, 0x28) = 0;
    field<u8>(arg, 0x39) = 0xC4;
    field<u8>(arg, 0x1C) = 1;
    field<s32>(arg, 0x18) = 1;
    ActorModel* actorModel = createActorModel((ModelCreateArg*)arg);
    mBowModel = actorModel;
    setModelLighting(actorModel, 1);
    ModelData* itemModel7 = ((PlayerModelResources*)field<s32>(arg, 0x3C))->getItemModel(0, (u8)mLevel, 0);
    new (arg) sead::SafeString((const char*)data_006C57E0);
    field<s32>(arg, 0x10) = (s32)itemModel7;
    field<s32>(arg, 0x14) = 0;
    new ((void*)((s32)arg + 8)) sead::SafeString((const char*)data_006C57E0);
    field<u8>(arg, 0x38) = 1;
    field<u8>(arg, 0x1D) = 0;
    field<s32>(arg, 0x30) = 0;
    field<s32>(arg, 0x34) = 0;
    field<s32>(arg, 0x24) = 0;
    field<s32>(arg, 0x2C) = 0;
    field<s32>(arg, 0x20) = 0;
    field<s32>(arg, 0x28) = 0;
    field<u8>(arg, 0x39) = 0xC4;
    field<u8>(arg, 0x1C) = 1;
    field<s32>(arg, 0x18) = 1;
    ActorModel* actorModel2 = createActorModel((ModelCreateArg*)arg);
    mArrowModel = actorModel2;
    setModelLighting(actorModel2, 1);
    mBowModel->mTiltBackRate = 0.0f;
    updateBow();
    mStateMachine.change(cState_Wait);
    sead::Heap* heap3 = prevHeap;
    if ((u32)(s32)prevHeap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap3);
}

void ShadowLinkBow::onPutAway()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkBow::executeAttack()
{

}

void ShadowLinkBow::enterWait()
{
    mHasArrow = true;
    mIsShooting = false;
}

void ShadowLinkBow::exitAttack(s32 next)
{

}

void ShadowLinkBow::enterAttack()
{
    mIsShooting = true;
}

void ShadowLinkBow::updateModel()
{
    copyVisibility(mBowModel);
    if (!mHasArrow) {
        mArrowModel->setVisible(false);
    } else {
        copyVisibility(mArrowModel);
    }
    copyColors(mBowModel);
    copyColors(mArrowModel);
    updateBow();
}

// Puts the bow into the right hand and the arrow in front of the shadow Link, and shoots it when asked to.
void ShadowLinkBow::updateBow()
{
    sead::Vector3f arrowOffset;
    sead::Vector3f shotPosition;
    sead::Matrix34f arrowMatrix;
    f32 x;
    ActorModel* bowModel = mBowModel;
    bowModel->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 rightHandJoint = owner->mLinkModel.mRightHandJoint;
    copyMatrix(&bowModel->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[rightHandJoint]);
    mBowModel->updateMatrix();
    if (mHasArrow) {
        EnemyShadowLink* owner2 = mOwner;
        makeMatrixY(&arrowMatrix, owner2->mAngle, &owner2->mPosition);
        arrowOffset = *&sShadowLinkBowArrowOffset;
        rotateY(&arrowOffset, mOwner->mAngle);
        f32 x17 = arrowMatrix.m[2][3] + arrowOffset.z;
        f32 x18 = arrowMatrix.m[1][3] + arrowOffset.y;
        arrowMatrix.m[0][3] = arrowMatrix.m[0][3] + arrowOffset.x + sShadowLinkBowArrowShift.x;
        arrowMatrix.m[1][3] = x18 + sShadowLinkBowArrowShift.y;
        arrowMatrix.m[2][3] = x17 + sShadowLinkBowArrowShift.z;
        ActorModel* arrowModel = mArrowModel;
        arrowModel->mFlags |= 0x40000000;
        copyMatrix(&arrowModel->mMatrix, &arrowMatrix);
        mArrowModel->updateMatrix();
        if (mIsShooting) {
            mHasArrow = false;
            mIsShooting = false;
            shotPosition.x = arrowMatrix.m[0][3];
            shotPosition.y = arrowMatrix.m[1][3];
            shotPosition.z = arrowMatrix.m[2][3];
            shotPosition.y = mOwner->mPosition.y + sShadowLinkBowArrowOffset.y;
            EnemyShadowLink* owner3 = mOwner;
            ObjArrow::shoot(&shotPosition, owner3->mAngle, 4, owner3->mId, 0.0f, mLevel);
            s8 level = mLevel;
            if (level >= 2) {
                EnemyShadowLink* owner4 = mOwner;
                ObjArrow::shoot(&shotPosition, owner4->mAngle + sShadowLinkBowSpreadAngle, 4, owner4->mId, 0.0f, level);
                EnemyShadowLink* owner5 = mOwner;
                ObjArrow::shoot(&shotPosition, owner5->mAngle - sShadowLinkBowSpreadAngle, 4, owner5->mId, 0.0f, mLevel);
            }
        }
    }
}

void ShadowLinkBow::setModelVisible(bool isVisible)
{
    mArrowModel->setVisible(isVisible);
    mBowModel->setVisible(isVisible);
}

void ShadowLinkBow::update()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void ShadowLinkBow::onTakeOut()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkBow::use(s16 action)
{
    mStateMachine.change(cState_Attack);
}

void ShadowLinkBow::executeWait()
{

}

ShadowLinkBow::ShadowLinkBow(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    mBowModel = NULL;
    mArrowModel = NULL;
    mIsShooting = false;
    mHasArrow = false;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkBow::enterWait, &ShadowLinkBow::executeWait, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkBow::enterAttack, &ShadowLinkBow::executeAttack, &ShadowLinkBow::exitAttack);
    mStateMachine.change(cState_Wait);
}
