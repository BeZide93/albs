#include "Field/StageLoad.hpp"

#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorProfileKinds.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/HammerStopState.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Field/MapEntrance.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRooms.hpp"
#include "Field/StagePlacement.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/HeapSafeString.hpp"
#include "Library/PtrArrayImpl.hpp"
#include "Math/Angle.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Byaml.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

extern s32 data_0069E78C;
extern s32 data_0069E790;

bool readRails(sead::PtrArrayImpl* rails, ByamlIter* iter, sead::Vector3f* offset)
{
    s32 bc8;
    s32 bb0[1];
    s32 rotation[6];
    s32 b88;
    s32 b84;
    s32 railId;
    sead::Vector3f position;
    bool isRead;
    void* rail;
    s32 v16;
    ByamlIter railsIter;
    if (iter->tryGetIterByKey(&railsIter, "Rails")) {
        s32 size = railsIter.getSize();
        if (size > 0) {
            s32 maxId = 0;
            s32 railIndex = maxId;
            s32 v4 = maxId;
            do {
                ByamlIter byamlIter;
                isRead = railsIter.tryGetIterByIndex(&byamlIter, railIndex);
                if (!isRead) return isRead;
                bc8 = v4;
                isRead = byamlIter.tryGetIntByKey(&bc8, "UNQ");
                if (!isRead) return isRead;
                s32 id = bc8;
                railIndex++;
                if (id > maxId) maxId = id;
            } while (size > railIndex);
            sead::allocatePtrArrayBuffer(rails, maxId + 1, NULL, 4);
            s32 i = 0;
            s32 v10 = i;
            if (size > 0) {
                for (;;) {
                    ByamlIter railIter;
                    railsIter.tryGetIterByIndex(&railIter, v10);
                    railId = v4;
                    railIter.tryGetIntByKey(&railId, "UNQ");
                    do {
                        void* newRail = operator new(0x2C);
                        if (!newRail) {
                            rail = NULL;
                        } else {
                            field<s32>(newRail, 0x0) = -1;
                            rail = newRail;
                            field<u8>(newRail, 0x4) = v4;
                            field<s32>(newRail, 0x20) = v4;
                            field<s32>(newRail, 0x24) = v4;
                            field<s32>(newRail, 0x28) = v4;
                        }
                        s32 ptrNum = rails->mPtrNum;
                        if (ptrNum < rails->mPtrNumMax) {
                            rails->mPtrs[ptrNum] = rail;
                            rails->mPtrNum++;
                        }
                        field<s32>(rail, 0x0) = i;
                        v16 = i;
                        i++;
                    } while (v16 != railId);
                    field<u8>(bb0, 0x0) = v4;
                    if (railIter.tryGetBoolByKey((bool*)bb0, "RNG")) field<u8>(rail, 0x4) = field<u8>(bb0, 0x0);
                    new ((void*)((s32)rotation + 8)) ByamlIter();
                    if (railIter.tryGetIterByKey((ByamlIter*)((s32)rotation + 8), "ARG")) {
                        for (s32 j = 0; 4 > j; j++) {
                            if (!((ByamlIter*)((s32)rotation + 8))->tryGetIntByIndex((s32*)((u8*)rail + j * 4 + 0x8), j)) goto L88;
                        }
                        s32 k = 0;
                        while (((ByamlIter*)((s32)rotation + 8))->tryGetFloatByIndex((f32*)((u8*)rail + k * 4 + 0x18), k + 4)) {
                            k++;
                            if (2 <= k) break;
                        }
                    }
                L88:;
                    ByamlIter pointsIter;
                    isRead = railIter.tryGetIterByKey(&pointsIter, "PNT");
                    if (!isRead) return isRead;
                    s32 size3 = pointsIter.getSize();
                    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)((u8*)rail + 0x20), size3, NULL, 4);
                    s32 v23 = 0;
                    if (size3 > 0) {
                        for (;;) {
                            ByamlIter pointIter;
                            if (!pointsIter.tryGetIterByIndex(&pointIter, v23)) {
                                freePtrArray((sead::PtrArrayImpl*)((u8*)rail + 0x20));
                                goto L193;
                            }
                            void* newPoint = operator new(0xB4);
                            if (newPoint) {
                                __aeabi_vec_ctor_nocookie_nodtor((u8*)newPoint + 0x24, (void*)&constructVector3f, 0xC, 2);
                                s32 v29 = (s32)newPoint;
                                field<s32>(newPoint, 0x3C) = v10;
                                field<s32>(newPoint, 0x40) = v23;
                                field<s32>(v29, 0x5C) = v4;
                                field<s32>(v29, 0x60) = v4;
                                field<s32>(v29, 0x64) = v4;
                                ((sead::PtrArrayImpl*)(v29 + 0x5C))->setBuffer(4, (void*)(v29 + 0x68));
                                field<s32>(v29, 0x78) = v4;
                                field<s32>(v29, 0x7C) = v4;
                                field<s32>(v29, 0x80) = v4;
                                ((sead::PtrArrayImpl*)(v29 + 0x78))->setBuffer(4, (void*)(v29 + 0x84));
                                field<s32>(v29, 0x94) = v4;
                                field<s32>(v29, 0x98) = v4;
                                field<s32>(v29, 0x9C) = v4;
                                field<s32>(v29, 0xA0) = v4;
                                field<s32>(v29, 0xA4) = v4;
                                field<s32>(v29, 0xA8) = v4;
                                field<s32>(v29, 0xAC) = v4;
                                field<u8>(v29, 0xB0) = v4;
                                newPoint = (void*)v29;
                                field<u8>(v29, 0xB1) = v4;
                            }
                            s32 v32 = (s32)((u8*)rail + 0x20);
                            void* point = newPoint;
                            s32 v33 = field<s32>(v32, 0x0);
                            if (v33 < field<s32>(v32, 0x4)) {
                                field<s32>(field<s32>(v32, 0x8), v33 * 4) = (s32)point;
                                field<s32>(v32, 0x0)++;
                            }
                            isRead = readTransform((sead::Vector3f*)((s32)rotation + 0xC), (sead::Vector3f*)rotation, &position, &pointIter);
                            if (!isRead) return isRead;
                            field<s32>(point, 0x0) = field<s32>(rotation, 0xC);
                            field<s32>(point, 0x4) = field<s32>(rotation, 0x10);
                            field<s32>(point, 0x8) = field<s32>(rotation, 0x14);
                            field<s32>(point, 0xC) = field<s32>(rotation, 0x0);
                            field<s32>(point, 0x10) = field<s32>(rotation, 0x4);
                            field<s32>(point, 0x14) = field<s32>(rotation, 0x8);
                            ((sead::Vector3f*)((u8*)point + 0x18))->setAdd(position, *offset);
                            field<s32>(point, 0x3C) = field<s32>(rail, 0x0);
                            field<s32>(point, 0x40) = v23;
                            field<s32>(point, 0xAC) = (s32)rail;
                            ByamlIter valuesIter;
                            if (!pointIter.tryGetIterByKey(&valuesIter, "ARG")) break;
                            for (s32 m = 0; 4 > m; m++) {
                                if (!valuesIter.tryGetIntByIndex((s32*)((u8*)point + m * 4 + 0x44), m)) return false;
                            }
                            for (s32 n = 0; 2 > n; n++) {
                                if (!valuesIter.tryGetFloatByIndex((f32*)((u8*)point + n * 4 + 0x54), n + 4)) return false;
                            }
                            ByamlIter itemIter;
                            b88 = v4;
                            if (pointIter.tryGetIterByKey(&itemIter, "CTL")) {
                                for (s32 controlIndex = 0; controlIndex < 6; controlIndex++) {
                                    isRead = itemIter.tryGetFloatByIndex((f32*)((u8*)&b88 + controlIndex * 4), controlIndex);
                                    if (!isRead) return isRead;
                                }
                            }
                            field<s32>(point, 0x24) = b88;
                            field<s32>(point, 0x28) = v4;
                            field<s32>(point, 0x2C) = v4;
                            field<s32>(point, 0x30) = v4;
                            field<s32>(point, 0x34) = v4;
                            field<s32>(point, 0x38) = v4;
                            ((sead::Vector3f*)((u8*)point + 0x24))->setAdd(*(sead::Vector3f*)((u8*)point + 0x24), *offset);
                            ((sead::Vector3f*)((u8*)point + 0x30))->setAdd(*(sead::Vector3f*)((u8*)point + 0x30), *offset);
                            ByamlIter valuesIter2;
                            if (!pointIter.tryGetIterByKey(&valuesIter2, "LNK")) break;
                            s32 linkNum = field<s32>(point, 0x60);
                            s32 size5 = valuesIter2.getSize();
                            if (linkNum >= size5) linkNum = size5;
                            s32 v43 = linkNum;
                            if (v43 != 0) {
                                s32 linkIndex = 0;
                                if (v43 > 0) {
                                    do {
                                        ByamlIter itemIter2;
                                        if (!valuesIter2.tryGetIterByIndex(&itemIter2, linkIndex)) return false;
                                        b88 = v4;
                                        if (!itemIter2.tryGetIntByIndex(&b88, 0)) return false;
                                        b84 = v4;
                                        if (!itemIter2.tryGetIntByIndex(&b84, 1)) return false;
                                        s32 v48 = (s32)((u8*)point + linkIndex * 28 + 0x5C);
                                        void* link = operator new(8);
                                        if (link) {
                                            s32 v50 = b84;
                                            field<s32>(link, 0x0) = b88;
                                            field<s32>(link, 0x4) = v50;
                                        }
                                        s32 v51 = field<s32>(v48, 0x0);
                                        if (v51 < field<s32>(v48, 0x4)) {
                                            field<s32>(field<s32>(v48, 0x8), v51 * 4) = (s32)link;
                                            field<s32>(v48, 0x0)++;
                                        }
                                        linkIndex++;
                                    } while (linkIndex < linkNum);
                                }
                            }
                            s32 v52 = v23 + 1;
                            v23++;
                            if (v52 >= size3) goto L193;
                        }
                        return false;
                    }
                L193:;
                    s32 v53 = v10 + 1;
                    v10++;
                    if (v53 >= size) goto L199;
                }
                return false;
            }
        L199:;
            linkRailPoints(rails);
            return true;
        }
    }
    isRead = true;
    return isRead;
}

