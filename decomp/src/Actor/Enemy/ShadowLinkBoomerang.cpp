#include "Actor/Enemy/ShadowLinkBoomerangParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkBoomerang.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjBoomerangBase.hpp"
#include "Actor/Object/ObjBoomerangBaseParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Lets the boomerang hit the player.
void ObjBoomerangBase::setThrownByShadowLink()
{
    sCollisionMgr->removeCollider(&mCollider);
    sCollisionMgr->addCollider(&mCollider, 3);
    mCollider.mAttr.unk12 = 0x920;
    mCollider.mAttr.mDamageKind = 5;
}

void ShadowLinkBoomerang::loadModel()
{
    s32 modelArg[15];
    sead::Heap* prevHeap;
    sead::Heap* heap = unk8.mHeap;
    if (!heap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(heap);
    }
    ModelData* itemModel = sPlayerObjectMgr->mModelResources->getItemModel(1, (u8)mLevel, 0);
    new (((ModelCreateArg*)modelArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelArg)->mModelData = itemModel;
    ((ModelCreateArg*)modelArg)->mSource = NULL;
    ((ModelCreateArg*)modelArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelArg)->unk1D = 0;
    ((ModelCreateArg*)modelArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelArg)->unk2C = 0;
    ((ModelCreateArg*)modelArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelArg)->unk28 = 0;
    ((ModelCreateArg*)modelArg)->mModelKind = 1;
    ((ModelCreateArg*)modelArg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelArg));
    mModel = actorModel;
    setModelLighting(actorModel, 1);
    mModel->mTiltBackRate = 0.0f;
    updateHand();
    mStateMachine.change(cState_Wait);
    sead::Heap* heap3 = prevHeap;
    if ((u32)(s32)prevHeap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap3);
}

void ShadowLinkBoomerang::onPutAway()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkBoomerang::executeAttack()
{

}

void ShadowLinkBoomerang::enterWait()
{
    mIsInHand = true;
    mIsThrowWanted = false;
}

bool ShadowLinkBoomerang::canThrow()
{
    if (mThrownNum > 0) {
        s32 thrownNumMax = mThrownNumMax;
        ActorMgr* sActorMgr2 = sActorMgr;
        s32 firstThrown = mFirstThrown;
        if (thrownNumMax <= firstThrown) firstThrown -= thrownNumMax;
        if (!sActorMgr2->mTable.findById(mThrownIds[firstThrown])) {
            s32 thrownNum = mThrownNum;
            if (thrownNum > 0) {
                s32 nextFirst = mFirstThrown + 1;
                s32 idNumMax = mThrownNumMax;
                mFirstThrown = nextFirst;
                if (nextFirst >= idNumMax) mFirstThrown = 0;
                mThrownNum = thrownNum - 1;
            }
        } else if (mLevel < 2 || mThrownNum >= 3) {
            return false;
        }
    }
    return true;
}

void ShadowLinkBoomerang::exitAttack(s32 next)
{

}

void ShadowLinkBoomerang::enterAttack()
{
    mIsThrowWanted = true;
}

void ShadowLinkBoomerang::updateModel()
{
    ActorModel* model = mModel;
    if (!mIsInHand) {
        model->setVisible(false);
    } else {
        copyVisibility(model);
    }
    copyColors(mModel);
    updateHand();
}

// Holds the model in the left hand, or throws the boomerang.
void ShadowLinkBoomerang::updateHand()
{
    s32 param[177];
    f32 x;
    if (mIsInHand) {
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        EnemyShadowLink* owner = mOwner;
        s32 leftHandJoint = owner->mLinkModel.mLeftHandJoint;
        copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint]);
        mModel->updateMatrix();
        if (mIsThrowWanted) {
            mIsInHand = false;
            EnemyShadowLink* owner2 = mOwner;
            s32 leftHandJoint2 = owner2->mLinkModel.mLeftHandJoint;
            sead::Matrix34f* matrix34f = &owner2->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint2];
            f32 handX = matrix34f->m[0][3];
            f32 handY = matrix34f->m[1][3];
            f32 handZ = matrix34f->m[2][3];
            ((ActorParam*)param)->mAngleY = 0;
            ((ActorParam*)param)->mAngleZ = 0;
            ((ActorParam*)param)->mAngleX = 0;
            ((ActorParam*)param)->mPlacementType = 0;
            ((ActorParam*)param)->mParentId = 0;
            field<s32>(((ActorParam*)param), 0x2C0) = 0;
            ((ActorParam*)param)->reset();
            s8 level = mLevel;
            if (level == 0) {
                ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjBoomerangRental);
            } else if (level == 1) {
                ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjBoomerang);
            } else if (level == 2) {
                ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjBoomerangHypha);
            }
            ((ActorParam*)param)->mPosition.x = handX;
            ((ActorParam*)param)->mPosition.y = handY;
            ((ActorParam*)param)->mPosition.z = handZ;
            ((ActorParam*)param)->mAngleY = mOwner->mAngle;
            ((ActorParam*)param)->mParentId = mOwner->mId;
            ((ActorParam*)param)->mArgs[1] = mLevel;
            ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)param), 0);
            if (actorBase) {
                ((ObjBoomerangBase*)actorBase)->setThrownByShadowLink();
                s32 thrownNum = mThrownNum;
                s32 thrownNumMax = mThrownNumMax;
                s32 id = actorBase->mId;
                if (thrownNumMax > thrownNum) {
                    mThrownNum = thrownNum + 1;
                    s32 slot = thrownNum + mFirstThrown;
                    if (thrownNumMax <= slot) slot -= thrownNumMax;
                    mThrownIds[slot] = id;
                }
            }
        }
    }
}

void ShadowLinkBoomerang::setModelVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
}

void ShadowLinkBoomerang::update()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ShadowLinkBoomerang::onTakeOut()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkBoomerang::use(s16 action)
{
    mStateMachine.change(cState_Attack);
}

void ShadowLinkBoomerang::executeWait()
{

}

ShadowLinkBoomerang::ShadowLinkBoomerang(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    mModel = NULL;
    mIsThrowWanted = false;
    mIsInHand = false;
    mThrownIds = NULL;
    mThrownNumMax = 0;
    mFirstThrown = 0;
    mThrownNum = 0;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkBoomerang::enterWait, &ShadowLinkBoomerang::executeWait, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkBoomerang::enterAttack, &ShadowLinkBoomerang::executeAttack, &ShadowLinkBoomerang::exitAttack);
    mStateMachine.change(cState_Wait);
    void* thrownIds = operator new[](0xC, NULL, 4);
    if (thrownIds) {
        __aeabi_vec_ctor_nocookie_nodtor(thrownIds, (void*)&constructActorHandle, 4, 3);
        if (thrownIds) {
            mThrownNum = 0;
            mThrownIds = (s32*)thrownIds;
            mThrownNumMax = 3;
            mFirstThrown = 0;
        }
    }
}
