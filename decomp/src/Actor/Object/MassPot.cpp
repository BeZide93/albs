#include "Actor/Object/MassPot.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorParam.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorShapeTableGet.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/CourseWork.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcGuardMan.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassPotState.hpp"
#include "Actor/Object/MassReach.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MojPushPull.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Actor/Object/ObjSwordBeam.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeFactory.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/MaterialHook.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/TextureHook.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "Types.hpp"

void func_004BA630();
extern s32 data_0069E7AC;
extern s32 data_0069E7B0;
extern f32 data_0069E7B4;
extern f32 data_0069E7B8;
extern s32 data_0069E7BC;
extern s32 data_0069E7C0;
extern u8 data_0069E7C4[];
extern u8 data_006F60BC[];
extern s32 data_00727788;
extern s32 data_0072778C;

s32 MassPot::startAction(ActionInfo* info)
{
    s32 param[177];
    s32 index = info ? info->mIndex : 0;
    ((u32)mUnits.mSize > (u32)index ? &mUnits.mBuffer[index] : mUnits.mBuffer)->mState = cMassPotState_Remove;
    MassPotUnit* massPotUnit = (u32)mUnits.mSize <= (u32)index ? mUnits.mBuffer : &mUnits.mBuffer[index];
    MassRemovedFlags* massRemovedFlags = &sActorMgr->mCourseWork->mPotFlags;
    massPotUnit->mModel->setVisible(false);
    massPotUnit->mShadow->setVisible(false);
    massPotUnit->mState = cMassPotState_Gone;
    if (massPotUnit->mIsColliderAdded == 1) {
        massPotUnit->mIsColliderAdded = false;
        sCollisionMgr->removeCollider(&massPotUnit->mCollider);
        sCollisionMgr->removeBody(&massPotUnit->mBody);
    }
    massRemovedFlags->setRemoved(index);
    CollisionShape* shape = ((u32)mUnits.mSize > (u32)index ? &mUnits.mBuffer[index] : mUnits.mBuffer)->mCollider.mShape;
    if (shape) {
        mPosition = shape->mPosition;
        mPosition.y -= mShapeOffsetY;
    }
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    s32 actorId = getActorId();
    if (actorId != cActorId_MassPotLight) {
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjPotSkull);
    } else {
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjPotLight);
    }
    ((ActorParam*)param)->mScale = mStartScale;
    ((ActorParam*)param)->mPosition = mPosition;
    MassPotUnit* buffer = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer = &buffer[index];
    ((ActorParam*)param)->mArgs[1] = buffer->mItem;
    ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)param), 0);
    if (actorBase && info) {
        info->mActorHandle = actorBase->mId;
        InteractActor* interactActor = sead::DynamicCast<InteractActor>(actorBase);
        if (interactActor) return interactActor->startAction(info);
    }
    return 0;
}

// EnemyJewelRock does this to the skulls of its room when it appears.
void MassPot::setShadows(s32 actorId, sead::Vector3f* scale, sead::Vector3f* offset)
{
    f32 x;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** p = sActorMgr2->findNextActor(actorId, sActorMgr2->mTable.mActors);
    if (p != sActorMgr->mTable.mEnd) {
        ActorBase* massPot = *p;
        p = (ActorBase**)data_00727788;
        if (((s32)p & 1) == 0) {
            p = (ActorBase**)__cxa_guard_acquire((s32*)&data_00727788);
            if (p) {
                data_0072778C = (s32)data_006F60BC;
                p = (ActorBase**)&data_00727788;
            }
        }
        if (massPot) {
            p = (ActorBase**)massPot->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_0072778C);
            if (p) goto L28;
        }
        massPot = NULL;
    L28:;
        if (massPot) {
            p = (ActorBase**)field<s32>(massPot, 0x478);
            s32 block = field<s32>(massPot, 0x480);
            s32 i = 0;
            s32 blockEnd = block + ((s32)p << 2);
            while (block != blockEnd) {
                s32 unit = (u32)field<s32>(massPot, 0x620) <= (u32)i ? field<s32>(massPot, 0x624) : field<s32>(massPot, 0x624) + i * 0x104;
                p = (ActorBase**)((Shadow*)field<s32>(unit, 0xE4))->isVisible();
                if (p) {
                    s32 shadow = field<s32>(unit, 0xE4);
                    field<s32>(shadow, 0x4) = bits(offset->x);
                    field<s32>(shadow, 0x8) = bits(offset->y);
                    field<s32>(shadow, 0xC) = bits(offset->z);
                    ((Shadow*)field<s32>(unit, 0xE4))->setPosition((sead::Vector3f*)(unit + 0xE8));
                    s32 shadowVolume = field<s32>(field<s32>(unit, 0xE4), 0x1C);
                    field<u8>(shadowVolume, 0xA0) = 1;
                    copy<3>((void*)(shadowVolume + 0x94), scale);
                    ((Shadow*)field<s32>(unit, 0xE4))->setVisible(true);
                }
                block += 4;
                i++;
            }
        }
    }
}