bool ActorParam::loadArgs(ByamlIter* iter)
{
    s32 flags[4];
    s32 args[14];
    ByamlIter argIter;
    bool isRead = iter->tryGetIterByKey(&argIter, "ARG");
    if (isRead) {
        for (s32 i = 0; i < 0xD; i++) {
            isRead = argIter.tryGetIntByIndex((s32*)((s32)args + (i << 2)), i);
            if (!isRead) return isRead;
        }
        isRead = argIter.tryGetFloatByIndex(&mFloatArg, 0xD);
        if (isRead) {
            mArgs[0] = field<s32>(args, 0x0);
            mArgs[1] = field<s32>(args, 0x4);
            mArgs[2] = field<s32>(args, 0x8);
            mArgs[3] = field<s32>(args, 0xC);
            mFlagKinds[0] = field<s32>(args, 0x10);
            mFlagNums[0] = field<s32>(args, 0x18);
            mRailMode = field<s32>(args, 0x20);
            mFlagKinds[1] = field<s32>(args, 0x14);
            mFlagNums[1] = field<s32>(args, 0x1C);
            mRailSpeedKind = field<s32>(args, 0x24);
            mRailWaitFrames = field<s32>(args, 0x28);
            mRailTurnFrames = field<s32>(args, 0x2C);
            mRailMoveFrames = field<s32>(args, 0x30);
            ByamlIter flagIter;
            if (iter->tryGetIterByKey(&flagIter, "FLG")) {
                for (s32 j = 0; j < 4; j++) {
                    if (!flagIter.tryGetIntByIndex((s32*)((s32)flags + (j << 2)), j)) return false;
                }
                mAppearFlagKind = field<s32>(flags, 0x0);
                mAppearFlagNum = field<s32>(flags, 0x8);
                mEraseFlagKind = field<s32>(flags, 0x4);
                mEraseFlagNum = field<s32>(flags, 0xC);
                isRead = true;
                return isRead;
            }
            return false;
        }
    }
    return isRead;
}

