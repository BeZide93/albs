#include "Actor/Object/MassBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks1.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/HitKind.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRooms.hpp"
#include "Field/MapRoomsBlocks.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/PtrArrayImpl.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MassBase::createEventPlayer()
{
    s32 b38[9];
    ActorProfile* profile = mProfile;
    if (profile && *profile->mName.mStringTop != 0) {
        s32 ptrNum = mBlockEvents.mPtrNum;
        s32 v = ptrNum;
        if (v != 0) {
            s32 i = 0;
            if (v > 0) {
                do {
                    void* p = (u32)ptrNum > (u32)i ? mBlockEvents.mPtrs[i] : NULL;
                    new (b38) EventPlayerArg(profile->mName.cstr(), (EventPlayerHost*)p);
                    ((u32)mBlockEvents.mPtrNum > (u32)i ? (EventPlayerHost*)mBlockEvents.mPtrs[i] : NULL)->createEventPlayerFromArg((EventPlayerArg*)b38, NULL);
                    ptrNum = mBlockEvents.mPtrNum;
                    i++;
                } while (ptrNum > i);
            }
        }
    }
}

bool SwordCutCheck::isCut(HitKind kind, s32 swordKind, sead::Vector3f* position, bool canPush)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 b34;
    s32 b2c;
    s32 b28;
    s32 v4;
    f32 z;
    f32 x;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        if (canPush && sPlayerMgr2->isBracingSword()) {
            sead::Vector3f* playerPosition2 = sPlayerMgr2->mPlayerPosition;
            f32 x4 = playerPosition2->x;
            f32 y = playerPosition2->y;
            z = playerPosition2->z;
            vector.x = x4;
            vector.y = y;
            vector.z = z;
            f32 x5 = y - position->y;
            if (x5 >= -1.0f && x5 <= 1.0f) {
                f32 x6 = x4 - position->x;
                f32 x7 = z - position->z;
                if (x6 * x6 + x7 * x7 <= 9.0f) {
                    sead::Matrix34f* leftHandMatrix = sPlayerMgr2->getLeftHandMatrix();
                    f32 x8 = leftHandMatrix->m[0][3] - position->x;
                    f32 x9 = leftHandMatrix->m[2][3] - position->z;
                    b28 = *sPlayerMgr2->mPlayerAngle;
                    b34 = absAngle(&b28) + (s32)(s32)0x80000000;
                    f32 x10 = 0.9f + (f32)(u32)absAngle(&b34) * 4.656613e-10f * 0.2f;
                    if (!(x8 * x8 + x9 * x9 > x10 * x10)) {
                        vector2.setSub(*position, vector);
                        f32 z2 = vector2.z;
                        f32 x15 = vector2.x;
                        s32 playerAngle = *sPlayerMgr2->mPlayerAngle;
                        if (z2 == 0.0f && x15 == 0.0f) {
                            v4 = 0;
                        } else if (!(z2 >= 0.0f)) {
                            if (!(x15 >= 0.0f)) {
                                if (!(z2 <= x15)) {
                                    v4 = (s32)(s32)0xC0000000 - atanTable(z2 / x15);
                                } else {
                                    v4 = atanTable(x15 / z2) + (s32)(s32)0x80000000;
                                }
                            } else if (!(-z2 >= x15)) {
                                v4 = atanTable(-z2 / x15) + 0x40000000;
                            } else {
                                v4 = (s32)(s32)0x80000000 - atanTable(x15 / -z2);
                            }
                        } else if (!(x15 >= 0.0f)) {
                            if (!(z2 >= -x15)) {
                                v4 = atanTable(z2 / -x15) + (s32)(s32)0xC0000000;
                            } else {
                                v4 = -atanTable(-x15 / z2);
                            }
                        } else if (!(z2 >= x15)) {
                            v4 = 0x40000000 - atanTable(z2 / x15);
                        } else {
                            v4 = atanTable(x15 / z2);
                        }
                        b2c = playerAngle - v4;
                        s32 v13 = absAngle(&b2c);
                        if ((u32)v13 <= 0x1C71C71C) {
                            bool v14 = sPlayerMgr2->isPlayerFacing(position);
                            if (v14) sPlayerMgr2->slowDown();
                            bool v17 = sPlayerMgr2->isPlayerPushingToward(position);
                            if (!v17) goto LBA;
                            s32 v19 = (u16)(mPushFrames + 1);
                            mPushFrames = v19;
                            if ((u32)v19 < 0xA) return false;
                            return true;
                        }
                    }
                }
            }
            mPushFrames = 0;
            return false;
        }
        if (kind == cHitKind_Sword) {
            if ((u8)swordKind == 2 || (u8)swordKind == 3 || (u8)swordKind == 4) return true;
            f32 swordReach2 = sPlayerMgr2->getSwordReach();
            sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
            x = position->x - playerPosition->x;
            f32 x2 = position->z - playerPosition->z;
            f32 x3 = x * x + x2 * x2;
            s32 v = x3 <= swordReach2 * swordReach2 ? 1 : 0;
            if ((u8)swordKind == 0) {
                if (v != 0) {
                    sPlayerMgr2->setSwordReach(__builtin_sqrtf(x3) + 0.5f);
                    return true;
                }
            } else {
                if ((u8)swordKind != 1) return true;
                if (v != 0 && sPlayerMgr2->isSwordReachUnlimited()) sPlayerMgr2->setSwordReach(__builtin_sqrtf(x3) + 0.5f);
            }
            mIsHit = true;
            return false;
        }
    LBA:;
        mPushFrames = 0;
        return false;
    }
    return false;
}

