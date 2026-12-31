#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkInsectNet.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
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
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_006993EC;
extern s32 data_006993F0;
extern u8 data_006993FC[];

void ShadowLinkInsectNet::loadModel()
{
    s32 arg[15];
    sead::Heap* prevHeap;
    sead::Heap* heap = unk8.mHeap;
    if (!heap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(heap);
    }
    ModelData* itemModel = sPlayerObjectMgr->mModelResources->getItemModel(0xA, (u8)mLevel, 0);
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
    mModel = createActorModel(((ModelCreateArg*)arg));
    mHitJoint = mModel->findJoint("Hit");
    setModelLighting(mModel, 1);
    mCollider.mAttr.mHitKind = cHitKind_Net;
    mCollider.mAttr.mDamageKind = 0;
    if (mLevel > 1) {
        mCollider.mAttr.mDamage = 8;
    } else {
        mCollider.mAttr.mDamage = 1;
    }
    mModel->mTiltBackRate = 0.0f;
    updateMatrix();
    mStateMachine.change(cState_Wait);
    sead::Heap* heapToRestore = prevHeap;
    if ((u32)(s32)prevHeap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heapToRestore);
}

void ShadowLinkInsectNet::onPutAway()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkInsectNet::executeAttack()
{
    if (!mHasHitPlayer) return;
    sCollisionMgr->removeCollider(&mCollider);
}

void ShadowLinkInsectNet::enterWait()
{

}

void ShadowLinkInsectNet::exitAttack(s32 next)
{
    sCollisionMgr->removeCollider(&mCollider);
}

void ShadowLinkInsectNet::enterAttack()
{
    mHasHitPlayer = false;
    sCollisionMgr->addCollider(&mCollider, 3);
    if (mLevel < 2) {
        sSoundMgr->playShadowLinkSE("SE_PL_Net_SWING", NULL);
        return;
    }
    sSoundMgr->playShadowLinkSE("SE_PL_Net_SWING_Lv2", NULL);
}

void ShadowLinkInsectNet::updateModel()
{
    copyVisibility(mModel);
    copyColors(mModel);
    updateMatrix();
}

void ShadowLinkInsectNet::updateMatrix()
{
    f32 x;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 leftHandJoint = owner->mLinkModel.mLeftHandJoint;
    copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint]);
    mModel->updateMatrix();
    s32 hitJoint = mHitJoint;
    sead::Matrix34f* hitMatrix = &mOwner->mWeapons.mInsectNet.mModel->mSkeletonState->mMatrices[hitJoint];
    f32 hitY = hitMatrix->m[1][3];
    f32 hitZ = hitMatrix->m[2][3];
    mShape.mPosition.x = hitMatrix->m[0][3];
    mShape.mPosition.y = hitY;
    mShape.mPosition.z = hitZ;
    mShape.mRadius = 0.8f;
    mShape.update();
}

void ShadowLinkInsectNet::setModelVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
}

void ShadowLinkInsectNet::update()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 time = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = time;
    if (!events) return;
    events->update(true, (f32)(u32)time);
}

bool ShadowLinkInsectNet::onContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_PlayerObject) mHasHitPlayer = true;
    }
    return true;
}

void ShadowLinkInsectNet::onTakeOut()
{
    mStateMachine.change(cState_Attack);
}

void ShadowLinkInsectNet::use(s16 action)
{
    mStateMachine.change(cState_Attack);
}

void ShadowLinkInsectNet::executeWait()
{

}

ShadowLinkInsectNet::ShadowLinkInsectNet(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    s32 ownerId;
    f32 x;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mHasHitPlayer = false;
    mShape.mPosition.x = 0.0f;
    mShape.mPosition.y = 0.0f;
    mShape.mPosition.z = 0.0f;
    mShape.mPrevPosition.x = 0.0f;
    mShape.mPrevPosition.y = 0.0f;
    mShape.mPrevPosition.z = 0.0f;
    mShape.mLastPosition.x = 0.0f;
    mShape.mLastPosition.y = 0.0f;
    mShape.mLastPosition.z = 0.0f;
    mShape.mAttribute = 0;
    mShape.mFlags = 0;
    mShape.mIsPlaced = false;
    mShape.mMin.x = 3.40282347e38f;
    mShape.mMin.y = 3.40282347e38f;
    mShape.mMin.z = 3.40282347e38f;
    mShape.mMax.x = -3.40282347e38f;
    mShape.mMax.y = -3.40282347e38f;
    mShape.mMax.z = -3.40282347e38f;
    mShape.unk4C = 0;
    mShape.unk50 = 0;
    mShape.mType = cCollisionShapeType_Sphere;
    mShape.mRadius = 0.0f;
    mContactDelegate.mOwner = NULL;
    copy<2>((void*)mContactDelegate.mFunction, (void*)data_006993FC);
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkInsectNet::enterWait, &ShadowLinkInsectNet::executeWait, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkInsectNet::enterAttack, &ShadowLinkInsectNet::executeAttack, &ShadowLinkInsectNet::exitAttack);
    mStateMachine.change(cState_Wait);
    mShape.mFlags |= 8;
    mCollider.mShape = &mShape;
    s32 v3 = data_006993EC;
    s32 v4 = data_006993F0;
    mContactDelegate.mOwner = this;
    mContactDelegate.mFunction[0] = v3;
    mContactDelegate.mFunction[1] = v4;
    mCollider.mContactDelegate = (ContactDelegate*)&mContactDelegate;
    ownerId = mOwner->mId;
    mCollider.setOwner(&ownerId);
}