void spawnColiseumAudience(Course course)
{
    s32 param[178];
    if (course != cCourse_EnemyAttackS && course != cCourse_EnemyAttackM && course != cCourse_EnemyAttackL) return;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_MojColiseumAudience);
    ((ActorParam*)param)->mPlacementId = -cActorId_MojColiseumAudience;
    sActorMgr->spawn(((ActorParam*)param), 0);
}

bool placeObjects(void* byaml, sead::Vector3f* offset)
{
    s32 systemId;
    s32 objectId;
    bool isRead;
    ByamlIter rootIter(byaml);
    ByamlIter systemIter;
    rootIter.tryGetIterByKey(&systemIter, "System");
    s32 size = systemIter.getSize();
    for (s32 systemIndex = 0; systemIndex < size; systemIndex++) {
        ByamlIter iter;
        systemIter.tryGetIterByIndex(&iter, systemIndex);
        systemId = 0;
        bool hasId = iter.tryGetIntByKey(&systemId, "ID");
        if (hasId) placeSystemObject((u16)systemId, &iter, offset);
    }
    MapRooms* rooms = sMapMgr->mRooms;
    if (rooms) rooms->linkRooms();
    f32* firstRoomBounds = &sMapMgr->mRooms->mRooms[0].mMinX;
    s32 hasRooms = (!(*firstRoomBounds > firstRoomBounds[3]) && !(firstRoomBounds[1] > firstRoomBounds[4]) && !(firstRoomBounds[5] < firstRoomBounds[2]) ? 0 : 1) ^ 1;
    ByamlIter iter2;
    rootIter.tryGetIterByKey(&iter2, "Objs");
    s32 size3 = iter2.getSize();
    for (s32 i = 0; i < size3; i++) {
        ByamlIter objectIter;
        iter2.tryGetIterByIndex(&objectIter, i);
        objectId = 0;
        isRead = objectIter.tryGetIntByKey(&objectId, "ID");
        if (!isRead) return isRead;
        s32 id = objectId;
        if (id >= 0) {
            s32 actorIndex = getActorIndexFromMapId((u16)id);
            s32 actorIdFromIndex = getActorIdFromIndex(actorIndex);
            if (actorIdFromIndex >= 0) placeActor(&objectIter, actorIdFromIndex, actorIndex, hasRooms, offset);
        }
    }
    isRead = true;
    return isRead;
}

