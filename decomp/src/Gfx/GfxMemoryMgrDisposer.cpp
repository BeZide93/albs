#include "Gfx/GfxMemoryMgrDisposer.hpp"

#include "Gfx/GfxMemoryMgr.hpp"
#include "Heap/VramHeapSet.hpp"
#include "Types.hpp"

GfxMemoryMgrDisposer::~GfxMemoryMgrDisposer()
{
    if (this == sGfxMemoryMgrDisposer) {
        sGfxMemoryMgrDisposer = NULL;
        GfxMemoryMgr* sGfxMemoryMgr2 = sGfxMemoryMgr;
        sGfxMemoryMgr2->~GfxMemoryMgr();
        sGfxMemoryMgr = NULL;
    }
}
