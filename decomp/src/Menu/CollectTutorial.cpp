#include "Menu/CollectTutorialParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/CompareText.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/CollectIcon.hpp"
#include "Menu/CollectTutorial.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/GameTagProcessor.hpp"
#include "Message/MessageWriter.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void formatCollectNameLabel(sead::BufferedSafeString* label, s32 icon)
{
    switch (icon) {
    case 0:
        label->format("cl_name_sword");
        return;
    case 1:
        label->format("cl_name_masterswordLv1");
        return;
    case 2:
        label->format("cl_name_masterswordLv2");
        return;
    case 3:
        label->format("cl_name_masterswordLv3");
        return;
    case 4:
        label->format("cl_name_clothesLv2");
        return;
    case 5:
        label->format("cl_name_clothesLv3");
        return;
    case 6:
        label->format("cl_name_clothesLv4");
        return;
    case 7:
        label->format("cl_name_shieldLv1");
        return;
    case 8:
        label->format("cl_name_shieldLv2");
        return;
    case 9:
        label->format("cl_name_emptyBracelet");
        return;
    case 10:
        label->format("cl_name_bracelet");
        return;
    case 11:
        label->format("cl_name_powerglovesLv1");
        return;
    case 12:
        label->format("cl_name_powerglovesLv2");
        return;
    case 13:
        label->format("cl_name_pegasus");
        return;
    case 14:
        label->format("cl_name_stonebeauty");
        return;
    case 15:
        label->format("cl_name_web");
        return;
    case 16:
        label->format("cl_name_beebadge");
        return;
    case 17:
        label->format("cl_name_ganbari_power_up");
        return;
    case 18:
        label->format("cl_name_power");
        return;
    case 19:
        label->format("cl_name_wisdom");
        return;
    case 20:
        if (sPlayerMgr->getItemLevel(0x1A) == 0) {
            label->format("cl_name_charm");
            return;
        }
        label->format("cl_name_courage");
        return;
    case 21: case 22: case 23: case 24:
        label->format("cl_name_heartpiece");
        return;
    case 25:
        label->format("cl_name_rupee");
        return;
    case 26:
        label->format("cl_name_kinsta");
        return;
    case 27:
        label->format("cl_name_liver_blue");
        return;
    case 28:
        label->format("cl_name_liver_purple");
        return;
    case 29:
        label->format("cl_name_liver_yellow");
        return;
    case 30:
        label->format("cl_name_ore");
        return;
    case 31:
        label->format("cl_name_painting_inpa");
        return;
    case 32:
        label->format("cl_name_painting_blacksmithKid");
        return;
    case 33:
        label->format("cl_name_painting_maple");
        return;
    case 34:
        label->format("cl_name_painting_sahaspupil");
        return;
    case 35:
        label->format("cl_name_painting_prestgirl");
        return;
    case 36:
        label->format("cl_name_painting_zora");
        return;
    case 37:
        label->format("cl_name_painting_miner");
        return;
    default:
        label->format("");
        return;
    }
}

