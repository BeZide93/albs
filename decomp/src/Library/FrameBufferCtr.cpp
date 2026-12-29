#include "Library/FrameBufferCtr.hpp"

#include "Gfx/RenderStateCommands.hpp"
#include "Library/CmdlistParameter.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/NngxMoveCommandbufferPointer.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "System/FramebufferState.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_0079DF74[];

void sead::FrameBufferCtr::clear(u32 flags, sead::Color4f* color, u8 stencil, f32 depth)
{
    s32 clearMask = (s32)(flags & 1) != 0 ? 1 : 0;
    if ((s32)(flags & 2) != 0) clearMask |= 2;
    if ((s32)(flags & 4) != 0) clearMask |= 4;
    memcpy((void*)mRenderBuffer.mClearColor, color, 16);
    mRenderBuffer.mClearDepth = depth;
    mRenderBuffer.mClearStencil = stencil;
    nngxFlush3DCommand();
    mRenderBuffer.clear(clearMask, 0);
}

sead::FrameBufferCtr::FrameBufferCtr(sead::RenderBuffer* renderBuffer, sead::Vector2f* virtualSize, void* a3, f32 x, f32 y, f32 width, f32 height)
{
    mVirtualSize = *virtualSize;
    if (x < x + width) {
        mPhysicalMin.x = x;
        mPhysicalMax.x = x + width;
    } else {
        mPhysicalMin.x = x + width;
        mPhysicalMax.x = x;
    }
    if (y < y + height) {
        mPhysicalMin.y = y;
        mPhysicalMax.y = y + height;
    } else {
        mPhysicalMin.y = y + height;
        mPhysicalMax.y = y;
    }
    memcpy(&mRenderBuffer, renderBuffer, 0x48);
    mRenderBuffer.mColorAddress = renderBuffer->mColorAddress;
    mRenderBuffer.mColorFormat = renderBuffer->mColorFormat;
    mRenderBuffer.mIsBlock32 = renderBuffer->mIsBlock32;
    mRenderBuffer.mColorWidth = renderBuffer->mColorWidth;
    mRenderBuffer.mColorHeight = renderBuffer->mColorHeight;
    memcpy((void*)mRenderBuffer.mClearColor, (void*)renderBuffer->mClearColor, 16);
    mRenderBuffer.mDepthAddress = renderBuffer->mDepthAddress;
    mRenderBuffer.mDepthFormat = renderBuffer->mDepthFormat;
    mRenderBuffer.mDepthWidth = renderBuffer->mDepthWidth;
    mRenderBuffer.mDepthHeight = renderBuffer->mDepthHeight;
    mRenderBuffer.mClearDepth = renderBuffer->mClearDepth;
    mRenderBuffer.mClearStencil = renderBuffer->mClearStencil;
    mRenderBuffer.mWidth = renderBuffer->mWidth;
    mRenderBuffer.mHeight = renderBuffer->mHeight;
}

void sead::FrameBufferCtr::bindImpl_()
{
    s32 commandBuffer;
    if (sCurrentRenderBuffer.mColorAddress != mRenderBuffer.mColorAddress || sCurrentRenderBuffer.mColorFormat != mRenderBuffer.mColorFormat || sCurrentRenderBuffer.mIsBlock32 != mRenderBuffer.mIsBlock32 || sCurrentRenderBuffer.mColorWidth != mRenderBuffer.mColorWidth || sCurrentRenderBuffer.mColorHeight != mRenderBuffer.mColorHeight || sCurrentRenderBuffer.mDepthAddress != mRenderBuffer.mDepthAddress || sCurrentRenderBuffer.mDepthFormat != mRenderBuffer.mDepthFormat || sCurrentRenderBuffer.mDepthWidth != mRenderBuffer.mDepthWidth || sCurrentRenderBuffer.mDepthHeight != mRenderBuffer.mDepthHeight || sCurrentRenderBuffer.mWidth != mRenderBuffer.mWidth || sCurrentRenderBuffer.mHeight != mRenderBuffer.mHeight) {
        nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &commandBuffer);
        s32 start = commandBuffer;
        s32 end = mRenderBuffer.makeBindCommands(start, 7, true);
        commandBuffer = end;
        nngxMoveCommandbufferPointer(end - start & ~3);
        sCurrentRenderBuffer.mColorAddress = mRenderBuffer.mColorAddress;
        sCurrentRenderBuffer.mColorFormat = mRenderBuffer.mColorFormat;
        sCurrentRenderBuffer.mIsBlock32 = mRenderBuffer.mIsBlock32;
        sCurrentRenderBuffer.mColorWidth = mRenderBuffer.mColorWidth;
        sCurrentRenderBuffer.mColorHeight = mRenderBuffer.mColorHeight;
        memcpy((void*)data_0079DF74, (void*)mRenderBuffer.mClearColor, 16);
        sCurrentRenderBuffer.mDepthAddress = mRenderBuffer.mDepthAddress;
        sCurrentRenderBuffer.mDepthFormat = mRenderBuffer.mDepthFormat;
        sCurrentRenderBuffer.mDepthWidth = mRenderBuffer.mDepthWidth;
        sCurrentRenderBuffer.mDepthHeight = mRenderBuffer.mDepthHeight;
        sCurrentRenderBuffer.mClearDepth = mRenderBuffer.mClearDepth;
        sCurrentRenderBuffer.mClearStencil = mRenderBuffer.mClearStencil;
        sCurrentRenderBuffer.mWidth = mRenderBuffer.mWidth;
        sCurrentRenderBuffer.mHeight = mRenderBuffer.mHeight;
    }
}
