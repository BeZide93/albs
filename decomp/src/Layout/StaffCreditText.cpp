#include "Layout/StaffCreditText.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/TextBox.hpp"
#include "Layout/TextDrawRect.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

f32 func_001B6C04(void*);

void StaffCreditText::updateWait()
{
    if (mLayout->mLayout->mRootPane->mTranslate.y + mShownTextBox->mSize.y - mHalfTextHeight < 120.0f) return;
    requestOut();
}

bool StaffCreditText::isInDone()
{
    s32 newAlpha;
    s32 isDone = InOutWidget::isInDone();
    u8 alpha = mAlpha;
    f32 alphaRate = mAlphaRate;
    if ((f32)(u32)alpha + alphaRate >= 255.0f) {
        newAlpha = 0xFF;
    } else {
        isDone = 0;
        newAlpha = toUInt((f32)(u32)alpha + alphaRate);
    }
    mAlpha = newAlpha;
    mShownTextBox->mAlpha = mAlpha;
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    return isDone;
}

void StaffCreditText::startIn()
{
    f32 textHeight;
    f32 startY;
    f32 halfTextHeight = func_001B6C04(this);
    nw::lyt::TextBox* shownTextBox = mShownTextBox;
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    if (shownTextBox == mRightsTextBox) {
        startY = 0.0f;
    } else {
        nw::lyt::TextBox* textBox = shownTextBox;
        if (!textBox) halfTextHeight = mHalfTextHeight;
        if (textBox) {
            shownTextBox = mJobTextBox;
        } else {
            textHeight = halfTextHeight * 2.0f;
        }
        if (textBox) textHeight = shownTextBox->mFontSize.y;
        startY = -120.0f - textHeight * 0.5f;
    }
    rootPane->mTranslate.y = startY;
    rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
    nw::lyt::TextBox* shownTextBox2 = mShownTextBox;
    if (shownTextBox2 != mRightsTextBox) {
        mAlphaRate = 8.0f;
    } else {
        mAlphaRate = 2.0f;
    }
    mAlpha = 1;
    shownTextBox2->mAlpha = 1;
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    unk51 = 0;
}

bool StaffCreditText::isOutDone()
{
    s32 newAlpha;
    s32 isDone = InOutWidget::isOutDone();
    u8 alpha = mAlpha;
    f32 alphaRate = mAlphaRate;
    if (!((f32)(u32)alpha > alphaRate)) {
        newAlpha = 0;
    } else {
        isDone = 0;
        newAlpha = toUInt((f32)(u32)alpha - alphaRate);
    }
    mAlpha = newAlpha;
    mShownTextBox->mAlpha = mAlpha;
    AnimLayout* layout = mLayout;
    layout->mFlags |= 2;
    return isDone;
}

void StaffCreditText::showRights(MessageWriter* writer)
{
    nw::ut::Rect textRect;
    MessageInfo message;
    message.mIndex = -1;
    message.mText = NULL;
    message.mSize = 0;
    message.mFile = NULL;
    if (sMessageMgr->getMessage(&message, "StaffCredit", "Kenri_00")) {
        writer->start(&message);
        nw::lyt::TextBox* rightsTextBox = mRightsTextBox;
        writer->mDrawnLineNum = 0;
        writer->mDrawnPauseNum = 0;
        rightsTextBox->setString(writer->mText, 0, writer->mTextSize >> 1);
    }
    textRect = getTextDrawRect(mRightsTextBox);
    f32 textHeight = textRect.mBottom - textRect.mTop;
    mShownTextBox = mRightsTextBox;
    if (!(textHeight > 0.0f)) textHeight = -textHeight;
    mHalfTextHeight = textHeight * 0.5f;
    mLayout->setPaneVisible(mJobTextBox, 0);
    mLayout->setPaneVisible(mNameTextBox, 0);
    mLayout->setPaneVisible(mRightsTextBox, 1);
}

void StaffCreditText::update()
{
    Widget::update();
    if ((u8)mState != 0 || (u8)mNextState != 0) {
        nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
        f32 y = rootPane->mTranslate.y;
        if (mShownTextBox != mRightsTextBox) y += 0.69f;
        rootPane->mTranslate.y = y;
        rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
        AnimLayout* layout = mLayout;
        layout->mFlags |= 2;
    }
}

StaffCreditText::StaffCreditText()
{
    s32 layoutName[2];
    mJobTextBox = NULL;
    mNameTextBox = NULL;
    mRightsTextBox = NULL;
    mShownTextBox = NULL;
    mHalfTextHeight = 0.0f;
    mAlphaRate = 8.0f;
    mAlpha = 0xFF;
    unk51 = 0;
    sAreTextCommandsDynamic = true;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Ed_StaffCreditT");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    nw::lyt::Pane* jobPane = layout->findPane("T_Job_00");
    if (jobPane) {
        s32 typeInfo = jobPane->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L33;
            typeInfo = field<s32>(typeInfo, 0x0);
        } while (typeInfo != 0);
    }
    jobPane = NULL;
L33:;
    mJobTextBox = (nw::lyt::TextBox*)jobPane;
    nw::lyt::Pane* namePane = layout->findPane("T_Name_00");
    if (namePane) {
        s32 typeInfo2 = namePane->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo2 == (u32)(s32)&sGameTextBoxTypeInfo) goto L47;
            typeInfo2 = field<s32>(typeInfo2, 0x0);
        } while (typeInfo2 != 0);
    }
    namePane = NULL;
L47:;
    mNameTextBox = (nw::lyt::TextBox*)namePane;
    nw::lyt::Pane* rightsPane = layout->findPane("T_Kenri_00");
    if (rightsPane) {
        s32 typeInfo3 = rightsPane->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo3 == (u32)(s32)&sGameTextBoxTypeInfo) goto L5B;
            typeInfo3 = field<s32>(typeInfo3, 0x0);
        } while (typeInfo3 != 0);
    }
    rightsPane = NULL;
L5B:;
    mRightsTextBox = (nw::lyt::TextBox*)rightsPane;
    sAreTextCommandsDynamic = false;
}
