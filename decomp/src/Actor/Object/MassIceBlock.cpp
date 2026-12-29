#include "Actor/Object/MassIceBlock.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MassIceBlockState.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeFactory.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemLevel.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void func_001BC86C();
extern s32 data_0069E79C;
extern s32 data_0069E7A0;
extern u8 data_0069E7A4[];

s32 MassIceBlock::startAction(ActionInfo* info)
{
    s32 param[178];
    MassIceBlockUnit* unit;
    MassIceBlockUnit* unit2;
    f32 x;
    s32 index = info ? info->mIndex : 0;
    if ((u32)mUnits.mSize <= (u32)index) {
        unit = mUnits.mBuffer;
    } else {
        s32 v3 = index * 9;
        unit = (MassIceBlockUnit*)((u8*)mUnits.mBuffer + v3 * 24);
    }
    unit->mState = cMassIceBlockState_Lifted;
    if ((u32)mUnits.mSize <= (u32)index) {
        unit2 = mUnits.mBuffer;
    } else {
        s32 v4 = index * 9;
        unit2 = (MassIceBlockUnit*)((u8*)mUnits.mBuffer + v4 * 24);
    }
    CollisionShape* unitShape = unit2->mCollider.mShape;
    if (unitShape) {
        mPosition = unitShape->mPosition;
        mPosition.y -= mShapeOffsetY;
    }
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjIceBlock);
    ((ActorParam*)param)->mScale = mStartScale;
    ((ActorParam*)param)->mPosition.x = mPosition.x;
    ((ActorParam*)param)->mPosition.y = mPosition.y;
    f32 z = mPosition.z;
    ((ActorParam*)param)->mArgs[3] = 0;
    ((ActorParam*)param)->mPosition.z = z;
    ActorBase* block = sActorMgr->spawn(((ActorParam*)param), 0);
    if (block) {
        if (info) info->mActorHandle = block->mId;
        InteractActor* interactActor = sead::DynamicCast<InteractActor>(block);
        if (interactActor) return interactActor->startAction(info);
    }
    return 0;
}

bool MassIceBlock::onHit(ContactInfo* contact)
{
    mHitInfo->add(NULL, contact);
    return false;
}

void MassIceBlock::createUnits()
{
    s32 b204c;
    s32 b104c;
    s32 b4c;
    f32 x;
    MassIceBlockUnit* unit;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        s32 v = ptrNum * 9;
        void* unitsMemory = operator new[](v * 0x18 + 8, NULL, 4);
        if (unitsMemory) {
            field<s32>(unitsMemory, 0x0) = 0xD8;
            field<s32>(unitsMemory, 0x4) = ptrNum;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)unitsMemory + 0x8, (void*)&func_001BC86C, 0xD8, ptrNum);
            unitsMemory = (u8*)unitsMemory + 0x8;
        }
        if (unitsMemory) {
            mUnits.mBuffer = (MassIceBlockUnit*)unitsMemory;
            mUnits.mSize = ptrNum;
        }
    }
    MassBlock** p3 = mBlocks.ptrs();
    s32 i = 0;
    MassBlock** blocksEnd = &p3[mBlocks.mPtrNum];
    while (p3 != blocksEnd) {
        b4c = 8;
        CollisionShape* shape = createCollisionShape(&b4c);
        field<f32>(shape, 0x64) = 1.0f;
        field<f32>(shape, 0x68) = 0.0f;
        field<f32>(shape, 0x6C) = 0.0f;
        field<f32>(shape, 0x70) = 0.0f;
        field<f32>(shape, 0x74) = 1.0f;
        field<f32>(shape, 0x78) = 0.0f;
        field<f32>(shape, 0x7C) = 0.0f;
        field<f32>(shape, 0x80) = 0.0f;
        field<f32>(shape, 0x84) = 1.0f;
        shape->mPosition.setAdd(shape->mPosition, (*p3)->mPosition);
        field<f32>(shape, 0x58) = 1.0f;
        field<f32>(shape, 0x5C) = 0.5f;
        field<f32>(shape, 0x60) = 1.0f;
        MassBlock* block = *p3;
        f32 blockX = block->mPosition.x;
        f32 blockZ = block->mPosition.z;
        f32 shapeY = block->mPosition.y + 0.5f;
        mShapeOffsetY = 0.5f;
        shape->mPosition.x = blockX;
        shape->mPosition.y = shapeY;
        shape->mPosition.z = blockZ;
        shape->update();
        shape->mFlags |= 0xF0;
        shape->mAttribute = 0x120;
        if ((u32)mUnits.mSize <= (u32)i) {
            unit = mUnits.mBuffer;
        } else {
            s32 v7 = i * 9;
            unit = (MassIceBlockUnit*)((u8*)mUnits.mBuffer + v7 * 24);
        }
        bool isRegistered = unit->mIsRegistered;
        unit->mShape = shape;
        if (!isRegistered) {
            unit->mIsRegistered = true;
            unit->mCollider.mShape = shape;
            b104c = mId;
            unit->mCollider.setOwner(&b104c);
            unit->mCollider.mUserData = i;
            unit->mCollider.mRoom = (u16)mRoom;
            unit->mCollider.mAttr.mHitKind = cHitKind_Object;
            unit->mCollider.mAttr.mDamageKind = 0;
            unit->mCollider.mAttr.mDamage = 0;
            unit->mBody.mShape = shape;
            b204c = mId;
            unit->mBody.setOwner(&b204c);
            s32 v12 = data_0069E79C;
            s32 v13 = data_0069E7A0;
            unit->mTouchDelegate.mOwner = unit;
            unit->mBody.mTouchDelegate = (TouchDelegate*)&unit->mTouchDelegate;
            unit->mTouchDelegate.mFunction[1] = v13;
            unit->mTouchDelegate.mFunction[0] = v12;
            unit->mBody.mRoom = (u16)mRoom;
            sCollisionMgr->addCollider(&unit->mCollider, 0xD);
            sCollisionMgr->addStaticBody(&unit->mBody, 2);
        }
        unit->mModel = mModels.at(i);
        MassBlock* block2 = *p3;
        if (block2->mFlagNums[0] != 0 && block2->isFlagOn(0)) {
            unit->mModel->setVisible(false);
            bool isRegistered2 = unit->mIsRegistered;
            unit->mState = cMassIceBlockState_Gone;
            if (isRegistered2 == 1) {
                unit->mIsRegistered = false;
                sCollisionMgr->removeCollider(&unit->mCollider);
                sCollisionMgr->removeBody(&unit->mBody);
            }
        }
        p3 = &p3[1];
        i++;
    }
}

