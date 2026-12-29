#include "Field/StagePlacement.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorProfileKinds.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Field/StageLoad.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/HeapSafeString.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Raw.hpp"
#include "Resource/H3dHeader.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Byaml.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool loadRails(sead::PtrArrayImpl* rails, void* byaml, sead::Vector3f* offset)
{
    ByamlIter iter(byaml);
    bool isRead = readRails(rails, &iter, offset);
    if (isRead) isRead = true;
    return isRead;
}

void placeActor(ByamlIter* iter, s32 actorId, s32 actorIndex, bool hasRooms, sead::Vector3f* offset)
{
    const char* name4;
    const char* name3;
    const char* name2;
    s32 otherLoadArg[20];
    s32 roomIndex;
    sead::Vector3f position;
    sead::Vector3f scale;
    const char* name;
    s32 path[35];
    s32 placementId;
    s32 loadArg[20];
    sead::Vector3f rotation;
    s32 serial;
    s32 placementType;
    f32 x;
    void* modelName;
    sead::FormatFixedSafeString<128>* formatFixedSafeString;
    sead::Heap* heap;
    MenuMgr* sMenuMgr2;
    s32 menuFlags;
    s16 linkedId;
    s32 room;
    MapRooms* rooms;
    placementId = 0;
    if (iter->tryGetIntByKey(&placementId, "UNQ")) {
        void* param = operator new(0x2C4);
        if (param) {
            field<s32>(param, 0x1C) = 0;
            field<s32>(param, 0x20) = 0;
            field<s32>(param, 0x24) = 0;
            field<s32>(param, 0x48) = 0;
            field<s32>(param, 0x4C) = 0;
            field<s32>(param, 0x2C0) = 0;
            ((ActorParam*)param)->reset();
        }
        serial = -1;
        if (iter->tryGetIntByKey(&serial, "SER")) {
            s32 serial2 = serial;
            field<u16>(param, 0x56) = serial2;
            MapMgr* sMapMgr2 = sMapMgr;
            s32* lastSerial = &sMapMgr2->mRooms->mLastSerial;
            s32 maxSerial = *lastSerial;
            if (maxSerial <= serial2) maxSerial = serial2;
            *lastSerial = maxSerial;
            if (!sMapMgr2->isRemoved(serial2)) {
                s32 placementId2 = placementId;
                field<u16>(param, 0x54) = placementId2;
                s32* lastPlacementId = &sMapMgr->mRooms->mLastPlacementId;
                s32 maxPlacementId = *lastPlacementId;
                if (maxPlacementId > placementId2) placementId2 = maxPlacementId;
                *lastPlacementId = placementId2;
                if (readTransform(&scale, &rotation, &position, iter)) {
                    position.setAdd(position, *offset);
                    field<s32>(param, 0x0) = (s32)ActorProfile::get(actorId);
                    field<s32>(param, 0x10) = bits(scale.x);
                    field<s32>(param, 0x14) = bits(scale.y);
                    field<s32>(param, 0x18) = bits(scale.z);
                    field<s32>(param, 0x4) = bits(position.x);
                    field<s32>(param, 0x8) = bits(position.y);
                    field<s32>(param, 0xC) = bits(position.z);
                    field<s32>(param, 0x1C) = degToAngle(rotation.x);
                    field<s32>(param, 0x20) = degToAngle(rotation.y);
                    field<s32>(param, 0x24) = degToAngle(rotation.z);
                    if (((ActorParam*)param)->hasShapeTable()) {
                        placementType = 0;
                        if (iter->tryGetIntByKey(&placementType, "TYP")) {
                            field<s32>(param, 0x48) = placementType;
                            if (((ActorParam*)param)->loadArgs(iter) && !((ActorParam*)param)->isHiddenByFlags()) {
                                if (field<s32>(param, 0x48) == 7) {
                                    name = NULL;
                                    if (!iter->tryGetStringByKey(&name, "NME")) return;
                                    void* p4 = operator new(0xC);
                                    if (!p4) {
                                        field<s32>(param, 0x2BC) = (s32)p4;
                                    } else {
                                        new (p4) sead::HeapSafeString(NULL, name);
                                        field<s32>(param, 0x2BC) = (s32)p4;
                                    }
                                    sTextureResource = sMapMgr->mSharedResource;
                                    new (loadArg) ModelLoadArg("");
                                    new (((sead::FormatFixedSafeString<128>*)path)) sead::FormatFixedSafeString<128>("MapActor/%s.bch", ((sead::SafeString*)field<s32>(param, 0x2BC))->cstr());
                                    field<s32>(loadArg, 0x40) = (s32)((sead::FormatFixedSafeString<128>*)path)->mStringTop;
                                    field<u8>(loadArg, 0x36) = 7;
                                    sModelResourceMgr->load((ModelLoadArg*)loadArg);
                                    sTextureResource = NULL;
                                }
                                s32 v17 = field<s32>(param, 0x48);
                                if (v17 == 3) {
                                    name2 = NULL;
                                    if (!iter->tryGetStringByKey(&name2, "NME")) goto LF9;
                                    modelName = operator new(0xC);
                                    if (!modelName) goto LF8;
                                    formatFixedSafeString = ((sead::FormatFixedSafeString<128>*)path);
                                    heap = NULL;
                                } else {
                                    if (v17 != 6 && v17 != 5) {
                                        if (v17 != 0xA) goto LF9;
                                        name3 = NULL;
                                        if (!iter->tryGetStringByKey(&name3, "NME")) return;
                                        void* p8 = operator new(0xC);
                                        void* p9 = p8;
                                        if (p9) {
                                            new (p9) sead::HeapSafeString(NULL, name3);
                                            p8 = p9;
                                        }
                                        field<s32>(param, 0x2BC) = (s32)p8;
                                        new (otherLoadArg) ModelLoadArg("");
                                        return;
                                    }
                                    name4 = NULL;
                                    if (!iter->tryGetStringByKey(&name4, "NME")) goto LF9;
                                    modelName = operator new(0xC);
                                    void* p11 = modelName;
                                    if (!p11) goto LF8;
                                    formatFixedSafeString = ((sead::FormatFixedSafeString<128>*)path);
                                    heap = NULL;
                                    modelName = p11;
                                }
                                new (modelName) sead::HeapSafeString(heap, *formatFixedSafeString);
                            LF8:;
                                field<s32>(param, 0x2BC) = (s32)modelName;
                            LF9:;
                                if (actorIndex != 0x15D) {
                                    if (actorIndex > 0x15D) {
                                        if (actorIndex - 0x15D == 0x22) {
                                            sPlayerMgr->setItemsDisabled(true);
                                            sMenuMgr2 = sMenuMgr;
                                            menuFlags = sMenuMgr->mCreateFlags | 0x30;
                                            goto L154;
                                        }
                                        if (actorIndex - 0x15D == 0x5E) {
                                            sMenuMgr2 = sMenuMgr;
                                            menuFlags = sMenuMgr2->mCreateFlags | 1;
                                            goto L154;
                                        }
                                        if (actorIndex - 0x15D == 0xB5) {
                                            sMenuMgr->mShadowLinkMenu->mNeedsSetting = true;
                                            goto L15A;
                                        }
                                        if (actorIndex - 0x15D != 0xCD) goto L15A;
                                        sMenuMgr->mShadowLinkMenu->mNeedsShadowLinkInfo = true;
                                        goto L15A;
                                    }
                                    if (actorIndex == 0x1A) {
                                        MenuMgr* sMenuMgr3 = sMenuMgr;
                                        sMenuMgr3->mCreateFlags |= 64;
                                        goto L15A;
                                    }
                                    if (actorIndex - 0x100 == 0x26) {
                                        sMenuMgr->mShadowLinkMenu->mNeedsSignBoard = true;
                                        goto L15A;
                                    }
                                    if (actorIndex - 0x126 == 5) {
                                        sMenuMgr2 = sMenuMgr;
                                        menuFlags = sMenuMgr2->mCreateFlags | 4;
                                        goto L154;
                                    }
                                    if (actorIndex - 0x126 != 0x16) goto L15A;
                                }
                                sMenuMgr2 = sMenuMgr;
                                menuFlags = sMenuMgr2->mCreateFlags | 8;
                            L154:;
                                sMenuMgr2->mCreateFlags = menuFlags;
                            L15A:;
                                if (!hasRooms) field<u16>(param, 0x50) = 0;
                                if (((ActorParam*)param)->loadLinks(iter) && ((ActorParam*)param)->loadRails(iter)) {
                                    s32 i = 0;
                                    roomIndex = -1;
                                    for (;;) {
                                        linkedId = field<s16>(param, i * 6 + 0x5A);
                                        if (linkedId <= 0) break;
                                        room = 0;
                                        rooms = sMapMgr->mRooms;
                                        while (rooms->mRooms[room].mParam.mPlacementId != linkedId) {
                                            room++;
                                            if (room >= 64) {
                                                room = -1;
                                                break;
                                            }
                                        }
                                        roomIndex = room;
                                        if (room < 0) {
                                            i++;
                                            if (i < 0x60) continue;
                                            break;
                                        }
                                    L18F:;
                                        field<u16>(param, 0x52) = room;
                                        field<u16>(param, 0x50) = room;
                                    L194:;
                                        if (((ActorParam*)param)->isRoomSpawn() || ((ActorParam*)param)->isAreaSpawn()) {
                                            if (field<s16>(param, 0x50) < 0) {
                                                sActorMgr->requestSpawn((ActorParam*)param);
                                                return;
                                            }
                                            MapRooms* rooms2 = sMapMgr->mRooms;
                                            s32 ptrNum = rooms2->mActorParams.mPtrNum;
                                            if (ptrNum < rooms2->mActorParams.mPtrNumMax) {
                                                rooms2->mActorParams.mPtrs[ptrNum] = param;
                                                rooms2->mActorParams.mPtrNum++;
                                            }
                                            ((ActorProfile*)field<s32>(param, 0x0))->loadModels(false, 0);
                                            return;
                                        }
                                        field<u16>(param, 0x50) = -1;
                                        if (((ActorProfile*)field<s32>(param, 0x0))->isMap()) {
                                            sActorMgr->spawn((ActorParam*)param, 0);
                                            return;
                                        }
                                        sActorMgr->requestSpawn((ActorParam*)param);
                                        if (((ActorProfile*)field<s32>(param, 0x0))->isMapVR()) sMapMgr->mHasVr = true;
                                        ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(-cActorId_MapVRSimple, 0);
                                        if (!actorBase) return;
                                        actorBase->mIsDead = true;
                                        return;
                                    }
                                    if (iter->tryGetIntByKey(&roomIndex, "CLP")) {
                                        room = roomIndex;
                                        if (room >= 0) goto L18F;
                                    }
                                    ((ActorParam*)param)->isRespawning();
                                    goto L194;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

// Makes the actors of a room again that come back each time.
void spawnRoomActors(s32 room)
{
    MapMgr* sMapMgr2 = sMapMgr;
    MapRooms* rooms = sMapMgr2->mRooms;
    void** ptrs = rooms->mActorParams.mPtrs;
    void** end = &ptrs[rooms->mActorParams.mPtrNum];
    MapRoom* mapRoom = sMapMgr2->getRoom(room);
    while (ptrs != end) {
        if (((ActorParam*)*ptrs)->isRespawning() && !((ActorParam*)*ptrs)->isHiddenByFlags() && !((ActorParam*)*ptrs)->isRemoved()) {
            bool isAreaSpawn = ((ActorParam*)*ptrs)->isAreaSpawn();
            void* ptrs2 = *ptrs;
            if (!isAreaSpawn) {
                if (field<s16>(ptrs2, 0x50) != room) goto L47;
                if (!((ActorProfile*)field<s32>(ptrs2, 0x0))->isMap()) {
                    sActorMgr->requestSpawn((ActorParam*)*ptrs);
                    goto L47;
                }
            } else {
                if (sActorMgr->mTable.findByPlacementId(field<s16>(ptrs2, 0x54), 0)) goto L47;
                MapRoom* actorRoom = sMapMgr->getRoom(field<s16>(*ptrs, 0x50));
                if (actorRoom->mParam.mArgs[1] != mapRoom->mParam.mArgs[1]) goto L47;
            }
            sActorMgr->spawn((ActorParam*)*ptrs, 0);
        }
    L47:;
        ptrs = &ptrs[1];
    }
}
