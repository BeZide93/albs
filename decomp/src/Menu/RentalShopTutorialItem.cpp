#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/TextBox.hpp"
#include "Menu/RentalShopTutorial.hpp"
#include "Menu/SelectPowerUp.hpp"
#include "Menu/ShopTutorial.hpp"
#include "Menu/TutorialItem.hpp"
#include "Message/MessageWriter.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays11.hpp"
#include "Types.hpp"

bool RentalShopTutorial::setItem(s32 kind)
{
    MessageInfo message;
    if ((u32)kind < 0x17) {
        TutorialItem* tutorialItem = &sTutorialItemsA[kind];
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
