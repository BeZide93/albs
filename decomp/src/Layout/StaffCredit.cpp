#include "Layout/StaffCreditParts.hpp"

#include "Actor/EventPlayer.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/StaffCredit.hpp"
#include "Layout/StaffCreditText.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void StaffCredit::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void StaffCredit::startIn()
{
    InOutWidget::startIn();
    mIsStartRequested = false;
    mAreRightsWanted = false;
    mStateMachine.change(cState_Wait);
}

void StaffCredit::executeRights()
{
    u8 textIndex = mTextIndex;
    StaffCreditText* staffCreditText = &mTexts[safeIndex(textIndex, 0xC)];
    s8 state = staffCreditText->mState;
    if (state != 0 || (u8)staffCreditText->mNextState != 0) {
        if (staffCreditText->mShownTextBox != staffCreditText->mRightsTextBox || state != 3) return;
        if ((u8)staffCreditText->mNextState != 3) return;
    }
    mStateMachine.change(cState_Outro);
}

bool StaffCredit::isOutDone()
{
    s32 isDone = InOutWidget::isOutDone();
    s32 i = 0;
    do {
        StaffCreditText* staffCreditText = &mTexts[safeIndex(i, 0xC)];
        i++;
        if ((u8)staffCreditText->mState != 0 || (u8)staffCreditText->mNextState != 0) isDone = 0;
    } while (i < 0xC);
    return isDone;
}

void StaffCredit::startOut()
{
    InOutWidget::startOut();
    for (s32 i = 0; i < 0xC; i++) {
        mTexts[safeIndex(i, 0xC)].requestClose();
    }
}

void StaffCredit::enterEnd()
{

}

void StaffCredit::enterWait()
{
    mTimer = 0;
}

void StaffCredit::update()
{
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        Widget* widget = (Widget*)((u8*)next + -widgetsOffset);
        if ((u32)(s32)widget == (u32)(s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        if (widget->isActive()) widget->update();
        next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
    }
    Widget::update();
}

void StaffCredit::onHidden()
{
    for (s32 i = 0; i < 0xC; i++) {
        mTexts[safeIndex(i, 0xC)].skipOut();
    }
    InOutWidget::onHidden();
}

void StaffCredit::executeWait()
{
    s32 timer = (u16)(mTimer + 1);
    mTimer = timer;
    if ((u32)timer < 0x3C) return;
    mStateMachine.change(cState_Title);
}

StaffCredit::StaffCredit()
    : LayoutWindow(0)
{
    mStateMachine.mOwner = NULL;
    mMessageWriter = new MessageWriter(0x400, NULL, false);
    mTimer = 0;
    mTextIndex = 0;
    mCreditIndex = 0;
    mIsStartRequested = false;
    mAreRightsWanted = false;
    addWidget(&mTitle);
    for (s32 i = 0; i < 0xC; i++) {
        addWidget(&mTexts[safeIndex(i, 0xC)]);
    }
    mStateMachine.initialize(this, 8);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &StaffCredit::enterWait, &StaffCredit::executeWait, NULL);
    mStateMachine.registerState(cState_Title, "cState_Title", &StaffCredit::enterTitle, &StaffCredit::executeTitle, NULL);
    mStateMachine.registerState(cState_Intro, "cState_Intro", &StaffCredit::enterIntro, &StaffCredit::executeIntro, NULL);
    mStateMachine.registerState(cState_Staff, "cState_Staff", &StaffCredit::enterStaff, &StaffCredit::executeStaff, NULL);
    mStateMachine.registerState(cState_Interval, "cState_Interval", &StaffCredit::enterInterval, &StaffCredit::executeInterval, NULL);
    mStateMachine.registerState(cState_Rights, "cState_Rights", &StaffCredit::enterRights, &StaffCredit::executeRights, NULL);
    mStateMachine.registerState(cState_Outro, "cState_Outro", &StaffCredit::enterOutro, &StaffCredit::executeOutro, NULL);
    mStateMachine.registerState(cState_End, "cState_End", &StaffCredit::enterEnd, &StaffCredit::executeEnd, NULL);
}
