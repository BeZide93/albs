#include "Gfx/MosaicCapture.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/TaskRender.hpp"
#include "Gfx/WorldCapture.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/GxLowCommands.hpp"
#include "Library/GxLowRequests.hpp"
#include "Library/GxRequestKind.hpp"
#include "Library/NngxClearCmdlist.hpp"
#include "Library/NngxRequests.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "Types.hpp"

extern s32 sMosaicCellSizes[7];

sead::Heap* GameResourceMgr::getOtherStageHeap()
{
    sead::Heap* subHeap;
    if (mLevel <= 3) {
        subHeap = NULL;
    } else {
        s32 level = 5 - mStageSide;
        subHeap = mLevels[safeIndex(level, 7)].mSubHeap;
    }
    return subHeap;
}

void WorldCapture::convertTextures(CaptureTexture** textures)
{
    const u32 heapSize = mHeap->getSize();
    flushDataCache(mHeap->getStartAddress(), heapSize);
    for (s32 eye = 0; eye < 2; eye++) {
        CaptureTexture** ownTextures = &mTextures[eye * 2];
        nngx::clearCmdlist(&mCmdlist);
        nngxAddL2BTransfer(&mCmdlist, (s32)textures[eye]->mPixels, (s32)ownTextures[1]->mPixels, textures[eye]->mWidth, ownTextures[0]->mHeight, 0x8D62, 8);
        nngx::runCmdlist(&mCmdlist);
        nngxWaitCmdlistDone();
        nngxStopCmdlist();
    }
}

void MosaicCapture::executeReady()
{
    if (mStep != 0 && mStep < mStepNum) {
        s32 startLine = (8 - mStripsLeft) * sMosaicStripLines;
        s32 endLine = startLine + sMosaicStripLines;
        s32 cellSize = sMosaicCellSizes[mIsFadeIn ? mStepNum - mStep - 1 : mStep - 1];
        f32 brightness = (f32)(mIsFadeIn ? mStep + 1 : mStepNum - mStep) / mStepNum;
        for (s32 eye = 0; eye < 2; eye++) {
            drawMosaic(mMosaicTextures[eye], mTextures[eye * 2], startLine, brightness, endLine, cellSize, cellSize);
        }
        mStripsLeft--;
    } else if (mStep == mStepNum) {
        if (--mStripsLeft < 0) mStripsLeft = 0;
    }
}

sead::ExpHeap* MosaicCapture::start(s32 a1, u8 kind, bool allocates)
{
    sead::Heap* const cUnchanged = (sead::Heap*)1;
    sead::ExpHeap* heap = WorldCapture::start(a1, kind, allocates);
    if (allocates) {
        sead::Heap* textureHeap = mMosaicHeap;
        if (textureHeap == NULL) {
            textureHeap = sGameResourceMgr->getOtherStageHeap();
            if (textureHeap == NULL || textureHeap->getMaxAllocatableSize(4) < 0x40080) textureHeap = sGameResourceMgr->mCurrentHeap;
        }
        sead::Heap* previousHeap = textureHeap != NULL ? sHeapMgr->setCurrentHeap(textureHeap) : cUnchanged;
        for (s32 eye = 0; eye < 2; eye++) {
            CaptureTexture* texture = new CaptureTexture();
            mMosaicTextures[eye] = texture;
            u16* pixels = (u16*)new (NULL, 128) u8[0x40000];
            if (pixels != NULL) {
                texture->mPixels = pixels;
                texture->mWidth = 256;
                texture->mHeight = 512;
            }
        }
        if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
    }
    sTaskRender->setWorldHidden(false, true);
    return heap;
}

