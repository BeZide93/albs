#include "Library/NngxRequests.hpp"

#include "Library/GxLowCache.hpp"
#include "Library/GxLowCommands.hpp"
#include "Library/GxLowRequests.hpp"
#include "Library/GxRequestKind.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "System/GameFrameworkCtr.hpp"
#include "Types.hpp"

extern void* sUpperVBlankCallback;
extern void* sLowerVBlankCallback;

// The two areas are filled at the same time; bits is how many one value has: 16, 24 or 32.
void nngx::addMemoryFillRequest(nngx::Cmdlist* cmdlist, s32 address0, s32 size0, s32 value0, s32 bits0, s32 address1, s32 size1, s32 value1, s32 bits1)
{
    s32 newControl0;
    s32 v4;
    nngx::Request* request = &cmdlist->mRequests[cmdlist->mNumRequests];
    request->mKind = cGxRequestKind_MemoryFill;
    request->mParameters[0] = address0;
    request->mParameters[1] = value0;
    s32 control0 = size0 & 0x7FFFFF | (u32)request->mParameters[2] >> 0x17 << 0x17;
    request->mParameters[2] = control0;
    if (bits0 == 16) {
        request->mParameters[2] = control0 & ~0x1800000;
    } else {
        if (bits0 == 0x18) {
            newControl0 = control0 & ~0x1800000 | 0x800000;
        } else {
            if (bits0 != 32) goto L22;
            newControl0 = control0 & ~0x1800000 | 0x1000000;
        }
        request->mParameters[2] = newControl0;
    }
L22:;
    s32 control1 = (u32)request->mParameters[5] >> 0x17 << 0x17 | size1 & 0x7FFFFF;
    request->mParameters[5] = control1;
    request->mParameters[4] = value1;
    request->mParameters[3] = address1;
    if (bits1 == 16) {
        request->mParameters[5] = control1 & ~0x1800000;
    } else {
        if (bits1 == 0x18) {
            v4 = control1 & ~0x1800000 | 0x800000;
        } else {
            if (bits1 != 32) goto L38;
            v4 = control1 & ~0x1800000 | 0x1000000;
        }
        request->mParameters[5] = v4;
    }
L38:;
    nn::gxlow::disableInterrupts();
    cmdlist->mNumRequests++;
    if (sRunningCmdlist == cmdlist && sIsRunRequested && !sIsCmdlistRunning) {
        sIsCmdlistRunning = true;
        nngx::startNextRequests();
    }
    nn::gxlow::enableInterrupts();
}

void nngx::on3DCommandsDone()
{
    nngx::Cmdlist* sRunningCmdlist2 = sRunningCmdlist;
    nngx::Request* request = &sRunningCmdlist2->mRequests[sRunningCmdlist2->mNumFinishedRequests];
    if ((request->mParameters[2] & 2) == 0) sRunningCmdlist2->mSavedOffset = request->mParameters[1] + sRunningCmdlist2->mSavedOffset;
    nngx::finishRequest();
}

void nngx::onUpperVBlank()
{
    void* sUpperVBlankCallback2 = sUpperVBlankCallback;
    if (sUpperVBlankCallback2) ((void (*)(s32))sUpperVBlankCallback2)(0x400);
    s32 v3 = sUpperVBlankCount + 1;
    s32 v4 = (s32)(((s64)0x40000001 * v3) >> 32);
    s32 v5 = (v4 >> 0x1D) - (v4 >> 0x1F);
    sUpperVBlankCount = v3 + (v5 + (v5 << 0x1F));
}

void nngx::onLowerVBlank()
{
    void* sLowerVBlankCallback2 = sLowerVBlankCallback;
    if (sLowerVBlankCallback2) ((void (*)(s32))sLowerVBlankCallback2)(0x401);
    s32 v3 = sLowerVBlankCount + 1;
    s32 v4 = (s32)(((s64)0x40000001 * v3) >> 32);
    s32 v5 = (v4 >> 0x1D) - (v4 >> 0x1F);
    sLowerVBlankCount = v3 + (v5 + (v5 << 0x1F));
}

void nngx::onDisplayTransferDone()
{
    nngx::finishRequest();
}

void nngx::onMemoryFill0Done()
{
    nngx::finishRequest();
}

void nngx::onMemoryFill1Done()
{
    nngx::finishRequest();
}

void nngx::finishRequest()
{
    s32 r7;
    void* wantedCallback = NULL;
    nngx::Cmdlist* cmdlist = sRunningCmdlist;
    nngx::Request* request = &cmdlist->mRequests[cmdlist->mNumFinishedRequests];
    nn::gxlow::disableInterrupts();
    s32 numFinished = cmdlist->mNumFinishedRequests + 1;
    cmdlist->mNumFinishedRequests = numFinished;
    void* callback = cmdlist->mCallback;
    if (callback && (request->mIsCallbackEnabled || (numFinished == cmdlist->mNumRequests && cmdlist->mIsCallbackForAll))) {
        wantedCallback = callback;
        r7 = numFinished;
    }
    if (!request->mIsLast) {
        if (numFinished >= cmdlist->mNumRequests) {
            sIsCmdlistRunning = false;
        } else {
            nngx::startNextRequests();
        }
    } else {
        sIsRunRequested = false;
        sIsStopRequested = false;
        sIsCmdlistRunning = false;
    }
    nn::gxlow::enableInterrupts();
    if (!wantedCallback) return;
    ((void (*)(s32))wantedCallback)(r7);
}

