#include "Actor/Object/MassRock.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Map/MassRockRupeeRate.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassReach.hpp"
#include "Actor/Object/MassRockRupeeState.hpp"
#include "Actor/Object/MassRockState.hpp"
#include "Actor/Object/MassRockUnit.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MojPushPull.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeFactory.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/ConstantColor.hpp"
#include "Gfx/ConstantColorHook.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/MaterialHook.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Library/CameraActivate.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemLevel.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "Types.hpp"

void func_0038793C();
void func_004D5F10();
void func_00688B2C();
extern s32 data_0069E7EC;
extern s32 data_0069E7F0;
extern f32 data_0069E7F4;
extern s32 data_0069E7F8;
extern f32 data_0069E7FC;
extern f32 data_0069E800;
extern s32 data_0069E804;
extern s32 data_0069E808;
extern u8 data_0069E80C[];
extern MassRockRupeeRate sMassRockRupeeRates[3];

s32 MassRock::startAction(ActionInfo* info)
{
    s32 param[178];
    s32 finder[6];
    s32 y;
    f32 x;
    s32 index = info ? info->mIndex : 0;
    ((u32)mUnits.mSize <= (u32)index ? mUnits.mBuffer : &mUnits.mBuffer[index])->mState = cMassRockState_Lift;
    s32 size = mUnits.mSize;
    ((u32)size <= (u32)index ? mUnits.mBuffer : &mUnits.mBuffer[index])->remove(this, mBlocks.at(index));
    CollisionShape* shape = ((u32)mUnits.mSize <= (u32)index ? mUnits.mBuffer : &mUnits.mBuffer[index])->mCollider.mShape;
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
    if (actorId != cActorId_MassRockL) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MassRock) {
            s32 actorId3 = getActorId();
            if (actorId3 != cActorId_MassRockSDark) {
                s32 actorId4 = getActorId();
                if (actorId4 == cActorId_MassRockLDark) ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjRockLDark);
            } else {
                ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjRockSDark);
            }
        } else {
            ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjRock);
        }
    } else {
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjRockL);
    }
    ((ActorParam*)param)->mScale = mStartScale;
    ((ActorParam*)param)->mPosition = mPosition;
    ActorBase* liftedRock = sActorMgr->spawn(((ActorParam*)param), 0);
    if (liftedRock && info) {
        info->mActorHandle = liftedRock->mId;
        InteractActor* liftedActor = sead::DynamicCast<InteractActor>(liftedRock);
        if (liftedActor) {
            if ((u32)mBlocks.mPtrNum > (u32)index) {
                MassBlock* block = mBlocks.unsafeAt(index);
                if (block && block->mArgs[3] == 1) {
                    s32 cActorId_ObjKinSta2 = cActorId_ObjKinSta;
                    field<s32>(finder, 0x0) = (s32)data_006E8A20;
                    field<s32>(finder, 0x4) = cActorId_ObjKinSta2;
                    s32 x9 = bits(block->mPosition.x);
                    y = bits(block->mPosition.y);
                    field<s32>(finder, 0x10) = bits(block->mPosition.z);
                    field<s32>(finder, 0x8) = x9;
                    field<s32>(finder, 0xC) = y;
                    field<f32>(finder, 0x14) = 0.5f;
                    ActorMgr* sActorMgr2 = sActorMgr;
                    ActorBase** end = sActorMgr2->mTable.mEnd;
                    ActorBase** found = sActorMgr2->mTable.findNextIf(finder, sActorMgr2->mTable.mActors);
                    if (found != end) {
                        ActorBase* kinSta = *found;
                        if (kinSta) ((ObjKinSta*)kinSta)->startBound();
                    }
                }
            }
            return liftedActor->startAction(info);
        }
    }
    return 0;
}

// Picks at most one rock of a group to hide rupees under.
void MassRock::chooseRupeeRocks()
{
    s32 candidates[212];
    s32 chanceSums[5];
    s32 candidate2;
    s32 actorId = getActorId();
    if (actorId == cActorId_MassRock) {
        s32 index = 0;
        chanceSums[0] = 0;
        chanceSums[1] = 0;
        chanceSums[2] = 0;
        chanceSums[3] = 0;
        __aeabi_vec_ctor_nocookie_nodtor(candidates, (void*)&func_00688B2C, 0xD4, 4);
        MassBlock** p2 = mBlocks.ptrs();
        MassBlock** blocksEnd = &p2[mBlocks.mPtrNum];
        while (p2 != blocksEnd) {
            MassBlock* block = *p2;
            s32 group = (s16)block->mArgs[2];
            f32 chance = (f32)(s16)block->mArgs[1];
            if (chance > 0.0f) {
                s32 groupCandidates = (s32)candidates + ((s16)group * (s16)0x35 << 2);
                if (field<s32>(groupCandidates, 0x4) > field<s32>(groupCandidates, 0x0)) {
                    s32 candidate = field<s32>(groupCandidates, 0xC);
                    if (candidate != 0) {
                        field<s32>(groupCandidates, 0xC) = field<s32>(candidate, 0x0);
                        field<s32>(candidate, 0x0) = 0;
                        field<s32>(candidate, 0x4) = 0;
                    }
                    s32 candidateNum = field<s32>(groupCandidates, 0x0);
                    if (candidateNum < field<s32>(groupCandidates, 0x4)) {
                        field<s32>(field<s32>(groupCandidates, 0x8), candidateNum * 4) = candidate;
                        field<s32>(groupCandidates, 0x0)++;
                    }
                    if (candidate != 0) {
                        field<f32>(candidate, 0x0) = chance;
                        s32 v6 = (s32)&chanceSums[group];
                        field<s32>(candidate, 0x4) = index;
                        field<f32>(v6, 0x0) += chance;
                    }
                }
            }
            p2 = &p2[1];
            index++;
        }
        sead::Random* random = &sPadMgr->mRandom;
        for (s32 i = 0; i < 4; i++) {
            f32 chanceSum = flt(chanceSums[i]);
            if (chanceSum > 0.0f) {
                if (chanceSum < 100.0f) chanceSum = 100.0f;
                f32 randomRate = random->getF32();
                s32 groupCandidates2 = (s32)candidates + (i * 0x35 << 2);
                s32 candidates2 = field<s32>(groupCandidates2, 0x8);
                s32 candidatesEnd = candidates2 + (field<s32>(groupCandidates2, 0x0) << 2);
                f32 draw = randomRate * chanceSum;
                if (candidates2 != candidatesEnd) {
                    for (;;) {
                        candidate2 = field<s32>(candidates2, 0x0);
                        draw -= field<f32>(candidate2, 0x0);
                        if (0.0f > draw) break;
                        candidates2 += 4;
                        if (candidates2 == candidatesEnd) goto L7B;
                    }
                    s32 unitIndex = field<s32>(candidate2, 0x4);
                    MassRockUnit* unit = (u32)mUnits.mSize <= (u32)unitIndex ? mUnits.mBuffer : &mUnits.mBuffer[unitIndex];
                    unit->mRupeeState = cMassRockRupeeState_Start;
                    unit->mRupeeNum = 0xA;
                    unit->mRupeeFrames = 0xB4;
                }
            }
        L7B:;
        }
    }
}

