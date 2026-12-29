#include "Gfx/FreeGraphicsMemory.hpp"

#include "Library/GxMemoryArea.hpp"
#include "Library/GxMemoryUse.hpp"
#include "System/DefaultGfxMemoryMgrCtr.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

void freeGraphicsMemory(GxMemoryArea area, GxMemoryUse use, s32 id, s32 address)
{
    sead::DefaultGfxMemoryMgrCtr* sGraphicsMemoryMgr2 = sGraphicsMemoryMgr;
    sGraphicsMemoryMgr2->free(area, use, id, address);
}
