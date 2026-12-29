#include "System/GameFrameworkCtr.hpp"

#include "Gfx/FrameBuffer.hpp"
#include "Gfx/Graphics.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/RenderStateCommands.hpp"
#include "Heap/Heap.hpp"
#include "Library/CmdlistParameter.hpp"
#include "Library/Gfx/Displaybuffer.hpp"
#include "Library/Gfx/NngxCommand.hpp"
#include "Library/GxDisplay.hpp"
#include "Library/GxMemoryArea.hpp"
#include "Library/GxMemoryUse.hpp"
#include "Library/NngxRequests.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/DefaultGfxMemoryMgrCtr.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/MethodTreeMgr.hpp"
#include "System/MethodTreeMgrCtr.hpp"
#include "System/SafeString.hpp"
#include "System/TaskMgr.hpp"
#include "System/Thread.hpp"
#include "System/TickTimeDiffToNow.hpp"
#include "Types.hpp"

sead::GameFrameworkCtr::GameFrameworkCtr(s32 createArg)
{
    memcpy(&mTopBufferWidth, (void*)createArg, 0x50);
    mLastVSyncCount = 0;
    field<s32>(this, 0xA8) = 0;
    field<s32>(this, 0xAC) = 0;
    unkC0 = 0;
    mRenderBuffer.construct();
    mTopFrameBuffer = NULL;
    mBottomFrameBuffer = NULL;
    mDisplayBufferIndex = 0;
}

void sead::GameFrameworkCtr::procFrame()
{
    enum { cDisplayState_Ready = 1, cDisplayState_Started = 2 };

    sGraphics->lockDrawContext();
    nngxRunCmdlist();
    procDraw();
    procCalc();
    procReset();
    swapDisplayBuffers();
    sGraphics->unlockDrawContext();

    sead::TickSpan frameTime;
    getTimeSince(&frameTime, &mFrameStartTick);
    mFrameTime = frameTime.mSpan;
    mFrameStartTick.mTick = nn::svc::getSystemTick();
    waitForVSync();

    u8& displayState = mDisplayState;
    if (displayState == cDisplayState_Ready) {
        nngxStartLcdDisplay();
        displayState = cDisplayState_Started;
    }
}

void sead::GameFrameworkCtr::copyBottomToDisplay()
{
    nngxActiveDisplay(cGxDisplay_Lower);
    sead::copyToDisplayBuffer(mBottomDisplayBuffers[mDisplayBufferIndex], &mRenderBuffer, 0, 0, 0x500, false);
    nngxActiveDisplay(cGxDisplay_Lower);
    nngxBindDisplaybuffer(mBottomDisplayBuffers[mDisplayBufferIndex]);
}

void sead::GameFrameworkCtr::swapDisplayBuffers()
{
    s32 b10;
    nngxRunCmdlist();
    nngxGetCmdlistParameteri(cCmdlistParameter_IsRunning, &b10);
    if (b10 != 0) nngxWaitCmdlistDone();
    nngxStopCmdlist();
    nngxClearCmdlist();
    mDisplayBufferIndex = 1 - mDisplayBufferIndex;
}

// Waits until mVSyncsPerFrame refreshes have passed since the last frame.
void sead::GameFrameworkCtr::waitForVSync()
{
    s32 vSyncCount;
    s32 v26;
    sead::Graphics* sGraphics2 = sGraphics;
    sGraphics2->waitForVBlankImpl();
    s32 v3 = (s32&)sTicksPerSecond;
    s32 v4 = data_0071545C * 0xA + (v3 * 0 + (s32)(((s64)((u64)(u32)0xA * (u32)v3)) >> 32));
    s32 v5 = (s32)((s64)((u64)(u32)0xA * (u32)v3));
    for (;;) {
        vSyncCount = nngxCheckVSync(0x402);
        s32 lastVSyncCount = mLastVSyncCount;
        s32 vSyncsPerFrame = mVSyncsPerFrame;
        s32 passedVSyncs = lastVSyncCount > vSyncCount ? 0x7FFFFFFE - lastVSyncCount + vSyncCount : vSyncCount - lastVSyncCount;
        if ((u32)vSyncsPerFrame <= (u32)passedVSyncs) break;
        if (vSyncsPerFrame != passedVSyncs + 1) {
            sead::Thread::sleep((s32)(join(v5, v4) / join(0x3E8, 0)), (s32)((join(v5, v4) / join(0x3E8, 0)) >> 32));
        } else {
            sGraphics->lockDrawContext();
            nngxSwapBuffers(cGxDisplay_Both);
            sGraphics->unlockDrawContext();
            sead::Graphics* sGraphics3 = sGraphics;
            sGraphics3->waitForVBlankImpl();
        }
    }
    sGraphics->lockDrawContext();
    nngxSwapBuffers(cGxDisplay_Both);
    sGraphics->unlockDrawContext();
    mLastVSyncCount = vSyncCount;
    s32 v25 = svc<0x28, 0x0>(v26);
    field<s32>(this, 0xB8) = v25;
    field<s32>(this, 0xBC) = v26;
}