// Writes the size of the commands after the last jump into the jump, and leaves the request with the part before the first one.
void nngx::finishJump(nngx::Cmdlist* cmdlist, nngx::Request* request)
{
    s32 lastJump = cmdlist->mLastJump;
    field<s32>(lastJump, 0x8) = (u32)(request->mParameters[0] + request->mParameters[1] - lastJump - 0x18) >> 3;
    nn::gxlow::flushDataCache((void*)request->mParameters[0], request->mParameters[1]);
    request->mParameters[2] |= 4;
    request->mParameters[1] = cmdlist->mSizeBeforeJump;
    cmdlist->mLastJump = 0;
    cmdlist->mSizeBeforeJump = 0;
}

s32 nngx::startNextRequests()
{
    s32 inSize;
    s32 gapFlags;
    s32 outSizes;
    s32 commandFlags;
    s32 control1;
    s32 control0;
    s32 address0;
    s32 address1;
    s32 transferFlags;
    s32 sourceSize;
    s32 outSize;
    s32 isFlipped;
    s32 numStarted = sIsStopRequested;
    if (numStarted != 1) {
        nngx::Cmdlist* cmdlist = sRunningCmdlist;
        numStarted = cmdlist->mNumStartedRequests;
        if (cmdlist->mNumRequests > numStarted) {
            for (;;) {
                if (sMaxRequestsInFlight + cmdlist->mNumFinishedRequests <= numStarted) return numStarted;
                nngx::Request* request = &cmdlist->mRequests[numStarted];
                switch (request->mKind) {
                case cGxRequestKind_Dma:
                    nn::gxlow::requestDma(request->mParameters[1], request->mParameters[0], request->mParameters[2], 1 & ~request->mParameters[3]);
                    break;
                case cGxRequestKind_3D:
                    commandFlags = request->mParameters[2];
                    nn::gxlow::requestCommandList(request->mParameters[0], request->mParameters[1], 1 & ~((u32)commandFlags >> 2), commandFlags & 1);
                    break;
                case cGxRequestKind_MemoryFill:
                    control1 = request->mParameters[5];
                    address1 = request->mParameters[3];
                    control0 = request->mParameters[2];
                    address0 = request->mParameters[0];
                    nn::gxlow::requestMemoryFill(address0, address0 + (control0 & 0x7FFFFF), request->mParameters[1], 0x300 & (u32)control0 >> 0xF | 1, address1, (control1 & 0x7FFFFF) + address1, request->mParameters[4], 0x300 & (u32)control1 >> 0xF | 1);
                    break;
                case cGxRequestKind_DisplayTransfer:
                    transferFlags = request->mParameters[4];
                    sourceSize = request->mParameters[2];
                    outSize = request->mParameters[3];
                    isFlipped = 0 | (u32)(transferFlags << 0x19) >> 0x1F;
                    nn::gxlow::requestDisplayTransfer(request->mParameters[0], (u16)sourceSize, (u32)sourceSize >> 16, request->mParameters[1], (u16)outSize, (u32)outSize >> 16, 32 & (u32)transferFlags >> 6 | ((0x10000 & transferFlags << 7 | (0x3000000 & transferFlags << 0x11 | ((((u16)outSize < (u16)sourceSize || (u32)outSize >> 16 < (u32)sourceSize >> 16 ? isFlipped | 4 : isFlipped & ~4) & ~0x700 | 0x700 & transferFlags << 8) & ~0x7000 | 0x7000 & transferFlags << 9) & ~0x3000000) & ~0x10000) & ~2 | 2 & (u32)transferFlags >> 9) & ~32);
                    break;
                case cGxRequestKind_TextureCopy:
                    inSize = request->mParameters[3];
                    if ((u16)inSize == 0) {
                        s32 v10 = request->mParameters[4] << 16;
                        gapFlags = (u32)v10 >> 16;
                        if (gapFlags == 0) goto L7D;
                    }
                    gapFlags = 4;
                L7D:;
                    outSizes = request->mParameters[4];
                    nn::gxlow::requestTextureCopy(request->mParameters[0], request->mParameters[1], request->mParameters[2], (u32)inSize >> 16, (u16)inSize, (u32)outSizes >> 16, (u16)outSizes, gapFlags | 8);
                    break;
                default:
                    break;
                }
                numStarted = cmdlist->mNumStartedRequests + 1;
                cmdlist->mNumStartedRequests = numStarted;
                if (request->mIsLast == 1) break;
                if (cmdlist->mNumRequests <= numStarted) return numStarted;
            }
            sIsStopRequested = true;
            return numStarted;
        }
    }
    return numStarted;
}