void MassPot::createUnits(ActorParam* param)
{
    s32 b1058;
    s32 b58;
    f32 y;
    f32 x;
    s32 i = 0;
    MassBlock** p = mBlocks.ptrs();
    MassBlock** end = &p[mBlocks.mPtrNum];
    while (p != end) {
        CollisionShape* collisionShape = mProfile->mShapeTable.createShape(param, 0);
        MassBlock* p3 = *p;
        f32 blockZ = p3->mPosition.z;
        f32 blockX = p3->mPosition.x;
        f32 shapeY = p3->mPosition.y + 0.5f;
        mShapeOffsetY = 0.5f;
        collisionShape->mPosition.z = blockZ;
        collisionShape->mPosition.x = blockX;
        collisionShape->mPosition.y = shapeY;
        collisionShape->update();
        MassPotUnit* massPotUnit = (u32)mUnits.mSize <= (u32)i ? mUnits.mBuffer : &mUnits.mBuffer[i];
        MassBlock* block = mBlocks.at(i);
        massPotUnit->mShape = collisionShape;
        collisionShape->mFlags = collisionShape->mFlags & ~0x700 | 0x1000381;
        if (!massPotUnit->mIsColliderAdded) {
            s32 room = mRoom;
            u16 v4 = block->mArgs[2];
            massPotUnit->mIsColliderAdded = true;
            massPotUnit->mCollider.mShape = collisionShape;
            s32 id = mId;
            if (v4 == 1) room = -1;
            b58 = id;
            massPotUnit->mCollider.setOwner(&b58);
            massPotUnit->mCollider.mUserData = i;
            massPotUnit->mCollider.mRoom = room;
            massPotUnit->mCollider.mAttr.mHitKind = cHitKind_Object;
            massPotUnit->mCollider.mAttr.mDamageKind = 0;
            massPotUnit->mCollider.mAttr.mDamage = 0;
            massPotUnit->mBody.mShape = collisionShape;
            b1058 = mId;
            massPotUnit->mBody.setOwner(&b1058);
            s32 touchFunction = data_0069E7BC;
            s32 touchAdjust = data_0069E7C0;
            massPotUnit->mTouchDelegate.mOwner = massPotUnit;
            massPotUnit->mTouchDelegate.mFunction[0] = touchFunction;
            massPotUnit->mTouchDelegate.mFunction[1] = touchAdjust;
            massPotUnit->mBody.mTouchDelegate = (TouchDelegate*)&massPotUnit->mTouchDelegate;
            massPotUnit->mBody.mRoom = room;
            massPotUnit->mHitInfo = new HitInfo();
            sCollisionMgr->addCollider(&massPotUnit->mCollider, 0xD);
            CollisionMgr* sCollisionMgr2 = sCollisionMgr;
            if (room == -1) {
                sCollisionMgr2->addBody(&massPotUnit->mBody, 2);
            } else {
                sCollisionMgr2->addStaticBody(&massPotUnit->mBody, 2);
            }
        }
        massPotUnit->mModel = mModels.at(i);
        y = block->mPosition.y;
        f32 x19 = block->mPosition.x;
        massPotUnit->mPosition.z = block->mPosition.z;
        massPotUnit->mPosition.y = y;
        massPotUnit->mPosition.x = x19;
        if (block->mArgs[1] == 0xB) {
            void* textureHook = operator new(0x44);
            if (textureHook) {
                new (textureHook) sead::IDisposer();
                void* p7 = textureHook;
                field<s32>(p7, 0x10) = 0;
                field<s32>(p7, 0x14) = 0;
                field<s32>(p7, 0x18) = (s32)p7;
                field<s32>(p7, 0x1C) = 0;
                field<s32>(p7, 0x20) = 0;
                field<u8>(p7, 0x38) = 0;
                field<s32>(p7, 0x0) = (s32)data_006E83AC;
                f32 x28 = data_0069E7B4;
                f32 x29 = data_0069E7B8;
                if ((s32)((u8*)p7 + 0x24) != 0) {
                    field<s32>(p7, 0x28) = (s32)p7;
                    field<f32>(p7, 0x2C) = x28;
                    field<f32>(p7, 0x30) = x29;
                    field<s32>(p7, 0x24) = (s32)data_006F7B6C;
                }
                field<s32>(p7, 0x20) = (s32)((u8*)p7 + 0x24);
                field<s32>(p7, 0x0) = (s32)data_006E16C8;
                field<s32>(p7, 0x3C) = 0;
                textureHook = p7;
                field<s32>(p7, 0x40) = 0;
            }
            massPotUnit->mTextureHook = (TextureHook*)textureHook;
            ActorModel* model = massPotUnit->mModel;
            field<s32>(textureHook, 0x3C) = (s32)model->mModelData->mH3dResource->mContents->mTextures[1];
            field<s32>(textureHook, 0x40) = 0;
            attachMaterialHook(model, 0, (MaterialHook*)massPotUnit->mTextureHook);
            model->setPriority((u8)(model->mPriority + 1));
        }
        p = &p[1];
        i++;
    }
}

