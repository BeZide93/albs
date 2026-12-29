#include "Actor/EventPlayer.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemPanelTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ItemPanel::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ItemPanel::startWait()
{
    LayoutWidget::startWait();
    mStateMachine.change(cState_Idle);
}

void ItemPanel::startIn()
{
    InOutWidget::startIn();
    mIcon.setSelected(0);
    if (mSkipsInOutAnim) {
        ((LayoutAnim*)&mInMode)->finish();
        mSkipsInOutAnim = false;
    }
}

void ItemPanel::enterOn()
{
    if (mIsSelected) return;
    mStateAnim.mLayout = mLayout;
    mStateAnim.mIndex = 2;
    mStateAnim.mMode = 0;
    mStateAnim.play(1.0f);
}

void ItemPanel::startOut()
{
    InOutWidget::startOut();
    if (mSkipsInOutAnim) {
        ((LayoutAnim*)&mOutMode)->finish();
        mSkipsInOutAnim = false;
    }
}

ItemPanel::ItemPanel(AnimLayout* parent, const sead::SafeString& partName)
{
    AnimLayout* layout;
    mStateMachine.mOwner = NULL;
    mEmptyAnim.mMode = 0;
    mEmptyAnim.mIndex = -1;
    mEmptyAnim.mFrame = 0.0f;
    mEmptyAnim.mLayout = NULL;
    mStateAnim.mMode = 0;
    mStateAnim.mIndex = -1;
    mStateAnim.mFrame = 0.0f;
    mStateAnim.mLayout = NULL;
    mItem = -1;
    mHasItem = false;
    mSkipsInOutAnim = false;
    mIsSelected = false;
    layout = new AnimLayout();
    (layout)->createPart(parent, partName);
    mLayout = layout;
    mFlags |= 16;
    const char* stringTop = mPartName.mStringTop;
    s32 length = partName.calcLength();
    s32 bufferSize = mPartName.mBufferSize;
    if (bufferSize <= length) length = bufferSize - 1;
    memcpy((void*)stringTop, (void*)partName.cstr(), length);
    ((char*)stringTop)[length] = 0;
    (layout)->createTracks(6);
    (layout)->addTrack(0, "Get", NULL);
    (layout)->addTrack(1, "Lost", NULL);
    (layout)->addTrack(2, "In", NULL);
    (layout)->addTrack(3, "OnOff", NULL);
    (layout)->addTrack(4, "Out", NULL);
    (layout)->addTrack(5, "Empty", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mIcon.create(layout, "L_Item_00");
    TouchArea* newTouchArea = new TouchArea();
    mTouchArea = newTouchArea;
    (newTouchArea)->connect(this, mLayout);
    mTouchArea->reset();
    TouchArea* touchArea2 = mTouchArea;
    s32 touchFlags = touchArea2->mFlags | 1;
    touchArea2->mFlags = touchFlags;
    mTouchArea->mFlags = touchFlags & ~64;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &ItemPanel::enterIdle, &ItemPanel::executeIdle, NULL);
    mStateMachine.registerState(cState_Push, "cState_Push", &ItemPanel::enterPush, &ItemPanel::executePush, NULL);
    mStateMachine.registerState(cState_Off, "cState_Off", &ItemPanel::enterOff, &ItemPanel::executeOff, NULL);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &ItemPanel::enterHide, &ItemPanel::executeHide, NULL);
    mStateMachine.registerState(cState_On, "cState_On", &ItemPanel::enterOn, &ItemPanel::executeOn, NULL);
}
