#include "Library/NngxMemoryFill.hpp"

#include "Library/Gfx/NngxCommand.hpp"
#include "Library/GxLowCommands.hpp"
#include "Library/GxRequestKind.hpp"
#include "Library/NngxRequests.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

// Fills up to two areas of video memory with a value of 16, 24 or 32 bits each.
void nngxAddMemoryFillCommand(s32 address0, s32 size0, s32 value0, s32 bits0, s32 address1, s32 size1, s32 value1, s32 bits1)
{
    nngx::addMemoryFillRequest(sBoundCmdlist, address0, size0, value0, bits0, address1, size1, value1, bits1);
}

void nngxAddVramDmaCommand(void* source, void* target, s32 size)
{
    nngx::Cmdlist* cmdlist = sBoundCmdlist;
    nngx::Request* request = &cmdlist->mRequests[cmdlist->mNumRequests];
    request->mKind = cGxRequestKind_Dma;
    request->mParameters[0] = (s32)source;
    request->mParameters[1] = (s32)target;
    request->mParameters[2] = size;
    request->mParameters[3] |= 1;
    nn::gxlow::disableInterrupts();
    cmdlist->mNumRequests++;
    if (sRunningCmdlist == cmdlist && sIsRunRequested && !sIsCmdlistRunning) {
        sIsCmdlistRunning = true;
        nngx::startNextRequests();
    }
    nn::gxlow::enableInterrupts();
}

void nngx::addVramDmaRequest(nngx::Cmdlist* cmdlist, void* source, void* destination, s32 size)
{
    nngx::Request* requests = cmdlist->mRequests;
    s32 requestWords = cmdlist->mNumRequests * 7;
    field<u8>(requests, requestWords * 4) = 0;
    s32 request = (s32)((u8*)requests + requestWords * 4);
    field<s32>(request, 0x4) = (s32)source;
    field<s32>(request, 0x8) = (s32)destination;
    field<s32>(request, 0xC) = size;
    field<s32>(request, 0x10) |= 1;
    nn::gxlow::disableInterrupts();
    cmdlist->mNumRequests++;
    if (sRunningCmdlist == cmdlist && sIsRunRequested && !sIsCmdlistRunning) {
        sIsCmdlistRunning = true;
        nngx::startNextRequests();
    }
    nn::gxlow::enableInterrupts();
}

// A list that no one has made yet is made. The place in the last one is kept.
void nngxBindCmdlist(s32 id)
{
    s32 bucket = ((id & 0x1F) << 2) + (s32)data_0079CAB8;
    void* cmdlist = (void*)field<s32>(bucket, 0x1C);
    if (cmdlist) {
        while (field<s32>(cmdlist, 0x0) != id) {
            cmdlist = (void*)field<s32>(cmdlist, 0x40);
            if (!cmdlist) goto L11;
        }
        if (cmdlist) goto L3D;
    }
L11:;
    if (id != 0) {
        void* allocator = sAllocator;
        if (!allocator) {
            cmdlist = NULL;
        } else {
            cmdlist = (void*)((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x44);
        }
        __aeabi_memclr(cmdlist, 0x44);
        field<s32>(cmdlist, 0x2C) = 0x300;
        field<s32>(cmdlist, 0x0) = id;
        s32 previous = field<s32>(bucket, 0x1C);
        if (previous == 0) {
            field<s32>(bucket, 0x1C) = (s32)cmdlist;
        } else if ((u32)field<s32>(previous, 0x0) > (u32)id) {
            field<s32>(cmdlist, 0x40) = previous;
            field<s32>(bucket, 0x1C) = (s32)cmdlist;
        } else {
            s32 next = field<s32>(previous, 0x40);
            if (next != 0) {
                while ((u32)field<s32>(next, 0x0) <= (u32)id) {
                    previous = next;
                    next = field<s32>(next, 0x40);
                    if (next == 0) goto L3C;
                }
                field<s32>(previous, 0x40) = (s32)cmdlist;
                field<s32>(cmdlist, 0x40) = next;
                if (next != 0) goto L3D;
            }
        L3C:;
            field<s32>(previous, 0x40) = (s32)cmdlist;
        }
    }
L3D:;
    nngx::Cmdlist* lastCmdlist = sBoundCmdlist;
    if (lastCmdlist) lastCmdlist->mUsedSize = (s32)((u8*)sCurrentCommand + -lastCmdlist->mBuffer);
    sBoundCmdlist = (nngx::Cmdlist*)cmdlist;
    if (cmdlist) {
        s32 buffer = field<s32>(cmdlist, 0x4);
        if (buffer != 0) {
            sCurrentCommand = (nngx::Command*)(field<s32>(cmdlist, 0xC) + buffer);
            sCommandBufferEnd = (nngx::Command*)(field<s32>(cmdlist, 0x8) + buffer);
            return;
        }
    }
    sCommandBufferEnd = NULL;
    sCurrentCommand = NULL;
}
