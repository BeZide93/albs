#include "Menu/ItemSlideTutorial.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/GameTagProcessor.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern const char* sItemSlideTutorialLayoutName;
extern const char* sItemSlideTutorialTextPaneName;

void ItemSlideTutorial::onHidden()
{
    InOutWidget::onHidden();
}

ItemSlideTutorial::ItemSlideTutorial()
    : LayoutWindow(0)
{
    s32 layoutName[2];
    MessageInfo message;
    mMessageWriter = new MessageWriter(0x400, NULL, false);
    mText = NULL;
    sAreTextCommandsDynamic = true;
    new (((sead::SafeString*)layoutName)) sead::SafeString(sItemSlideTutorialLayoutName);
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(1);
    layout->addTrack(0, "InOut", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 0;
    mOutMode = 2;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    nw::lyt::Pane* pane = mLayout->findPane(sItemSlideTutorialTextPaneName);
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L4B;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L4B:;
    mText = (GameTextBox*)pane;
    MessageWriter* messageWriter7 = mMessageWriter;
    messageWriter7->mTagProcessor = (GameTagProcessor*)((u8*)pane + 0x114);
    field<s32>(pane, 0x128) = (s32)messageWriter7;
    message.mText = NULL;
    message.mFile = NULL;
    message.mIndex = -1;
    message.mSize = 0;
    if (sMessageMgr->getMessage(&message, sItemSlideTutorialLayoutName, sItemSlideTutorialTextPaneName)) {
        mMessageWriter->start(&message);
        MessageWriter* messageWriter8 = mMessageWriter;
        GameTextBox* text = mText;
        messageWriter8->mDrawnLineNum = 0;
        messageWriter8->mDrawnPauseNum = 0;
        MessageWriter* messageWriter9 = mMessageWriter;
        text->setString(messageWriter9->mText, 0, messageWriter9->mTextSize >> 1);
    }
    mFlags |= 64;
    sAreTextCommandsDynamic = false;
}
