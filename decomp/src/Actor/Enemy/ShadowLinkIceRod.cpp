#include "Actor/Enemy/ShadowLinkIceRod.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjIceRod.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojBeamos.hpp"
#include "Types.hpp"

void ShadowLinkIceRod::loadModel()
{
    s32 arg[15];
    sead::Heap* prevHeap;
    sead::Heap* modelHeap = unk8.mHeap;
    if (!modelHeap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(modelHeap);
    }
    ModelData* itemModel = sPlayerObjectMgr->mModelResources->getItemModel(7, (u8)mLevel, 0);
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

void ShadowLinkIceRod::onPutAway()
{
    Actor* actor = sActorMgr->mTable.findById(mIceRodId);
    ObjIceRod* objIceRod = sead::DynamicCast<ObjIceRod>(actor);
    if (objIceRod) objIceRod->cancel();
    mStateMachine.change(cState_Wait);
}

void ShadowLinkIceRod::executeAttack()
{
    if (bits(mOwner->mLinkModel.mUpperAnimator->mTracks->mFrame) + (s32)(s32)0xC0000000 != 0x1200000) return;
    Actor* actor = sActorMgr->mTable.findById(mIceRodId);
    ObjIceRod* objIceRod = sead::DynamicCast<ObjIceRod>(actor);
    if (!objIceRod) return;
    objIceRod->dropIcicles();
}

void ShadowLinkIceRod::updateModel()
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

void ShadowLinkIceRod::enterWait()
{
    mIsWaiting = true;
}

void ShadowLinkIceRod::exitAttack(s32 next)
{

}

void ShadowLinkIceRod::enterAttack()
{

}

void ShadowLinkIceRod::setModelVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
}

void ShadowLinkIceRod::update()
{
    if (!mHasIceRod) {
        EnemyShadowLink* owner = mOwner;
        s32 targetAngle = owner->mTargetAngle;
        if (owner->mAngle == targetAngle) {
            mIceRodId = ObjIceRod::create(owner->mId, &owner->mPosition, targetAngle, mLevel >= 2 ? 1 : 0);
            mHasIceRod = true;
        }
    }
    mStateMachine.execute();
}

void ShadowLinkIceRod::onTakeOut()
{
    mHasIceRod = false;
    mStateMachine.change(cState_Wait);
}

void ShadowLinkIceRod::use(s16 action)
{
    mStateMachine.change(cState_Attack);
}

void ShadowLinkIceRod::executeWait()
{

}

ShadowLinkIceRod::ShadowLinkIceRod(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    mModel = NULL;
    mIceRodId = 0;
    mIsWaiting = false;
    mHasIceRod = false;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkIceRod::enterWait, &ShadowLinkIceRod::executeWait, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkIceRod::enterAttack, &ShadowLinkIceRod::executeAttack, &ShadowLinkIceRod::exitAttack);
    mStateMachine.change(cState_Wait);
}

s32 ObjIceRod::create(s32 ownerId, sead::Vector3f* position, s32 angle, bool isLv2)
{
    s32 param[177];
    sead::Vector3f direction;
    sead::Matrix33f tilt;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjIceRod);
    ((ActorParam*)param)->mPosition = *position;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mRoom = -1;
    ((ActorParam*)param)->mFloatArg = isLv2 ? 1.0f : 0.0f;
    s32 flags = field<s32>(((ActorParam*)param), 0x2C0);
    ((ActorParam*)param)->mParentId = ownerId;
    field<s32>(((ActorParam*)param), 0x2C0) = flags | 1;
    makeVector(&direction, angle, 1.0f);
    direction.y = 0.0f;
    sWorldRenderer->makeTiltMatrix(&tilt, &direction, 1.0f, 0.5f);
    ActorBase* rod = sActorMgr->spawn(((ActorParam*)param), 0);
    return rod->mId;
}