void SwordCutCheck::update(sead::Vector3f* position)
{
    if (mIsHit) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            if (!sPlayerMgr2->isSwordReachUnlimited()) {
                sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
                f32 x = position->x - playerPosition->x;
                f32 x2 = position->z - playerPosition->z;
                if (x * x + x2 * x2 <= 6.25f) return;
            }
            mIsHit = false;
        }
    }
}

void MassBase::createModels(ActorParam* param, s32 type, s32 resourceKind, s32 index)
{
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mModels, ptrNum, NULL, 4);
        sead::Heap* heap = sead::Heap::getCurrent();
        MassBlock** p2 = mBlocks.ptrs();
        MassBlock** p3 = &p2[mBlocks.mPtrNum];
        if (p2 != p3) {
            while (heap->getMaxAllocatableSize(4) >= 0x400) {
                ActorModel* actorModel = createBlockModel(*p2, type, resourceKind, index);
                if (actorModel) {
                    MassBlock* p22 = *p2;
                    actorModel->mFlags |= 0x40000000;
                    makeMatrix(&actorModel->mMatrix, p22->mAngleX, p22->mAngleY, &p22->mPosition);
                    MassBlock* p23 = *p2;
                    actorModel->mFlags |= 0x40000000;
                    actorModel->mScale = p23->mScale;
                    actorModel->updateMatrix();
                    mModels.pushBack(actorModel);
                    void* p4 = operator new(0x48);
                    void* p5 = p4;
                    if (p5) {
                        __aeabi_memclr(p4, 0x48);
                        field<s32>(p5, 0x0) = (s32)data_006DBB6C;
                        new ((u8*)p5 + 0x4) EventPlayer();
                        field<s32>(p5, 0x44) = 0;
                        field<s32>(p5, 0x0) = (s32)data_006D3ECC;
                        p4 = p5;
                    }
                    field<s32>(p4, 0x2C) = (s32)actorModel;
                    s32 ptrNum3 = mBlockEvents.mPtrNum;
                    if (ptrNum3 < mBlockEvents.mPtrNumMax) {
                        mBlockEvents.mPtrs[ptrNum3] = p4;
                        mBlockEvents.mPtrNum++;
                    }
                }
                p2 = &p2[1];
                if (p2 == p3) break;
            }
        }
    }
}

ActorModel* MassBase::createBlockModel(MassBlock* block, s32 type, s32 resourceKind, s32 index)
{
    return createActorModel(mProfile, type, resourceKind, index, 0, 0);
}

bool MassBase::isInRange()
{
    return true;
}

// Tells every block that one of its flags went on or off.
void MassBase::onFlagChange(s32 num, s32 kind, bool isOn)
{
    void* p4;
    s32 v;
    if (mBlockEvents.mPtrNum != 0) {
        MassBlock** p = mBlocks.ptrs();
        s32 i = 0;
        MassBlock** p2 = &p[mBlocks.mPtrNum];
        while (p != p2) {
            MassBlock* p3 = *p;
            for (s32 j = 0; j < 2; j++) {
                if (p3->mFlagNums[j] == num && p3->mFlagKinds[j] == kind) {
                    if (!isOn) {
                        s32 ptrNum = mBlockEvents.mPtrNum;
                        if (j == 0) {
                            p4 = (u32)ptrNum > (u32)i ? mBlockEvents.mPtrs[i] : NULL;
                            v = field<s32>(field<s32>(p4, 0x0), 0x50);
                        } else {
                            p4 = (u32)ptrNum > (u32)i ? mBlockEvents.mPtrs[i] : NULL;
                            v = field<s32>(field<s32>(p4, 0x0), 0x54);
                        }
                    } else {
                        s32 ptrNum2 = mBlockEvents.mPtrNum;
                        if (j == 0) {
                            p4 = (u32)ptrNum2 > (u32)i ? mBlockEvents.mPtrs[i] : NULL;
                            v = field<s32>(field<s32>(p4, 0x0), 0x48);
                        } else {
                            p4 = (u32)ptrNum2 > (u32)i ? mBlockEvents.mPtrs[i] : NULL;
                            v = field<s32>(field<s32>(p4, 0x0), 0x4C);
                        }
                    }
                    ((void (*)(s32))v)((s32)p4);
                }
            }
            p = &p[1];
            i++;
        }
    }
}

