#include "System/TripleBufferFramework.hpp"

#include "Gfx/Graphics.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/CmdlistParameter.hpp"
#include "Library/GxDisplay.hpp"
#include "Library/NngxMemoryFill.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "System/GameFrameworkCtr.hpp"
#include "System/Thread.hpp"
#include "System/TickTimeDiffToNow.hpp"
#include "Types.hpp"

extern sead::GameFrameworkCtrTriple* sGameFrameworkCtrTriple;

sead::GameFrameworkCtrTriple::GameFrameworkCtrTriple(s32 a1)
    : sead::GameFrameworkCtr(a1)
{
    mCmdlistIndex = 0;
    mFrameNum = 0;
    unk158 = 0;
    sGameFrameworkCtrTriple = this;
}

void sead::GameFrameworkCtrTriple::procFrame()
{
    sead::TickSpan tickSpan;
    s32 v14;
    sGraphics->lockDrawContext();
    nngxBindCmdlist(mCmdlists[mCmdlistIndex]);
    procCalc();
    procDraw();
    swapDisplayBuffers();
    sGraphics->unlockDrawContext();
    if (unk158 != 0) unk158 = 0;
    getTimeSince(&tickSpan, &mFrameStartTick);
    copy<2>(&mFrameTime, &tickSpan);
    s32 v13 = svc<0x28, 0x0>(v14);
    field<s32>(this, 0xB0) = v13;
    field<s32>(this, 0xB4) = v14;
    waitForVSync();
    sGraphics->lockDrawContext();
    if (unk158 == 0) unk158 = 1;
    nngxBindCmdlist(mCmdlists[mCmdlistIndex]);
    nngxRunCmdlist();
    s32 v23 = 1 - mCmdlistIndex;
    mCmdlistIndex = v23;
    nngxBindCmdlist(mCmdlists[v23]);
    s32 v26 = mDisplayBufferIndex + 1;
    s32 v27 = (s32)(((s64)0x55555556 * v26) >> 32);
    s32 v28 = v27 - (v27 >> 0x1F);
    mDisplayBufferIndex = v26 + (v28 - (v28 << 2));
    sGraphics->unlockDrawContext();
    if (mDisplayState == 1 && mFrameNum == 2) {
        nngxStartLcdDisplay();
        mDisplayState = 2;
    }
    s32 frameNum = mFrameNum;
    if (frameNum <= 2) mFrameNum = frameNum + 1;
}

void sead::GameFrameworkCtrTriple::copyBottomToDisplay()
{
    sead::copyToDisplayBuffer(mBottomTripleBuffers[mDisplayBufferIndex], &mRenderBuffer, mBottomX, mBottomY, 0x500, false);
}

void sead::GameFrameworkCtrTriple::copyTopToDisplay()
{
    sead::copyToDisplayBuffer(mTopTripleBuffers[mDisplayBufferIndex], &mRenderBuffer, mTopX, mTopY, 0x500, false);
}

// Waits until the graphics chip is done with the frame before, and shows that one next.
void sead::GameFrameworkCtrTriple::swapDisplayBuffers()
{
    s32 b10;
    if (mFrameNum <= 0) return;
    nngxBindCmdlist(mCmdlists[mCmdlistIndex * -1 + 1]);
    nngxGetCmdlistParameteri(cCmdlistParameter_IsRunning, &b10);
    if (b10 != 0) nngxWaitCmdlistDone();
    nngxStopCmdlist();
    nngxClearCmdlist();
    s32 v11 = mDisplayBufferIndex + 2;
    s32 v12 = (s32)(((s64)0x55555556 * v11) >> 32);
    s32 v13 = v12 - (v12 >> 0x1F);
    nngxActiveDisplay(cGxDisplay_Upper);
    s32 v16 = (s32)((u8*)this + -v13 * 12 + v11 * 4);
    nngxBindDisplaybuffer(field<s32>(v16, 0x130));
    nngxActiveDisplay(cGxDisplay_Lower);
    nngxBindDisplaybuffer(field<s32>(v16, 0x13C));
    nngxBindCmdlist(mCmdlists[mCmdlistIndex]);
}

// Waits until the frame has lasted as many vertical blanks as it should.
void sead::GameFrameworkCtrTriple::waitForVSync()
{
    s32 vSyncCount;
    s32 v30;
    s32 v = (s32&)sTicksPerSecond;
    s32 v2 = data_0071545C * 0xA + (v * 0 + (s32)(((s64)((u64)(u32)0xA * (u32)v)) >> 32));
    s32 v3 = (s32)((s64)((u64)(u32)0xA * (u32)v));
    if (mFrameNum <= 0) {
        s32 firstVSyncCount = nngxCheckVSync(0x402);
        s32 lastVSyncCount = mLastVSyncCount;
        s32 elapsedVSyncs2 = lastVSyncCount > firstVSyncCount ? 0x7FFFFFFE - lastVSyncCount + firstVSyncCount : firstVSyncCount - lastVSyncCount;
        while ((u32)mVSyncsPerFrame > (u32)elapsedVSyncs2) {
            sead::Graphics* sGraphics2 = sGraphics;
            sGraphics2->waitForVBlankImpl();
            elapsedVSyncs2++;
        }
        mLastVSyncCount = nngxCheckVSync(0x402);
    } else {
        for (;;) {
            vSyncCount = nngxCheckVSync(0x402);
            s32 lastVSyncCount2 = mLastVSyncCount;
            s32 vSyncsPerFrame = mVSyncsPerFrame;
            s32 elapsedVSyncs = lastVSyncCount2 > vSyncCount ? 0x7FFFFFFE - lastVSyncCount2 + vSyncCount : vSyncCount - lastVSyncCount2;
            if ((u32)vSyncsPerFrame <= (u32)elapsedVSyncs) break;
            if (vSyncsPerFrame != elapsedVSyncs + 1) {
                sead::Thread::sleep((s32)(join(v3, v2) / join(0x3E8, 0)), (s32)((join(v3, v2) / join(0x3E8, 0)) >> 32));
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
    }
    s32 v29 = svc<0x28, 0x0>(v30);
    field<s32>(this, 0xB8) = v29;
    field<s32>(this, 0xBC) = v30;
}

// The graphics library calls this when it has run a command list.
void onCmdlistDone(s32 a0)
{
    sead::GameFrameworkCtrTriple* sGameFrameworkCtrTriple2 = sGameFrameworkCtrTriple;
    sGameFrameworkCtrTriple2->onCmdlistDone(a0);
}

void sead::GameFrameworkCtrTriple::onCmdlistDone(s32 a0)
{
    s32 v2;
    s32 v = svc<0x28, 0x0>(v2);
    field<s32>(this, 0x150) = v;
    field<s32>(this, 0x154) = v2;
}

void sead::GameFrameworkCtrTriple::mainLoop()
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
    for (;;) {
        procFrame();
    }
}