void MassRock::createUnits()
{
    s32 b1068;
    s32 b70;
    s32 b68[1];
    f32 x;
    f32 z;
    f32 y;
    s32 attribute;
    MaterialHook* materialHook;
    s32 v;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        void* units = operator new[](ptrNum * 7 * 0x28 + 8, NULL, 4);
        if (units) {
            field<s32>(units, 0x0) = 0x118;
            field<s32>(units, 0x4) = ptrNum;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)units + 0x8, (void*)&func_004D5F10, 0x118, ptrNum);
            units = (u8*)units + 0x8;
        }
        if (units) {
            mUnits.mBuffer = (MassRockUnit*)units;
            mUnits.mSize = ptrNum;
        }
    }
    MassBlock** p3 = mBlocks.ptrs();
    s32 i = 0;
    MassBlock** blocksEnd = &p3[mBlocks.mPtrNum];
    while (p3 != blocksEnd) {
        CollisionShape* shape = NULL;
        s32 actorId = getActorId();
        if (actorId != cActorId_MassRock) {
            s32 actorId2 = getActorId();
            if (actorId2 == cActorId_MassRockSDark) {
                CollisionShape* darkShape = createShape(0);
                MassBlock* p33 = *p3;
                shape = darkShape;
                f32 x26 = p33->mPosition.x;
                f32 x27 = p33->mPosition.y + 0.5f;
                f32 x28 = p33->mPosition.z - 0.2f;
                mShapeOffsetY = 0.5f;
                darkShape->mPosition.x = x26;
                darkShape->mPosition.y = x27;
                darkShape->mPosition.z = x28;
                shape->update();
                shape->mFlags = shape->mFlags & ~0x700 | 0x3F1;
                goto LB3;
            }
            s32 actorId3 = getActorId();
            if (actorId3 != cActorId_MassRockL) {
                s32 actorId4 = getActorId();
                if (actorId4 != cActorId_MassRockLDark) goto LB3;
            }
            field<s32>(b68, 0x0) = 8;
            CollisionShape* largeShape = createCollisionShape((s32*)b68);
            shape = largeShape;
            field<f32>(largeShape, 0x64) = 1.0f;
            field<f32>(largeShape, 0x68) = 0.0f;
            field<f32>(largeShape, 0x6C) = 0.0f;
            field<f32>(largeShape, 0x70) = 0.0f;
            field<f32>(largeShape, 0x74) = 1.0f;
            field<f32>(largeShape, 0x78) = 0.0f;
            field<f32>(largeShape, 0x7C) = 0.0f;
            field<f32>(largeShape, 0x80) = 0.0f;
            field<f32>(largeShape, 0x84) = 1.0f;
            shape->mPosition.setAdd(shape->mPosition, (*p3)->mPosition);
            field<f32>(shape, 0x58) = 2.0f;
            field<f32>(shape, 0x5C) = 1.0f;
            field<f32>(shape, 0x60) = 2.0f;
            MassBlock* p32 = *p3;
            z = p32->mPosition.z;
            f32 x17 = p32->mPosition.x;
            y = p32->mPosition.y;
            mShapeOffsetY = 0.5f;
            shape->mPosition.x = x17;
            shape->mPosition.y = y + 0.5f;
            shape->mPosition.z = z;
            shape->update();
            attribute = 0xA0;
        } else {
            b70 = 8;
            CollisionShape* smallShape = createCollisionShape(&b70);
            shape = smallShape;
            field<f32>(smallShape, 0x64) = 1.0f;
            field<f32>(smallShape, 0x68) = 0.0f;
            field<f32>(smallShape, 0x6C) = 0.0f;
            field<f32>(smallShape, 0x70) = 0.0f;
            field<f32>(smallShape, 0x74) = 1.0f;
            field<f32>(smallShape, 0x78) = 0.0f;
            field<f32>(smallShape, 0x7C) = 0.0f;
            field<f32>(smallShape, 0x80) = 0.0f;
            field<f32>(smallShape, 0x84) = 1.0f;
            shape->mPosition.setAdd(shape->mPosition, (*p3)->mPosition);
            field<f32>(shape, 0x58) = 1.0f;
            field<f32>(shape, 0x5C) = 0.5f;
            field<f32>(shape, 0x60) = 1.0f;
            sead::Vector3f* vector3f = &(*p3)->mPosition;
            f32 x41 = vector3f->x;
            f32 y2 = vector3f->y;
            f32 z2 = vector3f->z;
            mShapeOffsetY = 0.5f;
            shape->mPosition.x = x41;
            shape->mPosition.y = y2 + 0.5f;
            shape->mPosition.z = z2;
            shape->update();
            attribute = 0xA0;
            shape->mFlags |= 0xF0;
            field<u16>(b68, 0x0) = attribute;
        }
        shape->mAttribute = attribute;
    LB3:;
        MassRockUnit* unit = (u32)mUnits.mSize <= (u32)i ? mUnits.mBuffer : &mUnits.mBuffer[i];
        unit->mShape = shape;
        if (!unit->mIsColliderAdded) {
            unit->mIsColliderAdded = true;
            unit->mCollider.mShape = shape;
            b1068 = mId;
            unit->mCollider.setOwner(&b1068);
            unit->mCollider.mUserData = i;
            unit->mCollider.mRoom = (u16)mRoom;
            unit->mCollider.mAttr.mHitKind = cHitKind_Object;
            unit->mCollider.mAttr.mDamageKind = 0;
            unit->mCollider.mAttr.mDamage = 0;
            unit->mCollisionBody.mShape = shape;
            field<s32>(b68, 0x0) = mId;
            unit->mCollisionBody.setOwner((s32*)b68);
            s32 actorId5 = getActorId();
            if (actorId5 == cActorId_MassRockSDark) {
                s32 v18 = data_0069E804;
                s32 v19 = data_0069E808;
                unit->mTouchDelegate.mOwner = unit;
                unit->mTouchDelegate.mFunction[0] = v18;
                unit->mTouchDelegate.mFunction[1] = v19;
                unit->mCollisionBody.mTouchDelegate = (TouchDelegate*)&unit->mTouchDelegate;
            }
            unit->mCollisionBody.mRoom = (u16)mRoom;
            sCollisionMgr->addCollider(&unit->mCollider, 0xD);
            sCollisionMgr->addStaticBody(&unit->mCollisionBody, 2);
        }
        unit->mModel = mModels.at(i);
        unit->mHitInfo = new HitInfo();
        if ((u32)mHoleModels.mPtrNum > (u32)i) {
            void* holeModel2 = mHoleModels.mPtrs[i];
            if (holeModel2) {
                unit->mHoleModel = (ActorModel*)holeModel2;
                ((ActorModel*)holeModel2)->setVisible(false);
            }
        }
        void* colorHook = operator new(0x58);
        if (!colorHook) {
            materialHook = NULL;
        } else {
            __aeabi_memclr(colorHook, 0x58);
            new (colorHook) sead::IDisposer();
            field<s32>(colorHook, 0x10) = 0;
            field<s32>(colorHook, 0x14) = 0;
            field<s32>(colorHook, 0x18) = (s32)colorHook;
            field<s32>(colorHook, 0x1C) = 0;
            field<s32>(colorHook, 0x20) = 0;
            field<u8>(colorHook, 0x38) = 0;
            field<f32>(colorHook, 0x0) = 1.014914e-38f;
            f32 x62 = data_0069E7FC;
            f32 x63 = data_0069E800;
            if ((s32)((u8*)colorHook + 0x24) != 0) {
                field<s32>(colorHook, 0x28) = (s32)colorHook;
                field<f32>(colorHook, 0x2C) = x62;
                field<f32>(colorHook, 0x30) = x63;
                field<s32>(colorHook, 0x24) = (s32)data_006F7B6C;
            }
            field<s32>(colorHook, 0x20) = (s32)((u8*)colorHook + 0x24);
            field<f32>(colorHook, 0x0) = 1.013734e-38f;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)colorHook + 0x39, (void*)&func_0038793C, 5, 6);
            materialHook = (MaterialHook*)colorHook;
        }
        unit->mColorHook = (ConstantColorHook*)materialHook;
        attachMaterialHook(unit->mHoleModel, 0, materialHook);
        ActorModel* holeModel = unit->mHoleModel;
        holeModel->setPriority(0x25);
        s32 actorId6 = getActorId();
        if (actorId6 != cActorId_MassRock) {
            s32 actorId7 = getActorId();
            if (actorId7 != cActorId_MassRockL) {
                s32 color = (s16)(*p3)->mArgs[0];
                if (color == 0) {
                    ConstantColor* constantColor = &unit->mColorHook->mColors[1];
                    constantColor->mIsUsed = true;
                    field<s32>(constantColor, 0x0) = (((v & ~0xFF | 0x17) & ~0xFF00 | 0x3100 & 0xFF00) & ~0xFF0000 | 0x170000 & 0xFF0000) & 0xFFFFFF | (s32)0xFF000000;
                    goto L19B;
                }
                if (color == 1) {
                    ConstantColor* constantColor2 = &unit->mColorHook->mColors[1];
                    constantColor2->mIsUsed = true;
                    field<s32>(constantColor2, 0x0) = (((u32)v >> 16 << 16 | 0xE | 0x1B00 & 0xFF00) & ~0xFF0000 | 0x400000 & 0xFF0000) & 0xFFFFFF | (s32)0xFF000000;
                    goto L19B;
                }
                ConstantColor* constantColor3 = &unit->mColorHook->mColors[1];
                constantColor3->mIsUsed = true;
                field<s32>(constantColor3, 0x0) = (((u32)v >> 16 << 16 | 0x53 | 0x5E00 & 0xFF00) & ~0xFF0000 | 0x800000 & 0xFF0000) & 0xFFFFFF | (s32)0xFF000000;
                goto L19B;
            }
        }
        if ((*p3)->mArgs[0] == 0) {
            ConstantColor* constantColor4 = &unit->mColorHook->mColors[1];
            constantColor4->mIsUsed = true;
            field<s32>(constantColor4, 0x0) = ((v & (-0x10000) | 0x22 | 0x4B00 & 0xFF00) & ~0xFF0000 | 0x90000 & 0xFF0000) & 0xFFFFFF | (s32)0xFF000000;
        } else {
            ConstantColor* constantColor5 = &unit->mColorHook->mColors[1];
            constantColor5->mIsUsed = true;
            field<s32>(constantColor5, 0x0) = ((v & (-0x10000) | 0x37 | 0x3C00 & 0xFF00) & ~0xFF0000 | 0x110000 & 0xFF0000) & 0xFFFFFF | (s32)0xFF000000;
        }
    L19B:;
        MassBlock* p34 = *p3;
        if (p34->mFlagNums[0] != 0 && p34->isFlagOn(0)) {
            unit->mModel->setVisible(false);
            unit->mState = cMassRockState_Gone;
            if (unit->mIsColliderAdded == 1) {
                unit->mIsColliderAdded = false;
                sCollisionMgr->removeCollider(&unit->mCollider);
                sCollisionMgr->removeBody(&unit->mCollisionBody);
            }
        }
        p3 = &p3[1];
        i++;
    }
}

