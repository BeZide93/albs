#include "Heap/CrossHeapAllocator.hpp"

#include "Heap/DeleteArray.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void func_0010CED0(s32 a0, s32 a1, s32 a2)
{
    operator new[](a1, (sead::Heap*)field<s32>(a0, 0x4), a2);
}

void CrossHeapAllocator::free(void* memory)
{
    deleteArray(memory);
}
