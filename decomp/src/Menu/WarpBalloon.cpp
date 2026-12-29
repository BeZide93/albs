#include "Menu/WarpBalloonParts.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/TextBox.hpp"
#include "Layout/TextDrawRect.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/WarpBalloon.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojBarrier.hpp"
#include "Types.hpp"

void WarpBalloon::startWait()
{
    LayoutWidget::startWait();
    ((LayoutAnim*)&mInMode)->stop();
    ((LayoutAnim*)&mOutMode)->showFirstFrame();
}

void WarpBalloon::startIn()
{
    InOutWidget::startIn();
    mWaitAnim.showFirstFrame();
    ((LayoutAnim*)&mOutMode)->stop();
}

void WarpBalloon::setPoint(const sead::SafeString& file, const sead::SafeString& label, f32 x, f32 y)
{
    nw::ut::Rect textRect;
    MessageInfo message;
    f32 frame;
    f32 textY;
    f32 textX;
    mPosition.x = x;
    mPosition.y = y;
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    rootPane->mTranslate.z = 0.0f;
    rootPane->mTranslate.x = x;
    rootPane->mTranslate.y = y;
    rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
    nw::lyt::TextBox* text = mText;
    if (mPosition.y < 20.0f) {
        frame = 0.0f;
        textY = 35.0f;
    } else {
        frame = 1.0f;
        textY = -32.0f;
    }
    if (text) {
        message.mIndex = -1;
        message.mText = NULL;
        message.mFile = NULL;
        message.mSize = 0;
        if (!sMessageMgr->getMessage(&message, file, label)) message.mText = (const char16*)0x47D658;
        sead::WFixedSafeString<32> name;
        s32 length = message.copyText(&name);
        nw::lyt::TextBox* text2 = mText;
        const char16* string = name.cstr();
        text2->setString(string, 0, (u16)length);
        textRect = getTextDrawRect(mText);
        nw::lyt::Pane* windowPane = mWindowPane;
        f32 width = textRect.mRight - textRect.mLeft + 32.0f;
        if (width < 80.0f) width = 80.0f;
        windowPane->mSize.x = width;
        windowPane->mFlags = windowPane->mFlags & 0xEF | 16;
        if (mPosition.x - width * 0.5f - 36.0f - 16.0f > -160.0f) {
            textX = 36.0f - width * 0.5f;
        } else {
            frame += 2.0f;
            textX = width * 0.5f - 36.0f;
        }
        mPositionAnim.setFrame(frame);
        nw::lyt::TextBox* text3 = mText;
        text3->mTranslate.z = 0.0f;
        text3->mTranslate.x = textX;
        text3->mTranslate.y = textY;
        text3->mFlags = text3->mFlags & 0xEF | 16;
    }
}

WarpBalloon::WarpBalloon()
{
    f32 x;
    mPositionAnim.mMode = 0;
    mPositionAnim.mIndex = -1;
    mPositionAnim.mFrame = 0.0f;
    mPositionAnim.mLayout = NULL;
    mWaitAnim.mMode = 0;
    mWaitAnim.mIndex = -1;
    mWaitAnim.mFrame = 0.0f;
    mWaitAnim.mLayout = NULL;
    mDecideAnim.mMode = 0;
    mDecideAnim.mIndex = -1;
    mDecideAnim.mFrame = 0.0f;
    mDecideAnim.mLayout = NULL;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mText = NULL;
    mWindowPane = NULL;
    init(sWarpBalloonLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(5);
    layout->addTrack(0, "BalloonIn", NULL);
    layout->addTrack(1, "BalloonOut", NULL);
    layout->addTrack(2, "Position", NULL);
    layout->addTrack(3, "BalloonWait", NULL);
    layout->addTrack(4, "BalloonDecide", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mPositionAnim.mLayout = layout;
    mPositionAnim.mIndex = 2;
    mPositionAnim.mMode = 5;
    mWaitAnim.mLayout = layout;
    mWaitAnim.mIndex = 3;
    mWaitAnim.mMode = 0;
    mDecideAnim.mLayout = layout;
    mDecideAnim.mIndex = 4;
    mDecideAnim.mMode = 0;
    nw::lyt::Pane* pane = layout->findPane("W_WarpBalloon_02");
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sWindowTypeInfo) goto L74;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L74:;
    mWindowPane = pane;
    nw::lyt::Pane* pane2 = layout->findPane(sWarpBalloonTextPaneName);
    if (pane2) {
        s32 runtimeTypeInfo7 = pane2->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo7 == (u32)(s32)&sTextBoxTypeInfo) goto L85;
            runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
        } while (runtimeTypeInfo7 != 0);
    }
    pane2 = NULL;
L85:;
    mText = (nw::lyt::TextBox*)pane2;
    mPriority = 0x5A;
}