void MassRock::createHoleModels()
{
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        sead::allocatePtrArrayBuffer(&mHoleModels, ptrNum, NULL, 4);
        sead::Heap* heap = sead::Heap::getCurrent();
        MassBlock** p2 = mBlocks.ptrs();
        MassBlock** blocksEnd = &p2[mBlocks.mPtrNum];
        if (p2 != blocksEnd) {
            while (heap->getMaxAllocatableSize(4) >= 0x400) {
                ActorModel* model = createActorModel(mProfile, 0, 1, 0, 0, 0);
                if (model) {
                    MassBlock* block = *p2;
                    model->mFlags |= 0x40000000;
                    makeMatrix(&model->mMatrix, block->mAngleX, block->mAngleY, &block->mPosition);
                    MassBlock* p23 = *p2;
                    model->mFlags |= 0x40000000;
                    model->mScale = p23->mScale;
                    model->updateMatrix();
                    s32 ptrNum2 = mHoleModels.mPtrNum;
                    if (mHoleModels.mPtrNumMax > ptrNum2) {
                        mHoleModels.mPtrs[ptrNum2] = model;
                        mHoleModels.mPtrNum++;
                    }
                }
                p2 = &p2[1];
                if (p2 == blocksEnd) break;
            }
        }
    }
}