void formatCollectInstructionLabel(sead::BufferedSafeString* label, s32 icon)
{
    switch (icon) {
    case 0:
        label->format("cl_instruction_sword");
        return;
    case 1:
        label->format("cl_instruction_masterswordLv1");
        return;
    case 2:
        label->format("cl_instruction_masterswordLv2");
        return;
    case 3:
        label->format("cl_instruction_masterswordLv3");
        return;
    case 4:
        label->format("cl_instruction_clothesLv2");
        return;
    case 5:
        label->format("cl_instruction_clothesLv3");
        return;
    case 6:
        label->format("cl_instruction_clothesLv4");
        return;
    case 7:
        label->format("cl_instruction_shieldLv1");
        return;
    case 8:
        label->format("cl_instruction_shieldLv2");
        return;
    case 9:
        label->format("cl_instruction_emptyBracelet");
        return;
    case 10:
        label->format("cl_instruction_bracelet");
        return;
    case 11:
        label->format("cl_instruction_powerglovesLv1");
        return;
    case 12:
        label->format("cl_instruction_powerglovesLv2");
        return;
    case 13:
        label->format("cl_instruction_pegasus");
        return;
    case 14:
        label->format("cl_instruction_stonebeauty");
        return;
    case 15:
        label->format("cl_instruction_web");
        return;
    case 16:
        label->format("cl_instruction_beebadge");
        return;
    case 17:
        label->format("cl_instruction_ganbari_power_up");
        return;
    case 18:
        label->format("cl_instruction_power");
        return;
    case 19:
        label->format("cl_instruction_wisdom");
        return;
    case 20:
        if (sPlayerMgr->getItemLevel(0x1A) == 0) {
            label->format("cl_instruction_charm");
            return;
        }
        label->format("cl_instruction_courage");
        return;
    case 21: case 22: case 23: case 24:
        label->format("cl_instruction_heartpiece");
        return;
    case 25:
        label->format("cl_instruction_rupee");
        return;
    case 26:
        if (!sEventMgr->isFlagOn(0x3B6)) {
            label->format("cl_instruction_kinsta");
            return;
        }
        if (sPlayerMgr->getKinStaTotal() == 0x64 && sPlayerMgr->getKinStaNum() == 0) {
            label->format("cl_instruction_kinstacomplete");
            return;
        }
        if (sPlayerMgr->getKinStaNum() == 0) {
            label->format("cl_instruction_kinstaFlagOn_00");
            return;
        }
        label->format("cl_instruction_kinstaFlagOn_01");
        return;
    case 27:
        label->format("cl_instruction_liver_blue");
        return;
    case 28:
        label->format("cl_instruction_liver_purple");
        return;
    case 29:
        label->format("cl_instruction_liver_yellow");
        return;
    case 30:
        label->format("cl_instruction_ore");
        return;
    case 31:
        label->format("cl_instruction_painting_inpa");
        return;
    case 32:
        label->format("cl_instruction_painting_blacksmithKid");
        return;
    case 33:
        label->format("cl_instruction_painting_maple");
        return;
    case 34:
        label->format("cl_instruction_painting_sahaspupil");
        return;
    case 35:
        label->format("cl_instruction_painting_prestgirl");
        return;
    case 36:
        label->format("cl_instruction_painting_zora");
        return;
    case 37:
        label->format("cl_instruction_painting_miner");
        return;
    default:
        label->format("");
        return;
    }
}

void CollectTutorial::startOut()
{
    mChangeAnim.stop();
    InOutWidget::startOut();
}

void CollectTutorial::show(s32 item, bool isTouched)
{
    s8 state = mState;
    if (state == 3) {
        if ((u8)mNextState == 3) {
            if (!isTouched) goto L34;
            goto L16;
        }
    } else if (state == 1) {
        if ((u8)mNextState != 1) goto L1F;
        skipIn();
        if (!isTouched) goto L34;
        goto L16;
    }
    if (state == 4 && (u8)mNextState == 4) {
        requestIn();
        skipIn();
        if (isTouched) goto L16;
        goto L34;
    }
L1F:;
    setItem(item);
    requestIn();
    return;
L16:;
    mChangeAnim.play(1.0f);
L34:;
    setItem(item);
}

