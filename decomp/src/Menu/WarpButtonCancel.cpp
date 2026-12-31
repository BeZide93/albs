#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/WarpBalloon.hpp"
#include "Menu/WarpButton.hpp"
#include "Menu/WarpPointScroll.hpp"
#include "Types.hpp"

void WarpButton::executeCancel()
{
    f32 x;
    TouchArea* touchArea = mTouchArea;
    if ((touchArea->mFlags & 8) == 0 || touchArea->mTouchFrames != 0) {
        if (!mAnim.isPlaying()) mStateMachine.change(cState_Wait);
        return;
    }
    mStateMachine.change(cState_Wait);
    mBalloon->requestIn();
    mBalloon->setPoint(mMessageFile, mMessageLabel, mPosition.x, mPosition.y);
    mBalloon->mWaitAnim.showFirstFrame();
    sMenuMgr->showWarpPoint(mMessageFile, mMessageLabel, cWarpPointScroll_None);
    mPriority = 0x64;
    mWindow->sortWidgets();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

// The button stays lit until the player warps or chooses another one.
void WarpButton::executeDecide()
{
    if (!mAnim.isPlaying()) mStateMachine.change(cState_Selected);
}