void MassIceBlockUnit::onTouch(s32* actorId, bool isTouching)
{
    Actor* actor;
    EnemyBlackShueyes* enemyBlackShueyes;
    if (mState == cMassIceBlockState_Whole && isTouching) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            s32 playerId = sPlayerMgr2->getPlayerId();
            if (*actorId == playerId) {
                if (sPlayerMgr2->isPreparingWallOut()) goto L46;
                f32 heightDiff = sPlayerMgr2->mPlayerPosition->y - (mBody.mShape->mPosition.y + 0.5f);
                if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
                if (heightDiff >= 0.1f) return;
                goto L46;
            }
        }
        actor = sActorMgr->mTable.findById(*actorId);
        if (!actor) return;
        enemyBlackShueyes = sead::DynamicCast<EnemyBlackShueyes>(actor);
        if (!enemyBlackShueyes) return;
    L46:;
        mState = cMassIceBlockState_Broken;
    }
}

MassIceBlockUnit::MassIceBlockUnit()
{
    mState = cMassIceBlockState_Whole;
    mAngle = 0;
    mModel = NULL;
    mShape = NULL;
    mTouchDelegate.mOwner = NULL;
    copy<2>((void*)mTouchDelegate.mFunction, (void*)data_0069E7A4);
    unkCC = 0;
    mIsRegistered = false;
}