bool MassRockUnit::onHit(ContactInfo* contact)
{
    mHitInfo->add(NULL, contact);
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_Bomb) mIsBombed = true;
    return false;
}

void MassRockUnit::onTouch(s32* actorId, bool isTouching)
{
    Actor* actor;
    Actor* enemy;
    if (!isTouching) return;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        s32 playerId = sPlayerMgr2->getPlayerId();
        if (*actorId == playerId) {
            if (sPlayerMgr2->isPreparingWallOut()) goto L76;
            f32 playerHeight = sPlayerMgr2->mPlayerPosition->y - (mCollisionBody.mShape->mPosition.y + 0.5f);
            if (!(playerHeight > 0.0f)) playerHeight = -playerHeight;
            if (playerHeight >= 0.1f) return;
            goto L76;
        }
    }
    actor = sActorMgr->mTable.findById(*actorId);
    if (!actor) return;
    enemy = (Actor*)actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)EnemyBase::getRuntimeTypeInfoStatic());
    if (enemy) enemy = actor;
    if (!enemy) {
        s32 actorId2 = actor->getActorId();
        if (actorId2 != cActorId_MojPushPullStatue) return;
        CollisionShape* shape = mCollisionBody.mShape;
        Actor* statue = sead::DynamicCast<Actor>(actor);
        f32 statueHeight = statue->mPosition.y - (shape->mPosition.y + 0.5f);
        if (!(statueHeight > 0.0f)) statueHeight = -statueHeight;
        if (statueHeight >= 0.1f) return;
    } else {
        f32 enemyHeight = enemy->mPosition.y - (mCollisionBody.mShape->mPosition.y + 0.5f);
        if (!(enemyHeight > 0.0f)) enemyHeight = -enemyHeight;
        if (enemyHeight >= 0.1f) return;
    }
L76:;
    mState = cMassRockState_Break;
}

void MassRockUnit::remove(Actor* actor, MassBlock* block)
{
    sead::Vector3f vector;
    s32 query[15];
    s32 blankQuery[11];
    s32 start[3];
    s32 end[3];
    ActorModel* model = mModel;
    field<s16>(blankQuery, 0x10) = -1;
    field<s32>(blankQuery, 0x0) = 0;
    field<s32>(blankQuery, 0x4) = 0;
    field<s32>(blankQuery, 0x8) = 0;
    field<s32>(blankQuery, 0xC) = 0;
    field<s32>(blankQuery, 0x14) = 0xFF;
    field<s32>(blankQuery, 0x18) = 0;
    field<s32>(blankQuery, 0x1C) = 0;
    field<s32>(blankQuery, 0x20) = 0;
    field<f32>(blankQuery, 0x24) = 0.0f;
    field<u8>(blankQuery, 0x28) = 0;
    field<u8>(blankQuery, 0x29) = 1;
    memcpy(query, blankQuery, 0x2A);
    field<f32>(query, 0x2C) = 0.0f;
    vector = *&sead::Vector3f::zero;
    s32 x = bits(block->mPosition.x);
    s32 y = bits(block->mPosition.y);
    s32 z = bits(block->mPosition.z);
    field<s32>(start, 0x0) = x;
    field<s32>(start, 0x8) = z;
    field<s32>(end, 0x0) = x;
    field<s32>(end, 0x4) = y;
    field<s32>(end, 0x8) = z;
    field<f32>(start, 0x4) = flt(y) + 0.1f;
    field<s32>(query, 0x20) = (s32)start;
    field<s32>(query, 0x1C) = (s32)end;
    field<s32>(query, 0x4) = (s32)&mFloorDelegate;
    field<s32>(query, 0x0) = 0;
    field<f32>(query, 0x2C) = 0.1f;
    field<f32>(query, 0x30) = 0.0f;
    field<f32>(query, 0x34) = 0.0f;
    field<f32>(query, 0x38) = 0.0f;
    field<s32>(query, 0x14) = 7;
    field<s32>(query, 0xC) = 0;
    field<u16>(query, 0x10) = (u16)actor->mRoom;
    sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)query, 0xF, 2.0f, 4.0f);
    bool showsHole = mIsOnGrass;
    s32 v5 = 0;
    if (showsHole == v5) {
        showsHole = mIsOnSnow;
        v5 = 0;
    }
    if (showsHole == v5) {
        model->setVisible(false);
    } else {
        model->setVisible(false);
        mHoleModel->setVisible(true);
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_MassRockSDark) mHoleModel->mTiltBackRate = 0.0f;
    }
    if (mRupeeState != cMassRockRupeeState_None) {
        xlink::EventELink* event = mTwinkleEffect.mEvent;
        if (event && event->mId == mTwinkleEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
    }
    mState = cMassRockState_Gone;
    if (mIsColliderAdded == 1) {
        mIsColliderAdded = false;
        sCollisionMgr->removeCollider(&mCollider);
        sCollisionMgr->removeBody(&mCollisionBody);
    }
}

