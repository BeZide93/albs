#include "Collision/CollisionMgrAddCollider.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/KclResource.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRooms.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void CollisionMgr::addCollider(Collider* collider, u8 layer)
{
    s16 actorRoom;
    MapRooms* rooms;
    sead::ListNode* listNode;
    s32 oldList;
    sead::ListNode* newList;
    collider->mAttr.mLayer = layer;
    CollisionShape* shape = collider->mShape;
    if (shape) {
        f32 x = shape->mPosition.x;
        shape->mLastPosition.x = x;
        shape->mLastPosition.y = shape->mPosition.y;
        shape->mLastPosition.z = shape->mPosition.z;
        shape->mPrevPosition.x = x;
        shape->mPrevPosition.y = shape->mPosition.y;
        shape->mPrevPosition.z = shape->mPosition.z;
    }
    s32 room = collider->mRoom;
    if (room == 0xFF) {
        Actor* actor = sActorMgr->mTable.findById(collider->mOwnerId);
        if (actor) {
            actorRoom = actor->mRoom;
            if (actorRoom >= 0) goto L29;
        }
        actorRoom = sMapMgr->mRooms->mCurrentRoom;
    L29:;
        room = (s16)actorRoom;
        if (room >= 0) goto L33;
        room = sMapMgr->mRooms->mCurrentRoom;
    }
    if (room < 0) goto L39;
L33:;
    rooms = sMapMgr->mRooms;
    if (rooms->mCurrentRoom >= 0) {
        listNode = &collider->mListNode;
        s32 v = (s32)((u8*)rooms + (s16)room * (s16)0x143 * 4 + 0x183C);
        newList = (sead::ListNode*)(v + 0x400);
        if (layer < 0xF) v = layer * 3;
        oldList = field<s32>(listNode, 0xC);
        if (layer < 0xF) newList = (sead::ListNode*)((u8*)newList + v * 4);
        if (oldList == 0) goto L55;
        goto L4F;
    }
L39:;
    listNode = &collider->mListNode;
    if (layer < 0xF) room = layer * 3;
    oldList = field<s32>(listNode, 0xC);
    newList = (sead::ListNode*)((u8*)this + (layer < 0xF ? room : 0) * 4 + 0x10);
    if (oldList == 0) goto L55;
L4F:;
    field<s32>(listNode, 0xC) = 0;
    listNode->erase();
    field<s32>(oldList, 0x8)--;
L55:;
    field<s32>(listNode, 0xC) = (s32)newList;
    newList->insertFront(listNode);
    field<s32>(newList, 0x8)++;
}

KclResource* loadKclResourceByArg(ModelLoadArg* arg)
{
    GameLoadArg gameLoadArg;
    field<s32>(&gameLoadArg, 0x0) = (s32)data_006F5988;
    gameLoadArg.mPath.mStringTop = arg->mPath.mStringTop;
    gameLoadArg.mInstanceHeap = arg->mInstanceHeap;
    gameLoadArg.mLoadDataHeap = arg->mLoadDataHeap;
    gameLoadArg.mInstanceAlignment = arg->mInstanceAlignment;
    gameLoadArg.mLoadDataAlignment = arg->mLoadDataAlignment;
    gameLoadArg.mLoadDataBuffer = arg->mLoadDataBuffer;
    gameLoadArg.mLoadDataBufferSize = arg->mLoadDataBufferSize;
    gameLoadArg.mFactory = arg->mFactory;
    gameLoadArg.mDevice = arg->mDevice;
    u32 divSize = arg->mDivSize;
    field<s32>(&gameLoadArg, 0x2C) = (s32)data_006F5988;
    gameLoadArg.mDivSize = divSize;
    gameLoadArg.mFolder.mStringTop = arg->mFolder.mStringTop;
    gameLoadArg.mLevel = (u8)arg->mLevel;
    gameLoadArg.mArchive = (u8)arg->mArchive;
    gameLoadArg.unk36 = arg->unk36;
    gameLoadArg.mCopiesData = arg->mCopiesData;
    gameLoadArg.mIsUnlisted = arg->mIsUnlisted;
    gameLoadArg.mFactory = sKclResourceFactory;
    GameResource* gameResource = sGameResourceMgr->load(&gameLoadArg);
    KclResource* kclResource = sead::DynamicCast<KclResource>(gameResource);
    return kclResource;
}
