#include "Layout/ArrowButtonParts.hpp"

#include "Actor/EventPlayer.hpp"
#include "Layout/ArrowButton.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCRecordList.hpp"
#include "Menu/SRCRecordListParts.hpp"
#include "Menu/SRCRecordListWindow.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays16.hpp"
#include "Types.hpp"

void ArrowButton::updateWait()
{
    s32 adjust3;
    StateMachine<ArrowButton>::Execute* function;
    s32 self;
    if (!mTouchArea->canBeTouched()) {
        mHeldFrames = 0;
        s8 state = mStateMachine.mState;
        StateMachine<ArrowButton>::Execute* execute = mStateMachine.mExecute;
        adjust3 = field<s32>(execute, state * 8 + 0x4);
        function = &execute[state];
        self = (s32)((u8*)mStateMachine.mOwner + (adjust3 >> 1));
        if ((adjust3 & 1) == 0) goto L1B;
    } else if ((mTouchArea->mFlags & 128) != 0) {
        mHeldFrames++;
        s8 state2 = mStateMachine.mState;
        StateMachine<ArrowButton>::Execute* execute2 = mStateMachine.mExecute;
        adjust3 = field<s32>(execute2, state2 * 8 + 0x4);
        function = &execute2[state2];
        self = (s32)((u8*)mStateMachine.mOwner + (adjust3 >> 1));
        if ((adjust3 & 1) == 0) goto L1B;
    } else {
        mHeldFrames = 0;
        s8 state3 = mStateMachine.mState;
        StateMachine<ArrowButton>::Execute* execute3 = mStateMachine.mExecute;
        adjust3 = field<s32>(execute3, state3 * 8 + 0x4);
        function = &execute3[state3];
        self = (s32)((u8*)mStateMachine.mOwner + (adjust3 >> 1));
        if ((adjust3 & 1) == 0) goto L1B;
    }
    function = (StateMachine<ArrowButton>::Execute*)(field<s32>(function, 0x0) + field<s32>(self, 0x0));
L1B:;
    ((void (*)(s32))field<s32>(function, 0x0))(self);
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ArrowButton::startIn()
{
    InOutWidget::startIn();
    mStateMachine.change(cState_Wait);
    mHeldFrames = 0;
}

void ArrowButton::executeOnAnim()
{
    bool isPlaying = mButtonAnim.isPlaying();
    if (!isPlaying) mStateMachine.change((mTouchArea->mFlags & 128) != 0 ? 2 : 3);
}

void ArrowButton::executeOnWait()
{
    if ((mTouchArea->mFlags & 128) != 0) return;
    mStateMachine.change(cState_DecideAnim);
}

void ArrowButton::enterWait()
{
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = 2;
    mButtonAnim.mMode = 0;
    mButtonAnim.showFirstFrame();
}

void ArrowButton::executeDecideAnim()
{
    if (!mButtonAnim.isPlaying()) mStateMachine.change(cState_Wait);
}

void ArrowButton::enterOnAnim()
{
    mButtonAnim.play(1.0f);
}

void ArrowButton::enterDecideAnim()
{
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = 3;
    mButtonAnim.mMode = 0;
    mButtonAnim.play(1.0f);
}

void SRCRecordListWindow::enterAnim()
{
    pcall<void>(mList, (void*)mScrollFunction);
    mArrowT->setEnabled(mList->mFirstMedal > -1 ? 1 : 0);
    mArrowB->setEnabled(mList->mFirstMedal < 0x2E ? 1 : 0);
}

void ArrowButton::setEnabled(bool isEnabled)
{
    AnimLayout* layout = mLayout;
    nw::lyt::Pane* rootPane = layout->mLayout->mRootPane;
    if (rootPane) {
        u8 flags = rootPane->mFlags;
        s32 wasEnabled = flags & 1;
        if (wasEnabled != 0) wasEnabled = 1;
        if (wasEnabled != isEnabled) {
            rootPane->mFlags = flags & 0xFE | isEnabled;
            if (!isEnabled) goto L18;
            layout->mFlags |= 2;
            goto L1B;
        }
    }
    if (isEnabled) goto L1B;
L18:;
    mStateMachine.change(cState_Wait);
L1B:;
    TouchArea* touchArea = mTouchArea;
    u16 flags2 = touchArea->mFlags;
    touchArea->mFlags = (isEnabled ^ 1) != 0 ? flags2 | 1 : flags2 & ~1;
    mIsEnabled = isEnabled;
    if (!isEnabled) {
        TouchArea* touchArea2 = mTouchArea;
        touchArea2->mFlags &= ~2;
    }
}

void ArrowButton::executeWait()
{
    if (mTouchArea->canBeTouched() && (mTouchArea->mFlags & 128) != 0 && mIsEnabled == 1) mStateMachine.change(cState_OnAnim);
}

ArrowButton::ArrowButton(AnimLayout* parent, const sead::SafeString& name)
{
    mStateMachine.mOwner = NULL;
    mButtonAnim.mMode = 0;
    mButtonAnim.mIndex = -1;
    mButtonAnim.mFrame = 0.0f;
    mButtonAnim.mLayout = NULL;
    mIsEnabled = true;
    AnimLayout* newLayout = new AnimLayout();
    void* layout = newLayout;
    (newLayout)->createPart(parent, name);
    mLayout = (AnimLayout*)layout;
    mFlags |= 16;
    ((AnimLayout*)layout)->createTracks(4);
    for (s32 i = 0; i < 4; i++) {
        ((AnimLayout*)layout)->addTrack(i, sArrowButtonAnimNames[i], NULL);
    }
    mInLayout = (AnimLayout*)layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = (AnimLayout*)layout;
    mOutAnim = 1;
    mOutMode = 2;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    (touchArea_)->connect(this, (AnimLayout*)layout);
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ArrowButton::enterWait, &ArrowButton::executeWait, NULL);
    mStateMachine.registerState(cState_OnAnim, "cState_OnAnim", &ArrowButton::enterOnAnim, &ArrowButton::executeOnAnim, NULL);
    mStateMachine.registerState(cState_OnWait, "cState_OnWait", NULL, &ArrowButton::executeOnWait, NULL);
    mStateMachine.registerState(cState_DecideAnim, "cState_DecideAnim", &ArrowButton::enterDecideAnim, &ArrowButton::executeDecideAnim, NULL);
    mStateMachine.change(cState_Wait);
}