void MassIceBlock::calc()
{
    s32 param[180];
    f32 x;
    s32 i = 0;
    s32 index = i;
    s32 size = mUnits.mSize;
    MassIceBlockUnit* buffer = mUnits.mBuffer;
    if (size != 0) {
        field<s32>(param, 0x2C4) = (s32)&mHitDelegate;
        field<s32>(param, 0x2C8) = (s32)&mSoundSources.mCount;
        field<s32>(param, 0x2CC) = (s32)&mHitInfo;
        do {
            s32 v2 = i * 9;
            s32 v3 = v2 * 3;
            s32 unit = (s32)((u8*)buffer + v3 * 8);
            u8 state = field<u8>(unit, 0x0);
            ActorModel* model = (ActorModel*)field<s32>(unit, 0x8);
            if (state != 4) {
                MassBlock* block = mBlocks.at(index);
                if (state == 1) {
                    model->setVisible(false);
                    s32 v8 = i * 9;
                    s32 v9 = i * 9;
                    s32 v10 = (s32)((u8*)buffer + v9 * 24);
                    field<u8>(buffer, v8 * 24) = 4;
                    if (field<u8>(v10, 0xD4) == 1) {
                        s32 v11 = i * 9;
                        field<u8>(v10, 0xD4) = 0;
                        sCollisionMgr->removeCollider((Collider*)((u8*)buffer + v11 * 24 + 0x10));
                        s32 v14 = i * 9;
                        sCollisionMgr->removeBody((CollisionBody*)((u8*)buffer + v14 * 24 + 0x74));
                    }
                } else if (state == 2 || state == 3) {
                    field<s32>(param, 0x20) = 0;
                    field<s32>(param, 0x24) = 0;
                    field<s32>(param, 0x1C) = 0;
                    field<s32>(param, 0x48) = 0;
                    field<s32>(param, 0x4C) = 0;
                    field<s32>(param, 0x2C0) = 0;
                    ((ActorParam*)param)->reset();
                    field<s32>(param, 0x0) = (s32)ActorProfile::get(cActorId_ObjIceBlock);
                    field<s32>(param, 0x10) = bits(mStartScale.x);
                    s32 v20 = i * 9;
                    field<s32>(param, 0x14) = bits(mStartScale.y);
                    s32 v21 = v20 * 3;
                    field<s32>(param, 0x18) = bits(mStartScale.z);
                    s32 shape = field<s32>(buffer, v21 * 8 + 0xC);
                    field<s32>(param, 0x4) = field<s32>(shape, 0x4);
                    x = field<f32>(shape, 0x8);
                    field<f32>(param, 0x8) = x;
                    field<s32>(param, 0xC) = field<s32>(shape, 0xC);
                    field<f32>(param, 0x8) = x - field<f32>(field<s32>(param, 0x2C8), 0x21C);
                    field<u16>(param, 0x2E) = field<u8>(buffer, v21 * 8) == 2 ? 1 : 2;
                    sActorMgr->spawn((ActorParam*)param, 0);
                    model->setVisible(false);
                    s32 v26 = i * 9;
                    s32 v27 = i * 9;
                    s32 v28 = (s32)((u8*)buffer + v27 * 24);
                    field<u8>(buffer, v26 * 24) = 4;
                    if (field<u8>(v28, 0xD4) == 1) {
                        s32 v29 = i * 9;
                        field<u8>(v28, 0xD4) = 0;
                        sCollisionMgr->removeCollider((Collider*)((u8*)buffer + v29 * 24 + 0x10));
                        s32 v32 = i * 9;
                        sCollisionMgr->removeBody((CollisionBody*)((u8*)buffer + v32 * 24 + 0x74));
                    }
                } else {
                    model->mFlags |= 0x40000000;
                    makeRotation(&model->mMatrix, 0, block->mAngleY + field<s32>(buffer, v3 * 8 + 0x4), 0);
                    model->mFlags |= 0x40000000;
                    model->mMatrix.m[0][3] = block->mPosition.x;
                    model->mMatrix.m[1][3] = block->mPosition.y;
                    model->mMatrix.m[2][3] = block->mPosition.z;
                    model->updateMatrix();
                    mHitInfo->reset();
                    s32 v39 = i * 9;
                    field<s32>(param, 0x0) = 0;
                    field<s32>(param, 0x4) = 0;
                    checkHitInRoom((CollisionShape*)field<s32>(buffer, v39 * 24 + 0xC), (ContactDelegate*)field<s32>(param, 0x2C4), 0x1000, (ContactDelegate*)field<s32>(param, 0x0), (HitAttr*)field<s32>(param, 0x4));
                    s32 v42 = field<s32>(field<s32>(param, 0x2CC), 0x0);
                    if (field<s32>(v42, 0x0) != 0) {
                        s8 v43 = field<s8>(v42, 0x21);
                        if (v43 == 1 || (v43 == 3 && field<u8>(v42, 0x23) == 1)) {
                            s32 v44 = i * 9;
                            field<u8>(buffer, v44 * 24) = 3;
                        } else if (v43 == 0xF) {
                            s32 v45 = i * 9;
                            field<u8>(buffer, v45 * 24) = 2;
                        }
                    }
                }
            }
            i++;
            index++;
        } while (i != size);
    }
}

MassIceBlock::~MassIceBlock()
{

}

static void setActionPosition(ActionInfo* info, const MassIceBlock& mass)
{
    s32 index = info->mIndex;
    const MassIceBlockUnit& unit = mass.mUnits[index];
    const sead::Vector3f& position = unit.mCollider.mShape->mPosition;
    info->mPosition.x = position.x;
    info->mPosition.y = position.y;
    info->mPosition.z = position.z;
    info->mPosition.y -= mass.mShapeOffsetY;
}

s32 MassIceBlock::getAction(ActionInfo* info)
{
    if (sPlayerMgr == NULL || sPlayerMgr->getItemLevel(cItem_PowerGlove) < 1) {
        setActionPosition(info, *this);
        return cPlayerAction_CantGrab;
    }
    if (info != NULL) setActionPosition(info, *this);
    return cPlayerAction_Grab;
}