void sead::GameFrameworkCtr::clearFrameBuffer(s32 methodType)
{
    getMethodFrameBuffer(methodType)->bind();
    sead::clearCurrentFrameBuffer(sGraphics, 7, (sead::Color4f*)unk74, 0, 1.0f);
}

sead::MethodTreeMgr* sead::GameFrameworkCtr::createMethodTreeMgr(sead::Heap* heap)
{
    return new (heap, 4) sead::MethodTreeMgrCtr();
}

// Copies what was drawn to a display buffer; the picture's rows lie the other way round there.
void sead::copyToDisplayBuffer(s32 displayBuffer, sead::RenderBuffer* renderBuffer, s32 x, s32 y, s32 transferMode, bool isFlipped)
{
    s32 b34;
    s32 b30;
    s32 b2c;
    s32 b28[4];
    nngxBindDisplaybuffer(displayBuffer);
    nngxGetDisplaybufferParameteri(0x600, &b30);
    nngxGetDisplaybufferParameteri(0x601, &b2c);
    nngxGetDisplaybufferParameteri(0x602, (s32*)b28);
    nngxGetDisplaybufferParameteri(0x603, &b34);
    u8 colorFormat = renderBuffer->mColorFormat;
    void* source = (void*)((renderBuffer->mColorWidth * (renderBuffer->mColorHeight - b34 - y) + x) * (colorFormat != 0 && (colorFormat == 2 || colorFormat == 3 || colorFormat == 4) ? 2 : 4) + renderBuffer->mColorAddress);
    nngxFlush3DCommand();
    u8 colorFormat2 = renderBuffer->mColorFormat;
    nngxAddB2LTransferCommand(source, renderBuffer->mColorWidth, renderBuffer->mColorHeight, colorFormat2 == 0 ? 0x8058 : (colorFormat2 == 2 ? 0x8057 : (colorFormat2 == 3 ? 0x8D62 : (colorFormat2 == 4 ? 0x8056 : 0))), (void*)b30, field<s32>(b28, 0x0), b34, b2c, transferMode, isFlipped, !renderBuffer->mIsBlock32 ? 8 : 32);
}

s32 allocateGraphicsMemory(GxMemoryArea area, GxMemoryUse use, s32 id, s32 size)
{
    return sGraphicsMemoryMgr->allocate(area, use, id, size);
}

void sead::GameFrameworkCtr::initRun()
{

}

void sead::GameFrameworkCtr::run()
{
    waitForStartDisplayLoop();
    mainLoop();
}

// Never returns.
void sead::GameFrameworkCtr::mainLoop()
{
    s32 v3;
    s32 v5;
    mLastVSyncCount = nngxCheckVSync(0x402);
    s32 v2 = svc<0x28, 0x0>(v3);
    field<s32>(this, 0xB0) = v2;
    field<s32>(this, 0xB4) = v3;
    s32 v4 = svc<0x28, 0x0>(v5);
    field<s32>(this, 0xB8) = v4;
    field<s32>(this, 0xBC) = v5;
    sGraphics->lockDrawContext();
    procCalc();
    sGraphics->unlockDrawContext();
    for (;;) {
        procFrame();
    }
}

