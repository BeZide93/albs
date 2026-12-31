#include "Actor/Object/MassFire.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassBase.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void func_004D3F2C();

void EventPlayerHost::setEffectClipped(bool isClipped)
{
    s32 user = field<s32>(this, 0x24);
    if (user != 0) field<u8>(user, 0x42) = isClipped;
}

void MassFire::createEventPlayer()
{
    s32 effect[5];
    s32 arg[12];
    s32 v10;
    s32 v11;
    xlink::HandleELink* handleELink;
    s32 i = 0;
    s32 blockIndex = i;
    MassFireUnit* buffer = mUnits.mBuffer;
    field<s32>(arg, 0x2C) = (s32)&mProfile->mName;
    if (mUnits.mSize > 0) {
        field<s32>(effect, 0xC) = (s32)data_006DBB6C;
        do {
            void* p = operator new(0x48);
            void* host = p;
            if (host) {
                __aeabi_memclr(p, 0x48);
                field<s32>(host, 0x0) = field<s32>(effect, 0xC);
                new ((u8*)host + 0x4) EventPlayer();
                s32 v5 = (s32)((u8*)host + 0x4);
                host = (void*)(v5 - 4);
                field<s32>(v5, 0x40) = 0;
                field<s32>(host, 0x0) = (s32)data_006D3ECC;
            }
            new (arg) EventPlayerArg(((sead::SafeString*)field<s32>(arg, 0x2C))->cstr(), (EventPlayerHost*)host);
            field<s32>(arg, 0xC) = (s32)&(mBlocks.at(blockIndex))->mPosition;
            field<s32>(arg, 0x10) = (s32)&(mBlocks.at(blockIndex))->mScale;
            ((EventPlayerHost*)host)->createEventPlayerFromArg((EventPlayerArg*)arg, NULL);
            s32 ptrNum = mBlocks.mPtrNum;
            MassBlock* block = mBlocks.at(blockIndex);
            if (block->mFlagNums[0] != 0) {
                bool isBurning = ((u32)ptrNum > (u32)blockIndex ? mBlocks.unsafeAt(blockIndex) : NULL)->isFlagOn(0);
                if (!isBurning) {
                    buffer[i].mIsOut = true;
                    buffer[i].mCollider->mIsEnabled = false;
                    buffer[i].mCollisionBody->mIsEnabled = false;
                    goto L74;
                }
            }
            v10 = field<s32>(host, 0x24);
            v11 = (s32)((u8*)host + 0x4);
            handleELink = &buffer[i].mEffect;
            field<s32>(effect, 0x10) = (s32)"Fire";
            if (v10 == 0) {
                handleELink->mEvent = NULL;
                handleELink->mId = 0;
            } else {
                xlink::EventELink* event = handleELink->mEvent;
                if (event && event->mId == handleELink->mId) event->fade();
                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)effect, (xlink::UserInstanceELink*)field<s32>(v11, 0x20), (const char*)field<s32>(effect, 0x10));
                copy<2>(handleELink, effect);
            }
            buffer[i].mIsOut = false;
        L74:;
            s32 ptrNum2 = mBlockEvents.mPtrNum;
            if (ptrNum2 < mBlockEvents.mPtrNumMax) {
                mBlockEvents.mPtrs[ptrNum2] = host;
                mBlockEvents.mPtrNum++;
            }
            blockIndex++;
            i++;
        } while (mUnits.mSize > blockIndex);
    }
}

