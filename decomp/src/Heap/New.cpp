#include "Heap/New.hpp"

#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* operator new[](u32 size, sead::Heap* heap, s32 alignment)
{
    sead::Heap* current = heap;
    if (!current) {
        current = sead::Heap::getCurrent();
        if (!current) return current;
    }
    return current->tryAlloc(size, alignment);
}

void* operator new(u32 size, sead::Heap* heap, s32 alignment)
{
    sead::Heap* current = heap;
    if (!current) {
        current = sead::Heap::getCurrent();
        if (!current) return current;
    }
    return current->tryAlloc(size, alignment);
}

// The address of a word in the thread's own memory; nothing calls it.
s32 func_0010CF70()
{
    return tls() + 0x5C;
}
