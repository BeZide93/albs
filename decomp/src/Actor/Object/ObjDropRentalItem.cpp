#include "Actor/Object/ObjDropRentalItem.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBirdLiftCollectStart.hpp"
#include "Actor/Object/DropRentalItemParam.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

extern DropRentalItemParam sDropRentalItemParams[9];

void ObjDropRentalItem::enterWait()
{
    mModel->setVisible(true);
}

void ObjDropRentalItem::enterChain()
{
    f32 length;
    sPlayerMgr->setItemLevel(mArgs[0], 0);
    mModel->setVisible(true);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    Actor* actor = sActorMgr->mTable.findById(mCarrierId);
    if (!actor) {
        length = 0.6f;
    } else {
        f32 dx = mPosition.x - actor->mPosition.x;
        f32 dy = mPosition.y - actor->mPosition.y;
        f32 dz = mPosition.z - actor->mPosition.z;
        length = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
    }
    mChainLength = length;
}

void ObjDropRentalItem::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateModel();
}

void ObjDropRentalItem::updateModel()
{
    sead::Vector3f modelPosition;
    sead::Vector3f position;
    sead::Matrix34f itemRotation;
    sead::Matrix34f tiltRotation;
    f32 x;
    position = mPosition;
    if ((u16)mArgs[1] == 0) {
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        s32* angles = &mItemParam->mAngleX;
        makeRotation(&model->mMatrix, *angles, angles[1], angles[2]);
    } else {
        s32* angles2 = &mItemParam->mAngleX;
        makeRotation(&itemRotation, *angles2, angles2[1], angles2[2]);
        makeRotation(&tiltRotation, sObjDropRentalItemTiltAngle, 0, 0);
        ActorModel* model2 = mModel;
        model2->mFlags |= 0x40000000;
        multiplyMatrix(&model2->mMatrix, &tiltRotation, &itemRotation);
    }
    DropRentalItemParam* itemParam = mItemParam;
    f32 modelX = position.x + itemParam->mOffset.x;
    modelPosition.x = modelX;
    modelPosition.y = position.y + itemParam->mOffset.y;
    modelPosition.z = position.z + mItemParam->mOffset.z;
    ActorModel* model3 = mModel;
    model3->mFlags |= 0x40000000;
    model3->mMatrix.m[0][3] = modelX;
    model3->mMatrix.m[1][3] = modelPosition.y;
    model3->mMatrix.m[2][3] = modelPosition.z;
    ActorModel* model4 = mModel;
    f32 scale = mScale.y;
    u32 flags = model4->mFlags;
    model4->mScale.x = scale;
    model4->mFlags = flags | 0x40000000;
    model4->mScale.y = scale;
    model4->mScale.z = scale;
    mModel->updateMatrix();
    ActorModel* secondModel = mSecondModel;
    if (secondModel) {
        secondModel->mFlags |= 0x40000000;
        makeRotation(&secondModel->mMatrix, sObjDropRentalItemSecondAngleX, sObjDropRentalItemSecondAngleY, sObjDropRentalItemSecondAngleZ);
        modelPosition.setAdd(modelPosition, sObjDropRentalItemSecondOffset);
        ActorModel* secondModel2 = mSecondModel;
        secondModel2->mFlags |= 0x40000000;
        secondModel2->mMatrix.m[0][3] = modelPosition.x;
        secondModel2->mMatrix.m[1][3] = modelPosition.y;
        secondModel2->mMatrix.m[2][3] = modelPosition.z;
        ActorModel* secondModel3 = mSecondModel;
        f32 scale2 = mScale.y;
        u32 flags2 = secondModel3->mFlags;
        secondModel3->mScale.x = scale2;
        secondModel3->mFlags = flags2 | 0x40000000;
        secondModel3->mScale.y = scale2;
        secondModel3->mScale.z = scale2;
        mSecondModel->updateMatrix();
    }
}

s32 ObjDropRentalItem::spawn(sead::Vector3f* position, s32 angle, s16 item)
{
    s32 param[177];
    f32 z = position->z;
    f32 x = position->x + 0.2f;
    f32 y = position->y + 0.2f;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjDropRentalItem);
    ((ActorParam*)param)->mScale.x = 1.0f;
    ((ActorParam*)param)->mScale.y = 1.0f;
    ((ActorParam*)param)->mScale.z = 1.0f;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mPosition.x = x;
    ((ActorParam*)param)->mPosition.y = y;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mArgs[0] = item;
    ((ActorParam*)param)->mArgs[1] = 1;
    sActorMgr->requestSpawn(((ActorParam*)param));
    return 0;
}

