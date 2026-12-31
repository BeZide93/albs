#include "Gfx/GraphicsCtr.hpp"

#include "Gfx/DepthTestCommands.hpp"
#include "Gfx/RenderStateCommands.hpp"
#include "Gfx/WBufferCommands.hpp"
#include "Library/CmdlistParameter.hpp"
#include "Library/GxDisplay.hpp"
#include "Library/NngxMoveCommandbufferPointer.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "System/GameFrameworkCtr.hpp"
#include "Types.hpp"

void sead::GraphicsCtr::initializeImpl()
{

}

void sead::GraphicsCtr::setScissorImpl(f32 x, f32 y, f32 width, f32 height)
{
    s32 bufferAddress;
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &bufferAddress);
    u32* commands = (u32*)bufferAddress;
    s32 width2 = sCurrentRenderBuffer.mWidth;
    s32 height2 = sCurrentRenderBuffer.mHeight;
    mScissor.mX = toInt(x);
    mScissor.mY = toInt(y);
    mScissor.mWidth = toInt(width);
    mScissor.mHeight = toInt(height);
    mScissor.mBufferWidth = width2;
    mScissor.mBufferHeight = height2;
    u32* commandsEnd = mScissor.makeCommand(commands);
    bufferAddress = (s32)commandsEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandsEnd + -(s32)commands) & ~3);
}

void sead::GraphicsCtr::setViewportImpl(f32 x, f32 y, f32 width, f32 height)
{
    s32 bufferAddress;
    mViewport.mX = toInt(x);
    mViewport.mY = toInt(y);
    mViewport.mWidth = toInt(width);
    mViewport.mHeight = toInt(height);
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &bufferAddress);
    u32* commands = (u32*)bufferAddress;
    u32* commandsEnd = mViewport.makeCommand(commands);
    bufferAddress = (s32)commandsEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandsEnd + -(s32)commands) & ~3);
}

void sead::GraphicsCtr::setColorMaskImpl(bool r, bool g, bool b, bool a)
{
    s32 bufferAddress;
    bufferAddress = b;
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &bufferAddress);
    u32* commands = (u32*)bufferAddress;
    mRenderState.mColorMask = (g ? 2 : 0) | r | (b ? 4 : 0) | (a ? 8 : 0);
    u32* commandsEnd = writeBufferAccess(&mRenderState.mFrameBufferAccess, commands, true);
    bufferAddress = (s32)commandsEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandsEnd + -(s32)commands) & ~3);
}

void sead::GraphicsCtr::waitForVBlankImpl()
{
    waitForVBlank(cGxDisplay_Both);
}

void sead::GraphicsCtr::setBlendEnableImpl(bool isEnabled)
{
    s32 bufferAddress;
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &bufferAddress);
    u32* commands = (u32*)bufferAddress;
    mRenderState.mIsBlendEnabled = isEnabled;
    u32* commandsEnd = writeBlend(&mRenderState, commands, true);
    bufferAddress = (s32)commandsEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandsEnd + -(s32)commands) & ~3);
}

void sead::GraphicsCtr::vf44()
{

}

void sead::GraphicsCtr::setStencilTestOpImpl(u8 failOperation, u8 depthFailOperation, u8 passOperation)
{
    s32 bufferAddress;
    bufferAddress = passOperation;
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &bufferAddress);
    u32* commands = (u32*)bufferAddress;
    mRenderState.mStencilTest.mFailOperation = failOperation;
    mRenderState.mStencilTest.mDepthFailOperation = depthFailOperation;
    mRenderState.mStencilTest.mPassOperation = passOperation;
    u32* commandsEnd = writeStencilTest(&mRenderState.mStencilTest, commands, true);
    bufferAddress = (s32)commandsEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandsEnd + -(s32)commands) & ~3);
}

void sead::GraphicsCtr::vf48()
{

}

void sead::GraphicsCtr::setDepthTestEnableImpl(bool isEnabled)
{
    s32 bufferAddress;
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &bufferAddress);
    u32* commands = (u32*)bufferAddress;
    mRenderState.mDepthTest.mIsEnabled = isEnabled;
    u32* commandsEnd = writeDepthTest(&mRenderState.mDepthTest, commands, true);
    bufferAddress = (s32)commandsEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandsEnd + -(s32)commands) & ~3);
}

void sead::GraphicsCtr::setStencilTestFuncImpl(u8 function, s32 reference, u32 mask)
{
    s32 bufferAddress;
    bufferAddress = mask;
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &bufferAddress);
    u32* commands = (u32*)bufferAddress;
    mRenderState.mStencilTest.mReference = reference;
    mRenderState.mStencilTest.mCompareMask = mask;
    mRenderState.mStencilTest.mFunction = function;
    u32* commandsEnd = writeStencilTest(&mRenderState.mStencilTest, commands, true);
    bufferAddress = (s32)commandsEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandsEnd + -(s32)commands) & ~3);
}

void sead::GraphicsCtr::setDepthWriteEnableImpl(bool isEnabled)
{
    s32 bufferAddress;
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &bufferAddress);
    u32* commands = (u32*)bufferAddress;
    mRenderState.mDepthTest.mIsWriting = isEnabled;
    u32* commandsEnd = writeDepthTest(&mRenderState.mDepthTest, commands, true);
    bufferAddress = (s32)commandsEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandsEnd + -(s32)commands) & ~3);
}

void sead::GraphicsCtr::setStencilTestEnableImpl(bool isEnabled)
{
    s32 bufferAddress;
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &bufferAddress);
    u32* commands = (u32*)bufferAddress;
    mRenderState.mStencilTest.mIsEnabled = isEnabled;
    mRenderState.mStencilTest.mWriteMask = isEnabled ? 0xFF : 0;
    u32* commandsEnd = writeStencilTest(&mRenderState.mStencilTest, commands, true);
    bufferAddress = (s32)commandsEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandsEnd + -(s32)commands) & ~3);
}

sead::GraphicsCtr::GraphicsCtr()
{
    mViewport.mX = 0;
    mViewport.mHeight = 0x140;
    mViewport.mY = 0;
    mViewport.mWidth = 0xF0;
    mScissor.mIsEnabled = true;
    mScissor.mX = 0;
    mScissor.mHeight = 0x140;
    mScissor.mBufferWidth = 0x100;
    mScissor.mBufferHeight = 0x140;
    mScissor.mY = 0;
    mScissor.mWidth = 0xF0;
}

sead::GraphicsCtr::~GraphicsCtr()
{

}

void waitForVBlank(GxDisplay display)
{
    s32 sUpperVBlankCount3;
    s32 sUpperVBlankCount2 = sUpperVBlankCount;
    s32 sLowerVBlankCount2 = sLowerVBlankCount;
    for (;;) {
        if (display == cGxDisplay_Upper) {
            sUpperVBlankCount3 = sUpperVBlankCount;
            if (sUpperVBlankCount2 != sUpperVBlankCount3) break;
        } else {
            sUpperVBlankCount3 = display - 0x401;
            if (sUpperVBlankCount3 == 0) {
                sUpperVBlankCount3 = sLowerVBlankCount;
                if (sLowerVBlankCount2 != sUpperVBlankCount3) break;
            } else if (sUpperVBlankCount3 == 1) {
                sUpperVBlankCount3 = sUpperVBlankCount;
                if (sUpperVBlankCount2 != sUpperVBlankCount3) {
                    sUpperVBlankCount3 = sLowerVBlankCount;
                    if (sLowerVBlankCount2 != sUpperVBlankCount3) break;
                }
            }
        }
        nn::gxlow::waitForInterrupt();
    }
}
