#include "Gfx/CaptureRequest.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MosaicCapture.hpp"
#include "Gfx/TaskRender.hpp"
#include "Gfx/WorldCapture.hpp"
#include "Heap/AllocateAligned.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/NngxClearCmdlist.hpp"
#include "Library/NngxRequests.hpp"
#include "Library/NngxRequestsSize.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void WorldCapture::executeReady()
{

}

void WorldCapture::executeSleep()
{

}

void WorldCapture::executeCapture()
{
    if (!mIsCaptured) {
        mStateMachine.mTimer = 0;
        return;
    }
    if ((s32)mStateMachine.mTimer < 1) return;
    mStateMachine.change(cState_Ready);
}

sead::ExpHeap* WorldCapture::start(s32 timing, u8 kind, bool allocates)
{
    sead::Heap* previousHeap;
    bool freesCaptureHeap = mFreesCaptureHeap;
    mKind = kind;
    if (freesCaptureHeap) {
        sead::Heap* captureHeap = sTaskRender->mCaptureHeap;
        captureHeap->freeAll();
    }
    mFreesCaptureHeap = true;
    sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(0, sead::SafeString("CaptureReal"), sTaskRender->mCaptureHeap, 1, false);
    mHeap = expHeap;
    if (!expHeap) {
        previousHeap = (sead::Heap*)1;
    } else {
        previousHeap = sHeapMgr->setCurrentHeap(expHeap);
    }
    s32 width = 0x100;
    s32 height = 0x200;
    if (kind == 2) {
        width = 128;
        height = 0x100;
    }
    if (allocates) {
        for (s32 i = 0; i < 2; i++) {
            CaptureTexture** p = &mTextures[i * 2];
            void* texture = operator new(0xC);
            if (texture) {
                field<s32>(texture, 0x0) = 0;
                field<s32>(texture, 0x4) = 0;
                field<s32>(texture, 0x8) = 0;
            }
            s32 v8 = width;
            s32 v9 = 0;
            if (v8 > v9) {
                v8 = height;
                v9 = 0;
            }
            *p = (CaptureTexture*)texture;
            if (v8 > v9) {
                s32 v10 = width;
                s32 v11 = height;
                void* pixels = operator new[](width * height << 1, NULL, 128);
                if (pixels) {
                    field<s32>(texture, 0x0) = v10;
                    field<s32>(texture, 0x4) = v11;
                    field<s32>(texture, 0x8) = (s32)pixels;
                }
            }
            if (kind != 0) {
                void* p4 = operator new(0xC);
                if (p4) {
                    field<s32>(p4, 0x0) = 0;
                    field<s32>(p4, 0x4) = 0;
                    field<s32>(p4, 0x8) = 0;
                }
                s32 v14 = width;
                s32 v15 = 0;
                void* blockTexture = p4;
                p[1] = (CaptureTexture*)p4;
                if (v14 > v15) {
                    p4 = (void*)height;
                    v14 = height;
                    v15 = 0;
                }
                if (v14 > v15) {
                    void* p6 = p4;
                    s32 v16 = width;
                    void* blockPixels = operator new[](width * (s32)p6 << 1, NULL, 128);
                    if (blockPixels) {
                        field<s32>(blockTexture, 0x8) = (s32)blockPixels;
                        field<s32>(blockTexture, 0x4) = (s32)p6;
                        field<s32>(blockTexture, 0x0) = v16;
                    }
                }
            }
        }
    }
    request(timing, kind);
    sead::Heap* heap2 = previousHeap;
    sead::Heap* heap3 = mHeap;
    if ((u32)(s32)heap2 != (u32)1) sHeapMgr->setCurrentHeap(heap2);
    return (sead::ExpHeap*)heap3;
}

void WorldCapture::enterReady()
{

}

void WorldCapture::enterSleep()
{

}

void WorldCapture::request(s32 timing, u8 kind)
{
    s32 r12;
    f32 x0;
    f32 address;
    f32 address2;
    mKind = kind;
    mIsCaptured = false;
    CaptureTexture* textures = mTextures[0];
    s32 size = (u16)(0 | textures->mWidth) | textures->mHeight << 16;
    s32 flags = 0 & 0xFF00 | (((u8)timing | r12 & ~0xFF) & ~0xFF0000 | (kind != 0 ? 1 : 0) << 16 & 0xFF0000) & ~0xFF00;
    if (kind != 1) {
        address = flt((s32)textures->mPixels);
    } else {
        x0 = flt((s32)textures->mPixels);
        address = flt((s32)mTextures[1]->mPixels);
    }
    TaskRender* sTaskRender2 = sTaskRender;
    s32 captureNum = sTaskRender2->mCaptureNum;
    s32 captureNumMax = sTaskRender2->mCaptureNumMax;
    if (captureNum < captureNumMax) {
        sTaskRender2->mCaptureNum = captureNum + 1;
        CaptureRequest* captures = sTaskRender2->mCaptures;
        s32 index = captureNum + sTaskRender2->mCaptureHead;
        if (index >= captureNumMax) index -= captureNumMax;
        CaptureRequest* captureRequest = &captures[index];
        (f32&)captureRequest->mAddress = address;
        (f32&)captureRequest->mConvertedAddress = x0;
        field<s32>(captureRequest, 0x8) = size;
        field<s32>(captureRequest, 0xC) = flags;
        captureRequest->mIsDone = (u8*)&mIsCaptured;
    }
    if (kind != 1) {
        address2 = flt((s32)mTextures[2]->mPixels);
    } else {
        address2 = flt((s32)mTextures[3]->mPixels);
        x0 = flt((s32)mTextures[2]->mPixels);
    }
    TaskRender* sTaskRender3 = sTaskRender;
    s32 captureNum2 = sTaskRender3->mCaptureNum;
    s32 captureNumMax2 = sTaskRender3->mCaptureNumMax;
    if (captureNum2 < captureNumMax2) {
        sTaskRender3->mCaptureNum = captureNum2 + 1;
        CaptureRequest* captures2 = sTaskRender3->mCaptures;
        s32 index2 = captureNum2 + sTaskRender3->mCaptureHead;
        if (index2 >= captureNumMax2) index2 -= captureNumMax2;
        CaptureRequest* captureRequest2 = &captures2[index2];
        (f32&)captureRequest2->mAddress = address2;
        (f32&)captureRequest2->mConvertedAddress = x0;
        field<s32>(captureRequest2, 0x8) = size;
        field<s32>(captureRequest2, 0xC) = flags & ~0xFF00 | 0x100 & 0xFF00;
        captureRequest2->mIsDone = (u8*)&mIsCaptured;
    }
    mStateMachine.change(cState_Capture);
}

WorldCapture::WorldCapture()
{
    mHeap = NULL;
    mStateMachine.mOwner = NULL;
    mFreesCaptureHeap = true;
    s32 v = nngx::getRequestsSize(4);
    void* p = allocateAligned(128, 16);
    nngx::initializeCmdlist(&mCmdlist, 128, (s32)p, 4, (nngx::Request*)allocateAligned(v, 16));
    nngx::clearCmdlist(&mCmdlist);
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Sleep, "cState_Sleep", &WorldCapture::enterSleep, &WorldCapture::executeSleep, NULL);
    mStateMachine.registerState(cState_Capture, "cState_Capture", NULL, &WorldCapture::executeCapture, NULL);
    mStateMachine.registerState(cState_Ready, "cState_Ready", &WorldCapture::enterReady, &WorldCapture::executeReady, NULL);
    mStateMachine.change(cState_Sleep);
}
