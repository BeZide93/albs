#include "Collision/CollisionMgrCheckHit.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrCheckLists.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Event/RoomChangeEventParts.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRooms.hpp"
#include "Field/MapRoomsBlocks.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

bool CollisionMgr::checkHit(HitQuery* query, s32 layerMask)
{
    sead::BoundBox3f totalCorrection;
    s16 room;
    s32 j;
    s32 i;
    sead::ListNode* node;
    s32 activeListsOffset;
    CollisionLists* lists;
    sead::Vector3f* correction;
    sead::Vector3f* correction2;
L0_0:;
    totalCorrection.set(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    s32 isHit = 0;
    Actor* actor = sActorMgr->mTable.findById(query->mOwnerId);
    if (!actor) goto L19;
L16:;
    room = actor->mRoom;
    if (room >= 0) goto L1E;
L19:;
    room = sMapMgr->mRooms->mCurrentRoom;
L1E:;
    if (room < 0) goto L31;
    goto L23;
L31:;
    i = 0;
    if ((layerMask & lsl(1, i)) == 0) goto L3D;
    goto L34;
L23:;
    if (!&sMapMgr->mRooms->mRooms[room].mCollisionLists) goto L31_230;
    goto L2C;
L31_230:;
    i = 0;
    if ((layerMask & lsl(1, i)) == 0) goto L3D;
L34:;
    isHit |= checkGlobalList(&totalCorrection, i, query);
    if (mIsCheckStopped) goto L5C;
L3D:;
    i++;
    if (i < 0xF) goto L32_3D0;
    goto L5C;
L32_3D0:;
    if ((layerMask & lsl(1, i)) == 0) goto L3D;
    goto L34;
L2C:;
    j = 0;
    if ((layerMask & lsl(1, j)) != 0) goto L43_1;
L59:;
    j++;
    if (j < 0xF) goto L41_590;
    goto L5C;
L41_590:;
    if ((layerMask & lsl(1, j)) != 0) goto L43_1;
    goto L59;
L43_1:;
    node = mActiveLists.mStartEnd.mNext;
    activeListsOffset = mActiveListsOffset;
L46:;
    lists = (CollisionLists*)((u8*)node + -activeListsOffset);
    if ((u32)(s32)lists == (u32)(s32)((u8*)this + -mActiveListsOffset + 0xBF3C)) goto L59;
L4B:;
    isHit = isHit | checkLists(lists, &totalCorrection, j, query);
    if (!mIsCheckStopped) goto L55_1;
    goto L5C;
L55_1:;
    node = (sead::ListNode*)field<s32>(lists, activeListsOffset + 0x4);
    goto L46;
L5C:;
    if (isHit != 0) goto L5D_1;
    goto L67;
L5D_1:;
    correction = query->mCorrection;
    if (!correction) goto L67;
L60:;
    correction->setAdd(*correction, *(sead::Vector3f*)&totalCorrection);
    correction2 = query->mCorrection;
    correction2->setAdd(*correction2, totalCorrection.mMax);
L67:;
    return isHit;
}

void CollisionMgr::collectCells(sead::Vector3f* start, sead::Vector3f* end, sead::PtrArrayImpl* out, s32 layer)
{
    s32 startCell = getCellIndex(start, sMapMgr->mRooms->mCurrentRoom);
    s32 endCell = getCellIndex(end, sMapMgr->mRooms->mCurrentRoom);
    s32 v2 = (s32)(((s64)0x4EC4EC4F * (endCell - startCell)) >> 32);
    s32 firstCell = startCell > endCell ? endCell : startCell;
    s32 rowNum = (v2 >> 3) - (v2 >> 0x1F);
    s32 columnNum = endCell - (startCell + rowNum * 0x1A);
    s32 rowEnd = (rowNum ^ rowNum >> 0x1F) - (rowNum >> 0x1F) + 2;
    s32 foundNum = 0;
    s32 row = -1;
    if (rowEnd > -1) {
        s32 columnEnd = (columnNum ^ columnNum >> 0x1F) - (columnNum >> 0x1F) + 2;
        do {
            s32 v8 = row * 0xD;
            s32 rowCell = firstCell + (v8 << 1);
            if (firstCell + (v8 << 1) >= 0 && rowCell < 0x2A4) {
                s32 column = -1;
                if (columnEnd > -1) {
                    do {
                        s32 cell = rowCell + column;
                        if (rowCell + column >= 0 && cell < 0x2A4) {
                            foundNum++;
                            if (foundNum >= 0x64) return;
                            s32 ptrNum = out->mPtrNum;
                            s32 ptrNumMax = out->mPtrNumMax;
                            if (ptrNum < ptrNumMax) {
                                out->mPtrs[ptrNum] = &mCells[safeIndex(cell, 0x2A4)].mBodies[safeIndex(layer, 6)];
                                out->mPtrNum++;
                            }
                        }
                        column++;
                    } while (column < columnEnd);
                }
            }
            row++;
        } while (row < rowEnd);
    }
}

// The collider can be hit from every room.
void CollisionMgr::addGlobalCollider(Collider* collider, u8 layer)
{
    collider->mAttr.mLayer = layer;
    sead::ListImpl* list = collider->mList;
    sead::ListImpl* listImpl = &mGlobalLists.mColliders[safeIndex(layer, 0xF)];
    if (list) {
        collider->mList = NULL;
        collider->mListNode.erase();
        list->mCount--;
    }
    collider->mList = listImpl;
    listImpl->mStartEnd.insertFront(&collider->mListNode);
    listImpl->mCount++;
}
