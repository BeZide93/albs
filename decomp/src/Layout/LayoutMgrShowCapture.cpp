#include "Gfx/Matrix44f.hpp"
#include "Layout/CaptureWindow.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Types.hpp"

void LayoutMgr::showCapture(bool a1)
{
    CaptureWindow* captureWindow = mCaptureWindow;
    if ((u8)captureWindow->mState == 0 && (u8)captureWindow->mNextState == 0) {
        if (!a1) captureWindow->mFreesCaptureHeap = false;
        mCaptureWindow->mNextState = 1;
    }
}
