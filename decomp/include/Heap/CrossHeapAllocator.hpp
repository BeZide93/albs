#pragma once

#include "Types.hpp"

namespace sead { class Heap; }

// The allocator that the StreetPass data uses, with a heap of its own.
// 0x8 bytes, as far as is known
class CrossHeapAllocator
{
public:
    virtual void* alloc(u32 size, s32 alignment); // 0010CED0 v00
    virtual void free(void* memory); // 0058FA00 v04

    sead::Heap* mHeap; // 4
};