// Gives each pot its contents from the room's data and takes away those that were broken before.
void MassPot::initUnits()
{
    s32 i = 0;
    MassBlock** p = mBlocks.ptrs();
    MassRemovedFlags* massRemovedFlags = &sActorMgr->mCourseWork->mPotFlags;
    MassBlock** end = &p[mBlocks.mPtrNum];
    while (p != end) {
        MassPotUnit* massPotUnit = (u32)mUnits.mSize <= (u32)i ? mUnits.mBuffer : &mUnits.mBuffer[i];
        s32 item = 2;
        switch ((s16)(*p)->mArgs[1]) {
        case 1:
            item = 0;
            break;
        case 2:
            item = 1;
            break;
        case 4:
            item = 3;
            break;
        case 5:
            item = 4;
            break;
        case 6:
            item = 5;
            break;
        case 7:
            item = 7;
            break;
        case 8:
            item = 8;
            break;
        case 9:
            item = 9;
            break;
        case 10:
            item = 0xA;
            break;
        case 11:
            item = 0xF;
            break;
        case 0: case 3: default:
            break;
        }
        massPotUnit->mItem = item;
        bool isRemoved = massRemovedFlags->isRemoved(i);
        if (isRemoved) {
            massPotUnit->mModel->setVisible(false);
            massPotUnit->mShadow->setVisible(false);
            massPotUnit->mState = cMassPotState_Gone;
            if (massPotUnit->mIsColliderAdded == 1) {
                massPotUnit->mIsColliderAdded = false;
                sCollisionMgr->removeCollider(&massPotUnit->mCollider);
                sCollisionMgr->removeBody(&massPotUnit->mBody);
            }
            massPotUnit->mState = cMassPotState_Gone;
        }
        p = &p[1];
        i++;
    }
}

void MassPotUnit::onTouch(s32* actorId, bool isTouching)
{
    Actor* actor;
    Actor* actor2;
    if (!isTouching) return;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        s32 playerId = sPlayerMgr2->getPlayerId();
        if (*actorId == playerId) {
            if (sPlayerMgr2->isPreparingWallOut()) goto L76;
            f32 playerHeightDiff = sPlayerMgr2->mPlayerPosition->y - (mBody.mShape->mPosition.y + 0.5f);
            if (!(playerHeightDiff > 0.0f)) playerHeightDiff = -playerHeightDiff;
            if (playerHeightDiff >= 0.1f) return;
            goto L76;
        }
    }
    actor = sActorMgr->mTable.findById(*actorId);
    if (!actor) return;
    actor2 = (Actor*)actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)EnemyBase::getRuntimeTypeInfoStatic());
    if (actor2) actor2 = actor;
    if (!actor2) {
        s32 actorId2 = actor->getActorId();
        if (actorId2 != cActorId_MojPushPullStatue) return;
        CollisionShape* shape = mBody.mShape;
        Actor* actor3 = sead::DynamicCast<Actor>(actor);
        f32 statueHeightDiff = actor3->mPosition.y - (shape->mPosition.y + 0.5f);
        if (!(statueHeightDiff > 0.0f)) statueHeightDiff = -statueHeightDiff;
        if (statueHeightDiff >= 0.1f) return;
    } else {
        f32 enemyHeightDiff = actor2->mPosition.y - (mBody.mShape->mPosition.y + 0.5f);
        if (!(enemyHeightDiff > 0.0f)) enemyHeightDiff = -enemyHeightDiff;
        if (enemyHeightDiff >= 0.1f) return;
    }
