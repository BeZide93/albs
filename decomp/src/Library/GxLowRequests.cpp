#include "Library/GxLowRequests.hpp"

#include "Library/Gfx/Command.hpp"
#include "Library/GxLowWriteHwRegs.hpp"
#include "Library/OsLightEvent.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

extern s32 sFlushProcess;

void nn::gxlow::CTR::requestMemoryFill(s32 start0, s32 end0, s32 value0, u16 control0, s32 start1, s32 end1, s32 value1, u16 control1)
{
    nn::gxlow::Command command;
    nn::gxlow::Command* sEmptyCommand2 = sEmptyCommand;
    s32 args = sEmptyCommand2->mArgs[6];
    command.mHeader = sEmptyCommand2->mHeader;
    command.mArgs[6] = args;
    field<u8>(&command, 0x0) = 2;
    u8 v = data_00722A38;
    command.mArgs[5] = end1;
    field<u8>(&command, 0x3) = v;
    command.mArgs[0] = start0;
    command.mArgs[1] = value0;
    command.mArgs[2] = end0;
    command.mArgs[3] = start1;
    command.mArgs[4] = value1;
    field<u16>(&command, 0x1C) = control0;
    field<u16>(&command, 0x1E) = control1;
    nn::gxlow::getInterruptMgr()->mCommandQueue.push(&command);
}

void flushDataCache(void* address, s32 size)
{
    nn::gxlow::CTR::flushDataCache(address, size);
}

void nn::gxlow::CTR::flushDataCache(void* address, s32 size)
{
    s32 sFlushProcess2 = sFlushProcess;
    nn::gxlow::cmdFlushDataCache(nn::gxlow::getSession(), sFlushProcess2, address, size);
}

void nn::gxlow::requestCommandList(s32 address, s32 size, bool isGasUpdated, bool isCacheFlushed)
{
    nn::gxlow::CTR::requestCommandList(address, size, isGasUpdated, isCacheFlushed);
}

void nn::gxlow::CTR::requestCommandList(s32 address, s32 size, bool isGasUpdated, bool isCacheFlushed)
{
    nn::gxlow::Command command2;
    nn::gxlow::Command command;
    s32 v = 0;
    s32 v2 = v;
    if (isGasUpdated) {
        nn::gxlow::Command* sEmptyCommand2 = sEmptyCommand;
        s32 args = sEmptyCommand2->mArgs[5];
        s32 header = sEmptyCommand2->mHeader;
        s32 args2 = sEmptyCommand2->mArgs[3];
        s32 args3 = sEmptyCommand2->mArgs[4];
        s32 args4 = sEmptyCommand2->mArgs[6];
        command.mArgs[2] = sEmptyCommand2->mArgs[2];
        command.mHeader = header;
        command.mArgs[3] = args2;
        command.mArgs[4] = args3;
        command.mArgs[5] = args;
        command.mArgs[6] = args4;
        field<u8>(&command, 0x0) = 5;
        field<u8>(&command, 0x3) = v2;
        command.mArgs[0] = address;
        command.mArgs[1] = size;
        v = nn::gxlow::getInterruptMgr()->mCommandQueue.push(&command);
    }
    if ((v & (s32)0x80000000) >= 0) {
        nn::gxlow::Command* sEmptyCommand3 = sEmptyCommand;
        s32 args5 = sEmptyCommand3->mArgs[3];
        s32 args6 = sEmptyCommand3->mArgs[4];
        s32 args7 = sEmptyCommand3->mArgs[5];
        command2.mHeader = sEmptyCommand3->mHeader;
        command2.mArgs[3] = args5;
        command2.mArgs[4] = args6;
        command2.mArgs[5] = args7;
        field<u8>(&command2, 0x0) = 1;
        u8 v4 = data_00722A38;
        command2.mArgs[6] = v2;
        field<u8>(&command2, 0x3) = v4;
        command2.mArgs[0] = address;
        command2.mArgs[1] = size;
        command2.mArgs[2] = isCacheFlushed;
        nn::gxlow::getInterruptMgr()->mCommandQueue.push(&command2);
    }
}

// Widths and gaps count 16 bytes.
void nn::gxlow::CTR::requestTextureCopy(s32 in, s32 out, s32 size, s32 inWidth, s32 inGap, s32 outWidth, s32 outGap, s32 flags)
{
    nn::gxlow::Command command;
    nn::gxlow::Command* sEmptyCommand2 = sEmptyCommand;
    s32 args = sEmptyCommand2->mArgs[6];
    command.mHeader = sEmptyCommand2->mHeader;
    command.mArgs[6] = args;
    field<u8>(&command, 0x0) = 4;
    field<u8>(&command, 0x3) = data_00722A38;
    command.mArgs[0] = in;
    command.mArgs[1] = out;
    command.mArgs[2] = size;
    command.mArgs[3] = inWidth | inGap << 16;
    command.mArgs[4] = outWidth | outGap << 16;
    command.mArgs[5] = flags;
    nn::gxlow::getInterruptMgr()->mCommandQueue.push(&command);
}