// Only the actors of the given floor and of the ones right above and below it stay.
void destroyActorsOnFarFloors(s32 floor)
{
    if (floor == 0) return;
    sActorMgr->mTable.forEach((void*)&destroyIfOnFarFloor, (void*)floor);
}

void destroyRoomActors(s32 room)
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) sPlayerMgr2 = (PlayerMgr*)*sPlayerMgr2->mCarriedId;
    sCarriedId = (s32)sPlayerMgr2;
    sActorMgr->mTable.forEach((void*)&destroyIfInRoom, (void*)room);
}

void linkRailPoints(sead::PtrArrayImpl* rails)
{
    s32 prevPoint;
    void** ptrs = rails->mPtrs;
    void* i = (void*)rails->mPtrNum;
    void** end = &ptrs[(s32)i];
    while (ptrs != end) {
        i = *ptrs;
        s32 pointEntry = field<s32>(i, 0x28);
        if (pointEntry != 0) {
            void* ptrs2 = *ptrs;
            i = (void*)field<s32>(ptrs2, 0x20);
            s32 pointsEnd = field<s32>(ptrs2, 0x28) + ((s32)i << 2);
            while (pointEntry != pointsEnd) {
                s32 point = field<s32>(pointEntry, 0x0);
                i = (void*)field<s32>(point, 0x5C);
                if ((s32)i > 0) {
                    s32 linkEntry = field<s32>(point, 0x64);
                    i = (void*)field<s32>(point, 0x5C);
                    s32 linksEnd = linkEntry + ((s32)i << 2);
                    while (linkEntry != linksEnd) {
                        s32 link = field<s32>(linkEntry, 0x0);
                        s32 railIndex = field<s32>(link, 0x0);
                        s32 pointIndex = field<s32>(link, 0x4);
                        void* linkedRail = (u32)rails->mPtrNum > (u32)railIndex ? rails->mPtrs[railIndex] : NULL;
                        s32 linkedPoint = (u32)field<s32>(linkedRail, 0x20) > (u32)pointIndex ? field<s32>(field<s32>(linkedRail, 0x28), pointIndex * 4) : 0;
                        i = operator new(8);
                        if (i) copy<2>(i, (void*)(linkedPoint + 0x3C));
                        s32 v11 = field<s32>(linkedPoint, 0x78);
                        if (v11 < field<s32>(linkedPoint, 0x7C)) {
                            field<s32>(field<s32>(linkedPoint, 0x80), v11 * 4) = (s32)i;
                            i = (void*)(field<s32>(linkedPoint, 0x78) + 1);
                            field<s32>(linkedPoint, 0x78) = (s32)i;
                        }
                        linkEntry += 4;
                    }
                }
                pointEntry += 4;
            }
        }
        ptrs = &ptrs[1];
    }
    void** ptrs3 = rails->mPtrs;
    while (ptrs3 != end) {
        i = *ptrs3;
        if (field<s32>(i, 0x28) != 0) {
            s32 pointNum = field<s32>(i, 0x20);
            for (s32 j = 1; j < pointNum; j++) {
                void* ptrs32 = *ptrs3;
                s32 prevIndex = j - 1;
                s32 v14 = (s32)((u8*)ptrs32 + 0x20);
                s32 v15 = field<s32>(ptrs32, 0x20);
                if ((u32)v15 > (u32)prevIndex) {
                    v14 = field<s32>(v14, 0x8);
                    prevPoint = field<s32>(v14, prevIndex * 4);
                } else {
                    prevPoint = 0;
                }
                s32 v17 = j;
                if ((u32)v15 > (u32)v17) v14 = field<s32>(ptrs32, 0x28);
                s32 nextPoint = (u32)v15 > (u32)v17 ? field<s32>(v14, j * 4) : 0;
                void* prevLink = operator new(8);
                if (prevLink) copy<2>(prevLink, (void*)(prevPoint + 0x3C));
                s32 v20 = field<s32>(nextPoint, 0x78);
                if (v20 < field<s32>(nextPoint, 0x7C)) {
                    field<s32>(field<s32>(nextPoint, 0x80), v20 * 4) = (s32)prevLink;
                    field<s32>(nextPoint, 0x78)++;
                }
                void* nextLink = operator new(8);
                if (nextLink) copy<2>(nextLink, (void*)(nextPoint + 0x3C));
                s32 v22 = field<s32>(prevPoint, 0x5C);
                if (v22 < field<s32>(prevPoint, 0x60)) {
                    field<s32>(field<s32>(prevPoint, 0x64), v22 * 4) = (s32)nextLink;
                    field<s32>(prevPoint, 0x5C)++;
                }
            }
            void* ptrs33 = *ptrs3;
            s32 v23 = field<s32>(ptrs33, 0x20);
            s32 firstPoint = v23 != 0 ? field<s32>(field<s32>(ptrs33, 0x28), 0x0) : 0;
            s32 lastPoint = (u32)v23 > (u32)(v23 - 1) ? field<s32>(field<s32>(ptrs33, 0x28), v23 * 4 - 0x4) : 0;
            field<u8>(firstPoint, 0xB0) = 1;
            field<u8>(lastPoint, 0xB1) = 1;
            i = (void*)field<u8>(*ptrs3, 0x4);
            if (i) {
                void* p5 = operator new(8);
                if (p5) {
                    s32 v27 = field<s32>(*ptrs3, 0x0);
                    field<s32>(p5, 0x4) = field<s32>(firstPoint, 0x40);
                    field<s32>(p5, 0x0) = v27;
                }
                s32 v28 = field<s32>(lastPoint, 0x5C);
                if (v28 < field<s32>(lastPoint, 0x60)) {
                    field<s32>(field<s32>(lastPoint, 0x64), v28 * 4) = (s32)p5;
                    field<s32>(lastPoint, 0x5C)++;
                }
                i = operator new(8);
                if (i) {
                    s32 v30 = field<s32>(lastPoint, 0x40);
                    field<s32>(i, 0x0) = field<s32>(*ptrs3, 0x0);
                    field<s32>(i, 0x4) = v30;
                }
                s32 v31 = field<s32>(firstPoint, 0x78);
                if (v31 < field<s32>(firstPoint, 0x7C)) {
                    field<s32>(field<s32>(firstPoint, 0x80), v31 * 4) = (s32)i;
                    i = (void*)(field<s32>(firstPoint, 0x78) + 1);
                    field<s32>(firstPoint, 0x78) = (s32)i;
                }
            }
        }
        ptrs3 = &ptrs3[1];
    }
    void** ptrs4 = rails->mPtrs;
    while (ptrs4 != end) {
        i = *ptrs4;
        if (field<s32>(i, 0x28) != 0) {
            s32 railPointNum = field<s32>(i, 0x20);
            for (s32 k = 0; k < railPointNum; k++) {
                void* ptrs42 = *ptrs4;
                i = (u8*)ptrs42 + 0x20;
                s32 railPoint = (u32)field<s32>(ptrs42, 0x20) > (u32)k ? field<s32>(field<s32>(i, 0x8), k * 4) : 0;
                s32 nextNum = field<s32>(railPoint, 0x5C);
                if (nextNum > 0) {
                    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)(railPoint + 0x94), nextNum, NULL, 4);
                    i = NULL;
                    do {
                        s32 ptrNum = rails->mPtrNum;
                        s32 nextPointLink = (u32)field<s32>(railPoint, 0x5C) > (u32)(s32)i ? field<s32>(field<s32>(railPoint, 0x64), (s32)i * 4) : 0;
                        s32 nextRailIndex = field<s32>(nextPointLink, 0x0);
                        s32 nextPointIndex = field<s32>(nextPointLink, 0x4);
                        void* nextRail = (u32)ptrNum > (u32)nextRailIndex ? rails->mPtrs[nextRailIndex] : NULL;
                        s32 nextRailPoint = (s32)((u8*)nextRail + 0x20);
                        s32 v40 = field<s32>(nextRail, 0x20);
                        if ((u32)v40 > (u32)nextPointIndex) nextRailPoint = field<s32>(field<s32>(nextRailPoint, 0x8), nextPointIndex * 4);
                        if ((u32)v40 <= (u32)nextPointIndex) nextRailPoint = 0;
                        s32 v41 = field<s32>(railPoint, 0x94);
                        if (v41 < field<s32>(railPoint, 0x98)) {
                            field<s32>(field<s32>(railPoint, 0x9C), v41 * 4) = nextRailPoint;
                            field<s32>(railPoint, 0x94)++;
                        }
                        i = (u8*)i + 0x1;
                    } while ((s32)i < nextNum);
                }
                s32 prevNum = field<s32>(railPoint, 0x78);
                if (prevNum > 0) {
                    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)(railPoint + 0xA0), prevNum, NULL, 4);
                    i = NULL;
                    do {
                        s32 ptrNum2 = rails->mPtrNum;
                        s32 prevPointLink = (u32)field<s32>(railPoint, 0x78) > (u32)(s32)i ? field<s32>(field<s32>(railPoint, 0x80), (s32)i * 4) : 0;
                        s32 prevRailIndex = field<s32>(prevPointLink, 0x0);
                        s32 prevRailPoint = field<s32>(prevPointLink, 0x4);
                        void* prevRail = (u32)ptrNum2 > (u32)prevRailIndex ? rails->mPtrs[prevRailIndex] : NULL;
                        s32 v47 = field<s32>(prevRail, 0x20);
                        s32 v48 = prevRailPoint;
                        if ((u32)v47 > (u32)v48) prevRailPoint = field<s32>(field<s32>(prevRail, 0x28), prevRailPoint * 4);
                        if ((u32)v47 <= (u32)v48) prevRailPoint = 0;
                        s32 v49 = field<s32>(railPoint, 0xA0);
                        if (v49 < field<s32>(railPoint, 0xA4)) {
                            field<s32>(field<s32>(railPoint, 0xA8), v49 * 4) = prevRailPoint;
                            field<s32>(railPoint, 0xA0)++;
                        }
                        i = (u8*)i + 0x1;
                    } while ((s32)i < prevNum);
                }
            }
        }
        ptrs4 = &ptrs4[1];
    }
}

