#include "Heap/HeapMgrInitialize.hpp"

#include "Heap/ExpHeap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/S_0079E050.hpp"
#include "Heap/UnitHeapParts.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern sead::Arena* sArena;

void sead::HeapMgr::initialize(sead::Arena* arena)
{
    sArena = arena;
    sHeapMgrInstance.mAllocFailedCallback = NULL;
    sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(arena->mStart, arena->mSize, sead::SafeString("RootHeap"), false);
    s32 sRootHeapNum2 = sRootHeapNum;
    if (sRootHeapNum2 < sRootHeapMax) {
        sHeapMgrRootHeaps[sRootHeapNum2] = expHeap;
        sRootHeapNum++;
    }
    sHeapMgr = &sHeapMgrInstance;
}

void sead::HeapMgr::initialize(u32 size)
{
    sHeapTreeLock.lock();
    sArena = &sDefaultArena;
    sDefaultArena.initialize(size);
    sHeapMgrInstance.mAllocFailedCallback = NULL;
    sead::Arena* sArena2 = sArena;
    sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(sArena2->mStart, sArena2->mSize, sead::SafeString("RootHeap"), false);
    s32 sRootHeapNum2 = sRootHeapNum;
    if (sRootHeapNum2 < sRootHeapMax) {
        sHeapMgrRootHeaps[sRootHeapNum2] = expHeap;
        sRootHeapNum++;
    }
    sHeapMgr = &sHeapMgrInstance;
    sHeapTreeLock.unlock();
}

sead::TickTime::TickTime()
{
    s32 tickHigh;
    s32 tickLow = svc<0x28, 0x0>(tickHigh);
    field<s32>(this, 0x0) = tickLow;
    field<s32>(this, 0x4) = tickHigh;
}
