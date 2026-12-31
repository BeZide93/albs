#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionCell.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/KclShape.hpp"
#include "Event/RoomChangeEventParts.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRooms.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void CollisionMgr::addRoom(MapRooms* rooms)
{
    s32 mapRoom = (s32)((u8*)rooms + (s16)(u16)rooms->mCurrentRoom * (s16)0x143 * 4 + 0x183C);
    s32 activeListsOffset = mActiveListsOffset;
    s32 listsNode = mapRoom + activeListsOffset + 0x400;
    if (field<s32>(listsNode, 0x4) == 0 && field<s32>(listsNode, 0x0) == 0) {
        mActiveLists.mStartEnd.insertFront((sead::ListNode*)(activeListsOffset + mapRoom + 0x400));
        mActiveLists.mCount++;
    }
    s32 shownRoomNum = field<s32>(mapRoom, 0x304);
    for (s32 i = 0; i < shownRoomNum; i++) {
        s32 v4 = field<s32>(mapRoom, 0x304);
        s32 activeListsOffset2 = mActiveListsOffset;
        s32 shownListsNode = (s32)((u8*)rooms + field<s32>((u32)v4 > (u32)i ? field<s32>(field<s32>(mapRoom, 0x30C), i * 4) : 0, 0x3C0) * 1292 + activeListsOffset2 + 0x1C3C);
        if (field<s32>(shownListsNode, 0x4) == 0 && field<s32>(shownListsNode, 0x0) == 0) {
            mActiveLists.mStartEnd.insertFront((sead::ListNode*)((u8*)rooms + activeListsOffset2 + field<s32>((u32)v4 > (u32)i ? field<s32>(field<s32>(mapRoom, 0x30C), i * 4) : 0, 0x3C0) * 1292 + 0x1C3C));
            mActiveLists.mCount++;
        }
    }
}

void CollisionMgr::enterStage(MapRooms* rooms)
{
    s16 currentRoom = rooms->mCurrentRoom;
    sead::ListNode* listNode = (sead::ListNode*)((u8*)this + mActiveListsOffset + 0x10);
    if (!listNode->mNext && !listNode->mPrev) {
        mActiveLists.mStartEnd.insertFront(listNode);
        mActiveLists.mCount++;
    }
    if (currentRoom < 0) return;
    addRoom(rooms);
}

// A small body that doesn't move goes into the list of its place in the room, a big one into the room's.
void CollisionMgr::addStaticBody(CollisionBody* body, s32 layer)
{
    CollisionCell* collisionCell;
    CollisionBodyListNode* collisionBodyListNode;
    sead::ListImpl* list;
    body->mLayer = layer;
    if (!body->hasModel()) {
        CollisionShape* shape = body->mShape;
        if (shape->mMax.x - shape->mMin.x <= 2.0f && shape->mMax.z - shape->mMin.z <= 2.0f) {
            s16 room = body->mRoom;
            if (room < 0) room = sMapMgr->mRooms->mCurrentRoom;
            s32 cellIndex = getCellIndex(&shape->mPosition, room);
            collisionCell = &mCells[0];
            if ((u32)cellIndex < 0x2A4) {
                cellIndex *= 9;
                collisionCell = (CollisionCell*)((u8*)collisionCell + cellIndex * 8);
            }
            collisionBodyListNode = &body->mListNode;
            if ((u32)layer < 6) cellIndex = layer * 3;
            list = collisionBodyListNode->mList;
            if ((u32)layer < 6) collisionCell = (CollisionCell*)((u8*)collisionCell + cellIndex * 4);
            if (!list) goto L56;
            goto L50;
        }
    } else {
        KclShape* kclShape = body->mKclShape;
        if (kclShape->mMax.x - kclShape->mMin.x <= 2.0f && kclShape->mMax.z - kclShape->mMin.z <= 2.0f) {
            s16 room2 = body->mRoom;
            if (room2 < 0) room2 = sMapMgr->mRooms->mCurrentRoom;
            s32 cellIndex7 = getCellIndex(&kclShape->mPosition, room2);
            collisionCell = &mCells[0];
            if ((u32)cellIndex7 < 0x2A4) {
                cellIndex7 *= 9;
                collisionCell = (CollisionCell*)((u8*)collisionCell + cellIndex7 * 8);
            }
            collisionBodyListNode = &body->mListNode;
            if ((u32)layer < 6) cellIndex7 = layer * 3;
            list = collisionBodyListNode->mList;
            if ((u32)layer < 6) collisionCell = (CollisionCell*)((u8*)collisionCell + cellIndex7 * 4);
            if (!list) goto L56;
            goto L50;
        }
    }
    addBody(body, layer);
    return;
L50:;
    collisionBodyListNode->mList = NULL;
    collisionBodyListNode->mNode.erase();
    list->mCount--;
L56:;
    collisionBodyListNode->mList = &collisionCell->mBodies[0];
    ((sead::ListNode*)collisionCell)->insertFront(&collisionBodyListNode->mNode);
    collisionCell->mBodies[0].mCount++;
}
