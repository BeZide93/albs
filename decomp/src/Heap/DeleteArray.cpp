#include "Heap/DeleteArray.hpp"

#include "Heap/FindContainHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Menu/SharedWindowCreate.hpp"

// Nintendo's operator delete[](void*): the heap that the memory lies in takes it back.
void deleteArray(void* memory)
{
    if (!memory) return;
    sead::Heap* heap = sHeapMgr->findContainHeap(memory);
    if (!heap) return;
    heap->free(memory);
}
