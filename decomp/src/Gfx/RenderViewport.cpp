#include "Gfx/FrameBuffer.hpp"

#include "Gfx/GfxMemoryMgr.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/Viewport.hpp"
#include "Heap/AllocateAligned.hpp"
#include "Heap/VramHeapSet.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_0074F838[];

// The commands go to video memory unless it is asked for main memory.
RenderViewport::RenderViewport(sead::FrameBuffer* frameBuffer, bool isInMainMemory)
    : sead::Viewport(frameBuffer)
{
    sead::Vector2f size;
    sead::Vector2f position;
    f32 x;
    f32 y;
    mCommands = NULL;
    mCommandNum = 0;
    mViewport.mX = 0;
    mViewport.mHeight = 0x140;
    mViewport.mWidth = 0xF0;
    mViewport.mY = 0;
    mScissor.mIsEnabled = true;
    mScissor.mX = 0;
    mScissor.mWidth = 0xF0;
    mScissor.mY = 0;
    mScissor.mHeight = 0x140;
    mScissor.mBufferWidth = 0x100;
    mScissor.mBufferHeight = 0x140;
    getOnFrameBufferPos(&position, frameBuffer);
    getOnFrameBufferSize(&size, frameBuffer);
    f32 positionY = flt(toInt(position.y));
    f32 width = size.x;
    f32 height = flt(toUInt(size.y));
    f32 positionX = flt(toInt(position.x));
    (f32&)mViewport.mX = positionX;
    (f32&)mViewport.mY = positionY;
    mViewport.mWidth = toUInt(width);
    (f32&)mViewport.mHeight = height;
    y = position.y;
    f32 height2 = size.y;
    (f32&)mScissor.mX = positionX;
    mScissor.mY = toInt(y);
    mScissor.mWidth = toUInt(width);
    mScissor.mHeight = toUInt(height2);
    f32 bufferHeight = flt(toInt(size.y));
    mScissor.mBufferWidth = toInt(width);
    (f32&)mScissor.mBufferHeight = bufferHeight;
    u32* viewportEnd = mScissor.makeCommand(mViewport.makeCommand((u32*)data_0074F838));
    s32 byteNum = ((s32)&viewportEnd[-1916430] & ~3) + 8;
    u32* paddedEnd = viewportEnd;
    if ((byteNum & 0xF) != 0) {
        s32 padNum = 4 - ((u32)(byteNum << 0x1C) >> 0x1E);
        if (padNum > 0) {
            u32* out = &paddedEnd[-1];
            if ((padNum & 1) != 0) {
                out[1] = 0;
                out = &out[1];
            }
            s32 pairNum = padNum >> 1;
            if (pairNum != 0) {
                do {
                    out[1] = 0;
                    pairNum--;
                    out[2] = 0;
                    out = &out[2];
                } while (pairNum != 0);
            }
            paddedEnd = &paddedEnd[padNum];
        }
    }
    s32 commandNum = (s32)&writeCommandJump(paddedEnd, true)[-1916430] >> 2;
    if (!isInMainMemory) {
        void* buffer = allocateAligned(commandNum << 2, 16);
        memcpy(buffer, (void*)data_0074F838, commandNum << 2);
        mCommandNum = commandNum;
        mCommands = (u32*)buffer;
    } else {
        void* vramBuffer = sGfxMemoryMgr->allocateVram(commandNum << 2, 16, 2);
        mCommands = commandNum << 2 != 0 ? (u32*)((s32)((u8*)vramBuffer + 0xF) & ~0xF) : NULL;
        mCommandNum = commandNum;
        ModelResourceMgr::copyToVram((void*)data_0074F838, vramBuffer, commandNum << 2);
    }
}

void sead::Viewport::getOnFrameBufferPos(sead::Vector2f* dst, sead::FrameBuffer* frameBuffer)
{
    f32 width;
    f32 frameHeight;
    f32 turnedY;
    f32 frameHeight2;
    f32 height;
    f32 x = mMin.x;
    dst->x = x;
    f32 y = mMin.y;
    dst->y = y;
    switch (mDevicePosture) {
    case 1:
        width = mMax.x - mMin.x;
        frameHeight = frameBuffer->mVirtualSize.y;
        dst->x = y;
        turnedY = frameHeight - width - x;
        break;
    case 2:
        dst->x = frameBuffer->mVirtualSize.x - (mMax.y - mMin.y) - y;
        dst->y = x;
        goto L40;
    case 3:
        height = mMax.y - mMin.y;
        frameHeight2 = frameBuffer->mVirtualSize.y;
        dst->x = frameBuffer->mVirtualSize.x - (mMax.x - mMin.x) - x;
        turnedY = frameHeight2 - height - y;
        break;
    case 4:
        dst->x = frameBuffer->mVirtualSize.x - (mMax.x - mMin.x) - x;
        goto L40;
    case 5:
        dst->y = frameBuffer->mVirtualSize.y - (mMax.y - mMin.y) - y;
        goto L40;
    case 0: default:
        goto L40;
    }
    dst->y = turnedY;
L40:;
    f32 rateX = dst->x / frameBuffer->mVirtualSize.x;
    dst->x = rateX;
    f32 rateY = dst->y / frameBuffer->mVirtualSize.y;
    dst->y = rateY;
    f32 physicalX = (frameBuffer->mPhysicalMax.x - frameBuffer->mPhysicalMin.x) * rateX;
    dst->x = physicalX;
    f32 physicalY = (frameBuffer->mPhysicalMax.y - frameBuffer->mPhysicalMin.y) * rateY;
    dst->y = physicalY;
    dst->x = physicalX + frameBuffer->mPhysicalMin.x;
    dst->y = physicalY + frameBuffer->mPhysicalMin.y;
}

void sead::Viewport::getOnFrameBufferSize(sead::Vector2f* dst, sead::FrameBuffer* frameBuffer)
{
    f32 width = mMax.x - mMin.x;
    f32 height = mMax.y - mMin.y;
    dst->x = width;
    dst->y = height;
    switch (mDevicePosture) {
    case 1: case 2:
        dst->x = height;
        dst->y = width;
        break;
    case 0: default:
        break;
    }
    f32 x3 = dst->x / frameBuffer->mVirtualSize.x;
    dst->x = x3;
    f32 rateY = dst->y / frameBuffer->mVirtualSize.y;
    dst->y = rateY;
    dst->x = (frameBuffer->mPhysicalMax.x - frameBuffer->mPhysicalMin.x) * x3;
    dst->y = (frameBuffer->mPhysicalMax.y - frameBuffer->mPhysicalMin.y) * rateY;
}