void MosaicCapture::enterReady()
{
    mStep = 1;
    mStripsLeft = 8;
    sTaskRender->setWorldHidden(true, true);
    s32 cellSize;
    f32 brightness;
    if (mIsFadeIn) {
        cellSize = sMosaicCellSizes[mStepNum];
        brightness = 1.0f / mStepNum;
    } else {
        cellSize = 8;
        brightness = (f32)(mStepNum - 1) / mStepNum;
        mStep++;
    }
    for (s32 eye = 0; eye < 2; eye++) {
        drawMosaic(mMosaicTextures[eye], mTextures[eye * 2], 0, brightness, 400, cellSize, cellSize);
    }
    CaptureTexture* textures[] = { mMosaicTextures[0], mMosaicTextures[1] };
    convertTextures(textures);
}

void MosaicCapture::enterSleep()
{
    sTaskRender->setWorldHidden(false, true);
}

void MosaicCapture::drawMosaic(CaptureTexture* to, CaptureTexture* from, s32 startLine, f32 brightness, s32 endLine, s32 cellSizeX, s32 cellSizeY)
{
    s32 outGreen;
    s32 outRed;
    s32 outBlue;
    s32 lastLine;
    s32 cellX = 0;
    f32 tintRate = 1.0f - brightness;
    s32 cellY = startLine / cellSizeY * cellSizeY;
    if ((u8)mStripsLeft != 1) {
        lastLine = endLine / cellSizeY * cellSizeY;
        if (lastLine < 0x190) goto L22;
    }
    lastLine = 0x190;
L22:;
    s32 endCellLine = lastLine;
    for (;;) {
        s32 readY = cellY;
        s32 pixelNum = 0;
        s32 cellEndX = cellX + cellSizeX;
        s32 red = pixelNum;
        s32 green = pixelNum;
        s32 blue = pixelNum;
        s32 cellEndY = readY + cellSizeY;
        while (cellEndY > readY && 0x190 > readY) {
            s32 readX = cellX;
            while (cellEndX > readX && 0xF0 > readX) {
                s32 readIndex = from->mWidth * readY + readX;
                pixelNum = (u16)(pixelNum + 1);
                readX++;
                u16 pixels = from->mPixels[readIndex];
                blue = blue + (pixels & 0x1F);
                green = green + ((u32)(pixels & 0x7E0) >> 5);
                red = red + ((u32)(pixels & 0xF800) >> 0xB);
            }
            readY++;
        }
        if (pixelNum != 0) {
            s32 pixelNum2 = pixelNum;
            if (!mFadesToBlack) {
                f32 scale = brightness / (f32)(u32)pixelNum2;
                f32 x3 = (f32)(u32)blue * scale + tintRate * 28.0f;
                outBlue = toInt(x3);
                if ((f32)outBlue != x3 && !(0.0f <= x3)) outBlue--;
                f32 greenValue = (f32)(u32)green * scale + tintRate * 57.0f;
                outGreen = toInt(greenValue);
                f32 x5 = (f32)outGreen;
                f32 x6 = greenValue;
                if (x5 != x6) {
                    x5 = 0.0f;
                    x6 = greenValue;
                }
                s32 v17 = red;
                if (!(x5 <= x6)) outGreen--;
                f32 redValue = (f32)(u32)v17 * scale + tintRate * 28.0f;
                outRed = toInt(redValue);
                if ((f32)outRed == redValue || 0.0f <= redValue) goto L7A;
            } else {
                f32 scale2 = brightness / (f32)(u32)pixelNum2;
                f32 blueValue2 = (f32)(u32)blue * scale2;
                outBlue = toInt(blueValue2);
                f32 x10 = (f32)outBlue;
                f32 x11 = blueValue2;
                if (x10 != x11) {
                    x10 = 0.0f;
                    x11 = blueValue2;
                }
                s32 v19 = green;
                if (!(x10 <= x11)) outBlue--;
                f32 greenValue2 = (f32)(u32)v19 * scale2;
                outGreen = toInt(greenValue2);
                f32 x13 = (f32)outGreen;
                f32 x14 = greenValue2;
                if (x13 != x14) {
                    x13 = 0.0f;
                    x14 = greenValue2;
                }
                s32 v20 = red;
                if (!(x13 <= x14)) outGreen--;
                f32 redValue2 = (f32)(u32)v20 * scale2;
                outRed = toInt(redValue2);
                if ((f32)outRed == redValue2 || 0.0f <= redValue2) goto L7A;
            }
            outRed--;
        L7A:;
            s32 writeY = cellY;
            s32 color = outBlue & 0x1F | 0x7E0 & outGreen << 5 | 0xF800 & outRed << 0xB;
            while (cellEndY > writeY && 0x190 > writeY) {
                s32 writeX = cellX;
                for (;;) {
                    s32 writeX2 = writeX;
                    if (cellEndX <= writeX2 || 0xF0 <= writeX2) break;
                    s32 width = to->mWidth;
                    *((u32)width > (u32)writeX2 && (u32)to->mHeight > (u32)writeY ? &to->mPixels[width * writeY + writeX2] : NULL) = color;
                    writeX = writeX2 + 1;
                }
                writeY++;
            }
        }
        cellX = cellEndX;
        if (cellEndX >= 0xF0) {
            cellX = 0;
            cellY = cellEndY;
            if (cellEndY > endCellLine) break;
        }
    }
}

