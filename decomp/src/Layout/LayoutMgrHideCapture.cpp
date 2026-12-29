#include "Gfx/Matrix44f.hpp"
#include "Layout/CaptureWindow.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Types.hpp"

void LayoutMgr::hideCapture()
{
    CaptureWindow* captureWindow = mCaptureWindow;
    if ((u8)captureWindow->mState != 3 || (u8)captureWindow->mNextState != 3) return;
    captureWindow->requestOut();
}
