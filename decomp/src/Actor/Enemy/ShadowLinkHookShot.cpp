#include "Actor/Enemy/ShadowLinkHookShot.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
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
#include "Resource/H3dHeader.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"
#include "Types.hpp"

extern s32 data_006A3288[];

void ShadowLinkHookShot::loadModel()
{
    s32 arg[15];
    sead::Heap* prevHeap;
    sead::Heap* heap = unk8.mHeap;
    if (!heap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(heap);
    }
    ModelData* modelData = sPlayerObjectMgr->mModelResources->findItemModel(4, (u8)mLevel, "Shooter");
    new (((ModelCreateArg*)arg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)arg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)arg)->mModelData = modelData;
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
    mHookMesh = mModel->findMesh("hook");
    mModel->mTiltBackRate = 0.0f;
    updateMatrix();
    mStateMachine.change(cState_Wait);
    sead::Heap* heap3 = prevHeap;
    if ((u32)(s32)prevHeap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap3);
}

void ShadowLinkHookShot::onPutAway()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkHookShot::executeAttack()
{

}

void ShadowLinkHookShot::exitPull(s32 next)
{

}

void ShadowLinkHookShot::enterPull()
{
    mIsShootingWanted = true;
}

void ShadowLinkHookShot::enterWait()
{
    mModel->setMeshVisible(true, mHookMesh);
    unk39 = 1;
    mIsShootingWanted = false;
}

void ShadowLinkHookShot::exitAttack(s32 next)
{

}

void ShadowLinkHookShot::enterAttack()
{
    mModel->setMeshVisible(false, mHookMesh);
    mIsShootingWanted = true;
}

void ShadowLinkHookShot::updateModel()
{
    copyVisibility(mModel);
    copyColors(mModel);
    updateMatrix();
}

void ShadowLinkHookShot::updateMatrix()
{
    sead::Vector3f position;
    f32 x;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 leftHandJoint = owner->mLinkModel.mLeftHandJoint;
    copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint]);
    mModel->updateMatrix();
    if (mIsShootingWanted) {
        mIsShootingWanted = false;
        EnemyShadowLink* owner2 = mOwner;
        s32 leftHandJoint2 = owner2->mLinkModel.mLeftHandJoint;
        sead::Matrix34f* handMatrix = &owner2->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint2];
        position.x = handMatrix->m[0][3];
        position.y = handMatrix->m[1][3];
        position.z = handMatrix->m[2][3];
        position.y = mOwner->mPosition.y + sShadowLinkHookShotOffset.y;
        s8 level = mLevel;
        EnemyShadowLink* owner3 = mOwner;
        mHookShotId = ObjHookShot::create(owner3->mId, &position, owner3->mAngle, level >= 2 ? 1 : 0, level == 0 ? 1 : 0);
    }
}

void ShadowLinkHookShot::setModelVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
}

void ShadowLinkHookShot::update()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 time = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = time;
    if (!events) return;
    events->update(true, (f32)(u32)time);
}

void ShadowLinkHookShot::onTakeOut()
{
    mStateMachine.change(cState_Wait);
    setModelVisible(true);
}

void ShadowLinkHookShot::use(s16 action)
{
    mStateMachine.change(cState_Attack);
}

void ShadowLinkHookShot::executePull()
{

}

void ShadowLinkHookShot::executeWait()
{

}

ShadowLinkHookShot::ShadowLinkHookShot(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    mModel = NULL;
    mIsShootingWanted = false;
    unk39 = 0;
    mHookShotId = 0;
    mHookMesh = 0;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkHookShot::enterWait, &ShadowLinkHookShot::executeWait, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkHookShot::enterAttack, &ShadowLinkHookShot::executeAttack, &ShadowLinkHookShot::exitAttack);
    mStateMachine.registerState(cState_Pull, "cState_Pull", &ShadowLinkHookShot::enterPull, &ShadowLinkHookShot::executePull, &ShadowLinkHookShot::exitPull);
}

ModelData* PlayerModelResources::findItemModel(s32 item, s32 level, const char* name)
{
    return loadItemModel(item, level)->findModel(name);
}

ModelData* PlayerModelResources::getItemModel(s32 item, s32 level, s32 index)
{
    ModelResource* modelResource = loadItemModel(item, level);
    return (u32)modelResource->mModels.mPtrNum > (u32)index ? (ModelData*)modelResource->mModels.unsafeAt(index) : NULL;
}

ModelResource* PlayerModelResources::loadItemModel(s32 item, s32 level)
{
    s32 arg[20];
    sead::FixedSafeString<256> path;
    ActorProfile* actorProfile = ActorProfile::get(cActorId_PlayerObject);
    sTextureResource = actorProfile->mModelResources[19];
    field<s32>(arg, 0x8) = 0;
    new (arg) sead::SafeString((const char*)data_006C57E0);
    field<s32>(arg, 0xC) = 0;
    field<s32>(arg, 0x10) = 32;
    field<s32>(arg, 0x14) = 0;
    field<s32>(arg, 0x1C) = 0;
    field<s32>(arg, 0x20) = 0;
    field<s32>(arg, 0x30) = (s32)"World";
    field<u8>(arg, 0x34) = 7;
    field<u8>(arg, 0x37) = 0;
    field<s32>(arg, 0x48) = 0;
    field<s32>(arg, 0x44) = 0;
    field<u8>(arg, 0x35) = 0xFF;
    const char* stringTop = path.mStringTop;
    field<s32>(arg, 0x18) = 0;
    field<s32>(arg, 0x24) = 0;
    field<s32>(arg, 0x2C) = (s32)data_006F5988;
    field<s32>(arg, 0x28) = 0;
    field<u8>(arg, 0x38) = 0;
    new ((void*)((s32)arg + 0x3C)) sead::SafeString(stringTop);
    field<u8>(arg, 0x4C) = 0;
    field<u8>(arg, 0x36) = 0xA;
    s32 v2 = data_006A3288[item * 4 + level];
    path.copy("PlayerItem/");
    path.append((const char*)v2, -1);
    path.append(".bch", -1);
    ModelResource* modelResource = sModelResourceMgr->load((ModelLoadArg*)arg);
    sTextureResource = NULL;
    return modelResource;
}