L76:;
    mState = cMassPotState_Break;
}

bool MassPotUnit::onHit(ContactInfo* contact)
{
    mHitInfo->add(NULL, contact);
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_Bomb) mIsBombed = true;
    return false;
}

MassPotUnit::MassPotUnit()
{
    mState = cMassPotState_Idle;
    mAngleOffset = 0;
    mModel = NULL;
    mTextureHook = NULL;
    mShape = NULL;
    mHitInfo = NULL;
    s32 v2 = data_0069E7AC;
    s32 v = data_0069E7B0;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v2;
    mHitDelegate.mFunction[1] = v;
    mTouchDelegate.mOwner = NULL;
    copy<2>((void*)mTouchDelegate.mFunction, (void*)data_0069E7C4);
    mShakeRate = 0.0f;
    mShakeDirection = 0;
    mShakeAngle = 0;
    mIsColliderAdded = false;
    mIsBombed = false;
}

void MassPot::calc()
{
    sead::Vector3f breakPosition;
    MassPotUnit* massPotUnit4;
    s32 newState;
    f32 newRate;
    f32 slowedRate;
    f32 x;
    s32 j = -1;
    s32 size = mUnits.mSize;
    MassPotUnit* buffer = mUnits.mBuffer;
    PlayerMgr* playerMgr = sPlayerMgr;
    for (s32 i = 0; i != size; i++) {
        j++;
        MassPotUnit* massPotUnit = &buffer[i];
        ActorModel* model = massPotUnit->mModel;
        if (massPotUnit->mState != cMassPotState_Gone) {
            s32 isShaken = 0;
            MassBlock* block = mBlocks.at(j);
            massPotUnit->mHitInfo->clear();
            MassPotUnit* massPotUnit2 = &buffer[i];
            if ((s32)(massPotUnit2->mModel->mFlags & 0x20000) == 0) {
                CollisionShape* shape = massPotUnit2->mShape;
                MassPotUnit* massPotUnit3 = &buffer[i];
                shape->mFlags = shape->mFlags & ~0x700 | 0x500;
                s32 hasHit = checkHitInRoom(massPotUnit3->mShape, (ContactDelegate*)&massPotUnit3->mHitDelegate, 0x1600, NULL, NULL);
                s32 v5 = i * 0x41;
                CollisionShape* shape2 = buffer[i].mShape;
                shape2->mFlags = shape2->mFlags & ~0x700 | 0x300;
                s32 hitInfo = field<s32>(buffer, v5 * 4 + 0xC0);
                s8 hitKind = field<s8>(hitInfo, 0x21);
                if (hasHit != 0) {
                    if (hitKind == 5) {
                        bool isInReach = isInSwordReach((u32)field<s32>(hitInfo, 0x38) >> 0x1C, &block->mPosition);
                        if (!isInReach && !playerMgr->isBracingSword()) goto L6A;
                        newState = 1;
                        massPotUnit4 = &buffer[i];
                    } else {
                        if (hitKind == 0xB && field<u8>(buffer, v5 * 4 + 0x103) == 0) {
                            s32 v11 = (s32)((u8*)buffer + v5 * 4);
                            if (field<u8>(v11, 0x0) == 2) goto L6A;
                            f32* rate = &buffer[i].mShakeRate;
                            field<u8>(v11, 0x0) = 3;
                            f32 oldRate = *rate;
                            f32 rateStep = (0.1f - oldRate) * 0.005f;
                            if (!(rateStep > 0.0f)) rateStep = -rateStep;
                            if (rateStep < 0.02f) {
                                rateStep = 0.02f;
                            } else if (rateStep > 3.40282347e38f) {
                                rateStep = 3.40282347e38f;
                            }
                            if (!(oldRate < 0.1f)) {
                                if (!(oldRate > 0.1f)) goto LA0;
                                newRate = oldRate - rateStep;
                                if (!(newRate <= 0.1f) && !(newRate > oldRate)) goto L9F;
                            } else {
                                newRate = oldRate + rateStep;
                                if (!(0.1f <= newRate) && !(oldRate > newRate)) goto L9F;
                            }
                            *rate = 0.1f;
                            goto LA0;
                        L9F:;
                            *rate = newRate;
                        LA0:;
                            isShaken = 1;
                            goto L6A;
                        }
                        massPotUnit4 = (MassPotUnit*)((u8*)buffer + v5 * 4);
                        newState = 1;
                    }
                    massPotUnit4->mState = (MassPotState)newState;
                }
            }
        L6A:;
            MassPotUnit* massPotUnit5 = &buffer[i];
            if (massPotUnit5->mState == cMassPotState_Shake) {
                if (isShaken == 0) {
                    f32 shakeRate = massPotUnit5->mShakeRate;
                    f32 decay = -shakeRate * 0.01f;
                    if (!(decay > 0.0f)) decay = -decay;
                    if (decay < 0.0025f) {
                        decay = 0.0025f;
                    } else if (decay > 3.40282347e38f) {
                        decay = 3.40282347e38f;
                    }
                    if (!(shakeRate < 0.0f)) {
                        if (!(shakeRate > 0.0f)) goto LB7;
                        slowedRate = shakeRate - decay;
                        if (slowedRate <= 0.0f || slowedRate > shakeRate) goto L13C;
                    } else {
                        slowedRate = shakeRate + decay;
                        if (0.0f <= slowedRate || shakeRate > slowedRate) goto L13C;
                    }
                    massPotUnit5->mShakeRate = slowedRate;
                    goto LB7;
                L13C:;
                    massPotUnit5->mShakeRate = 0.0f;
                } else {
                    s32 actorId = getActorId();
                    if (actorId == cActorId_MassPotLight) playSENum("SE_Pot_ROLL", &buffer[i].mPosition, j, NULL);
                }
            LB7:;
                MassPotUnit* massPotUnit6 = &buffer[i];
                s32 v14 = i * 0x41;
                massPotUnit6->mShakeDirection = sMassPotShakeDirectionSpeed + massPotUnit6->mShakeDirection;
                MassPotUnit* massPotUnit7 = &buffer[i];
                s32 v15 = (s32)((u8*)buffer + v14 * 4);
                MassPotUnit* massPotUnit8 = &buffer[i];
                massPotUnit7->mShakeAngle += sMassPotShakeSpeed;
                massPotUnit8->mPosition = block->mPosition;
                s32 rateBits = field<s32>(v15, 0xF4);
                s32 shakeAngle = field<s32>(buffer, v14 * 4 + 0xFC);
                f32* p3 = &sSinCosTable[((u32)shakeAngle >> 0x18) * 4];
                f32 sinAngle = *p3 + p3[1] * ((f32)(u32)(shakeAngle & 0xFFFFFF) * 5.9604645e-8f);
                if (0x3A03126F <= rateBits) {
                    s32 sMassPotShakeAngle2 = sMassPotShakeAngle;
                    s32 shakeDirection = field<s32>(buffer, v14 * 4 + 0xF8);
                    f32* p4 = &sSinCosTable[((u32)shakeDirection >> 0x18) * 4];
                    f32* p5 = &sSinCosTable[((u32)shakeDirection >> 0x18) * 4];
                    s32 angleX = toInt(flt(rateBits) * (f32)sMassPotShakeAngle2 * ((p4[2] + p4[3] * ((f32)(u32)(shakeDirection & 0xFFFFFF) * 5.9604645e-8f)) * sinAngle));
                    s32 angleZ = toInt(flt(rateBits) * (f32)sMassPotShakeAngle2 * ((*p5 + p5[1] * ((f32)(u32)(shakeDirection & 0xFFFFFF) * 5.9604645e-8f)) * sinAngle));
                    ((Shadow*)field<s32>(v15, 0xE4))->setPosition((sead::Vector3f*)(v15 + 0xE8));
                    model->mFlags |= 0x40000000;
                    makeRotation(&model->mMatrix, angleX, buffer[i].mAngleOffset + block->mAngleY, angleZ);
                    MassPotUnit* massPotUnit9 = &buffer[i];
                    model->mFlags |= 0x40000000;
                    model->mMatrix.m[0][3] = massPotUnit9->mPosition.x;
                    model->mMatrix.m[1][3] = massPotUnit9->mPosition.y;
                    model->mMatrix.m[2][3] = massPotUnit9->mPosition.z;
                    model->updateMatrix();
                } else {
                    ((Shadow*)field<s32>(v15, 0xE4))->setPosition((sead::Vector3f*)(v15 + 0xE8));
                    model->mFlags |= 0x40000000;
                    makeRotation(&model->mMatrix, 0, block->mAngleY + buffer[i].mAngleOffset, 0);
                    MassPotUnit* massPotUnit10 = &buffer[i];
                    model->mFlags |= 0x40000000;
                    model->mMatrix.m[0][3] = massPotUnit10->mPosition.x;
                    model->mMatrix.m[1][3] = massPotUnit10->mPosition.y;
                    model->mMatrix.m[2][3] = massPotUnit10->mPosition.z;
                    model->updateMatrix();
                    buffer[i].mState = cMassPotState_Idle;
                }
            }
            s32 v31 = i * 0x41;
            if (field<u8>(buffer, v31 * 4) == 1) {
                s32 v32 = (s32)((u8*)buffer + v31 * 4 + 0xE8);
                f32 x44 = field<f32>(v32, 0x0);
                f32 x45 = field<f32>(v32, 0x4);
                breakPosition.z = field<f32>(v32, 0x8);
                breakPosition.x = x44;
                s32 actorId2 = getActorId();
                if (actorId2 != cActorId_MassPotSkull) {
                    playSEAt("SE_Pot_BREAK", &breakPosition, NULL);
                } else {
                    playSEAt("SE_Skull_BREAK", &breakPosition, NULL);
                }
                MassPotUnit* massPotUnit11 = (u32)mUnits.mSize > (u32)j ? &mUnits.mBuffer[j] : mUnits.mBuffer;
                s32 ptrNum = mBlockEvents.mPtrNum;
                s32 v37 = j;
                if (massPotUnit11->mItem == 0xF) {
                    ((EventPlayer*)((u8*)((u32)ptrNum > (u32)v37 ? mBlockEvents.mPtrs[j] : NULL) + 0x4))->setVariation(1);
                } else {
                    ((EventPlayer*)((u8*)((u32)ptrNum > (u32)v37 ? mBlockEvents.mPtrs[j] : NULL) + 0x4))->setVariation(0);
                }
                void* blockEvent = (u32)mBlockEvents.mPtrNum > (u32)j ? mBlockEvents.mPtrs[j] : NULL;
                vcall<void>(blockEvent, 0x30);
                breakPosition.y = x45 + 0.5f;
                dropItem(&breakPosition, block->mAngleY, (s8)buffer[i].mItem);
                buffer[i].mState = cMassPotState_Remove;
            }
            MassPotUnit* massPotUnit12 = &buffer[i];
            if (massPotUnit12->mState == cMassPotState_Remove) {
                MassRemovedFlags* massRemovedFlags = &sActorMgr->mCourseWork->mPotFlags;
                massPotUnit12->mModel->setVisible(false);
                massPotUnit12->mShadow->setVisible(false);
                massPotUnit12->mState = cMassPotState_Gone;
                if (massPotUnit12->mIsColliderAdded == 1) {
                    massPotUnit12->mIsColliderAdded = false;
                    sCollisionMgr->removeCollider(&massPotUnit12->mCollider);
                    sCollisionMgr->removeBody(&massPotUnit12->mBody);
                }
                massRemovedFlags->setRemoved(j);
            }
        }
    }
}