// Gives a rupee each time the player bumps into the rock, ten at most, for three seconds after the first one. a3 is a leftover register and isn't used.
void MassRockUnit::updateRupees(Actor* actor, MassBlock* block, s32 a3)
{
    sead::Vector3f rupeeVelocity;
    sead::Vector3f awayFromPlayer;
    sead::Vector3f rupeePosition;
    HitQuery query;
    sead::Vector3f forward;
    xlink::EventELink* event2;
    nw::eft::EmitterSet* emitterSet2;
    f32 x;
    u8 rupeeWaitFrames = mRupeeWaitFrames;
    if (rupeeWaitFrames != 0) mRupeeWaitFrames = rupeeWaitFrames - 1;
    if (mRupeeNum != 0 && mRupeeWaitFrames == 0) {
        if (mRupeeState == cMassRockRupeeState_Give) {
            u16 rupeeFrames = mRupeeFrames;
            if (rupeeFrames != 0) {
                s32 framesLeft = (rupeeFrames - 1) * 0x10000;
                mRupeeFrames = (u32)framesLeft >> 16;
                if ((s32)((u32)framesLeft >> 16) == 0) {
                    mRupeeState = cMassRockRupeeState_None;
                    xlink::EventELink* event = mTwinkleEffect.mEvent;
                    if (!event || event->mId != mTwinkleEffect.mId) return;
                    nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                    if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                    event->mFlags = event->mFlags & ~4 | 8;
                    return;
                }
            }
        }
        query.mCorrection = NULL;
        query.mContactDelegate = NULL;
        query.mFilterDelegate = NULL;
        field<s32>(&query, 0x10) = (u32)-1 >> 16 | a3 & (-0x10000);
        query.mOwnerId = 0;
        query.mCodeMask = 0xFF;
        query.mHitAttr = NULL;
        query.mShape = NULL;
        query.unk20 = 0;
        query.mOwnerId = actor->mId;
        query.mShape = mShape;
        if (sCollisionMgr->checkHitInRoom(&query, 0x200)) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (sPlayerMgr2) {
                f32 y = block->mPosition.y;
                f32 z = block->mPosition.z;
                PadMgr* sPadMgr2 = sPadMgr;
                rupeePosition.x = block->mPosition.x;
                rupeePosition.y = y;
                rupeePosition.z = z;
                rupeePosition.y = y + 0.5f;
                awayFromPlayer.setSub(rupeePosition, *sPlayerMgr2->mPlayerPosition);
                f32 x9 = sPadMgr2->mRandom.getF32();
                f32 x10 = awayFromPlayer.x;
                f32 speed = x9 * 0.0f + 0.02f;
                f32 z2 = awayFromPlayer.z;
                f32 length = __builtin_sqrtf(x10 * x10 + 0.0f * 0.0f + z2 * z2);
                if (length > 0.0f) {
                    f32 scale = speed / length;
                    awayFromPlayer.z = z2 * scale;
                    awayFromPlayer.x = x10 * scale;
                    awayFromPlayer.y = 0.0f * scale;
                }
                rupeeVelocity.y = sPadMgr2->mRandom.getF32() * 0.15f + 0.35f;
                f32 x14 = sPadMgr2->mRandom.getF32();
                rupeeVelocity.x = x14 * 0.06f + -0.03f + awayFromPlayer.x;
                f32 x15 = sPadMgr2->mRandom.getF32();
                rupeeVelocity.z = x15 * 0.06f + -0.03f + awayFromPlayer.z;
                s32 playerAngle = *sPlayerMgr2->mPlayerAngle;
                makeVector(&forward, playerAngle, sPadMgr2->mRandom.getF32() * 0.007000001f + 0.018f);
                forward.y = 0.0f;
                rupeeVelocity.setAdd(rupeeVelocity, forward);
                f32 randomRate = sPadMgr2->mRandom.getF32();
                s32 rupeeKind = 0;
                f32 rate = sMassRockRupeeRates[1].mRate;
                f32 rate2 = sMassRockRupeeRates[2].mRate;
                s32 kind = sMassRockRupeeRates[0].mKind;
                s32 kind2 = sMassRockRupeeRates[1].mKind;
                s32 kind3 = sMassRockRupeeRates[2].mKind;
                f32 percent = randomRate * 100.0f;
                if (sMassRockRupeeRates[0].mRate >= percent) {
                    rupeeKind = (u8)kind;
                } else if (rate >= percent) {
                    rupeeKind = (u8)kind2;
                } else if (rate2 >= percent) {
                    rupeeKind = (u8)kind3;
                }
                spawnRupee(&rupeePosition, rupeeKind, 2, &rupeeVelocity, -1);
                u8 rupeeNum = mRupeeNum;
                mRupeeWaitFrames = 0x14;
                if (rupeeNum == 0) {
                    mRupeeState = cMassRockRupeeState_None;
                    event2 = mTwinkleEffect.mEvent;
                    if (!event2 || event2->mId != mTwinkleEffect.mId) goto L107;
                    emitterSet2 = event2->mEffect.mEmitterSet;
                    if (!emitterSet2 || event2->mEffect.mCreateId != emitterSet2->mCreateId || emitterSet2->mEmitterNum <= 0) goto L103;
                } else {
                    s32 rupeesLeft = (u8)(rupeeNum - 1);
                    mRupeeNum = rupeesLeft;
                    if (rupeesLeft != 0) {
                        mRupeeState = cMassRockRupeeState_Give;
                        goto L107;
                    }
                    mRupeeState = cMassRockRupeeState_None;
                    event2 = mTwinkleEffect.mEvent;
                    if (!event2 || event2->mId != mTwinkleEffect.mId) goto L107;
                    emitterSet2 = event2->mEffect.mEmitterSet;
                    if (!emitterSet2 || event2->mEffect.mCreateId != emitterSet2->mCreateId || emitterSet2->mEmitterNum <= 0) goto L103;
                }
                emitterSet2->mIsFading = 1;
            L103:;
                event2->mFlags = event2->mFlags & ~4 | 8;
            L107:;
                actor->playSEAt("SE_Rupee_APPEAR_1", &rupeePosition, NULL);
            }
        }
    }
}

