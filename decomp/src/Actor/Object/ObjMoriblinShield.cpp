#include "Actor/Object/ObjMoriblinShield.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapLoruleCastle.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

void ObjMoriblinShield::enterHook()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void ObjMoriblinShield::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void ObjMoriblinShield::executeDrop()
{
    sead::Matrix33f rotation;
    sead::Matrix33f tumble;
    f32 velocityY = mVelocity.y - 0.05f;
    mVelocity.y = velocityY;
    if (velocityY <= -0.7f) velocityY = -0.7f;
    mVelocity.y = velocityY;
    mPosition.setAdd(mPosition, mVelocity);
    s32 tumbleX = mTumbleSpeedX + mTumbleX;
    mTumbleX = tumbleX;
    mAngle = mTumbleSpeedY + mAngle;
    s32 tumbleZ = mTumbleZ + mTumbleSpeedZ;
    mTumbleZ = tumbleZ;
    makeRotationXYZ(&tumble, tumbleX, mAngle, tumbleZ);
    copyRotation(&rotation, &mBaseMatrix);
    multiplyMatrix(&rotation, &rotation, &tumble);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, &rotation, &mPosition);
    mModel->updateMatrix();
    if (moveAndCollide(&mPosition, (sead::Vector3f*)&sead::Vector3f::zero, 0xD9F, mProfile->mShapeTable.getShape(0)->mSize.x) != 0) mIsDead = true;
}

// Drops the shield as soon as the hook no longer flies or has it.
void ObjMoriblinShield::executeHook()
{
    f32 x;
    Actor* actor = sActorMgr->mTable.findById(mHookShotId);
    ObjHookShot* objHookShot = sead::DynamicCast<ObjHookShot>(actor);
    if (!objHookShot || !objHookShot->getTipPosition(&mPosition, 0.0f)) {
        mStateMachine.change(cState_Drop);
        mVelocity.x = 0.0f;
        mVelocity.y = 0.7f;
        mVelocity.z = 0.07f;
        rotateY(&mVelocity, sMoriblinShieldHookDropAngle + *sPlayerMgr->mPlayerAngle);
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, &mBaseMatrix);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
}

