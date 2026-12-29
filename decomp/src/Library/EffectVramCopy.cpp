#include "Library/EffectVramCopy.hpp"

#include "Library/GxLowRequests.hpp"
#include "Library/NngxMemoryFill.hpp"
#include "Library/NngxRequests.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

// Place 1 and 2 are the two banks of VRAM; elsewhere the data stays where it is.
void* nw::eft::copyToVram(void* data, s32 size, s32 place, s32 kind, nngx::Cmdlist* commandList, bool isNullReturned)
{
    void* allocator;
    s32 deallocator[2];
    s32 area;
    if (size != 0) flushDataCache(data, size);
    if (place == 1) {
        nngxGetAllocator(&allocator, (void**)deallocator);
        area = 0x20000;
    } else {
        if (place != 2) return data;
        nngxGetAllocator(&allocator, (void**)deallocator);
        area = 0x30000;
    }
    void* vramData = (void*)((s32 (*)(s32, s32, s32, s32))allocator)(area, kind, 0, size);
    if (vramData || isNullReturned) {
        if (!commandList) {
            nngxAddVramDmaCommand(data, vramData, size);
        } else {
            nngx::addVramDmaRequest(commandList, data, vramData, size);
        }
        return vramData;
    }
    return data;
}