bool MassRockUnit::onFloorContact(ContactInfo* contact)
{
    s32 material = contact->mAttribute & 0x7E0;
    if (material == 128) {
        mIsOnGrass = true;
    } else if (material == 0x140) {
        mIsOnSnow = true;
    }
    return true;
}

MassRockUnit::MassRockUnit()
{
    mState = cMassRockState_Idle;
    field<s32>(this, 0x4) = 0;
    mModel = NULL;
    mHoleModel = NULL;
    mShape = NULL;
    mTwinkleEffect.mEvent = NULL;
    s32 v2 = data_0069E7EC;
    s32 v = data_0069E7F0;
    mFloorDelegate.mOwner = this;
    mFloorDelegate.mFunction[0] = v2;
    mFloorDelegate.mFunction[1] = v;
    s32 v3 = data_0069E7F8;
    f32 x = data_0069E7F4;
    mHitDelegate.mOwner = this;
    (f32&)mHitDelegate.mFunction[0] = x;
    mTouchDelegate.mOwner = NULL;
    mHitDelegate.mFunction[1] = v3;
    copy<2>((void*)mTouchDelegate.mFunction, (void*)data_0069E80C);
    mHitInfo = NULL;
    mShakeRate = 0.0f;
    mShakeDirection = 0;
    mShakeAngle = 0;
    mRupeeState = cMassRockRupeeState_None;
    mRupeeNum = 0;
    mRupeeWaitFrames = 0;
    mIsColliderAdded = false;
    mIsBombed = false;
    mIsOnGrass = false;
    mIsOnSnow = false;
    mRupeeFrames = 0;
}