void sead::GameFrameworkCtr::procCalc()
{
    mTaskMgr->beforeCalc();
    sead::MethodTreeMgr* methodTreeMgr = mMethodTreeMgr;
    sead::MethodTreeMgrCtr* methodTreeMgrCtr = sead::DynamicCast<sead::MethodTreeMgrCtr>(methodTreeMgr);
    methodTreeMgrCtr->calc();
    mTaskMgr->afterCalc();
}

void sead::GameFrameworkCtr::procDraw()
{
    sead::MethodTreeMgr* methodTreeMgr = mMethodTreeMgr;
    sead::MethodTreeMgrCtr* methodTreeMgrCtr = sead::DynamicCast<sead::MethodTreeMgrCtr>(methodTreeMgr);
    clearFrameBuffer(6);
    mTopFrameBuffer->bind();
    methodTreeMgrCtr->drawTop();
    copyTopToDisplay();
    clearFrameBuffer(9);
    mBottomFrameBuffer->bind();
    methodTreeMgrCtr->drawBottom();
    copyBottomToDisplay();
    mTopFrameBuffer->bind();
}

void sead::MethodTreeMgrCtr::calc()
{
    mRootCalc.call();
}

void sead::MethodTreeMgrCtr::drawTop()
{
    mTopRootDraw.call();
}

void sead::clearCurrentFrameBuffer(sead::Graphics* graphics, u32 flags, sead::Color4f* color, u8 stencil, f32 depth)
{
    sead::FrameBuffer* sCurrentFrameBuffer2 = sCurrentFrameBuffer;
    vcall<void>(sCurrentFrameBuffer2, 0x14, flags, color, stencil, depth);
}

sead::FrameBuffer* sead::GameFrameworkCtr::getMethodFrameBuffer(s32 methodType)
{
    sead::MethodTreeMgr* methodTreeMgr;
    sead::MethodTreeMgrCtr* methodTreeMgrCtr;
    sead::MethodTreeMgr* methodTreeMgr2;
    sead::MethodTreeMgrCtr* methodTreeMgrCtr2;
    switch (methodType - 2) {
    case 0:
        methodTreeMgr = mMethodTreeMgr;
        methodTreeMgrCtr = sead::DynamicCast<sead::MethodTreeMgrCtr>(methodTreeMgr);
        if (methodTreeMgrCtr->mSysDrawScreen != 0) return mBottomFrameBuffer;
        break;
    case 1: case 2:
        methodTreeMgr2 = mMethodTreeMgr;
        methodTreeMgrCtr2 = sead::DynamicCast<sead::MethodTreeMgrCtr>(methodTreeMgr2);
        if (methodTreeMgrCtr2->mAppDrawScreen != 0) return mBottomFrameBuffer;
        break;
    case 3: case 4: case 5:
        break;
    case 6: case 7: case 8:
        return mBottomFrameBuffer;
    default:
        return NULL;
    }
    return mTopFrameBuffer;
}

void sead::GameFrameworkCtr::copyTopToDisplay()
{
    nngxActiveDisplay(cGxDisplay_Upper);
    sead::copyToDisplayBuffer(mTopDisplayBuffers[mDisplayBufferIndex], &mRenderBuffer, 0, 0, 0x500, false);
    nngxActiveDisplay(cGxDisplay_Upper);
    nngxBindDisplaybuffer(mTopDisplayBuffers[mDisplayBufferIndex]);
}

