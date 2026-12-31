#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/KclShape.hpp"
#include "Field/MapFieldParts.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void CollisionMgr::addBody(CollisionBody* body, s32 layer)
{
    sead::ListImpl* listImpl;
    sead::ListImpl* list;
    CollisionBodyListNode* collisionBodyListNode;
    f32 x;
    body->mLayer = layer;
    KclShape* kclShape = body->mKclShape;
    if (kclShape) {
        x = kclShape->mPosition.x;
        kclShape->mLastPosition.x = x;
        kclShape->mLastPosition.y = kclShape->mPosition.y;
        kclShape->mLastPosition.z = kclShape->mPosition.z;
        kclShape->mPrevPosition.x = x;
        kclShape->mPrevPosition.y = kclShape->mPosition.y;
        kclShape->mPrevPosition.z = kclShape->mPosition.z;
    }
    CollisionShape* shape = body->mShape;
    if (shape) {
        f32 x2 = shape->mPosition.x;
        shape->mLastPosition.x = x2;
        shape->mLastPosition.y = shape->mPosition.y;
        shape->mLastPosition.z = shape->mPosition.z;
        shape->mPrevPosition.x = x2;
        shape->mPrevPosition.y = shape->mPosition.y;
        shape->mPrevPosition.z = shape->mPosition.z;
    }
    s16 room = body->mRoom;
    if (room >= 0) {
        list = body->mListNode.mList;
        collisionBodyListNode = &body->mListNode;
        listImpl = (sead::ListImpl*)((u8*)sMapMgr->mRooms + (s16)room * (s16)0x143 * 4 + 0x1CF0);
        if ((u32)layer < 6) listImpl = &listImpl[layer];
        if (!list) goto L42;
    } else {
        list = body->mListNode.mList;
        collisionBodyListNode = &body->mListNode;
        listImpl = &mGlobalLists.mBodies[safeIndex(layer, 6)];
        if (!list) goto L42;
    }
    collisionBodyListNode->mList = NULL;
    collisionBodyListNode->mNode.erase();
    list->mCount--;
L42:;
    collisionBodyListNode->mList = listImpl;
    listImpl->mStartEnd.insertFront(&collisionBodyListNode->mNode);
    listImpl->mCount++;
}
