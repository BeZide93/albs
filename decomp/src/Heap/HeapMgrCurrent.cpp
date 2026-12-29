#include "Heap/HeapMgrCurrent.hpp"

#include "Heap/Arena.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "System/HeapFunctions.hpp"
#include "System/ThreadMgr.hpp"
#include "Types.hpp"

// Returns the heap that was the current one before.
sead::Heap* sead::HeapMgr::setCurrentHeap(sead::Heap* heap)
{
    s32 value = sThreadMgr->mCurrentThread.getValue();
    s32 v = field<s32>(value, 0x68);
    field<s32>(value, 0x68) = (s32)heap;
    return (sead::Heap*)v;
}
