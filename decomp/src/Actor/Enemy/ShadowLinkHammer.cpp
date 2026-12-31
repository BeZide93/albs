#include "Actor/Enemy/ShadowLinkHammer.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjShockWave.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ObjShockWave::becomeEnemyAttack()
{
    sCollisionMgr->removeCollider(&mCollider);
    sCollisionMgr->addCollider(&mCollider, 3);
    mCollider.mAttr.unk12 = 0x900;
    CollisionShape* shape = mShape;
    shape->mFlags |= 0x8000;
}

void ShadowLinkHammer::loadModel()
{
    s32 modelCreateArg[15];
    sead::Heap* heap2;
    sead::Heap* heap = unk8.mHeap;
    if (!heap) {
        heap2 = (sead::Heap*)1;
    } else {
        heap2 = sHeapMgr->setCurrentHeap(heap);
    }
    ModelData* itemModel = sPlayerObjectMgr->mModelResources->getItemModel(3, (u8)mLevel, 0);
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
    mModel = createActorModel(((ModelCreateArg*)modelCreateArg));
    mHitJoint = mModel->findJoint("Hit");
    setModelLighting(mModel, 1);
    s32 v5 = 8;
    mCollider.mAttr.mHitKind = (HitKind)v5;
    mCollider.mAttr.mDamageKind = 0;
    if (mLevel <= 1) v5 = 4;
    mCollider.mAttr.mDamage = v5;
    mModel->mTiltBackRate = 0.0f;
    updateMatrix();
    mStateMachine.change(cState_Wait);
    sead::Heap* heap3 = heap2;
    if ((u32)(s32)heap2 == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap3);
}

void ShadowLinkHammer::onPutAway()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkHammer::executeAttack()
{
    s32 b10;
    f32* p = &mOwner->mLinkModel.mUpperAnimator->mTracks->mFrame;
    f32 frame = *p;
    f32 prevFrame = p[1];
    f32 endFrame = p[3];
    if (!(prevFrame <= frame)) {
        if (!(endFrame <= prevFrame)) {
            if ((!(22.0f > prevFrame) || !(22.0f <= endFrame)) && !(22.0f <= frame)) goto L25;
        } else if (!(22.0f <= frame)) {
            goto L25;
        }
    } else if (!(prevFrame < 22.0f) || !(frame >= 22.0f)) {
        goto L25;
    }
    mHasHitGround = true;
L25:;
    s32 hitJoint = mHitJoint;
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[hitJoint];
    f32 hitY = matrix34f->m[1][3];
    f32 hitZ = matrix34f->m[2][3];
    mShape.mPosition.x = matrix34f->m[0][3];
    mShape.mPosition.y = hitY;
    mShape.mPosition.z = hitZ;
    if (hitY - mOwner->mPosition.y <= 1.0f) {
        if (!mIsColliderOn) {
            mIsColliderOn = true;
            sCollisionMgr->addCollider(&mCollider, 3);
        }
        b10 = mOwner->mAngle;
        s32 angleFromFront = absAngle(&b10);
        mShape.mPosition.y = mShape.mPosition.y + ((f32)(u32)angleFromFront * 4.656613e-10f - 0.5f) * 0.75f;
    }
}

void ShadowLinkHammer::enterWait()
{
    mCanMakeShockWave = true;
    mHasHitGround = false;
}

void ShadowLinkHammer::exitAttack(s32 next)
{
    sCollisionMgr->removeCollider(&mCollider);
}

void ShadowLinkHammer::enterAttack()
{
    mIsColliderOn = false;
}

void ShadowLinkHammer::updateModel()
{
    copyVisibility(mModel);
    copyColors(mModel);
    updateMatrix();
}

void ShadowLinkHammer::updateMatrix()
{
    sead::Vector3f hitPosition;
    f32 x;
    ObjShockWave* objShockWave;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 handJoint = owner->mLinkModel.mLeftHandJoint;
    copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[handJoint]);
    mModel->updateMatrix();
    s32 hitJoint = mHitJoint;
    sead::Matrix34f* matrix34f = &mOwner->mWeapons.mHammer.mModel->mSkeletonState->mMatrices[hitJoint];
    f32 m = matrix34f->m[0][3];
    hitPosition.x = m;
    hitPosition.y = matrix34f->m[1][3];
    hitPosition.z = matrix34f->m[2][3];
    f32 x9 = mOwner->mPosition.y;
    mShape.mPosition.x = m;
    mShape.mPosition.y = x9;
    mShape.mPosition.z = hitPosition.z;
    mShape.mRadius = 0.6f;
    mShape.update();
    if (mCanMakeShockWave && mHasHitGround) {
        mCanMakeShockWave = false;
        hitPosition.y = mOwner->mPosition.y;
        EnemyShadowLink* owner2 = mOwner;
        s32 id = owner2->mId;
        if (mLevel > 1) {
            objShockWave = ObjShockWave::create(&hitPosition, owner2->mAngle, true, id);
        } else {
            objShockWave = ObjShockWave::create(&hitPosition, owner2->mAngle, false, id);
        }
        if (objShockWave) objShockWave->becomeEnemyAttack();
        sCameraMgr->shake(7);
    }
}

void ShadowLinkHammer::setModelVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
}

void ShadowLinkHammer::update()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ShadowLinkHammer::onTakeOut()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkHammer::use(s16 action)
{
    mStateMachine.change(cState_Attack);
}

void ShadowLinkHammer::executeWait()
{

}

ShadowLinkHammer::ShadowLinkHammer(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    s32 ownerId;
    f32 x;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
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
    mHasHitGround = false;
    mCanMakeShockWave = false;
    mIsColliderOn = false;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkHammer::enterWait, &ShadowLinkHammer::executeWait, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkHammer::enterAttack, &ShadowLinkHammer::executeAttack, &ShadowLinkHammer::exitAttack);
    mStateMachine.change(cState_Wait);
    mShape.mFlags |= 8;
    mCollider.mShape = &mShape;
    ownerId = mOwner->mId;
    mCollider.setOwner(&ownerId);
}