bool ActorParam::loadLinks(ByamlIter* iter)
{
    s32 value[2];
    s32 i;
    ByamlIter linkIter;
    bool isRead = iter->tryGetIterByKey(&linkIter, "LNK");
    if (isRead) {
        s32 linkNum = 0x60;
        s32 size = linkIter.getSize();
        if (size <= 0x60) {
            linkNum = size;
            if (linkNum == 0) goto L39;
        }
        i = 0;
        mLinkCount = linkNum;
        if (linkNum > 0) {
            do {
                ByamlIter entryIter;
                isRead = linkIter.tryGetIterByIndex(&entryIter, i);
                if (!isRead) return isRead;
                field<s32>(value, 0x0) = 0;
                entryIter.tryGetIntByIndex((s32*)value, 0);
                s16* link = &mLinks[i * 3];
                *link = field<s32>(value, 0x0);
                entryIter.tryGetIntByIndex((s32*)value, 1);
                link[1] = field<s32>(value, 0x0);
                entryIter.tryGetIntByIndex((s32*)value, 2);
                i++;
                link[2] = field<s32>(value, 0x0);
            } while (i < linkNum);
        }
    L39:;
        isRead = true;
    }
    return isRead;
}

bool ActorParam::loadRails(ByamlIter* iter)
{
    s32 railIndex;
    s32 pointIndex;
    s32 noRail;
    ByamlIter railIter;
    bool isRead = iter->tryGetIterByKey(&railIter, "RIL");
    if (isRead) {
        s32 railNum = 4;
        s32 size = railIter.getSize();
        if (size <= 4) {
            railNum = size;
            noRail = -1;
            if (railNum != 0) goto L13;
        } else {
            noRail = -1;
            if (size != 4) goto L13;
        }
        mRails[0] = noRail;
        mRails[1] = noRail;
        return true;
    L13:;
        s32 i = 0;
        mRailCount = railNum;
        if (railNum > 0) {
            for (;;) {
                ByamlIter entryIter;
                if (!railIter.tryGetIterByIndex(&entryIter, i)) break;
                railIndex = 0;
                if (entryIter.tryGetIntByIndex(&railIndex, 0)) {
                    pointIndex = 0;
                    isRead = entryIter.tryGetIntByIndex(&pointIndex, 1);
                    if (!isRead) return isRead;
                    mRails[i * 2] = railIndex;
                    mRails[i * 2 + 1] = pointIndex;
                }
                i++;
                if (i >= railNum) goto L39;
            }
            mRails[i * 2] = noRail;
            mRails[i * 2 + 1] = noRail;
            return false;
        }
    L39:;
        if (railNum < 4) {
            mRails[railNum * 2] = noRail;
            mRails[railNum * 2 + 1] = noRail;
        }
        isRead = true;
    }
    return isRead;
}

