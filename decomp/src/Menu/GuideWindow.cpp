#include "Menu/GuideWindow.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/TextDrawRect.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* sGuideWindowName;
extern const char* sGuideMessageLabels[2];

void GuideWindow::updateWait()
{
    if (mIsTextChanging) {
        if (!mTextChangeAnim.isPlaying()) {
            mTextChangeAnim.stop();
            mIsTextChanging = false;
        } else {
            AnimLayout* layout = mLayout;
            s16 index = mTextChangeAnim.mIndex;
            AnimLayoutTrack* track = layout->mTracks;
            if ((u32)layout->mTrackNum > (u32)index) track = &track[index];
            if (bits(track->mFrame) + (s32)(s32)0xC0000000 == 0x1300000) updateText();
        }
    }
}

void GuideWindow::startWait()
{
    LayoutWidget::startWait();
    mWaitAnim.play(1.0f);
}

void GuideWindow::show(s8 kind)
{
    skipOut();
    if ((u8)mState == 0 && (u8)mNextState == 0) {
        mKind = kind;
        updateText();
        mNextState = 1;
        return;
    }
    if (mKind != kind) {
        mKind = kind;
        mTextChangeAnim.play(1.0f);
        mIsTextChanging = true;
    }
}

void GuideWindow::hide()
{
    requestClose();
}

static void hidePane(nw::lyt::Pane* pane)
{
    if (pane != NULL && (pane->mFlags & 1) != 0) pane->mFlags &= ~1;
}

static void showPane(AnimLayout* layout, nw::lyt::Pane* pane)
{
    if (pane != NULL && (pane->mFlags & 1) == 0) {
        pane->mFlags |= 1;
        layout->mFlags |= 2;
    }
}

static void setPaneX(nw::lyt::Pane* pane, f32 x)
{
    if (pane != NULL) {
        pane->mTranslate.x = x;
        pane->mFlags |= 0x10;
    }
}

void GuideWindow::updateText()
{
    if ((u32)mKind >= 2) {
        hidePane(mTextBox);
        hidePane(mShadowTextBox);
        mKind = -1;
        return;
    }
    showPane(mLayout, mTextBox);
    showPane(mLayout, mShadowTextBox);

    MessageInfo message;
    message.mText = NULL;
    message.mFile = NULL;
    message.mSize = 0;
    message.mIndex = -1;
    sMessageMgr->getMessage(&message, sGuideWindowName, sGuideMessageLabels[mKind]);
    sead::WFixedSafeString<64> text;
    message.copyText(&text);
    mTextBox->setString(text.cstr(), 0, text.calcLength());
    mShadowTextBox->setString(text.cstr(), 0, text.calcLength());

    // The arrows stand on both sides of the text.
    nw::ut::Rect rect = getTextDrawRect(mTextBox);
    f32 x = 10.0f + (rect.mRight - rect.mLeft) * 0.5f;
    setPaneX(mLayout->findPane("P_ArrowR_00"), x);
    setPaneX(mLayout->findPane("P_ArrowRS_00"), x);
    setPaneX(mLayout->findPane("P_ArrowL_00"), -x);
    setPaneX(mLayout->findPane("P_ArrowLS_00"), -x);
}

void GuideWindow::onHidden()
{
    mTextChangeAnim.stop();
    mIsTextChanging = false;
    mKind = 0xFF;
    InOutWidget::onHidden();
}

GuideWindow::GuideWindow()
    : LayoutWindow(0)
{
    s32 name[3];
    mWaitAnim.mMode = 0;
    mWaitAnim.mIndex = -1;
    mWaitAnim.mFrame = 0.0f;
    mWaitAnim.mLayout = NULL;
    mTextChangeAnim.mMode = 0;
    mTextChangeAnim.mIndex = -1;
    mTextChangeAnim.mFrame = 0.0f;
    mTextChangeAnim.mLayout = NULL;
    mTextBox = NULL;
    mShadowTextBox = NULL;
    mKind = -1;
    mIsTextChanging = false;
    sAreTextCommandsDynamic = true;
    new (((sead::SafeString*)name)) sead::SafeString(sGuideWindowName);
    init((*(sead::SafeString*)name), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(4);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "TextChange", NULL);
    layout->addTrack(2, "Wait", NULL);
    layout->addTrack(3, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 3;
    mOutMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mWaitAnim.mLayout = layout;
    mWaitAnim.mIndex = 2;
    mWaitAnim.mMode = 0;
    mTextChangeAnim.mLayout = layout;
    mTextChangeAnim.mIndex = 1;
    mTextChangeAnim.mMode = 0;
    nw::lyt::Pane* textBox = mLayout->findPane("T_Guide_00");
    if (textBox) {
        s32 runtimeTypeInfo = textBox->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L6D;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    textBox = NULL;
L6D:;
    mTextBox = (GameTextBox*)textBox;
    nw::lyt::Pane* shadowTextBox = mLayout->findPane("T_GuideS_00");
    if (shadowTextBox) {
        s32 runtimeTypeInfo7 = shadowTextBox->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo7 == (u32)(s32)&sGameTextBoxTypeInfo) goto L81;
            runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
        } while (runtimeTypeInfo7 != 0);
    }
    shadowTextBox = NULL;
L81:;
    mShadowTextBox = (GameTextBox*)shadowTextBox;
    mFlags |= 64;
    sAreTextCommandsDynamic = false;
}
