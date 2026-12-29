// Memory: heaps, and the operators new that take from them.
#pragma once

#include "Types.hpp"

namespace sead {

class Heap;         // Heap/Heap.hpp

// Which heap ends an object when none is given.
enum HeapNullOption
{
    HeapNullOption_AlwaysUseSpecifiedHeap = 0,
    HeapNullOption_FindContainHeap = 1,         // the one that the object lies in
    HeapNullOption_DoNotAppendDisposer = 2,     // none
    HeapNullOption_UseCurrentHeap = 3
};

// What a heap ends when it is destroyed.
class IDisposer
{
public:
    IDisposer();
    IDisposer(Heap* heap, HeapNullOption option);
    virtual ~IDisposer();

    Heap* mDisposerHeap; // 4
    IDisposer* mPrev;    // 8
    IDisposer* mNext;    // C
};

} // namespace sead

void* operator new(size_t size);
void* operator new[](size_t size);
void* operator new(size_t size, sead::Heap* heap, s32 alignment); // without a heap in the current one
void* operator new[](size_t size, sead::Heap* heap, s32 alignment);
inline void* operator new(size_t, void* place) { return place; }
