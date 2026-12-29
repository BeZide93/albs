#include "Layout/StaffCreditStates.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/LifeGaugeParts.hpp"
#include "Layout/StaffCredit.hpp"
#include "Layout/StaffCreditText.hpp"
#include "Layout/TextBox.hpp"
#include "Layout/TextDrawRect.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void StaffCredit::executeInterval()
{
    u16 timer = mTimer;
    if (timer != 0) {
        mTimer = timer - 1;
    } else {
        if (mCreditIndex < 0x2F) {
            mStateMachine.change(cState_Staff);
            return;
        }
        if (mAreRightsWanted) mStateMachine.change(cState_Rights);
    }
}

void StaffCredit::enterIntro()
{
    mTimer = 0;
}

void StaffCredit::enterOutro()
{
    mTimer = 0;
}

void StaffCredit::enterStaff()
{
    MessageInfo message;
    s32 emptyText[2];
    nw::ut::Rect rect;
    StaffCreditText* staffCreditText = &mTexts[0];
    s32 nextIndex = (u8)(mTextIndex + 1);
    mTextIndex = nextIndex;
    if ((u32)nextIndex >= 0xC) mTextIndex = 0;
    u8 textIndex = mTextIndex;
    if (textIndex < 0xC) staffCreditText = &staffCreditText[textIndex];
    if ((u8)staffCreditText->mState != 0 || (u8)staffCreditText->mNextState != 0) {
        staffCreditText->requestClose();
        staffCreditText->skipOut();
    }
    message.mText = NULL;
    sead::FixedSafeString<16> label;
    message.mIndex = -1;
    message.mFile = NULL;
    message.mSize = 0;
    label.format("Job_%02d", mCreditIndex);
    const char* jobLabel = label.cstr();
    bool hasJob = sMessageMgr->getMessage(&message, "StaffCredit", jobLabel);
    if (!hasJob) {
        ((sead::SafeString*)emptyText)->mStringTop = (const char*)0x44503C;
        field<s32>(((sead::SafeString*)emptyText), 0x0) = (s32)data_006F599C;
        message.mText = (const char16*)((sead::SafeString*)emptyText)->cstr();
        message.mSize = ((sead::WSafeString*)((sead::SafeString*)emptyText))->calcLength() << 1;
    }
    mMessageWriter->mLineNum = 2;
    mMessageWriter->start(&message);
    MessageWriter* messageWriter = mMessageWriter;
    nw::lyt::TextBox* jobTextBox = staffCreditText->mJobTextBox;
    messageWriter->mDrawnLineNum = 0;
    messageWriter->mDrawnPauseNum = 0;
    jobTextBox->setString(messageWriter->mText, 0, messageWriter->mTextSize >> 1);
    rect = getTextDrawRect(staffCreditText->mJobTextBox);
    f32 halfTextHeight = 0.0f;
    f32 height = rect.mBottom - rect.mTop;
    if (!(height > halfTextHeight)) height = -height;
    staffCreditText->mHalfTextHeight = height * 0.5f;
    nw::lyt::TextBox* jobTextBox2 = staffCreditText->mJobTextBox;
    staffCreditText->mShownTextBox = jobTextBox2;
    staffCreditText->mLayout->setPaneVisible(jobTextBox2, 1);
    staffCreditText->mLayout->setPaneVisible(staffCreditText->mNameTextBox, 0);
    staffCreditText->mLayout->setPaneVisible(staffCreditText->mRightsTextBox, 0);
    staffCreditText->mNextState = 1;
    u8 textIndex2 = mTextIndex;
    StaffCreditText* jobTextBox3 = &mTexts[safeIndex(textIndex2, 0xC)];
    nw::lyt::TextBox* shownTextBox = jobTextBox3->mShownTextBox;
    f32 space = 28.0f + mTexts[safeIndex(textIndex2, 0xC)].mHalfTextHeight * 2.0f;
    if (!shownTextBox) {
        halfTextHeight = jobTextBox3->mHalfTextHeight;
    } else {
        jobTextBox3 = (StaffCreditText*)jobTextBox3->mJobTextBox;
    }
    mTimer = toUInt(0.5f + (space - (!shownTextBox ? halfTextHeight * 2.0f : field<f32>(jobTextBox3, 0xBC))) * 1.4492754f);
    label.format("Name_%02d", mCreditIndex);
    const char* nameLabel = label.cstr();
    bool hasName = sMessageMgr->getMessage(&message, "StaffCredit", nameLabel);
    s32 length = 0;
    if (!hasName) {
        ((sead::SafeString*)emptyText)->mStringTop = (const char*)0x445068;
        field<s32>(((sead::SafeString*)emptyText), 0x0) = (s32)data_006F599C;
        message.mText = (const char16*)((sead::SafeString*)emptyText)->cstr();
        const char* letters = ((sead::SafeString*)emptyText)->cstr();
        s32 i = 0;
        while (field<u16>(letters, i * 2) != 0) {
            i++;
            if (i <= 0x40000) continue;
        LD9:;
            message.mSize = length << 1;
            goto LDB;
        }
        if (i > 0x40000) goto LD9;
        length = i;
        goto LD9;
    }
LDB:;
    mMessageWriter->mLineNum = 1;
    mMessageWriter->start(&message);
}

void StaffCredit::enterTitle()
{
    mTitle.mNextState = 1;
}

void StaffCredit::enterRights()
{
    StaffCreditText* staffCreditText = &mTexts[0];
    s32 nextIndex = (u8)(mTextIndex + 1);
    mTextIndex = nextIndex;
    if ((u32)nextIndex >= 0xC) mTextIndex = 0;
    u8 textIndex = mTextIndex;
    if (textIndex < 0xC) staffCreditText = &staffCreditText[textIndex];
    if ((u8)staffCreditText->mState != 0 || (u8)staffCreditText->mNextState != 0) {
        staffCreditText->requestClose();
        staffCreditText->skipOut();
    }
    mMessageWriter->mLineNum = 5;
    staffCreditText->showRights(mMessageWriter);
    staffCreditText->mNextState = 1;
}

void StaffCredit::enterInterval()
{
    s32 timer;
    s32 nextCredit = (u8)(mCreditIndex + 1);
    if (nextCredit != 0x22 && nextCredit == 0x25) nextCredit = 0x27;
    mCreditIndex = nextCredit;
    if (mCreditIndex < 0x2F) {
        timer = 0x48;
    } else {
        u8 textIndex = mTextIndex;
        timer = toUInt((240.0f + mTexts[safeIndex(textIndex, 0xC)].mHalfTextHeight * 2.0f) * 1.4492754f);
    }
    mTimer = timer;
}

void StaffCredit::executeEnd()
{

}
