#include "Scene/CaptureFader.hpp"

#include "Gfx/MosaicCapture.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/WorldCapture.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

// Both eyes: turns the captured lines into the picture in blocks that is drawn.
void WorldCapture::convertAll()
{
    CaptureTexture* textures[3];
    textures[0] = mTextures[0];
    textures[1] = mTextures[2];
    convertTextures((CaptureTexture**)textures);
}

void CaptureFader::updateFade()
{
    mCapture->update();
}

void CaptureFader::convertCapture()
{
    WorldCapture* capture = mCapture;
    if ((u8)capture->mStateMachine.mState != 2) return;
    capture->convertAll();
}

void CaptureFader::loadResources(sead::Heap* heap)
{

}

void CaptureFader::onFadeChange(s32* change)
{
    s32 previousHeap;
    if (*change == 2) {
        WorldCapture* capture = mCapture;
        sead::ExpHeap* expHeap = capture->start(mTiming, mCaptureKind, mAllocatesTextures);
        if (!expHeap) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(expHeap);
        }
        loadResources(expHeap);
        mCapture->adjustHeap();
        sead::Heap* heap = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap);
    }
}

void CaptureFader::startFade()
{
    setFadeFrames(0xA, 1, 0x1E);
}

void CaptureFader::drawFade(FaderDrawInfo* info)
{
    s32 color[5];
    u8 screen = info->mScreen;
    f32 doubleRate = mRate * 2.0f;
    f32 alpha = 1.0f;
    if (doubleRate < alpha) alpha = doubleRate;
    if (screen == 2) {
        RenderViewport* viewport = info->mViewport;
        ((sead::Color4f*)color)->r = 0.0f;
        ((sead::Color4f*)color)->g = 0.0f;
        ((sead::Color4f*)color)->b = 0.0f;
        ((sead::Color4f*)color)->a = alpha;
        drawFill(viewport, ((sead::Color4f*)color));
    } else if (mFrame != 0) {
        WorldCapture* capture = mCapture;
        if ((u8)capture->mStateMachine.mState == 2) {
            if (mFadeState != 3) alpha = 1.0f;
            capture->draw(screen == 0 ? 1 : 0, alpha);
        }
    }
}

CaptureFader::~CaptureFader()
{

}
