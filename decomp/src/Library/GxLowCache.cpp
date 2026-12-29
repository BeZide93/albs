#include "Library/GxLowCache.hpp"

#include "Effect/Emitter.hpp"
#include "Heap/Heap.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/GxLowRequests.hpp"
#include "Types.hpp"

void nn::gxlow::flushDataCache(void* address, s32 size)
{
    nn::gxlow::CTR::flushDataCache(address, size);
}

s32 nn::gxlow::convertToPhysicalAddress(s32 address)
{
    return func_001139FC((sead::Heap*)address);
}
