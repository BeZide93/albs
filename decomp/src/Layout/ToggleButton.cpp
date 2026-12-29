#include "Layout/ToggleButton.hpp"

#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/PinSticked.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void ToggleButton::updateWait()
{
    mIsToggled = false;
    mStateMachine.execute();
}

void ToggleButton::startIn()
{
    mStateMachine.change(mStateMachine.mState);
    InOutWidget::startIn();
}

void ToggleButton::startOut()
{
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    mIsToggled = false;
    InOutWidget::startOut();
}

void ToggleButton::turnOff(bool isEnabled)
{
    mTouchArea->reset();
    if (isEnabled) mIsEnabled = true;
    mIsOn = false;
    mStateMachine.change(cState_Idle);
}

void ToggleButton::showOn()
{

}

void ToggleButton::enterPop()
{
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    bool isOn = mIsOn;
    if (!mIsDecided) {
        if (!isOn) {
            playReleaseOff();
            return;
        }
        playReleaseOn();
        return;
    }
    if (!isOn) {
        playTurnOn();
    } else {
        playTurnOff();
    }
    mIsToggled = true;
}

void ToggleButton::executeInvalid()
{

}

void ToggleButton::showOff()
{

}

void ToggleButton::enterIdle()
{
    if (mIsEnabled) {
        TouchArea* touchArea = mTouchArea;
        touchArea->mFlags |= 64;
    }
    bool isOn = mIsOn;
    mIsDecided = false;
    if (!isOn) {
        showOff();
        return;
    }
    showOn();
}

void ToggleButton::enterPush()
{
    if (!mIsOn) {
        playPushOff();
        return;
    }
    playPushOn();
}

bool ToggleButton::isAnimPlaying()
{
    return false;
}

void ToggleButton::playReleaseOn()
{

}

void ToggleButton::playPushOn()
{

}

void ToggleButton::playReleaseOff()
{

}

void ToggleButton::playTurnOn()
{

}

void ToggleButton::enterInvalid()
{
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    mIsDecided = false;
    showInvalid();
}

void ToggleButton::showInvalid()
{

}

void ToggleButton::playPushOff()
{

}

void ToggleButton::playTurnOff()
{

}

void ToggleButton::executePop()
{
    bool isPlaying = isAnimPlaying();
    if (!isPlaying) {
        if (mIsDecided) mIsOn = mIsOn ? 0 : 1;
        mStateMachine.change(cState_Idle);
    }
}

void ToggleButton::onHidden()
{
    mTouchArea->reset();
    mIsOn = false;
    mIsDecided = false;
    mIsToggled = false;
    InOutWidget::onHidden();
}

void ToggleButton::executeIdle()
{
    if (!isAnimPlaying()) {
        TouchArea* touchArea = mTouchArea;
        if ((touchArea->mFlags & 8) != 0 && touchArea->mTouchFrames == 0) mStateMachine.change(cState_Push);
    }
}

void ToggleButton::executePush()
{
    if ((mTouchArea->mFlags & 16) != 0) mIsDecided = true;
    if (!isAnimPlaying() && (mIsDecided || (mTouchArea->mFlags & 8) == 0)) mStateMachine.change(cState_Pop);
}

ToggleButton::ToggleButton()
{
    mStateMachine.mOwner = NULL;
    mIsEnabled = true;
    mIsOn = false;
    mIsDecided = false;
    mIsToggled = false;
    mTouchArea = new TouchArea();
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &ToggleButton::enterIdle, &ToggleButton::executeIdle, NULL);
    mStateMachine.registerState(cState_Push, "cState_Push", &ToggleButton::enterPush, &ToggleButton::executePush, NULL);
    mStateMachine.registerState(cState_Pop, "cState_Pop", &ToggleButton::enterPop, &ToggleButton::executePop, NULL);
    mStateMachine.registerState(cState_Invalid, "cState_Invalid", &ToggleButton::enterInvalid, &ToggleButton::executeInvalid, NULL);
    mStateMachine.change(cState_Idle);
}

bool TouchArea::updateTouch(bool isTouched, bool isTouchStarted, sead::Vector2f* position)
{
    s32 newFlags;
    u16* p;
    s32 oldFlags = mFlags & ~0x30;
    mFlags = oldFlags;
    LayoutWidget* widget = mWidget;
    if (!widget || (u8)widget->mState != 3 || (u8)widget->mNextState != 3) {
        mTouchFrames = 0;
        mFlags = oldFlags & ~8;
        return false;
    }
    if ((oldFlags & 64) != 0) {
        nw::lyt::Pane* pane = mPane;
        if (pane) {
            if (!isTouched) {
                if ((oldFlags & 8) != 0) mFlags = oldFlags | 16;
                mTouchFrames = 0;
                mFlags &= ~8;
            } else {
                bool isHit = pane->isHit(position);
                u16 flags = mFlags;
                if (!isHit) {
                    if ((flags & 8) != 0) mFlags = flags | 32;
                    mTouchFrames = 0;
                    p = &mFlags;
                    newFlags = mFlags & ~8;
                } else {
                    if ((flags & 8) != 0) {
                        mTouchFrames++;
                        return (u32)(mFlags & 8) >> 3;
                    }
                    if (!isTouchStarted) return (u32)(mFlags & 8) >> 3;
                    newFlags = flags | 8;
                    p = &mFlags;
                    mTouchFrames = 0;
                }
                *p = newFlags;
            }
            return (u32)(mFlags & 8) >> 3;
        }
    }
    return (u32)(oldFlags & 8) >> 3;
}

s32 compareTouchAreas(TouchArea* a, TouchArea* b)
{
    s32 result;
    s32 priorityA = (s8)a->mPriority;
    s32 priorityB = (s8)b->mPriority;
    if (priorityA == priorityB) {
        result = 0;
        if (priorityA >= priorityB) return result;
    } else if (priorityA > priorityB) {
        result = 1;
        return result;
    }
    result = -1;
    return result;
}

void PinSticked::enterStandL()
{
    mStateAnim.stop();
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 4;
    mStateAnim.mMode = 0;
    mStateAnim.showLastFrame();
    TouchArea* touchArea = mTouchArea;
    s32 touchPaneL = (s32)mTouchPaneL;
    touchArea->mPane = (nw::lyt::Pane*)touchPaneL;
    if (touchPaneL != 0) touchPaneL = 1;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = touchPaneL != 0 ? flags | 64 : flags & ~64;
    mTouchArea->reset();
}

void TouchArea::reset()
{
    mTouchFrames = 0;
    mFlags &= ~0xBC;
}
