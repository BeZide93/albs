#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ToggleButton.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/MapSwitchButton.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MapSwitchButton::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void MapSwitchButton::startIn()
{
    InOutWidget::startIn();
    mStateMachine.change(cState_Idle);
}

void MapSwitchButton::startOut()
{
    InOutWidget::startOut();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    mTouchArea->reset();
}

MapSwitchButton::MapSwitchButton(AnimLayout* parent, const sead::SafeString& name)
{
    AnimLayout* layout;
    mPushAnim.mMode = 0;
    mPushAnim.mIndex = -1;
    mPushAnim.mFrame = 0.0f;
    mPushAnim.mLayout = NULL;
    unk44.mMode = 0;
    unk44.mIndex = -1;
    unk44.mFrame = 0.0f;
    unk44.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    layout = new AnimLayout();
    (layout)->createPart(parent, name);
    mLayout = layout;
    mFlags |= 16;
    (layout)->createTracks(4);
    (layout)->addTrack(0, "In", NULL);
    (layout)->addTrack(1, "TouchOn", NULL);
    (layout)->addTrack(2, "TouchOff", NULL);
    (layout)->addTrack(3, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 3;
    mOutMode = 0;
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    (touchArea_)->connect(this, layout);
    TouchArea* touchArea2 = mTouchArea;
    touchArea2->mFlags &= ~64;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &MapSwitchButton::enterIdle, &MapSwitchButton::executeIdle, NULL);
    mStateMachine.registerState(cState_Push, "cState_Push", &MapSwitchButton::enterPush, &MapSwitchButton::executePush, NULL);
    mStateMachine.registerState(cState_Pop, "cState_Pop", &MapSwitchButton::enterPop, &MapSwitchButton::executePop, NULL);
    mStateMachine.registerState(cState_Invalid, "cState_Invalid", &MapSwitchButton::enterInvalid, &MapSwitchButton::executeInvalid, NULL);
    EventMgr* sEventMgr2 = sEventMgr;
    if (!sEventMgr2 && sEventMgr2->isFlagOn(0x20A) && (u8)mState == 0 && (u8)mNextState == 0) {
        mNextState = 1;
        skipIn();
    }
}
