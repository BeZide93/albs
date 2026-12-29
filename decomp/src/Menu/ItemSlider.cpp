#include "Actor/EventPlayer.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/ItemSliderTypes.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ItemSlider::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ItemSlider::startIn()
{
    LayoutWidget::startIn();
    if (!mIsEnabled) {
        mStateMachine.change(cState_Invalid);
        return;
    }
    mStateMachine.change(cState_Idle);
}

ItemSlider::ItemSlider(AnimLayout* parent, const sead::SafeString& name, ItemMenu* menu)
{
    AnimLayout* layout;
    mStateMachine.mOwner = NULL;
    mMenu = menu;
    mAnim.mMode = 0;
    mAnim.mIndex = -1;
    mAnim.mFrame = 0.0f;
    mAnim.mLayout = NULL;
    mTouchOffset = 0.0f;
    mStepWidth = 1.0f;
    mDemoTouchX = 0.0f;
    mDemoSpeed = 2.0f;
    mIndex = 0;
    mIsEnabled = false;
    layout = new AnimLayout();
    (layout)->createPart(parent, name);
    mLayout = layout;
    mFlags |= 16;
    (layout)->createTracks(2);
    (layout)->addTrack(0, "TouchOnOff", NULL);
    (layout)->addTrack(1, "Open", NULL);
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    (touchArea_)->connect(this, mLayout);
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Invalid, "cState_Invalid", &ItemSlider::enterInvalid, &ItemSlider::executeInvalid, NULL);
    mStateMachine.registerState(cState_Open, "cState_Open", &ItemSlider::enterOpen, &ItemSlider::executeOpen, NULL);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &ItemSlider::enterIdle, &ItemSlider::executeIdle, NULL);
    mStateMachine.registerState(cState_Push, "cState_Push", &ItemSlider::enterPush, &ItemSlider::executePush, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &ItemSlider::enterMove, &ItemSlider::executeMove, &ItemSlider::exitMove);
    mStateMachine.registerState(cState_Reset, "cState_Reset", &ItemSlider::enterReset, &ItemSlider::executeReset, NULL);
    mStateMachine.registerState(cState_Demo, "cState_Demo", &ItemSlider::enterDemo, &ItemSlider::executeDemo, &ItemSlider::exitDemo);
    mStateMachine.change(cState_Invalid);
}
