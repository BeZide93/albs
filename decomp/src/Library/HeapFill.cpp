#include "Library/FrameHeap.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 sAllocatedHeapFill;
extern s32 sFreedHeapFill;

void nw::ut::FrameHeap::fillFreed(void* start, s32 size)
{
    if ((mOptions & 2) == 0) return;
    __aeabi_memset(start, size, sFreedHeapFill);
}

void nw::ut::FrameHeap::fillAllocated(void* start, s32 size)
{
    s32 options = mOptions;
    if ((options & 1) != 0) {
        __aeabi_memclr(start, size);
        return;
    }
    if ((options & 2) == 0) return;
    __aeabi_memset(start, size, sAllocatedHeapFill);
}