MassPot::MassPot(ActorParam* param)
    : MassBase(param)
{
    mShapeOffsetY = 0.5f;
    mUnits.mSize = 0;
    mUnits.mBuffer = NULL;
    sActorMgr->mCourseWork->mPotFlags.initStage(param);
    createModels(param, 0, 0, 0);
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        void* buffer = operator new[](ptrNum * 0x104 + 8, NULL, 4);
        if (buffer) {
            field<s32>(buffer, 0x0) = 0x104;
            field<s32>(buffer, 0x4) = ptrNum;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)buffer + 0x8, (void*)&func_004BA630, 0x104, ptrNum);
            buffer = (u8*)buffer + 0x8;
        }
        if (buffer) {
            mUnits.mBuffer = (MassPotUnit*)buffer;
            mUnits.mSize = ptrNum;
        }
    }
    createUnits(param);
    MassBlock** p3 = mBlocks.ptrs();
    s32 i = 0;
    MassBlock** end = &p3[mBlocks.mPtrNum];
    while (p3 != end) {
        MassPotUnit* massPotUnit = (u32)mUnits.mSize <= (u32)i ? mUnits.mBuffer : &mUnits.mBuffer[i];
        Shadow* shadow = createShadow(0);
        massPotUnit->mShadow = shadow;
        shadow->setPosition(&massPotUnit->mPosition);
        massPotUnit->mShadow->updateScale();
        massPotUnit->mShadow->setVisible(true);
        p3 = &p3[1];
        i++;
    }
    initUnits();
}