void MassBase::initModelMaterial()
{
    ActorProfile* profile = mProfile;
    if (profile && profile->mShapeTable.mGroundMaterialMode == 1) {
        for (s32 i = 0; mModels.mPtrNum > i; i++) {
            checkGroundMaterial(mModels.at(i));
            ((EventPlayer*)((u8*)((u32)mBlockEvents.mPtrNum > (u32)i ? mBlockEvents.mPtrs[i] : NULL) + 0x4))->setMaterial(mGroundMaterial);
        }
    }
}

MassBase::MassBase(ActorParam* param)
    : InteractActor(param)
{
    s32 i = 0;
    mBlocks.mPtrNum = i;
    mBlocks.mPtrNumMax = i;
    mBlocks.ptrs() = (MassBlock**)i;
    ((sead::PtrArrayImpl*)&mBlocks)->setBuffer(0x60, (void*)mBlockBuffer);
    mModels.mPtrNum = i;
    mModels.mPtrNumMax = i;
    mModels.ptrs() = (ActorModel**)i;
    mBlockEvents.mPtrNum = i;
    mBlockEvents.mPtrNumMax = i;
    mBlockEvents.mPtrs = (void**)i;
    s32 v2 = 0;
    MapRooms* rooms = sMapMgr->mRooms;
    s32 massByteSize = param->mProfile->mShapeTable.mMassByteSize;
    if (rooms) {
        do {
            s16 links = param->mLinks[i * 3];
            if (links < 0) break;
            MassBlock* massBlock = findMassBlock(rooms, links);
            if (massBlock) {
                s32 ptrNum = mBlocks.mPtrNum;
                if (mBlocks.mPtrNumMax > ptrNum) {
                    mBlocks.ptrs()[ptrNum] = massBlock;
                    mBlocks.mPtrNum++;
                }
            }
            v2 += massByteSize;
            if ((u32)v2 > 0x32000) break;
            i++;
        } while (i < 0x60);
    }
    sortPtrArray((sead::PtrArrayImpl*)&mBlocks, (void*)&compareUnitX);
    sead::allocatePtrArrayBuffer(&mBlockEvents, mBlocks.mPtrNum, NULL, 4);
}

void PlayerMgr::slowDown()
{
    mPlayer->mMover->slowDown();
}

bool PlayerMgr::isPlayerFacing(sead::Vector3f* position)
{
    return mPlayer->isFacing(position);
}

// By the direction of the Circle Pad, not of the body.
bool PlayerObject::isFacing(sead::Vector3f* position)
{
    s32 b1020;
    sead::Vector3f vector;
    f32 x;
    s32 v2;
    s32 v11;
    vector.setSub(*position, mPosition);
    f32 x5 = vector.x;
    f32 z = vector.z;
    s32 v = mInput->getStickAngle(mAngle);
    if (z == 0.0f && x5 == 0.0f) {
        v2 = 0;
    } else if (!(z >= 0.0f)) {
        if (!(x5 >= 0.0f)) {
            if (!(z <= x5)) {
                v2 = (s32)(s32)0xC0000000 - atanTable(z / x5);
            } else {
                v2 = atanTable(x5 / z) + (s32)(s32)0x80000000;
            }
        } else if (!(-z >= x5)) {
            v2 = atanTable(-z / x5) + 0x40000000;
        } else {
            v2 = (s32)(s32)0x80000000 - atanTable(x5 / -z);
        }
    } else if (!(x5 >= 0.0f)) {
        if (!(z >= -x5)) {
            v2 = atanTable(z / -x5) + (s32)(s32)0xC0000000;
        } else {
            v2 = -atanTable(-x5 / z);
        }
    } else if (!(z >= x5)) {
        v2 = 0x40000000 - atanTable(z / x5);
    } else {
        v2 = atanTable(x5 / z);
    }
    b1020 = v - v2;
    if ((f32)(u32)absAngle(&b1020) * 4.656613e-10f < 0.3f) {
        v11 = 1;
    } else {
        v11 = 0;
    }
    return v11;
}

bool PlayerMgr::isPlayerPushingToward(sead::Vector3f* position)
{
    return mPlayer->isPushingToward(position);
}

sead::SafeString* MassBase::getEventPlayerName()
{
    return &sEmptyString;
}

sead::Matrix34f* PlayerMgr::getLeftHandMatrix()
{
    return mPlayer->mModel->getLeftHandMatrix();
}

bool PlayerMgr::isSwordReachUnlimited()
{
    return bits(mPlayer->mSwordReach) == 0x7F7FFFFF ? 1 : 0;
}
