#include "Gfx/Graphics.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/OrthoCamera.hpp"
#include "Gfx/OrthoProjection.hpp"
#include "Gfx/PrimitiveRendererDestructor.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/TaskRender.hpp"
#include "Gfx/WorldCapture.hpp"
#include "Heap/Heap.hpp"
#include "Layout/CaptureWindow.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutAnimFrame.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutDrawer.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void FaderMgr::setupDraw(RenderViewport* viewport)
{
    sead::PrimitiveRenderer* sPrimitiveRenderer2 = sPrimitiveRenderer;
    sPrimitiveRenderer2->setViewport(viewport);
    sead::OrthoProjection orthoProjection(viewport, 0.0f, 1.0f);
    sPrimitiveRenderer2->setProjection(orthoProjection);
    sead::OrthoCamera orthoCamera(&orthoProjection);
    sPrimitiveRenderer2->setCamera(orthoCamera);
    sPrimitiveRenderer2->setModelMatrix(&sIdentityMatrix);
    sead::Graphics* sGraphics2 = sGraphics;
    sGraphics2->setDepthTestEnableImpl(false);
    sGraphics2->setDepthWriteEnableImpl(true);
    sead::Graphics* sGraphics3 = sGraphics;
    sGraphics3->setBlendEnableImpl(true);
}

void CaptureWindow::updateLayout()
{

}

bool CaptureWindow::isInDone()
{
    return mFlags << 0x1D >= 0 ? 1 : 0;
}

void CaptureWindow::drawPicture(bool isLeftEye)
{
    if ((u8)mCapture->mStateMachine.mState != 2 || (mFlags & 4) != 0) return;
    sFaderMgr->setupDraw(sTaskRender->mViewport);
    mCapture->draw(isLeftEye, mAlpha);
}

void CaptureWindow::startIn()
{
    if (!mFreesCaptureHeap) mCapture->mFreesCaptureHeap = false;
    WorldCapture* capture = mCapture;
    capture->start(0, 0, true);
    sead::Heap* heap = mCapture->mHeap;
    heap->adjust();
    mFrameNum = 1;
    mFrameStep = 1.0f;
    mFrame = 0;
    mAlpha = 1.0f;
    mShownNum = 0;
    mFlags |= 4;
}

bool CaptureWindow::isOutDone()
{
    s32 v;
    s32 frame = mFrame;
    s32 frameNum = mFrameNum;
    if ((u32)frame >= (u32)frameNum) {
        v = 1;
    } else {
        s32 v2 = frameNum;
        s32 v3 = 0;
        if (v2 != v3) {
            v2 = frame + 1;
            v3 = 0;
        }
        mFrame = frame + 1;
        mAlpha = 1.0f - (v2 == v3 ? 0.0f : ((u32)frameNum <= (u32)(frame + 1) ? 1.0f : (f32)(u32)(frame + 1) * mFrameStep));
        v = 0;
    }
    return v;
}

void CaptureWindow::startOut()
{
    mFrameNum = 0xF;
    mFrameStep = 0.06666667f;
    mFrame = 0;
    sTaskRender->setWorldHidden(false, true);
}

void LayoutMgr::startFrame()
{
    mCaptureWindow->startFrame();
}

void CaptureWindow::startFrame()
{
    if ((u8)mCapture->mStateMachine.mState == 2 && mShownNum == 0) {
        sTaskRender->setWorldHidden(true, false);
        mFlags &= ~4;
        mShownNum++;
    }
}

void CaptureWindow::draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo)
{

}

void CaptureWindow::update()
{
    Widget::update();
    WorldCapture* capture = mCapture;
    capture->mStateMachine.execute();
}

void CaptureWindow::onHidden()
{
    mFreesCaptureHeap = true;
    InOutWidget::onHidden();
    mCapture->mStateMachine.change(WorldCapture::cState_Sleep);
}

CaptureWindow::CaptureWindow()
    : LayoutWindow(0)
{
    mCapture = new WorldCapture();
    mFrame = 0;
    mFrameNum = 0;
    mFrameStep = 1.0f;
    mAlpha = 1.0f;
    mFreesCaptureHeap = true;
    mPriority = 0;
    mFlags |= 4;
}
