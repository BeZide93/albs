#include "Library/NngxMoveCommandbufferPointer.hpp"

#include "Library/Gfx/NngxCommand.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

void nngxMoveCommandbufferPointer(s32 size)
{
    sCurrentCommand = (nngx::Command*)((u8*)sCurrentCommand + size);
}