void ObjDropRentalItem::executeDrop()
{
    f32 y;
    u32 time = mDropTimer.mTime;
    u32 duration = mDropTimer.mDuration;
    if (time < duration) {
        s32 framesLeft = duration - ((s32)time + 1);
        if (framesLeft <= 1) framesLeft = 1;
        mDropTimer.mTime = (s32)time + 1;
        f32 speed = mSpeed;
        f32 newSpeed = speed + (0.0f - speed) * (1.0f / (f32)framesLeft);
        mSpeed = newSpeed;
        s32 angle = mAngle;
        f32* sinCos = &sSinCosTable[((u32)angle >> 0x18) * 4];
        mVelocity.x = (*sinCos + sinCos[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * newSpeed;
        mVelocity.z = (sinCos[2] + sinCos[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * newSpeed;
        mVelocity.y -= 0.02f;
        mPosition.setAdd(mPosition, mVelocity);
        y = mStartPosition.y;
        if (mPosition.y - y < 0.0f) {
            f32 speedY = mVelocity.y;
            if (speedY < 0.0f) {
                if (mDropTimer.mTime < mDropTimer.mDuration) {
                    u16 bounceNum = mBounceNum;
                    if (bounceNum < 3) {
                        mSpeed *= 0.75f;
                        mVelocity.y = speedY * -0.75f;
                        mBounceNum = bounceNum + 1;
                        return;
                    }
                }
                mPosition.y = y;
            }
        }
    }
}

void ObjDropRentalItem::executeWait()
{

}

ObjDropRentalItem::ObjDropRentalItem(ActorParam* param)
    : Actor(param)
{
    s32 secondCreateArg2[15];
    s32 createArg[15];
    ModelResource* playerObjectModel;
    s32 v22;
    s32 v23;
    ObjDropRentalItem* objDropRentalItem;
    mModel = NULL;
    mSecondModel = NULL;
    mStateMachine.mOwner = NULL;
    mDropTimer.mTime = 0;
    mDropTimer.mDuration = 0;
    mDropTimer.mRate = 1.0f;
    mSpeed = 0.0f;
    mChainLength = 0.6f;
    mScale = param->mScale;
    unk458 = 0;
    unk45C = 0;
    unk460 = 0;
    unk464 = *&sead::Vector3f::zero;
    mItemParam = NULL;
    DropRentalItemParam* itemParam = &sDropRentalItemParams[0];
    mBounceNum = 0;
    mCarrierId = 0;
    s16 args = mArgs[0];
    if (itemParam->mItem != args) {
        s32 v = 1;
        for (;;) {
            DropRentalItemParam* candidate = &itemParam[v];
            if (candidate->mItem == args) {
                itemParam = &itemParam[v];
                goto L40;
            }
            if (field<s32>(candidate, 0x20) == args) break;
            v += 2;
            if (v >= 9) goto L40;
        }
        itemParam = &itemParam[v + 1];
    }
L40:;
    mItemParam = itemParam;
    u8 modelIndex = itemParam->mModelIndex;
    PlayerMgr* playerMgr = sPlayerMgr;
    if (args == 2) {
        ModelResource* modelResource = ActorProfile::get(cActorId_ObjBombS)->findModelResource_00527934("BombR");
        playerObjectModel = modelResource->mModels.at(0);
    } else {
        if (modelIndex == 32) {
            objDropRentalItem = this;
            mIsDead = true;
            return;
        }
        playerObjectModel = (ModelResource*)playerMgr->getPlayerObjectModel(modelIndex);
    }
    new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mModelData = (ModelData*)playerObjectModel;
    ((ModelCreateArg*)createArg)->mSource = NULL;
    ((ModelCreateArg*)createArg)->mFlags = 0;
    new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->mModelKind = 0;
    ((ModelCreateArg*)createArg)->unk1D = 0;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ActorModel* actorModel = createModel(((ModelCreateArg*)createArg), true);
    mModel = actorModel;
    actorModel->mFlags |= 1;
    mModel->setRegistered(true, -1);
    ActorModel* model = mModel;
    model->mFlags |= 0x200000;
    if (args == 4) {
        ModelData* playerObjectModel2 = playerMgr->getPlayerObjectModel(0xB);
        new (((ModelCreateArg*)secondCreateArg2)) sead::SafeString((const char*)data_006C57E0);
        ((ModelCreateArg*)secondCreateArg2)->mModelData = playerObjectModel2;
        ((ModelCreateArg*)secondCreateArg2)->mSource = NULL;
        ((ModelCreateArg*)secondCreateArg2)->mFlags = 0;
        new (&((ModelCreateArg*)secondCreateArg2)->mName) sead::SafeString((const char*)data_006C57E0);
        ((ModelCreateArg*)secondCreateArg2)->mSharesMaterials = true;
        ((ModelCreateArg*)secondCreateArg2)->mModelKind = 0;
        ((ModelCreateArg*)secondCreateArg2)->unk1D = 0;
        ((ModelCreateArg*)secondCreateArg2)->mMaterialStates = NULL;
        ((ModelCreateArg*)secondCreateArg2)->mCommandHeap = NULL;
        ((ModelCreateArg*)secondCreateArg2)->mSkeletonState = NULL;
        ((ModelCreateArg*)secondCreateArg2)->mMaterialHeap = NULL;
        ((ModelCreateArg*)secondCreateArg2)->unk2C = 0;
        ((ModelCreateArg*)secondCreateArg2)->unk28 = 0;
        ((ModelCreateArg*)secondCreateArg2)->unk39 = 0xC4;
        ActorModel* actorModel2 = createModel(((ModelCreateArg*)secondCreateArg2), false);
        mSecondModel = actorModel2;
        actorModel2->mFlags |= 1;
        mSecondModel->setRegistered(true, -1);
        ActorModel* secondModel = mSecondModel;
        secondModel->mFlags |= 0x200000;
    }
    updateModel();
    mFlags |= 2;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjDropRentalItem::enterWait, &ObjDropRentalItem::executeWait, NULL);
    mStateMachine.registerState(cState_Drop, "cState_Drop", &ObjDropRentalItem::enterDrop, &ObjDropRentalItem::executeDrop, &ObjDropRentalItem::exitDrop);
    mStateMachine.registerState(cState_Chain, "cState_Chain", &ObjDropRentalItem::enterChain, &ObjDropRentalItem::executeChain, NULL);
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<ObjDropRentalItem>::Exit* exit = mStateMachine.mExit;
        s32 v12 = field<s32>(exit, state * 8);
        if (v12 == 0) {
            s32 v13 = field<s32>(exit, state * 8 + 0x4);
            if ((v13 & 1) == 0 || v13 == 0) goto L1BE;
        }
        s32 v14 = field<s32>(exit, state * 8 + 0x4);
        s32 v15 = (s32)((u8*)mStateMachine.mOwner + (v14 >> 1));
        if ((v14 & 1) != 0) v12 = field<s32>(v12, field<s32>(v15, 0x0));
        ((void (*)(s32, s32))v12)(v15, 1);
    }
L1BE:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 1;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        const char* p = ((u32)field<s32>(this, 0x41C) > 1 ? (sead::SafeString*)(field<s32>(this, 0x420) + 0x24) : (sead::SafeString*)field<s32>(this, 0x420))->cstr();
        mStateMachine.mEvents->start(p);
    }
    s8 state3 = mStateMachine.mState;
    StateMachine<ObjDropRentalItem>::Enter* enter = mStateMachine.mEnter;
    s32 v20 = field<s32>(enter, state3 * 8);
    if (v20 == 0) {
        s32 v21 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v21 & 1) == 0 || v21 == 0) goto L1EB;
    }
    v22 = field<s32>(enter, state3 * 8 + 0x4);
    v23 = (s32)((u8*)mStateMachine.mOwner + (v22 >> 1));
    if ((v22 & 1) != 0) v20 = field<s32>(v20, field<s32>(v23, 0x0));
    ((void (*)(s32))v20)(v23);
L1EB:;
    objDropRentalItem = this;
}

ObjDropRentalItem::~ObjDropRentalItem()
{

}

ModelData* PlayerMgr::getPlayerObjectModel(s32 index)
{
    return (ModelData*)sPlayerObjectMgr->mModelResources->mModels[index];
}
