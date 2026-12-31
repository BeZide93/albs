#include "Menu/ShopTutorial.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/TextBox.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/EmptyFunction.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/SelectPowerUp.hpp"
#include "Menu/TutorialItem.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays10.hpp"
#include "Types.hpp"

void ShopTutorial::startOut()
{
    InOutWidget::startOut();
    if (!mText) return;
    func_005452D4();
}

bool ShopTutorial::setItem(s32 kind)
{
    MessageInfo message;
    if ((u32)kind < 0x17) {
        TutorialItem* tutorialItem = &sTutorialItemsB[kind];
        if (*tutorialItem->mLabel.mStringTop != 0) {
            mItemAnim.setFrame(tutorialItem->mIconFrame);
            message.mIndex = -1;
            message.mText = NULL;
            message.mFile = NULL;
            message.mSize = 0;
            s32 itemNameLabel = (s32)getItemNameLabel(kind);
            if (itemNameLabel != 0) {
                if (sMessageMgr->getMessage(&message, sItemNameUpperFileName, (const char*)itemNameLabel)) {
                    mMessageWriter->start(&message);
                    MessageWriter* messageWriter = mMessageWriter;
                    nw::lyt::TextBox* nameText = mNameText;
                    messageWriter->mDrawnLineNum = 0;
                    messageWriter->mDrawnPauseNum = 0;
                    MessageWriter* messageWriter2 = mMessageWriter;
                    nameText->setString(messageWriter2->mText, 0, messageWriter2->mTextSize >> 1);
                }
                if (sMessageMgr->getMessage(&message, "ItemTutorial", tutorialItem->mLabel)) {
                    mMessageWriter->start(&message);
                    MessageWriter* messageWriter3 = mMessageWriter;
                    GameTextBox* text = mText;
                    messageWriter3->mDrawnLineNum = 0;
                    messageWriter3->mDrawnPauseNum = 0;
                    MessageWriter* messageWriter4 = mMessageWriter;
                    text->setString(messageWriter4->mText, 0, messageWriter4->mTextSize >> 1);
                }
                itemNameLabel = 1;
            }
            return itemNameLabel;
        }
    }
    return false;
}

ShopTutorial::ShopTutorial()
    : LayoutWindow(0)
{
    s32 layoutName[2];
    mItemAnim.mMode = 0;
    mItemAnim.mIndex = -1;
    mItemAnim.mFrame = 0.0f;
    mItemAnim.mLayout = NULL;
    mMessageWriter = new MessageWriter(0x400, NULL, false);
    mNameText = NULL;
    mText = NULL;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Gm_ShopTutorialB");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    layout->addTrack(2, "Item", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mItemAnim.mLayout = layout;
    mItemAnim.mIndex = 2;
    mItemAnim.mMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    nw::lyt::Pane* pane = mLayout->findPane("T_Itm_00");
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L62;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L62:;
    mNameText = (nw::lyt::TextBox*)pane;
    nw::lyt::Pane* pane2 = mLayout->findPane("T_Txt_00");
    if (pane2) {
        s32 runtimeTypeInfo7 = pane2->getRuntimeTypeInfo();
        while ((u32)runtimeTypeInfo7 != (u32)(s32)&sTextBoxTypeInfo) {
            runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
            if (runtimeTypeInfo7 == 0) goto L7E;
        }
        if (pane2) {
            s32 runtimeTypeInfo13 = pane2->getRuntimeTypeInfo();
            do {
                if ((u32)runtimeTypeInfo13 == (u32)(s32)&sGameTextBoxTypeInfo) goto L7F;
                runtimeTypeInfo13 = field<s32>(runtimeTypeInfo13, 0x0);
            } while (runtimeTypeInfo13 != 0);
        }
    }
L7E:;
    pane2 = NULL;
L7F:;
    mText = (GameTextBox*)pane2;
    mPriority = 64;
}