void MassFire::createUnits()
{
    s32 b50;
    s32 ownerId;
    f32 x;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        void* unitMemory = operator new[](ptrNum << 5, NULL, 4);
        if (unitMemory) __aeabi_vec_ctor_nocookie_nodtor(unitMemory, (void*)&func_004D3F2C, 32, ptrNum);
        if (ptrNum > 0 && unitMemory) {
            mUnits.mBuffer = (MassFireUnit*)unitMemory;
            mUnits.mSize = ptrNum;
        }
        MassBlock** p3 = mBlocks.ptrs();
        MassFireUnit* buffer = mUnits.mBuffer;
        s32 i = 0;
        MassBlock** blockEnd = &p3[mBlocks.mPtrNum];
        while (p3 != blockEnd) {
            CollisionShape* bodyShape = createShape(0);
            MassBlock* block = *p3;
            f32 z = block->mPosition.z;
            f32 bodyY = block->mPosition.y + mShapeOffsetY;
            bodyShape->mPosition.x = block->mPosition.x;
            bodyShape->mPosition.y = bodyY;
            bodyShape->mPosition.z = z;
            bodyShape->update();
            bodyShape->mFlags |= 0x2000;
            buffer[i].mBodyShape = bodyShape;
            CollisionBody* body = new CollisionBody();
            buffer[i].mCollisionBody = body;
            field<s32>(body, 0x18) = (s32)buffer[i].mBodyShape;
            b50 = mId;
            buffer[i].mCollisionBody->setOwner(&b50);
            buffer[i].mCollisionBody->mRoom = (u16)mRoom;
            buffer[i].mBodyShape->mAttribute = 0x1A5;
            sCollisionMgr->addStaticBody(buffer[i].mCollisionBody, 2);
            CollisionShape* newHitShape = createShape(1);
            MassBlock* block2 = *p3;
            f32 z2 = block2->mPosition.z;
            f32 x30 = block2->mPosition.y + mShapeOffsetY;
            newHitShape->mPosition.x = block2->mPosition.x;
            newHitShape->mPosition.y = x30;
            newHitShape->mPosition.z = z2;
            newHitShape->update();
            buffer[i].mHitShape = newHitShape;
            CollisionShape* hitShape = buffer[i].mHitShape;
            hitShape->mFlags |= 0x100000;
            buffer[i].mCollider = new Collider();
            ownerId = mId;
            MassFireUnit* unit = &buffer[i];
            initCollider(unit->mCollider, unit->mHitShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mPlayerDelegate, 0x1F00);
            p3 = &p3[1];
            i++;
        }
    }
}

MassFireUnit::MassFireUnit()
{
    mIsOut = false;
    mCollider = NULL;
    mBodyShape = NULL;
    mHitShape = NULL;
    mCollisionBody = NULL;
    mOutTimer = 0;
    mIsInView = true;
    mEffect.mEvent = NULL;
}

