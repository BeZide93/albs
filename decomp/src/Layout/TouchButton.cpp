#include "Layout/TouchButtonParts.hpp"

#include "Input/ControllerBase.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/PaneTraverse.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButton.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void TouchButton::startIn()
{
    mStateMachine.change(mStateMachine.mState);
    InOutWidget::startIn();
}

void TouchButton::startOut()
{
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    mIsDecideStarted = false;
    mIsDecided = false;
    InOutWidget::startOut();
}

void TouchButton::updateWait()
{
    mIsDecideStarted = false;
    mIsDecided = false;
    mStateMachine.execute();
}

bool TouchButton::isAnimPlaying()
{
    return false;
}

void TouchButton::playPush()
{

}

void TouchButton::playCancel()
{

}

void TouchButton::playDecide()
{

}

void TouchButton::showIdle()
{

}

void TouchButton::enterInvalid()
{
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    mIsPopInside = false;
    showInvalid();
}

void TouchButton::showInvalid()
{

}

void TouchButton::onHidden()
{
    mTouchArea->reset();
    mIsPopInside = false;
    mIsDecideStarted = false;
    mIsDecided = false;
    InOutWidget::onHidden();
}

void TouchButton::executeIdle()
{
    if (!isAnimPlaying()) {
        TouchArea* touchArea = mTouchArea;
        if ((touchArea->mFlags & 8) == 0) {
            if ((mTouchArea->mFlags & 4) == 0) return;
        } else if (touchArea->mTouchFrames != 0) {
            if ((mTouchArea->mFlags & 4) == 0) return;
        } else {
            mStateMachine.change(cState_Push);
            if ((mTouchArea->mFlags & 4) == 0) return;
        }
        mIsDecideStarted = true;
        mIsDecided = true;
        playOwnSE("SE_S_DECIDE", NULL, 0);
    }
}

void TouchButton::executePush()
{
    u16 flags = mTouchArea->mFlags;
    if ((flags & 16) != 0 || (flags & 4) != 0) mIsPopInside = true;
    if (!isAnimPlaying() && (mIsPopInside || (mTouchArea->mFlags & 8) == 0)) mStateMachine.change(cState_Pop);
}

TouchButton::TouchButton()
{
    mStateMachine.mOwner = NULL;
    mIsTouchEnabled = true;
    mIsPopInside = false;
    mIsDecideStarted = false;
    mIsDecided = false;
    mTouchArea = new TouchArea();
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &TouchButton::enterIdle, &TouchButton::executeIdle, NULL);
    mStateMachine.registerState(cState_Push, "cState_Push", &TouchButton::enterPush, &TouchButton::executePush, NULL);
    mStateMachine.registerState(cState_Pop, "cState_Pop", &TouchButton::enterPop, &TouchButton::executePop, NULL);
    mStateMachine.registerState(cState_Invalid, "cState_Invalid", &TouchButton::enterInvalid, &TouchButton::executeInvalid, NULL);
    mStateMachine.change(cState_Idle);
}

void TouchButton::connectTouchArea()
{
    mTouchArea->connect(this, mLayout);
}

void TouchArea::connect(LayoutWidget* widget, AnimLayout* layout)
{
    mWidget = widget;
    if (!layout) return;
    nw::lyt::Pane* pane = getNextPane(layout->mLayout->mRootPane);
    if (pane) {
        for (;;) {
            if (pane) {
                s32 typeInfo = pane->getRuntimeTypeInfo();
                while ((u32)typeInfo != (u32)(s32)&sBoundingTypeInfo) {
                    typeInfo = field<s32>(typeInfo, 0x0);
                    if (typeInfo == 0) goto L1C;
                }
                if (pane && !mPane) break;
            }
        L1C:;
            pane = getNextPane(pane);
            if (!pane) return;
        }
        mPane = pane;
        mFlags |= 64;
    }
}

bool TouchArea::updateButtons(sead::ControllerBase* pad)
{
    s32 newFlags = mFlags & ~0x84;
    mFlags = newFlags;
    s32 buttons = mButtons;
    if (buttons != 0) {
        mFlags = (s32)(buttons & pad->mPadHold) == 0 ? newFlags & ~128 : newFlags | 128;
        u16 flags = mFlags;
        s32 buttons2 = mButtons;
        if ((flags & 0x100) == 0) {
            if ((s32)(pad->mPadTrig & buttons2) == 0) return false;
        } else if ((s32)((pad->mPadRepeat | pad->mPadTrig) & buttons2) == 0) {
            return false;
        }
        mFlags = flags | 128;
        if (((flags | 128) & 2) != 0) {
            mFlags = flags | 0x84;
            return true;
        }
    }
    return false;
}

bool TouchArea::updateShortcutButtons(sead::ControllerBase* pad)
{
    s32 newFlags = mFlags & ~0x84;
    mFlags = newFlags;
    s32 shortcutButtons = mShortcutButtons;
    if (shortcutButtons != 0) {
        mFlags = (s32)(shortcutButtons & pad->mPadHold) == 0 ? newFlags & ~128 : newFlags | 128;
        u16 flags = mFlags;
        s32 shortcutButtons2 = mShortcutButtons;
        if ((flags & 0x100) == 0) {
            if ((s32)(pad->mPadTrig & shortcutButtons2) == 0) return false;
        } else if ((s32)((pad->mPadRepeat | pad->mPadTrig) & shortcutButtons2) == 0) {
            return false;
        }
        mFlags = flags | 0x84;
        return true;
    }
    return false;
}

TouchArea::TouchArea()
{
    mWidget = NULL;
    mPane = NULL;
    mTouchFrames = 0;
    mButtons = 0;
    mShortcutButtons = 0;
    mPriority = 0xFF;
    mFlags = 0;
    unk18 = 0;
    unk1C = 0;
}

bool TouchButton::isTouchEnabled()
{
    return mIsTouchEnabled;
}
