#include "System/GameFrameworkCtrStereo.hpp"

#include "Gfx/FrameBuffer.hpp"
#include "Heap/Heap.hpp"
#include "Library/CmdlistParameter.hpp"
#include "Library/GxDisplay.hpp"
#include "Library/NngxMemoryFill.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "System/GameFrameworkCtr.hpp"
#include "System/Heap.hpp"
#include "System/MethodTreeMgr.hpp"
#include "System/MethodTreeMgrCtr.hpp"
#include "System/MethodTreeMgrCtrStereo.hpp"
#include "System/TripleBufferFramework.hpp"
#include "Types.hpp"

sead::GameFrameworkCtrStereo::GameFrameworkCtrStereo(s32 a1)
    : sead::GameFrameworkCtrTriple(a1)
{

}

void sead::GameFrameworkCtrStereo::swapDisplayBuffers()
{
    s32 isRunning;
    if (mFrameNum <= 0) return;
    nngxBindCmdlist(mCmdlists[mCmdlistIndex * -1 + 1]);
    nngxGetCmdlistParameteri(cCmdlistParameter_IsRunning, &isRunning);
    if (isRunning != 0) nngxWaitCmdlistDone();
    nngxStopCmdlist();
    nngxClearCmdlist();
    s32 nextIndex = mDisplayBufferIndex + 2;
    s32 v12 = (s32)(((s64)0x55555556 * nextIndex) >> 32);
    s32 wrapNum = v12 - (v12 >> 0x1F);
    nngxActiveDisplay(cGxDisplay_Upper);
    s32 displayBuffers = (s32)((u8*)this + -wrapNum * 12 + nextIndex * 4);
    nngxBindDisplaybuffer(field<s32>(displayBuffers, 0x130));
    nngxActiveDisplay(cGxDisplay_UpperRight);
    nngxBindDisplaybuffer(field<s32>(displayBuffers, 0x15C));
    nngxActiveDisplay(cGxDisplay_Lower);
    nngxBindDisplaybuffer(field<s32>(displayBuffers, 0x13C));
    nngxBindCmdlist(mCmdlists[mCmdlistIndex]);
}

void sead::GameFrameworkCtrStereo::copyLeftToDisplay()
{
    copyTopToDisplay();
}

void sead::GameFrameworkCtrStereo::copyRightToDisplay()
{
    sead::copyToDisplayBuffer(mTopRightDisplayBuffers[mDisplayBufferIndex], &mRenderBuffer, mTopX, mTopY, 0x500, false);
}

sead::MethodTreeMgr* sead::GameFrameworkCtrStereo::createMethodTreeMgr(sead::Heap* heap)
{
    return new (heap, 4) sead::MethodTreeMgrCtrStereo();
}

void sead::GameFrameworkCtrStereo::procDraw()
{
    sead::MethodTreeMgr* methodTreeMgr = mMethodTreeMgr;
    sead::MethodTreeMgrCtrStereo* methodTreeMgrCtrStereo = sead::DynamicCast<sead::MethodTreeMgrCtrStereo>(methodTreeMgr);
    mTopFrameBuffer->bind();
    clearFrameBuffer(0xC);
    sead::MethodTreeMgrCtr::callDrawTop(methodTreeMgrCtrStereo);
    copyLeftToDisplay();
    mTopFrameBuffer->bind();
    clearFrameBuffer(0xF);
    methodTreeMgrCtrStereo->drawRight();
    copyRightToDisplay();
    mBottomFrameBuffer->bind();
    clearFrameBuffer(9);
    methodTreeMgrCtrStereo->drawBottom();
    copyBottomToDisplay();
    mTopFrameBuffer->bind();
}

sead::FrameBuffer* sead::GameFrameworkCtrStereo::getMethodFrameBuffer(s32 methodType)
{
    if ((u32)(methodType - 0xB) <= 5) return mTopFrameBuffer;
    return sead::GameFrameworkCtr::getMethodFrameBuffer(methodType);
}
