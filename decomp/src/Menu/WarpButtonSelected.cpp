#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/WarpBalloon.hpp"
#include "Menu/WarpButton.hpp"
#include "Menu/WarpPointScroll.hpp"
#include "Types.hpp"

void WarpButton::executeSelected()
{
    f32 x;
    u16 flags;
    WarpBalloon* balloon;
    s32 frames = mFrames;
    mIsTouchCanceled = false;
    mFrames = frames + 1;
    if (frames + 1 == 0x3C) mBalloon->mWaitAnim.play(1.0f);
    TouchArea* touchArea = mTouchArea;
    if ((touchArea->mFlags & 8) == 0) {
        flags = mTouchArea->mFlags;
        if ((flags & 16) != 0) goto L29;
    } else if (touchArea->mTouchFrames != 0) {
        flags = mTouchArea->mFlags;
        if ((flags & 16) != 0) goto L29;
    } else {
        mPriority = 0x64;
        mWindow->sortWidgets();
        mAnim.mLayout = mLayout;
        mAnim.mIndex = 3;
        mAnim.mMode = 0;
        mAnim.play(1.0f);
        mIsTouched = true;
        flags = mTouchArea->mFlags;
        if ((flags & 16) != 0) goto L29;
    }
    if ((flags & 32) != 0 || ((flags & 8) == 0 && mIsTouched)) {
        mPriority = 0x69;
        mWindow->sortWidgets();
        mAnim.mLayout = mLayout;
        mAnim.mIndex = 3;
        mAnim.mMode = 2;
        mAnim.play(1.0f);
        mIsTouched = false;
        mIsTouchCanceled = true;
    }
    balloon = mBalloon;
    if ((u8)balloon->mState != 0 || (u8)balloon->mNextState != 0) return;
    balloon->mNextState = 1;
    mBalloon->setPoint(mMessageFile, mMessageLabel, mPosition.x, mPosition.y);
    mBalloon->mWaitAnim.showFirstFrame();
    return;
L29:;
    mStateMachine.change(cState_WarpDecide);
}

void WarpButton::enterKeyOn()
{
    f32 x;
    mIsSelected = true;
    mPriority = 0x64;
    mWindow->sortWidgets();
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 1;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
    sMenuMgr->showWarpPoint(mMessageFile, mMessageLabel, (WarpPointScroll)mScroll);
    mBalloon->requestIn();
    mBalloon->setPoint(mMessageFile, mMessageLabel, mPosition.x, mPosition.y);
    mBalloon->mWaitAnim.showFirstFrame();
}

void WarpButton::enterCancel()
{
    mIsSelected = false;
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 7;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
    mPriority = 0x78;
    mWindow->sortWidgets();
    mBalloon->requestClose();
}

void WarpButton::enterDecide()
{
    mIsSelected = true;
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 2;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void WarpButton::executeWarpDecide()
{
    s32 frames = mFrames + 1;
    mFrames = frames;
    if (frames != 0x3C) return;
    mBalloon->mWaitAnim.play(1.0f);
}

void WarpButton::enterSelected()
{
    mPriority = 0x69;
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 2;
    mAnim.mMode = 0;
    mAnim.showLastFrame();
    mFrames = 0;
    mIsTouched = false;
    mIsTouchCanceled = false;
}

void WarpButton::enterWarpDecide()
{
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 6;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
    mShineAnim.play(1.0f);
    sMenuMgr->decideWarpPoint();
}