void MassRock::calc()
{
    s32 a3;                                                 // the declaration lacks this one
    sead::Vector3f vector;
    sead::Vector3f dropOffset;
    s32 start[3];
    s32 query[15];
    s32 blankQuery[11];
    s32 endPosition[3];
    sead::Vector3f dropPosition;
    s32 finder[10];
    s32 sound[2];
    s32 newState;
    MassRockUnit* brokenUnit;
    f32 x16;
    f32 x18;
    s32 y;
    f32 x;
    s32 i = 0;
    s32 blockIndex = i;
    s32 size = mUnits.mSize;
    MassRockUnit* buffer = mUnits.mBuffer;
    if (size != 0) {
        new ((void*)((s32)finder + 0x1C)) sead::SafeString((const char*)data_006E8A20);
        do {
            MassRockUnit* unit = &buffer[i];
            MassRockState state = unit->mState;
            field<s32>(finder, 0x0) = (s32)unit->mModel;
            if (state != cMassRockState_Gone) {
                MassBlock* block = mBlocks.at(blockIndex);
                MassRockRupeeState rupeeState = unit->mRupeeState;
                if (rupeeState != cMassRockRupeeState_None) {
                    if (rupeeState == cMassRockRupeeState_Start) {
                        unit->mRupeeState = cMassRockRupeeState_Wait;
                        void* blockEvent = (u32)mBlockEvents.mPtrNum > (u32)blockIndex ? mBlockEvents.mPtrs[blockIndex] : NULL;
                        xlink::HandleELink* twinkleEffect = &buffer[i].mTwinkleEffect;
                        if (field<s32>(blockEvent, 0x24) == 0) {
                            twinkleEffect->mEvent = NULL;
                            twinkleEffect->mId = 0;
                        } else {
                            xlink::EventELink* event = twinkleEffect->mEvent;
                            if (event && event->mId == twinkleEffect->mId) event->fade();
                            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)start + 4), (xlink::UserInstanceELink*)field<s32>(blockEvent, 0x24), "Twinkle");
                            copy<2>(twinkleEffect, (void*)((s32)start + 4));
                        }
                    }
                    buffer[i].updateRupees(this, block, a3);
                }
                s32 actorId = getActorId();
                if (actorId == cActorId_MassRockSDark) {
                    s32 pushedOrOffset = 0;
                    buffer[i].mHitInfo->clear();
                    MassRockUnit* massRockUnit2 = &buffer[i];
                    if ((s32)(massRockUnit2->mModel->mFlags & 0x20000) == 0) {
                        CollisionShape* shape = massRockUnit2->mShape;
                        MassRockUnit* massRockUnit3 = &buffer[i];
                        shape->mFlags = shape->mFlags & ~0x700 | 0x500;
                        s32 isHit = checkHitInRoom(massRockUnit3->mShape, (ContactDelegate*)&massRockUnit3->mHitDelegate, 0x1600, NULL, NULL);
                        s32 unitOffset = i * 7 * 5;
                        CollisionShape* shape2 = buffer[i].mShape;
                        a3 = shape2->mFlags & ~0x700 | 0x300;
                        shape2->mFlags = a3;
                        s32 hitInfo = field<s32>(buffer, unitOffset * 8 + 0xFC);
                        s8 hitKind = field<s8>(hitInfo, 0x21);
                        if (isHit != 0) {
                            if (hitKind == 5) {
                                s32 swordDirection = (u32)field<s32>(hitInfo, 0x38) >> 0x1C;
                                if (swordDirection != 1 && !isInSwordReach(swordDirection, &block->mPosition)) goto LA8;
                                newState = 2;
                                brokenUnit = &buffer[i];
                            } else {
                                if (hitKind == 0xB && field<u8>(buffer, unitOffset * 8 + 0x110) == 0) {
                                    s32 v17 = (s32)((u8*)buffer + unitOffset * 8);
                                    if (field<u8>(v17, 0x0) == 3) goto LA8;
                                    f32* p2 = &buffer[i].mShakeRate;
                                    field<u8>(v17, 0x0) = 1;
                                    f32 p22 = *p2;
                                    f32 step = (0.1f - p22) * 0.005f;
                                    if (!(step > 0.0f)) step = -step;
                                    if (step < 0.02f) {
                                        step = 0.02f;
                                    } else if (step > 3.40282347e38f) {
                                        step = 3.40282347e38f;
                                    }
                                    if (!(p22 < 0.1f)) {
                                        if (!(p22 > 0.1f)) goto LEE;
                                        x16 = p22 - step;
                                        if (!(x16 <= 0.1f) && !(x16 > p22)) goto LED;
                                    } else {
                                        x16 = p22 + step;
                                        if (!(0.1f <= x16) && !(p22 > x16)) goto LED;
                                    }
                                    *p2 = 0.1f;
                                    goto LEE;
                                LED:;
                                    *p2 = x16;
                                LEE:;
                                    pushedOrOffset = 1;
                                    goto LA8;
                                }
                                brokenUnit = (MassRockUnit*)((u8*)buffer + unitOffset * 8);
                                newState = 2;
                            }
                            brokenUnit->mState = (MassRockState)newState;
                        }
                    }
                LA8:;
                    MassRockUnit* massRockUnit5 = &buffer[i];
                    if (massRockUnit5->mState == cMassRockState_Shake) {
                        if (pushedOrOffset == 0) {
                            f32 shakeRate = massRockUnit5->mShakeRate;
                            f32 shakeStep = -shakeRate * 0.01f;
                            if (!(shakeStep > 0.0f)) shakeStep = -shakeStep;
                            if (shakeStep < 0.0025f) {
                                shakeStep = 0.0025f;
                            } else if (shakeStep > 3.40282347e38f) {
                                shakeStep = 3.40282347e38f;
                            }
                            if (!(shakeRate < 0.0f)) {
                                if (!(shakeRate > 0.0f)) goto L11B;
                                x18 = shakeRate - shakeStep;
                                if (x18 <= 0.0f || x18 > shakeRate) goto L10D;
                            } else {
                                x18 = shakeRate + shakeStep;
                                if (0.0f <= x18 || shakeRate > x18) goto L10D;
                            }
                            massRockUnit5->mShakeRate = x18;
                            goto L11B;
                        L10D:;
                            massRockUnit5->mShakeRate = 0.0f;
                        }
                    L11B:;
                        MassRockUnit* massRockUnit6 = &buffer[i];
                        s32 unitOffset2 = i * 7 * 5;
                        massRockUnit6->mShakeDirection = sMassRockShakeDirectionSpeed + massRockUnit6->mShakeDirection;
                        MassRockUnit* massRockUnit7 = &buffer[i];
                        s32 v19 = (s32)((u8*)buffer + unitOffset2 * 8);
                        massRockUnit7->mShakeAngle += sMassRockShakeSpeed;
                        s32 shakeAngle = field<s32>(buffer, unitOffset2 * 8 + 0x108);
                        s32 v21 = field<s32>(v19, 0x100);
                        f32* p3 = &sSinCosTable[((u32)shakeAngle >> 0x18) * 4];
                        f32 x19 = *p3 + p3[1] * ((f32)(u32)(shakeAngle & 0xFFFFFF) * 5.9604645e-8f);
                        if (0x3A03126F <= v21) {
                            s32 sMassRockShakeAngle2 = sMassRockShakeAngle;
                            s32 v22 = field<s32>(v19, 0x8);
                            s32 shakeDirection = field<s32>(buffer, unitOffset2 * 8 + 0x104);
                            f32* p4 = &sSinCosTable[((u32)shakeDirection >> 0x18) * 4];
                            f32* p5 = &sSinCosTable[((u32)shakeDirection >> 0x18) * 4];
                            f32 p42 = p4[3];
                            f32 p52 = p5[1];
                            f32 p43 = p4[2];
                            f32 p53 = *p5;
                            field<s32>(v22, 0x164) |= 0x40000000;
                            makeRotation((sead::Matrix34f*)(v22 + 128), toInt(flt(v21) * (f32)sMassRockShakeAngle2 * ((p43 + p42 * ((f32)(u32)(shakeDirection & 0xFFFFFF) * 5.9604645e-8f)) * x19)), block->mAngleY, toInt(flt(v21) * (f32)sMassRockShakeAngle2 * ((p53 + p52 * ((f32)(u32)(shakeDirection & 0xFFFFFF) * 5.9604645e-8f)) * x19)));
                            pushedOrOffset = i * 7 * 5;
                            s32 v25 = field<s32>(buffer, pushedOrOffset * 8 + 0x8);
                            field<s32>(v25, 0x164) |= 0x40000000;
                            field<s32>(v25, 0x8C) = bits(block->mPosition.x);
                            field<s32>(v25, 0x9C) = bits(block->mPosition.y);
                            field<s32>(v25, 0xAC) = bits(block->mPosition.z);
                            ((ActorModel*)field<s32>(buffer, pushedOrOffset * 8 + 0x8))->updateMatrix();
                        } else {
                            s32 v28 = field<s32>(v19, 0x8);
                            field<s32>(v28, 0x164) |= 0x40000000;
                            makeRotation((sead::Matrix34f*)(v28 + 128), 0, block->mAngleY, 0);
                            pushedOrOffset = i * 7 * 5;
                            s32 v30 = field<s32>(buffer, pushedOrOffset * 8 + 0x8);
                            field<s32>(v30, 0x164) |= 0x40000000;
                            field<s32>(v30, 0x8C) = bits(block->mPosition.x);
                            field<s32>(v30, 0x9C) = bits(block->mPosition.y);
                            field<s32>(v30, 0xAC) = bits(block->mPosition.z);
                            ((ActorModel*)field<s32>(buffer, pushedOrOffset * 8 + 0x8))->updateMatrix();
                            buffer[i].mState = cMassRockState_Idle;
                        }
                    }
                    if (buffer[i].mState == cMassRockState_Break) {
                        field<s32>(((sead::SafeString*)sound), 0x0) = field<s32>(finder, 0x1C);
                        ((sead::SafeString*)sound)->mStringTop = "SE_Skull_BREAK";
                        playSEAt((*(sead::SafeString*)sound), &block->mPosition, NULL);
                        dropOffset.x = 0.0f;
                        dropOffset.y = 0.5f;
                        dropOffset.z = 0.0f;
                        dropPosition.setAdd(block->mPosition, dropOffset);
                        dropItem(&dropPosition, (mBlocks.at(blockIndex))->mAngleY, 1);
                        field<s32>(blankQuery, 0x0) = 0;
                        field<s32>(blankQuery, 0x14) = 0xFF;
                        field<s32>(blankQuery, 0x4) = 0;
                        field<s32>(blankQuery, 0x8) = 0;
                        field<s32>(blankQuery, 0xC) = 0;
                        field<s16>(blankQuery, 0x10) = -1;
                        field<s32>(blankQuery, 0x18) = 0;
                        field<s32>(blankQuery, 0x1C) = 0;
                        field<s32>(blankQuery, 0x20) = 0;
                        field<f32>(blankQuery, 0x24) = 0.0f;
                        field<u8>(blankQuery, 0x28) = 0;
                        field<u8>(blankQuery, 0x29) = 1;
                        memcpy(query, blankQuery, 0x2A);
                        field<f32>(query, 0x2C) = 0.0f;
                        vector = *&sead::Vector3f::zero;
                        MassBlock* block2 = mBlocks.at(blockIndex);
                        s32 blockX = bits(block2->mPosition.x);
                        s32 blockZ = bits(block2->mPosition.z);
                        s32 blockY = bits(block2->mPosition.y);
                        field<s32>(start, 0x0) = blockX;
                        field<s32>(start, 0x8) = blockZ;
                        s32 v39 = field<s32>(start, 0x8);
                        field<s32>(endPosition, 0x0) = blockX;
                        field<s32>(endPosition, 0x4) = blockY;
                        field<s32>(endPosition, 0x8) = v39;
                        field<f32>(start, 0x4) = flt(blockY) + 0.1f;
                        field<s32>(query, 0x4) = (s32)&buffer[i].mFloorDelegate;
                        field<s32>(query, 0x20) = (s32)start;
                        field<s32>(query, 0x1C) = (s32)endPosition;
                        field<s32>(query, 0x0) = 0;
                        field<f32>(query, 0x2C) = 0.1f;
                        field<f32>(query, 0x30) = 0.0f;
                        field<f32>(query, 0x34) = 0.0f;
                        field<f32>(query, 0x38) = 0.0f;
                        field<s32>(query, 0x14) = 7;
                        field<s32>(query, 0xC) = 0;
                        field<u16>(query, 0x10) = (u16)mRoom;
                        sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)query, 0xF, 2.0f, 4.0f);
                        s32 v42 = i * 7 * 5;
                        if (field<u8>(buffer, v42 * 8 + 0x111) == 0 && field<u8>(buffer, v42 * 8 + 0x112) == 0) {
                            ((ActorModel*)field<s32>(finder, 0x0))->setVisible(false);
                        } else {
                            ((ActorModel*)field<s32>(finder, 0x0))->setVisible(false);
                            buffer[i].mHoleModel->setVisible(true);
                            s32 actorId2 = getActorId();
                            if (actorId2 == cActorId_MassRockSDark) buffer[i].mHoleModel->mTiltBackRate = 0.0f;
                        }
                        void* blockEvent2 = (u32)mBlockEvents.mPtrNum > (u32)blockIndex ? mBlockEvents.mPtrs[blockIndex] : NULL;
                        vcall<void>(blockEvent2, 0x30);
                        MassRockUnit* massRockUnit8 = &buffer[i];
                        buffer[i].mState = cMassRockState_Gone;
                        if (massRockUnit8->mIsColliderAdded == 1) {
                            massRockUnit8->mIsColliderAdded = false;
                            sCollisionMgr->removeCollider(&buffer[i].mCollider);
                            sCollisionMgr->removeBody(&buffer[i].mCollisionBody);
                        }
                        if (block && block->mArgs[3] == 1) {
                            s32 v55 = field<s32>(finder, 0x20);
                            field<s32>(finder, 0x4) = cActorId_ObjKinSta;
                            field<s32>(finder, 0x0) = v55;
                            y = bits(block->mPosition.y);
                            s32 z2 = bits(block->mPosition.z);
                            field<s32>(finder, 0x8) = bits(block->mPosition.x);
                            field<s32>(finder, 0xC) = y;
                            field<s32>(finder, 0x10) = z2;
                            field<f32>(finder, 0x14) = 0.5f;
                            ActorMgr* sActorMgr2 = sActorMgr;
                            ActorBase** end = sActorMgr2->mTable.mEnd;
                            ActorBase** found = sActorMgr2->mTable.findNextIf(finder, sActorMgr2->mTable.mActors);
                            if (found != end) {
                                ActorBase* kinSta = *found;
                                if (kinSta) ((ObjKinSta*)kinSta)->startBound();
                            }
                        }
                    }
                }
                MassRockUnit* massRockUnit9 = &buffer[i];
                if (massRockUnit9->mState == cMassRockState_Lift) massRockUnit9->remove(this, mBlocks.at(blockIndex));
            }
            i++;
            blockIndex++;
        } while (i != size);
    }
}

