#include "Actor/EventPlayer.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SelectWarpPointArrow.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SelectWarpPointArrow::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void SelectWarpPointArrow::startIn()
{
    InOutWidget::startIn();
    mStateMachine.change(cState_Wait);
}

SelectWarpPointArrow::SelectWarpPointArrow(AnimLayout* layout, const sead::SafeString& paneName, s32 buttons)
{
    mAnim.mMode = 0;
    mAnim.mIndex = -1;
    mAnim.mFrame = 0.0f;
    mAnim.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    mButtons = buttons;
    AnimLayout* arrowLayout = new AnimLayout();
    (arrowLayout)->createPart(layout, paneName);
    mLayout = arrowLayout;
    mFlags |= 16;
    (arrowLayout)->createTracks(3);
    (arrowLayout)->addTrack(0, "InOut", NULL);
    (arrowLayout)->addTrack(1, "On", NULL);
    (arrowLayout)->addTrack(2, "Decide", NULL);
    mInLayout = arrowLayout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = arrowLayout;
    mOutAnim = 0;
    mOutMode = 2;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &SelectWarpPointArrow::enterWait, &SelectWarpPointArrow::executeWait, NULL);
    mStateMachine.registerState(cState_OnAnim, "cState_OnAnim", &SelectWarpPointArrow::enterOnAnim, &SelectWarpPointArrow::executeOnAnim, NULL);
    mStateMachine.registerState(cState_OnWait, "cState_OnWait", &SelectWarpPointArrow::enterOnWait, &SelectWarpPointArrow::executeOnWait, NULL);
    mStateMachine.registerState(cState_Decide, "cState_Decide", &SelectWarpPointArrow::enterDecide, &SelectWarpPointArrow::executeDecide, NULL);
}
