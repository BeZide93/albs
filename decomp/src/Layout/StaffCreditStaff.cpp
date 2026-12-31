#include "Layout/StaffCreditStaff.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/LifeGaugeParts.hpp"
#include "Layout/StaffCredit.hpp"
#include "Layout/StaffCreditText.hpp"
#include "Layout/TextBox.hpp"
#include "Layout/TextDrawRect.hpp"
#include "Menu/AnimLayout.hpp"
#include "Message/MessageWriter.hpp"
#include "Types.hpp"

void StaffCredit::executeIntro()
{
    s32 timer = (u16)(mTimer + 1);
    mTimer = timer;
    if ((u32)timer < 0xC8) return;
    mCreditIndex = 0;
    mStateMachine.change(cState_Staff);
}

void StaffCredit::executeOutro()
{
    mTimer++;
    mStateMachine.change(cState_End);
}

void StaffCredit::executeStaff()
{
    nw::ut::Rect rect;
    s32 nextTimer;
    u16 timer = mTimer;
    if (timer != 0) {
        nextTimer = timer - 1;
    } else {
        MessageWriter* messageWriter = mMessageWriter;
        if (!messageWriter->mIsStarted || (messageWriter->mIsDone && messageWriter->mAutoPageTimer == 0)) {
            mStateMachine.change(cState_Interval);
            return;
        }
        messageWriter->finishPage();
        StaffCreditText* text = &mTexts[0];
        s32 nextIndex = (u8)(mTextIndex + 1);
        mTextIndex = nextIndex;
        if ((u32)nextIndex >= 0xC) mTextIndex = 0;
        u8 textIndex = mTextIndex;
        if (textIndex < 0xC) text = &text[textIndex];
        if ((u8)text->mState != 0 || (u8)text->mNextState != 0) {
            text->requestClose();
            text->skipOut();
        }
        MessageWriter* writer = mMessageWriter;
        nw::lyt::TextBox* nameTextBox = text->mNameTextBox;
        s32 shownLetterNum = writer->getShownLetterNum();
        writer->mDrawnLineNum = 0;
        writer->mDrawnPauseNum = 0;
        nameTextBox->setString(writer->mText, 0, shownLetterNum);
        rect = getTextDrawRect(text->mNameTextBox);
        f32 height = rect.mBottom - rect.mTop;
        if (!(height > 0.0f)) height = -height;
        text->mHalfTextHeight = height * 0.5f;
        text->mShownTextBox = text->mNameTextBox;
        text->mLayout->setPaneVisible(text->mJobTextBox, 0);
        text->mLayout->setPaneVisible(text->mNameTextBox, 1);
        text->mLayout->setPaneVisible(text->mRightsTextBox, 0);
        text->mNextState = 1;
        mMessageWriter->update();
        if (mMessageWriter->isWaitingForNext()) mMessageWriter->startPage();
        nextTimer = 0x28;
    }
    mTimer = nextTimer;
}

void StaffCredit::executeTitle()
{
    if ((u8)mTitle.mState != 0 || (u8)mTitle.mNextState != 0) return;
    if (!mIsStartRequested) return;
    mStateMachine.change(cState_Intro);
}
