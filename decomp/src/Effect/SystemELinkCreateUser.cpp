#include "Actor/EventPlayerFunctions.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/ErrorMgrClear.hpp"
#include "Effect/SystemELink.hpp"
#include "Effect/UserResourceELink.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

xlink::HandleELink::HandleELink()
{
    mEvent = NULL;
}

void xlink::SystemELink::clearError(xlink::UserResourceNodeELink* user)
{
    xlink::ErrorMgr* errorMgr = mErrorMgr;
    if (!errorMgr) return;
    errorMgr->clear(user);
}

xlink::UserInstanceELink* xlink::SystemELink::createUser(xlink::CreateArgELink* arg, sead::Heap* heap)
{
    xlink::UserInstanceELink* user;
    sead::Heap* userHeap = heap;
    if (!userHeap) userHeap = sead::Heap::getCurrent();
    s32 userResourcesOffset = mUserResourcesOffset;
    const char* name = arg->mName;
    void* resourceNode = (u8*)mUserResources.mStartEnd.mNext + -userResourcesOffset;
    while ((u32)(s32)resourceNode != (u32)(s32)((u8*)this + -mUserResourcesOffset + 0x4)) {
        if ((u32)field<s32>(resourceNode, 0x2C) != (u32)(s32)userHeap || func_0010FBAC((const char*)field<s32>(resourceNode, 0x8), name) != 0) {
            resourceNode = (void*)(field<s32>(resourceNode, userResourcesOffset + 0x4) - userResourcesOffset);
            continue;
        }
        if (!resourceNode) break;
    L37:;
        user = new (userHeap, 4) xlink::UserInstanceELink(arg, this, (xlink::UserResourceNodeELink*)resourceNode, userHeap);
        ((sead::ListNode*)((u8*)resourceNode + 0x10))->insertFront((sead::ListNode*)((u8*)user + field<s32>(resourceNode, 0x1C)));
        field<s32>(resourceNode, 0x18)++;
        return user;
    }
    resourceNode = new (userHeap, 4) xlink::UserResourceNodeELink(arg->mName, userHeap, this);
    mUserResources.mStartEnd.insertFront((sead::ListNode*)((u8*)resourceNode + mUserResourcesOffset));
    mUserResources.mCount++;
    goto L37;
}