MassPot::~MassPot()
{

}

CollisionShape* ActorShapeTable::createShape(ActorParam* param, s32 index)
{
    s32 b98[27];
    f32 x9;
    f32 y;
    f32 z;
    f32 halfHeight;
    f32 radius;
    f32 shapeHalfSize2;
    f32 cylinderSizeY;
    f32 cylinderSizeZ;
    f32 x;
    f32 boxSizeY;
    f32 boxSizeZ;
    ActorShapeParam* actorShapeParam = (u32)index < 4 ? &mShapes[index] : &sDefaultShapeParam;
    field<s32>(b98, 0x38) = actorShapeParam->mType;
    CollisionShape* collisionShape = createCollisionShape((s32*)((s32)b98 + 0x38));
    CollisionShape* collisionShape2 = collisionShape;
    if (collisionShape2) {
        s32 placementType = param->mPlacementType;
        if (placementType == 5 || placementType == 6) {
            field<u16>(b98, 0x0) = 0x224;
            field<s32>(b98, 0x8) = 0x224;
            collisionShape2->mAttribute = field<u16>(b98, 0x8);
        }
        copy<3>((void*)((s32)b98 + 16), &param->mPosition);
        CollisionShapeType type = collisionShape2->mType;
        field<s32>(b98, 0x38) = type;
        switch (type) {
        case cCollisionShapeType_Point:
            collisionShape2->mPosition = param->mPosition;
            break;
        case cCollisionShapeType_Plane:
            makeVector((sead::Vector3f*)b98, param->mAngleX, param->mAngleY, 1.0f);
            x9 = param->mPosition.x;
            y = param->mPosition.y;
            z = param->mPosition.z;
            field<s32>(collisionShape2, 0x58) = field<s32>(b98, 0x0);
            field<s32>(collisionShape2, 0x5C) = field<s32>(b98, 0x4);
            field<s32>(collisionShape2, 0x60) = field<s32>(b98, 0x8);
            field<f32>(collisionShape2, 0x64) = __builtin_sqrtf(x9 * x9 + y * y + z * z);
            break;
        case cCollisionShapeType_Sphere:
            shapeHalfSize2 = getShapeHalfSize(param, index, 1);
            field<f32>(b98, 0x14) += shapeHalfSize2;
            collisionShape2->mPosition.x = field<f32>(b98, 0x10);
            collisionShape2->mPosition.y = field<f32>(b98, 0x14);
            collisionShape2->mPosition.z = field<f32>(b98, 0x18);
            field<f32>(collisionShape2, 0x58) = shapeHalfSize2;
            break;
        case cCollisionShapeType_Cylinder:
            makeRotationXY((sead::Matrix33f*)((s32)b98 + 0x48), param->mAngleX, param->mAngleY);
            ((sead::Vector3f*)((s32)b98 + 0x3C))->setMul(sead::Vector3f::ey, getShapeHalfSize(param, index, 1));
            copy<3>((void*)((s32)b98 + 0x1C), (void*)((s32)b98 + 0x3C));
            transformVector(&collisionShape2->mPosition, (sead::Matrix33f*)((s32)b98 + 0x48), (sead::Vector3f*)((s32)b98 + 0x1C));
            collisionShape2->mPosition.setAdd(collisionShape2->mPosition, *(sead::Vector3f*)((s32)b98 + 16));
            cylinderSizeY = param->mScale.y * actorShapeParam->mSize.y;
            cylinderSizeZ = param->mScale.z * actorShapeParam->mSize.z;
            field<f32>(collisionShape2, 0x58) = param->mScale.x * actorShapeParam->mSize.x;
            field<f32>(collisionShape2, 0x5C) = cylinderSizeY;
            field<f32>(collisionShape2, 0x60) = cylinderSizeZ;
            break;
        case cCollisionShapeType_Box:
            makeRotationXY((sead::Matrix33f*)((u8*)collisionShape2 + 0x64), param->mAngleX, param->mAngleY);
            ((sead::Vector3f*)((s32)b98 + 0x3C))->setMul(sead::Vector3f::ey, getShapeHalfSize(param, index, 1));
            copy<3>((void*)((s32)b98 + 0x1C), (void*)((s32)b98 + 0x3C));
            transformVector(&collisionShape2->mPosition, (sead::Matrix33f*)((u8*)collisionShape2 + 0x64), (sead::Vector3f*)((s32)b98 + 0x1C));
            collisionShape2->mPosition.setAdd(collisionShape2->mPosition, *(sead::Vector3f*)((s32)b98 + 16));
            boxSizeY = param->mScale.y * actorShapeParam->mSize.y;
            boxSizeZ = param->mScale.z * actorShapeParam->mSize.z;
            field<f32>(collisionShape2, 0x58) = param->mScale.x * actorShapeParam->mSize.x;
            field<f32>(collisionShape2, 0x5C) = boxSizeY;
            field<f32>(collisionShape2, 0x60) = boxSizeZ;
            break;
        case cCollisionShapeType_Capsule:
            copy<3>((void*)((s32)b98 + 0x2C), (void*)&sead::Vector3f::ey);
            halfHeight = actorShapeParam->mSize.y * param->mScale.y;
            radius = actorShapeParam->mSize.x * param->mScale.x;
            ((sead::Vector3f*)((s32)b98 + 0x48))->setMul(*(sead::Vector3f*)((s32)b98 + 0x2C), halfHeight);
            copy<3>(b98, (void*)((s32)b98 + 0x48));
            ((sead::Vector3f*)((s32)b98 + 0x48))->setAdd(param->mPosition, *(sead::Vector3f*)b98);
            copy<3>((void*)((s32)b98 + 0x3C), (void*)((s32)b98 + 0x48));
            ((sead::Vector3f*)((s32)b98 + 0x50))->setMul(*(sead::Vector3f*)((s32)b98 + 0x2C), halfHeight);
            copy<3>(b98, (void*)((s32)b98 + 0x50));
            ((sead::Vector3f*)((s32)b98 + 0x50))->setSub(*(sead::Vector3f*)((s32)b98 + 0x3C), *(sead::Vector3f*)b98);
            copy<3>((u8*)collisionShape2 + 0x58, (void*)((s32)b98 + 0x50));
            ((sead::Vector3f*)((s32)b98 + 0x4C))->setMul(*(sead::Vector3f*)((s32)b98 + 0x2C), halfHeight);
            copy<3>(b98, (void*)((s32)b98 + 0x4C));
            ((sead::Vector3f*)((s32)b98 + 0x4C))->setAdd(*(sead::Vector3f*)((s32)b98 + 0x3C), *(sead::Vector3f*)b98);
            copy<3>((u8*)collisionShape2 + 0x64, (void*)((s32)b98 + 0x4C));
            field<f32>(collisionShape2, 0x70) = radius;
            break;
        case 0: case 2: case 3: case 4: default:
            break;
        }
        collisionShape = collisionShape2;
        collisionShape2->mLastPosition = collisionShape2->mPosition;
        collisionShape2->mPrevPosition = collisionShape2->mPosition;
    }
    return collisionShape;
}

