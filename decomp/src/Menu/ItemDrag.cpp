#include "Actor/EventPlayer.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemDragTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ItemDrag::onHidden()
{
    mStateMachine.change(cState_Idle);
    LayoutWidget::onHidden();
}

void ItemDrag::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void ItemDrag::startIn()
{
    LayoutWidget::startIn();
    mIcon.setSelected(1);
}

ItemDrag::ItemDrag(AnimLayout* parent, const sead::SafeString& partName)
{
    mStateMachine.mOwner = NULL;
    mStateAnim.mMode = 0;
    mStateAnim.mIndex = -1;
    mStateAnim.mFrame = 0.0f;
    mStateAnim.mLayout = NULL;
    mTouchAnim.mMode = 0;
    mTouchAnim.mIndex = -1;
    mTouchAnim.mFrame = 0.0f;
    mTouchAnim.mLayout = NULL;
    mItem = -1;
    AnimLayout* p = new AnimLayout();
    (p)->createPart(parent, partName);
    mLayout = p;
    mFlags |= 16;
    (p)->createTracks(2);
    (p)->addTrack(0, "TouchOnOff", NULL);
    (p)->addTrack(1, "Drag", NULL);
    mStateAnim.mLayout = p;
    mStateAnim.mIndex = 1;
    mStateAnim.mMode = 0;
    mStateAnim.play(1.0f);
    mIcon.create(p, "L_Item_00");
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &ItemDrag::enterIdle, &ItemDrag::executeIdle, NULL);
    mStateMachine.registerState(cState_Pick, "cState_Pick", &ItemDrag::enterPick, &ItemDrag::executePick, NULL);
    mStateMachine.registerState(cState_Drag, "cState_Drag", &ItemDrag::enterDrag, &ItemDrag::executeDrag, NULL);
    mStateMachine.registerState(cState_Drop, "cState_Drop", &ItemDrag::enterDrop, &ItemDrag::executeDrop, NULL);
    mStateMachine.registerState(cState_End, "cState_End", &ItemDrag::enterEnd, &ItemDrag::executeEnd, NULL);
    mStateMachine.change(cState_Idle);
}