void nngxAddL2BTransfer(nngx::Cmdlist* cmdlist, s32 source, s32 destination, s32 width, s32 height, s32 format, s32 blockSize)
{
    nngxAddL2BTransferCommand(cmdlist, source, destination, width, height, format, blockSize);
}

void nngxAddL2BTransferCommand(nngx::Cmdlist* cmdlist, s32 source, s32 destination, s32 width, s32 height, s32 format, s32 blockSize)
{
    s32 transferFlags;
    if (width == 0) return;
    if (height != 0) {
        nngx::Request* request = &cmdlist->mRequests[cmdlist->mNumRequests];
        if (format == 0x8057) {
            s32 v = request->mParameters[4] & ~0x38 | 0x18;
            transferFlags = v & ~7 | (u32)(v << 0x1A) >> 0x1D;
            request->mParameters[4] = transferFlags;
        } else {
            if (format > 0x8057) {
                if (format - 0x8057 == 1) {
                    s32 v3 = request->mParameters[4] & ~0x38;
                    transferFlags = v3 & ~7 | (u32)(v3 << 0x1A) >> 0x1D;
                    request->mParameters[4] = transferFlags;
                    goto L2B;
                }
                if (format - 0x8D57 != 0xB) return;
                s32 v4 = request->mParameters[4] & ~0x38 | 16;
                transferFlags = v4 & ~7 | (u32)(v4 << 0x1A) >> 0x1D;
            } else {
                if (format - 0x8000 != 0x51) {
                    if (format - 0x8051 != 5) return;
                    s32 v5 = request->mParameters[4] & ~0x38 | 32;
                    transferFlags = v5 & ~7 | (u32)(v5 << 0x1A) >> 0x1D;
                    request->mParameters[4] = transferFlags;
                    goto L2B;
                }
                transferFlags = request->mParameters[4] & ~0x3F | 8;
            }
            request->mParameters[4] = transferFlags;
        }
    L2B:;
        field<u16>(request, 0x10) = width;
        s32 parameters = request->mParameters[3];
        field<u16>(request, 0x12) = height;
        s32 parameters2 = request->mParameters[3];
        request->mKind = cGxRequestKind_DisplayTransfer;
        request->mParameters[0] = source;
        field<u16>(request, 0xC) = parameters;
        field<u16>(request, 0xE) = (u32)parameters2 >> 16;
        request->mParameters[4] = transferFlags & ~0x1C0;
        request->mParameters[1] = destination;
        request->mParameters[4] = (blockSize == 32 ? transferFlags & ~0x1C0 | 0x200 : transferFlags & ~0x3C0) & ~0x800 | 0x400;
        nn::gxlow::disableInterrupts();
        cmdlist->mNumRequests++;
        if (sRunningCmdlist == cmdlist && sIsRunRequested && !sIsCmdlistRunning) {
            sIsCmdlistRunning = true;
            nngx::startNextRequests();
        }
        nn::gxlow::enableInterrupts();
    }
}