void nngxBindDisplaybuffer(s32 buffer)
{
    s32 v = ((buffer & 0x1F) << 2) + (s32)data_0079CAB8;
    s32 v2 = field<s32>(v, 0xA4);
    if (v2 != 0) {
        while (field<s32>(v2, 0x0) != buffer) {
            v2 = field<s32>(v2, 0x18);
            if (v2 == 0) break;
        }
    }
    if (buffer != 0 && v2 == 0) {
        void* sAllocator2 = sAllocator;
        if (!sAllocator2) {
            v2 = 0;
        } else {
            v2 = ((s32 (*)(s32, s32, s32, s32))sAllocator2)(0x10000, 0x100, 0, 0x1C);
        }
        field<s32>(v2, 0x4) = 0;
        field<s32>(v2, 0x8) = 0;
        field<s32>(v2, 0xC) = 0;
        field<s32>(v2, 0x10) = 0;
        field<s32>(v2, 0x14) = 0;
        field<s32>(v2, 0x18) = 0;
        field<s32>(v2, 0x0) = buffer;
        s32 v4 = field<s32>(v, 0xA4);
        if (v4 == 0) {
            field<s32>(v, 0xA4) = v2;
        } else if ((u32)field<s32>(v4, 0x0) > (u32)buffer) {
            field<s32>(v2, 0x18) = v4;
            field<s32>(v, 0xA4) = v2;
        } else {
            s32 v5 = field<s32>(v4, 0x18);
            if (v5 != 0) {
                while ((u32)field<s32>(v5, 0x0) <= (u32)buffer) {
                    v4 = v5;
                    v5 = field<s32>(v5, 0x18);
                    if (v5 == 0) goto L3B;
                }
                field<s32>(v4, 0x18) = v2;
                field<s32>(v2, 0x18) = v5;
                if (v5 != 0) goto L3C;
            }
        L3B:;
            field<s32>(v4, 0x18) = v2;
        }
    }
L3C:;
    sBoundDisplaybuffers[sActiveDisplay] = (nngx::Displaybuffer*)v2;
}

// Display is 400 for the top screen, 401 for the bottom screen and 402 for the lower count of both.
s32 nngxCheckVSync(s32 display)
{
    s32 v = 0;
    s32 sUpperVBlankCount2 = sUpperVBlankCount;
    if (display != 0x400) {
        s32 sLowerVBlankCount2 = sLowerVBlankCount;
        if (display - 0x400 != 1) {
            if (display - 0x401 != 1) return v;
            if (sUpperVBlankCount2 == sLowerVBlankCount2) goto LF;
            if ((sUpperVBlankCount2 == 0x7FFFFFFE && sLowerVBlankCount2 == 0) || (sLowerVBlankCount2 == 0x7FFFFFFE && sUpperVBlankCount2 == 0)) return 0x7FFFFFFE;
            if (sLowerVBlankCount2 > sUpperVBlankCount2) goto LF;
        }
        return sLowerVBlankCount2;
    }
LF:;
    v = sUpperVBlankCount2;
    return v;
}

void nngxClearCmdlist()
{
    nngx::Cmdlist* sBoundCmdlist2 = sBoundCmdlist;
    if (sBoundCmdlist2 && (sBoundCmdlist2->mBuffer != 0 || sBoundCmdlist2->mRequests)) {
        __aeabi_memclr(sBoundCmdlist2->mRequests, sBoundCmdlist2->mNumRequests * 7 << 2);
        sBoundCmdlist2->mUsedSize = 0;
        sBoundCmdlist2->mSavedOffset = 0;
        sBoundCmdlist2->mNumRequests = 0;
        sBoundCmdlist2->mNumFinishedRequests = 0;
        sBoundCmdlist2->mSplitOffset = 0;
        sBoundCmdlist2->mNumStartedRequests = 0;
        sBoundCmdlist2->mLastJump = 0;
        sBoundCmdlist2->mSizeBeforeJump = 0;
        s32 buffer = sBoundCmdlist2->mBuffer;
        sCurrentCommand = (nngx::Command*)buffer;
        sCommandBufferEnd = (nngx::Command*)(buffer + sBoundCmdlist2->mBufferSize);
    }
}

// 600 is the address, 601 the format, 602 the width and 603 the height.
void nngxGetDisplaybufferParameteri(s32 name, s32* value)
{
    s32 address;
    nngx::Displaybuffer* sBoundDisplaybuffers2 = sBoundDisplaybuffers[sActiveDisplay];
    if (sBoundDisplaybuffers2) {
        if (name == 0x600) {
            address = sBoundDisplaybuffers2->mAddress;
        } else if (name - 0x600 == 1) {
            address = sBoundDisplaybuffers2->mFormat;
        } else if (name - 0x601 == 1) {
            address = sBoundDisplaybuffers2->mWidth;
        } else {
            if (name - 0x601 != 2) return;
            address = sBoundDisplaybuffers2->mHeight;
        }
        *value = address;
    }
}
