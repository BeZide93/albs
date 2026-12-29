#include "Menu/KeyBoardGuideParts.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/KeyBoardGuide.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/GameTagProcessor.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void KeyBoardGuide::startIn()
{
    MessageInfo message;
    InOutWidget::startIn();
    if (mText) {
        message.mIndex = -1;
        message.mText = NULL;
        message.mFile = NULL;
        message.mSize = 0;
        if (sMessageMgr->getMessage(&message, sKeyBoardGuideName, sKeyBoardGuideTextPaneName)) {
            mWriter->start(&message);
            GameTextBox* text = mText;
            MessageWriter* writer = mWriter;
            writer->mDrawnLineNum = 0;
            writer->mDrawnPauseNum = 0;
            MessageWriter* writer2 = mWriter;
            text->setString(writer2->mText, 0, writer2->mTextSize >> 1);
        }
    }
}

void KeyBoardGuide::onHidden()
{
    InOutWidget::onHidden();
}

KeyBoardGuide::KeyBoardGuide()
    : LayoutWindow(0)
{
    mText = NULL;
    mWriter = new MessageWriter(0x400, NULL, false);
    init(sKeyBoardGuideName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(2);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    nw::lyt::Pane* pane = mLayout->findPane(sKeyBoardGuideTextPaneName);
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L47;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L47:;
    mText = (GameTextBox*)pane;
    if (pane) {
        MessageWriter* writer = mWriter;
        writer->mTagProcessor = (GameTagProcessor*)((u8*)pane + 0x114);
        field<s32>(pane, 0x128) = (s32)writer;
    }
}