void MassFire::calc()
{
    s32 effect[2];
    s32 string[2];
    void** ptrs;
    s32 i = 0;
    MassFireUnit* buffer = mUnits.mBuffer;
    s32 size = mUnits.mSize;
    if (mBlocks.mPtrNum > 0) {
        s32 j = -1;
        if (size != 0) {
            do {
                j++;
                bool isInView = isSphereInView(sWorldRenderer, &(mBlocks.at(j))->mPosition, 2.0f);
                buffer[i].mIsInView = isInView;
                s32 ptrNum = mBlockEvents.mPtrNum;
                ((u32)ptrNum > (u32)j ? (EventPlayerHost*)mBlockEvents.mPtrs[j] : NULL)->setEffectClipped(!isInView ? 1 : 0);
                if (!sEventMgr->mCurrent) {
                    MassFireUnit* timedUnit = &buffer[i];
                    if (timedUnit->mIsOut == 1) {
                        timedUnit->mOutTimer = (u16)timedUnit->mOutTimer - 1;
                        if (buffer[i].mOutTimer <= 0) {
                            buffer[i].mOutTimer = 0;
                            s32 ptrNum2 = mBlocks.mPtrNum;
                            MassBlock* block = mBlocks.at(j);
                            if (block->mFlagNums[0] != 0) {
                                bool isBurning = ((u32)ptrNum2 > (u32)j ? mBlocks.unsafeAt(j) : NULL)->isFlagOn(0);
                                if (!isBurning) goto L14E;
                            }
                            buffer[i].mIsOut = false;
                            buffer[i].mCollider->mIsEnabled = true;
                            buffer[i].mCollisionBody->mIsEnabled = true;
                            field<u16>(((xlink::HandleELink*)effect), 0x0) = 0x1A5;
                            ((xlink::HandleELink*)effect)->mEvent = (xlink::EventELink*)0x1A5;
                            ptrs = (void**)field<u16>(((xlink::HandleELink*)effect), 0x0);
                            buffer[i].mBodyShape->mAttribute = (s32)ptrs;
                            s32 v6 = mBlockEvents.mPtrNum;
                            s32 v7 = j;
                            if ((u32)v6 > (u32)v7) ptrs = mBlockEvents.mPtrs;
                            s32 v8 = (i << 5) + 0x18;
                            void* host = (u32)v6 > (u32)v7 ? ptrs[j] : NULL;
                            if (field<s32>(host, 0x24) == 0) {
                                field<s32>(buffer, v8) = 0;
                                field<s32>(buffer, v8 + 0x4) = 0;
                            } else {
                                xlink::EventELink* eventELink = (xlink::EventELink*)field<s32>(buffer, v8);
                                if (eventELink && eventELink->mId == field<s32>(buffer, v8 + 0x4)) eventELink->fade();
                                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), (xlink::UserInstanceELink*)field<s32>(host, 0x24), "Fire");
                                copy<2>((u8*)buffer + v8, ((xlink::HandleELink*)effect));
                            }
                            sead::Vector3f* firePosition = &(mBlocks.at(j))->mPosition;
                            new (((sead::SafeString*)string)) sead::SafeString("SE_MassFire_BURN");
                            playSEAt("SE_MassFire_BURN", firePosition, NULL);
                        }
                    }
                    if (buffer[i].mIsInView) {
                        mHit->reset();
                        CollisionShape* bodyShape = buffer[i].mBodyShape;
                        ((xlink::HandleELink*)effect)->mEvent = NULL;
                        ((xlink::HandleELink*)effect)->mId = 0;
                        checkHitInRoom(bodyShape, (ContactDelegate*)&mHitDelegate, 0x1000, (ContactDelegate*)((xlink::HandleELink*)effect)->mEvent, (HitAttr*)((xlink::HandleELink*)effect)->mId);
                        HitInfo* hit = mHit;
                        if (hit->mKindMask != 0) {
                            HitKind kind = hit->mKind;
                            if (kind != cHitKind_Tornado) {
                                if (kind >= cHitKind_Tornado) {
                                    if (kind != cHitKind_Lantern) {
                                        if (kind != cHitKind_Bomber) goto L133;
                                        goto LB5;
                                    }
                                } else if (kind != cHitKind_Fire) {
                                    if (kind != cHitKind_Ice) goto L133;
                                    goto LB5;
                                }
                                MassFireUnit* litUnit = &buffer[i];
                                if (litUnit->mIsOut != 1) goto L133;
                                if (buffer[i].mOutTimer <= 1) goto L14E;
                                litUnit->mOutTimer = 1;
                                goto L133;
                            }
                        LB5:;
                            MassFireUnit* burningUnit = &buffer[i];
                            if (burningUnit->mIsOut) goto L14E;
                            burningUnit->mIsOut = true;
                            buffer[i].mOutTimer = 0x12C;
                            void* hitHost = (u32)mBlockEvents.mPtrNum > (u32)j ? mBlockEvents.mPtrs[j] : NULL;
                            vcall<void>(hitHost, 0x30);
                            MassFireUnit* effectUnit = &buffer[i];
                            xlink::EventELink* event = effectUnit->mEffect.mEvent;
                            if (event && event->mId == effectUnit->mEffect.mId) {
                                nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                                if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                                event->mFlags = event->mFlags & ~4 | 8;
                            }
                            buffer[i].mCollider->mIsEnabled = false;
                            buffer[i].mCollisionBody->mIsEnabled = false;
                            field<u16>(((xlink::HandleELink*)effect), 0x0) = 0x245;
                            buffer[i].mBodyShape->mAttribute = 0x245;
                            s32 v19 = (i << 5) + 0x18;
                            void* p3 = (u32)mBlockEvents.mPtrNum > (u32)j ? mBlockEvents.mPtrs[j] : NULL;
                            ((xlink::HandleELink*)effect)->mId = (s32)p3;
                            s32 v20 = field<s32>(p3, 0x24);
                            ((xlink::HandleELink*)effect)->mEvent = (xlink::EventELink*)"Break";
                            if (v20 == 0) {
                                field<s32>(buffer, v19) = 0;
                                field<s32>(buffer, v19 + 0x4) = 0;
                            } else {
                                xlink::EventELink* eventELink2 = (xlink::EventELink*)field<s32>(buffer, v19);
                                if (eventELink2 && eventELink2->mId == field<s32>(buffer, v19 + 0x4)) eventELink2->fade();
                                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((sead::SafeString*)string), (xlink::UserInstanceELink*)field<s32>(((xlink::HandleELink*)effect)->mId, 0x24), (const char*)((xlink::HandleELink*)effect)->mEvent);
                                const char* stringTop = ((sead::SafeString*)string)->mStringTop;
                                field<s32>(buffer, v19) = field<s32>(((sead::SafeString*)string), 0x0);
                                field<s32>(buffer, v19 + 0x4) = (s32)stringTop;
                            }
                            playSEAt("SE_MassFire_OFF", &(mBlocks.at(j))->mPosition, NULL);
                        }
                    }
                }
            L133:;
                if (!buffer[i].mIsOut) {
                    sead::Vector3f* burningPosition = &(mBlocks.at(j))->mPosition;
                    ((xlink::HandleELink*)effect)->mEvent = NULL;
                    new (((sead::SafeString*)string)) sead::SafeString("SE_MassFire_BURNING");
                    playSENum("SE_MassFire_BURNING", burningPosition, j, (SoundHandle*)((xlink::HandleELink*)effect)->mEvent);
                }
            L14E:;
                i++;
            } while (i != size);
        }
    }
}

MassFire::~MassFire()
{

}