void spawnSimpleVr(StageLocation* location)
{
    s32 param[177];
    void* modelName;
    if (!sMapMgr->mHasVr) {
        Course course = location->mCourse;
        ((ActorParam*)param)->mAngleY = 0;
        ((ActorParam*)param)->mAngleZ = 0;
        ((ActorParam*)param)->mAngleX = 0;
        ((ActorParam*)param)->mPlacementType = 0;
        ((ActorParam*)param)->mParentId = 0;
        field<s32>(((ActorParam*)param), 0x2C0) = 0;
        ((ActorParam*)param)->reset();
        switch (course) {
        case cCourse_FieldLight: case cCourse_FieldDark: case cCourse_IndoorLight: case cCourse_IndoorDark: case cCourse_CaveLight: case cCourse_CaveDark: case cCourse_CrossBattle: case cCourse_Demo: case cCourse_DungeonEast: case cCourse_DungeonWind: case cCourse_DungeonHera: case cCourse_DungeonCastle: case cCourse_DungeonDark: case cCourse_DungeonWater: case cCourse_DungeonDokuro: case cCourse_DungeonHagure: case cCourse_DungeonIce: case cCourse_DungeonSand: case cCourse_DungeonKame: case cCourse_DungeonGanon: case cCourse_DungeonBoss: case cCourse_AttractionLight: case cCourse_AttractionDark: case cCourse_EnemyAttackS: case cCourse_EnemyAttackM: case cCourse_EnemyAttackL:
            if (course != cCourse_Demo) {
                if (course != cCourse_FieldLight) {
                    if (course == cCourse_FieldDark) {
                        modelName = operator new(0xC);
                        if (!modelName) goto L7D;
                        new (modelName) sead::HeapSafeString(NULL, "vr_Ura");
                        goto L7D;
                    }
                    if (course == cCourse_CaveDark) {
                        if (location->mStage == 9) goto L94;
                        modelName = operator new(0xC);
                        if (!modelName) goto L7D;
                    } else if (course == cCourse_CrossBattle) {
                        s32 stage = location->mStage;
                        if (stage == 0 || stage == 3) break;
                        modelName = operator new(0xC);
                        if (!modelName) goto L7D;
                    } else {
                        modelName = operator new(0xC);
                        if (!modelName) goto L7D;
                    }
                    new (modelName) sead::HeapSafeString(NULL, "vr_Black");
                    goto L7D;
                }
                if (location->mStage != 0x2A) {
                    modelName = operator new(0xC);
                    if (!modelName) goto L7D;
                    new (modelName) sead::HeapSafeString(NULL, "vr_Omote");
                    goto L7D;
                }
            L94:;
                sSceneMgr->setClearing(false);
                return;
            L7D:;
                ((ActorParam*)param)->mModelName = (sead::SafeString*)modelName;
                ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_MapVRSimple);
                field<s32>(((ActorParam*)param), 0x2C0) |= 1;
                ((ActorParam*)param)->mPlacementId = -cActorId_MapVRSimple;
                sActorMgr->requestSpawn(((ActorParam*)param));
                sMapMgr->mHasVr = true;
            }
            break;
        case cCourse_Dummy7: default:
            break;
        }
    }
}

