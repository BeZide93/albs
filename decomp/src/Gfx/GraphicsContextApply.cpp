#include "Gfx/GraphicsContext.hpp"
#include "Gfx/RenderStateCommands.hpp"
#include "Library/CmdlistParameter.hpp"
#include "Library/NngxMoveCommandbufferPointer.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

void sead::GraphicsContext::apply()
{
    s32 commandAddress;
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &commandAddress);
    u32* commands = (u32*)commandAddress;
    u32* commandsEnd = writeRenderState(&mRenderState, commands, true);
    commandAddress = (s32)commandsEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandsEnd + -(s32)commands) & ~3);
}
