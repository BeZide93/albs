#include "Library/NngxDisplayTransfer.hpp"

#include "Library/GxLowCommands.hpp"
#include "Library/GxRequestKind.hpp"
#include "Library/NngxRequests.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

void func_00100974(s32, s32);

s32 sqrtBits(s32 value)
{
    s32 v = 0x7F800000 - (bits(__builtin_sqrtf(flt(value))) & 0x7FFFFFFF);
    if ((s32)((u32)v >> 0x1F) != 0) {
        s32 v2 = 0x7F800000 - (value & 0x7FFFFFFF);
        if ((s32)((u32)v2 >> 0x1F) == 0) func_00100974(1, 0x7F800000);
    }
    return bits(__builtin_sqrtf(flt(value)));
}

void nngx::addDisplayTransferRequest(nngx::Cmdlist* cmdlist, s32 source, s32 sourceWidth, s32 sourceHeight, s32 sourceFormat, s32 destination, s32 width, s32 height, s32 format, s32 antiAliasMode, s32 isFlipped, s32 blockSize)
{
    s32 flags;
    s32 flippedDestination;
    s32 scaleX;
    s32 scaleMode;
    s32 scaleY;
    s32 sourceFormatBits;
    s32 pixelSize;
    s32 formatBits;
    if (antiAliasMode == 0x500) {
        scaleMode = 0;
        scaleX = 1;
    } else {
        scaleX = antiAliasMode - 0x501;
        if (scaleX != 0) {
            if (scaleX != 1) return;
            scaleMode = 2;
            scaleX = scaleMode;
            scaleY = scaleMode;
            goto L16;
        }
        scaleMode = 1;
        scaleX = 2;
    }
    scaleY = 1;
L16:;
    if (sourceFormat == 0x8057) {
        sourceFormatBits = 3;
    } else if (sourceFormat >= 0x8057) {
        if (sourceFormat - 0x8057 == 1) {
            sourceFormatBits = 0;
        } else {
            if (sourceFormat - 0x8D57 != 0xB) return;
            sourceFormatBits = 2;
        }
    } else if (sourceFormat - 0x8000 == 0x51) {
        sourceFormatBits = 1;
    } else {
        if (sourceFormat - 0x8051 != 5) return;
        sourceFormatBits = 4;
    }
    if (format == 0x8057) {
        pixelSize = 2;
        formatBits = 3;
    } else if (format >= 0x8057) {
        if (format - 0x8057 == 1) {
            pixelSize = 4;
            formatBits = 0;
        } else {
            if (format - 0x8D57 != 0xB) return;
            pixelSize = 2;
            formatBits = pixelSize;
        }
    } else if (format - 0x8000 == 0x51) {
        pixelSize = 3;
        formatBits = 1;
    } else {
        if (format - 0x8051 != 5) return;
        pixelSize = 2;
        formatBits = 4;
    }
    if (sourceWidth != 0 && sourceHeight != 0 && width != 0 && height != 0) {
        nngx::Request* request = &cmdlist->mRequests[cmdlist->mNumRequests];
        request->mKind = cGxRequestKind_DisplayTransfer;
        request->mParameters[0] = source;
        request->mParameters[1] = destination;
        s32 formats = (request->mParameters[4] & ~7 | sourceFormatBits & 7) & ~0x38 | 0x38 & formatBits << 3;
        request->mParameters[4] = formats;
        field<u16>(request, 0xC) = sourceWidth;
        field<u16>(request, 0xE) = sourceHeight;
        field<u16>(request, 0x10) = width * scaleX;
        field<u16>(request, 0x12) = height * scaleY;
        if (isFlipped == 0) {
            flags = formats & ~64;
        } else {
            s32 size = request->mParameters[3];
            s32 sourceSize = request->mParameters[2];
            if ((u16)size < (u16)sourceSize || (u32)size >> 16 < (u32)sourceSize >> 16) {
                if (scaleX == 2) {
                    s32 widthDifference = (u16)sourceSize - (u16)size;
                    s32 v10 = pixelSize == 3 ? 16 : 8;
                    if ((widthDifference & v10) != 0) widthDifference -= v10;
                    s32 v11 = widthDifference * (height - 1) * pixelSize;
                    flippedDestination = destination - ((s32)(v11 + ((u32)v11 >> 0x1F)) >> 1);
                } else {
                    flippedDestination = destination - ((u16)sourceSize - (u16)size) * ((s32)((u32)size >> 16) - 1) * pixelSize;
                }
                request->mParameters[1] = flippedDestination;
            }
            flags = formats | 64;
        }
        s32 scaledFlags = flags & ~0x180 | 0x180 & scaleMode << 7;
        request->mParameters[4] = scaledFlags;
        request->mParameters[4] = (blockSize == 32 ? scaledFlags | 0x200 : scaledFlags & ~0x200) & ~0xC00;
        nn::gxlow::disableInterrupts();
        cmdlist->mNumRequests++;
        if (sRunningCmdlist == cmdlist && sIsRunRequested && !sIsCmdlistRunning) {
            sIsCmdlistRunning = true;
            nngx::startNextRequests();
        }
        nn::gxlow::enableInterrupts();
    }
}
