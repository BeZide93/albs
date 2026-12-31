#include "Resource/ResourceMgrFactory.hpp"

#include "Library/CompareText.hpp"
#include "Raw.hpp"
#include "Resource/ResourceFactory.hpp"
#include "Resource/ResourceMgr.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::ResourceFactory* sead::ResourceMgr::findFactory(const sead::SafeString& name)
{
    sead::ListNode* next = mFactories.mStartEnd.mNext;
    while ((s32)next != (s32)&mFactories) {
        if (((sead::SafeString*)(field<s32>(next, 0x8) + 32))->isEqual(name)) return (sead::ResourceFactory*)field<s32>(next, 0x8);
        next = next->mNext;
    }
    return mNullResourceFactory;
}

void sead::ResourceMgr::registerFactory(sead::IDisposer* factory, const sead::SafeString& extension)
{
    ((sead::BufferedSafeString*)((u8*)factory + 0x20))->copy(extension);
    sead::ListNode* listNode = factory ? (sead::ListNode*)((u8*)factory + 0x10) : NULL;
    s32 list = field<s32>(listNode, 0xC);
    if (list != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        field<s32>(list, 0x8)--;
    }
    field<s32>(listNode, 0xC) = (s32)&mFactories;
    mFactories.mStartEnd.insertFront(listNode);
    mFactories.mCount++;
}