bool readTransform(sead::Vector3f* scale, sead::Vector3f* rotation, sead::Vector3f* position, ByamlIter* iter)
{
    s32 values[12];
    new (&values[10]) ByamlIter();
    bool isFound = iter->tryGetIterByKey((ByamlIter*)&values[10], "SRT");
    if (isFound) {
        (f32&)values[9] = 0.0f;
        for (s32 i = 0; i < 9; i++) {
            if (((ByamlIter*)&values[10])->tryGetFloatByIndex((f32*)&values[9], i)) values[i] = values[9];
        }
        copy<3>(scale, values);
        copy<3>(rotation, &values[3]);
        copy<3>(position, &values[6]);
        isFound = true;
    }
    return isFound;
}

// Objects that are no actors: entrances, rooms and blocks that a mass actor draws.
void placeSystemObject(s32 id, ByamlIter* iter, sead::Vector3f* offset)
{
    s32 param2[177];
    s32 entrance[10];
    sead::Vector3f rotation;
    s32 param[177];
    sead::Vector3f position;
    const char* name;
    s32 placementId;
    sead::Vector3f scale;
    s32 roomIndex;
    f32 y;
    f32 z;
    f32 x;
    placementId = 0;
    MapRooms* isRead = (MapRooms*)iter->tryGetIntByKey(&placementId, "UNQ");
    if (isRead) {
        s32 maxPlacementId = placementId;
        s32* lastPlacementId = &sMapMgr->mRooms->mLastPlacementId;
        s32 p2 = *lastPlacementId;
        if (p2 > maxPlacementId) maxPlacementId = p2;
        *lastPlacementId = maxPlacementId;
        isRead = (MapRooms*)readTransform(&scale, &rotation, &position, iter);
        if (isRead) {
            position.setAdd(position, *offset);
            MapRooms* rooms = sMapMgr->mRooms;
            if (id == 7) {
                ((ActorParam*)param)->mAngleY = 0;
                ((ActorParam*)param)->mAngleZ = 0;
                ((ActorParam*)param)->mAngleX = 0;
                ((ActorParam*)param)->mPlacementType = 0;
                ((ActorParam*)param)->mParentId = 0;
                field<s32>(((ActorParam*)param), 0x2C0) = 0;
                ((ActorParam*)param)->reset();
                isRead = (MapRooms*)((ActorParam*)param)->loadArgs(iter);
                if (isRead) {
                    ((ActorParam*)param)->loadLinks(iter);
                    s32 linkId = ((ActorParam*)param)->mLinkCount != 0 ? ((ActorParam*)param)->mLinks[0] : -1;
                    roomIndex = 0;
                    isRead = (MapRooms*)iter->tryGetIntByKey(&roomIndex, "CLP");
                    if (isRead) {
                        s16 entranceIndex = ((ActorParam*)param)->mArgs[0];
                        ((StageEntrance*)entrance)->mPosition.x = 0.0f;
                        ((StageEntrance*)entrance)->mPosition.y = 0.0f;
                        ((StageEntrance*)entrance)->mPosition.z = 0.0f;
                        ((StageEntrance*)entrance)->mStartPosition.x = 0.0f;
                        ((StageEntrance*)entrance)->mStartPosition.y = 0.0f;
                        ((StageEntrance*)entrance)->mStartPosition.z = 0.0f;
                        ((StageEntrance*)entrance)->mAngle = 0;
                        f32 x6 = position.x;
                        ((StageEntrance*)entrance)->mIsRestart = 0;
                        ((StageEntrance*)entrance)->mPosition.x = x6;
                        y = position.y;
                        ((StageEntrance*)entrance)->mRoom = -1;
                        ((StageEntrance*)entrance)->mPlacementId = -1;
                        ((StageEntrance*)entrance)->mPosition.y = y;
                        z = position.z;
                        ((StageEntrance*)entrance)->mLinkId = -1;
                        ((StageEntrance*)entrance)->mName = NULL;
                        ((StageEntrance*)entrance)->mPosition.z = z;
                        s32 isRestart = (u16)((ActorParam*)param)->mArgs[1];
                        ((StageEntrance*)entrance)->mAngle = degToAngle(rotation.y);
                        ((StageEntrance*)entrance)->mIsRestart = isRestart;
                        ((StageEntrance*)entrance)->mRoom = roomIndex;
                        ((StageEntrance*)entrance)->mPlacementId = placementId;
                        ((StageEntrance*)entrance)->mLinkId = linkId;
                        name = NULL;
                        bool hasName = iter->tryGetStringByKey(&name, "NME");
                        if (hasName) {
                            void* entranceName = operator new(0xC);
                            void* p4 = entranceName;
                            if (p4) {
                                new (p4) sead::HeapSafeString(NULL, name);
                                entranceName = p4;
                            }
                            ((StageEntrance*)entrance)->mName = (sead::SafeString*)entranceName;
                        }
                        rooms->setEntrance(entranceIndex, ((StageEntrance*)entrance));
                        isRead = (MapRooms*)(s16)roomIndex;
                        if ((s32)isRead >= 0) {
                            s32 room = (s32)((u8*)rooms + (s16)(s32)isRead * (s16)0x143 * 4 + 0x183C);
                            s32 entranceNum = field<s32>(room, 0x3BC);
                            field<s32>(room, 0x3BC) = entranceNum + 1;
                            field<u16>(room, entranceNum * 2 + 0x33C) = entranceIndex;
                        }
                    }
                }
            } else {
                ((ActorParam*)param2)->mAngleY = 0;
                ((ActorParam*)param2)->mAngleZ = 0;
                ((ActorParam*)param2)->mAngleX = 0;
                ((ActorParam*)param2)->mPlacementType = 0;
                ((ActorParam*)param2)->mParentId = 0;
                field<s32>(((ActorParam*)param2), 0x2C0) = 0;
                if (id == 0x1B) {
                    ((ActorParam*)param2)->reset();
                    ((ActorParam*)param2)->mPosition = position;
                    ((ActorParam*)param2)->mScale = scale;
                    ((ActorParam*)param2)->mPlacementId = placementId;
                    isRead = (MapRooms*)((ActorParam*)param2)->loadArgs(iter);
                    if (isRead) {
                        isRead = (MapRooms*)((ActorParam*)param2)->loadRails(iter);
                        if (isRead) {
                            ((ActorParam*)param2)->loadLinks(iter);
                            rooms->addRoom(((ActorParam*)param2));
                        }
                    }
                } else {
                    ((ActorParam*)param2)->reset();
                    isRead = (MapRooms*)((ActorParam*)param2)->loadArgs(iter);
                    if (isRead) {
                        void* block = operator new(0x38);
                        if (block) {
                            field<s32>(block, 0x0) = placementId;
                            copy<3>((u8*)block + 0x4, &position);
                            copy<3>((u8*)block + 0x10, &scale);
                            field<s32>(block, 0x1C) = degToAngle(rotation.x);
                            field<s32>(block, 0x20) = degToAngle(rotation.y);
                            field<s32>(block, 0x24) = degToAngle(rotation.z);
                        }
                        field<u16>(block, 0x28) = (u16)((ActorParam*)param2)->mArgs[0];
                        field<u16>(block, 0x2A) = (u16)((ActorParam*)param2)->mArgs[1];
                        field<u16>(block, 0x2C) = (u16)((ActorParam*)param2)->mArgs[2];
                        field<u16>(block, 0x2E) = (u16)((ActorParam*)param2)->mArgs[3];
                        isRead = rooms;
                        field<u16>(block, 0x32) = ((ActorParam*)param2)->mFlagNums[0];
                        field<u8>(block, 0x30) = ((ActorParam*)param2)->mFlagKinds[0];
                        field<u16>(block, 0x34) = ((ActorParam*)param2)->mFlagNums[1];
                        field<u8>(block, 0x31) = ((ActorParam*)param2)->mFlagKinds[1];
                        isRead->addMassBlock((MassBlock*)block);
                    }
                }
            }
        }
    }
}

bool HammerStop::onContact(ContactInfo* contact)
{
    mHitInfo->add(NULL, contact);
    return false;
}

HammerStop::HammerStop()
{
    mState = cHammerStopState_Up;
    mModel = NULL;
    mShape = NULL;
    mHitInfo = NULL;
    mCollisionBody = NULL;
    s32 v = data_0069E78C;
    s32 v2 = data_0069E790;
    mContactDelegate.mOwner = this;
    mContactDelegate.mFunction[0] = v;
    mContactDelegate.mFunction[1] = v2;
    mDepth = 0.0f;
}