void CollectTutorial::setItem(s32 item)
{
    MessageInfo info;
    if ((u32)item >= 0x1A) return;
    s32 icon = CollectIcon::getIconFrame(item);
    mIconAnim.setFrame((f32)icon);
    info.mIndex = -1;
    info.mText = NULL;
    info.mFile = NULL;
    info.mSize = 0;
    sead::FixedSafeString<64> label;
    if (mNameText) {
        formatCollectNameLabel(&label, icon);
        if (sMessageMgr->getMessage(&info, "Collect", label)) {
            mNameWriter->start(&info);
            MessageWriter* nameWriter = mNameWriter;
            GameTextBox* nameText = mNameText;
            nameWriter->mDrawnLineNum = 0;
            nameWriter->mDrawnPauseNum = 0;
            MessageWriter* nameWriter2 = mNameWriter;
            nameText->setString(nameWriter2->mText, 0, nameWriter2->mTextSize >> 1);
        }
    }
    if (mInstructionText) {
        formatCollectInstructionLabel(&label, icon);
        if (sMessageMgr->getMessage(&info, "Collect", label)) {
            s32 hasNumber = 1;
            if (!label.isEqual("cl_instruction_kinstaFlagOn_01")) hasNumber = 0;
            if (hasNumber != 0) {
                MessageWriter* instructionWriter = mInstructionWriter;
                instructionWriter->mNumbers[0] = sPlayerMgr->getKinStaNum();
            }
            mInstructionWriter->start(&info);
            MessageWriter* instructionWriter2 = mInstructionWriter;
            GameTextBox* instructionText = mInstructionText;
            instructionWriter2->mDrawnLineNum = 0;
            instructionWriter2->mDrawnPauseNum = 0;
            MessageWriter* instructionWriter3 = mInstructionWriter;
            instructionText->setString(instructionWriter3->mText, 0, instructionWriter3->mTextSize >> 1);
        }
    }
}

void CollectTutorial::onHidden()
{
    InOutWidget::onHidden();
}

CollectTutorial::CollectTutorial()
    : LayoutWindow(3)
{
    mIconAnim.mMode = 0;
    mIconAnim.mIndex = -1;
    mIconAnim.mFrame = 0.0f;
    mIconAnim.mLayout = NULL;
    mChangeAnim.mMode = 0;
    mChangeAnim.mIndex = -1;
    mChangeAnim.mFrame = 0.0f;
    mChangeAnim.mLayout = NULL;
    mNameWriter = new MessageWriter(0x400, NULL, false);
    mInstructionWriter = new MessageWriter(0x400, NULL, false);
    mNameText = NULL;
    mInstructionText = NULL;
    sAreTextCommandsDynamic = true;
    init(sCollectTutorialLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(4);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Change", NULL);
    layout->addTrack(2, "Icon", NULL);
    layout->addTrack(3, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mChangeAnim.mLayout = layout;
    mChangeAnim.mIndex = 1;
    mChangeAnim.mMode = 0;
    mIconAnim.mLayout = layout;
    mIconAnim.mIndex = 2;
    mIconAnim.mMode = 5;
    mOutLayout = layout;
    mOutAnim = 3;
    mOutMode = 0;
    mFlags |= 64;
    nw::lyt::Pane* namePane = mLayout->findPane(sCollectTutorialNamePaneName);
    if (namePane) {
        s32 nameTypeInfo = namePane->getRuntimeTypeInfo();
        do {
            if ((u32)nameTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L7B;
            nameTypeInfo = field<s32>(nameTypeInfo, 0x0);
        } while (nameTypeInfo != 0);
    }
    namePane = NULL;
L7B:;
    mNameText = (GameTextBox*)namePane;
    nw::lyt::Pane* instructionPane = mLayout->findPane(sCollectTutorialInstructionPaneName);
    if (instructionPane) {
        s32 instructionTypeInfo = instructionPane->getRuntimeTypeInfo();
        do {
            if ((u32)instructionTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L8C;
            instructionTypeInfo = field<s32>(instructionTypeInfo, 0x0);
        } while (instructionTypeInfo != 0);
    }
    instructionPane = NULL;
L8C:;
    mInstructionText = (GameTextBox*)instructionPane;
    MessageWriter* nameWriter = mNameWriter;
    GameTagProcessor* nameTagProcessor = &mNameText->mGameTagProcessor;
    nameWriter->mTagProcessor = nameTagProcessor;
    nameTagProcessor->mWriter = nameWriter;
    MessageWriter* instructionWriter = mInstructionWriter;
    GameTagProcessor* instructionTagProcessor = &mInstructionText->mGameTagProcessor;
    instructionWriter->mTagProcessor = instructionTagProcessor;
    instructionTagProcessor->mWriter = instructionWriter;
    mPriority = 0x42;
    sAreTextCommandsDynamic = false;
}