ObjMoriblinShield::ObjMoriblinShield(ActorParam* param)
    : Actor(param)
{
    s32 modelArg[15];
    s32 bufferSize;
    ActorModel* model;
    ObjMoriblinShield* objMoriblinShield;
    sead::SafeString* safeString;
    const char* stringTop;
    s32 nameLength;
    ActorProfile* actorProfile2;
    f32 x;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mHookShotId = param->mParentId;
    mTumbleX = 0;
    mTumbleZ = 0;
    mTumbleSpeedX = 0;
    mTumbleSpeedY = 0;
    mTumbleSpeedZ = 0;
    ModelResource* modelResources = NULL;
    sead::FixedSafeString<24> modelName;
    if ((u16)param->mArgs[2] == 0) {
        ActorProfile* actorProfile = ActorProfile::get(cActorId_EnemyMoriblinSword);
        if (actorProfile) {
            modelResources = actorProfile->mModelResources[0];
            if (modelResources) goto L48;
        }
        actorProfile2 = ActorProfile::get(cActorId_EnemyMoriblinSpear);
        if (actorProfile2) modelResources = actorProfile2->mModelResources[0];
    L48:;
        new (&((ModelCreateArg*)modelArg)->mName) sead::SafeString("Moriblin_shield");
        safeString = &((ModelCreateArg*)modelArg)->mName;
        stringTop = modelName.mStringTop;
        ((void (*)(s32))data_006F5990)((s32)safeString);
        nameLength = sead::SafeString::calcLength(((ModelCreateArg*)modelArg)->mName.mStringTop);
        bufferSize = modelName.mBufferSize;
        if (bufferSize > nameLength) goto L67;
    } else {
        ActorProfile* actorProfile3 = ActorProfile::get(cActorId_EnemySoldierGreat);
        if (actorProfile3) modelResources = actorProfile3->mModelResources[0];
        new (&((ModelCreateArg*)modelArg)->mName) sead::SafeString("Heishi_great_shield");
        safeString = &((ModelCreateArg*)modelArg)->mName;
        stringTop = modelName.mStringTop;
        ((void (*)(s32))data_006F5990)((s32)safeString);
        nameLength = sead::SafeString::calcLength(((ModelCreateArg*)modelArg)->mName.mStringTop);
        bufferSize = modelName.mBufferSize;
        if (bufferSize > nameLength) goto L67;
    }
    nameLength = bufferSize - 1;
L67:;
    ((void (*)(s32))field<s32>(field<s32>(((ModelCreateArg*)modelArg), 0x8), 0x8))((s32)safeString);
    memcpy((void*)stringTop, (void*)((ModelCreateArg*)modelArg)->mName.mStringTop, nameLength);
    ((char*)stringTop)[nameLength] = 0;
    if (!modelResources) {
        model = mModel;
    } else {
        ModelData* modelData = modelResources->findModel(modelName);
        new (((ModelCreateArg*)modelArg)) sead::SafeString((const char*)data_006C57E0);
        new (&((ModelCreateArg*)modelArg)->mName) sead::SafeString((const char*)data_006C57E0);
        ((ModelCreateArg*)modelArg)->mModelData = modelData;
        ((ModelCreateArg*)modelArg)->mSource = NULL;
        ((ModelCreateArg*)modelArg)->mSharesMaterials = true;
        ((ModelCreateArg*)modelArg)->mModelKind = 0;
        ((ModelCreateArg*)modelArg)->mCommandHeap = NULL;
        ((ModelCreateArg*)modelArg)->mFlags = 0;
        ((ModelCreateArg*)modelArg)->unk1D = 0;
        ((ModelCreateArg*)modelArg)->mMaterialStates = NULL;
        ((ModelCreateArg*)modelArg)->unk39 = 0xC4;
        ((ModelCreateArg*)modelArg)->mSkeletonState = NULL;
        ((ModelCreateArg*)modelArg)->mMaterialHeap = NULL;
        ((ModelCreateArg*)modelArg)->unk2C = 0;
        ((ModelCreateArg*)modelArg)->unk28 = 0;
        model = createActorModel(((ModelCreateArg*)modelArg));
        mModel = model;
    }
    if (!model) {
        objMoriblinShield = this;
        mIsDead = true;
    } else {
        field<s32>(((ModelCreateArg*)modelArg), 0x8) = (s32)&mStateMachine;
        mEventPlayer.mStateMachine = (StateMachineBase*)field<s32>(((ModelCreateArg*)modelArg), 0x8);
        mEventPlayer.mStateNum = 2;
        mStateMachine.initialize(this, 2);
        mStateMachine.registerState(cState_Hook, "cState_Hook", &ObjMoriblinShield::enterHook, &ObjMoriblinShield::executeHook, NULL);
        mStateMachine.registerState(cState_Drop, "cState_Drop", &ObjMoriblinShield::enterDrop, &ObjMoriblinShield::executeDrop, NULL);
        if ((u16)param->mArgs[1] == 1) {
            ((StateMachine<ObjMoriblinShield>*)field<s32>(((ModelCreateArg*)modelArg), 0x8))->change(cState_Hook);
        } else {
            ((StateMachine<ObjMoriblinShield>*)field<s32>(((ModelCreateArg*)modelArg), 0x8))->change(cState_Drop);
            mVelocity.x = 0.0f;
            mVelocity.y = 0.5f;
            mVelocity.z = 0.1f;
            rotateY(&mVelocity, sMoriblinShieldDropAngle + param->mAngleY);
        }
        objMoriblinShield = this;
    }
}

ObjMoriblinShield::~ObjMoriblinShield()
{

}
