#include "Layout/LayoutAllocator.hpp"

#include "Heap/AllocateAligned.hpp"
#include "Heap/FindContainHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Types.hpp"

void LayoutAllocator::free(void* memory)
{
    deleteObject(memory);
}

// Nintendo's operator delete(void*): the heap that the memory lies in takes it back.
void deleteObject(void* memory)
{
    if (!memory) return;
    sead::Heap* heap = sHeapMgr->findContainHeap(memory);
    if (!heap) return;
    heap->free(memory);
}

void* LayoutAllocator::alloc(u32 size, u8 alignment)
{
    return allocateAligned(size, alignment);
}
