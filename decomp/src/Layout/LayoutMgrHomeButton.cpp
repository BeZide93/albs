#include "Layout/LayoutMgrHomeButton.hpp"

#include "Gfx/Matrix44f.hpp"
#include "Layout/CaptureWindow.hpp"
#include "Layout/HomeButtonIcon.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Types.hpp"

bool LayoutMgr::isHomeButtonIconShown()
{
    HomeButtonIcon* homeButtonIcon = mHomeButtonIcon;
    if (homeButtonIcon) homeButtonIcon = (HomeButtonIcon*)(((u8)homeButtonIcon->mState != 0 || (u8)homeButtonIcon->mNextState != 0 ? 0 : 1) ^ 1);
    return (s32)homeButtonIcon;
}

bool LayoutMgr::isCaptureHidden()
{
    CaptureWindow* captureWindow = mCaptureWindow;
    return (u8)captureWindow->mState != 0 || (u8)captureWindow->mNextState != 0 ? 0 : 1;
}