f32 ActorShapeTable::getShapeHalfSize(ActorParam* param, s32 index, s32 axis)
{
    ActorShapeTable* self = this;
    f32 x2;
    f32 scale;
    f32 size;
    if ((u32)index >= 4) self = (ActorShapeTable*)&sDefaultShapeParam;
    if ((u32)index < 4) self = (ActorShapeTable*)&self->mShapes[index];
    s16 type = field<s16>(self, 0x0);
    if (type == 6) {
        if (axis != 0) {
            scale = axis != 1 ? param->mScale.z : param->mScale.y;
            if (axis != 1) goto L1E;
            goto L1C;
        }
    } else if (type == 7) {
        if (axis != 0) {
            scale = axis != 1 ? param->mScale.z : param->mScale.y;
            if (axis != 1) goto L1E;
            goto L1C;
        }
    } else {
        if (type != 8) {
            x2 = 0.0f;
            return x2;
        }
        if (axis != 0) {
            scale = axis != 1 ? param->mScale.z : param->mScale.y;
            if (axis != 1) goto L1E;
            goto L1C;
        }
    }
    scale = param->mScale.x;
    size = flt((s32)self->mName.mStringTop);
    goto L1F;
L1E:;
    size = flt(self->mExtraName);
    goto L1F;
L1C:;
    size = field<f32>(self, 0x8);
L1F:;
    x2 = scale * size * 0.5f;
    return x2;
}

static void setActionPosition(ActionInfo* info, const MassPot& mass)
{
    s32 index = info->mIndex;
    const MassPotUnit& unit = mass.mUnits[index];
    const sead::Vector3f& position = unit.mCollider.mShape->mPosition;
    info->mPosition.x = position.x;
    info->mPosition.y = position.y;
    info->mPosition.z = position.z;
    info->mPosition.y -= mass.mShapeOffsetY;
}

s32 MassPot::getAction(ActionInfo* info)
{
    if (info != NULL) setActionPosition(info, *this);
    return cPlayerAction_Grab;
}