MassRock::~MassRock()
{

}

static void setActionPosition(ActionInfo* info, const MassRock& mass)
{
    s32 index = info->mIndex;
    const MassRockUnit& unit = mass.mUnits[index];
    const sead::Vector3f& position = unit.mCollider.mShape->mPosition;
    info->mPosition.x = position.x;
    info->mPosition.y = position.y;
    info->mPosition.z = position.z;
    info->mPosition.y -= mass.mShapeOffsetY;
}

s32 MassRock::getAction(ActionInfo* info)
{
    s32 level = 0;
    s32 neededLevel = 1;
    s32 action = cPlayerAction_Grab;
    if (getActorId() == cActorId_MassRockL || getActorId() == cActorId_MassRockLDark) {
        neededLevel = 3;
        action = cPlayerAction_GrabHeavy;
    }

    if (sPlayerMgr != NULL) {
        level = sPlayerMgr->getItemLevel(cItem_PowerGlove);
        s32 index = info->mIndex;
        const MassRockUnit& unit = mUnits[index];
        f32 height = sPlayerMgr->mPlayerPosition->y - unit.mCollider.mShape->mPosition.y;
        if (height > (action == cPlayerAction_GrabHeavy ? 0.4f : 0.2f)) return cPlayerAction_None;
    }

    if (info != NULL) {
        setActionPosition(info, *this);
        if (level < neededLevel) return cPlayerAction_CantGrab;
    }
    return action;
}
