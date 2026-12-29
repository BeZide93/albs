#include "Menu/MainSystemItemTutorial.hpp"

#include "Actor/Item/ItemId.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ItemIconKind.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/ItemLevel.hpp"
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

extern const char* sItemSelectFileName;
extern const char* sItemMessageNames[32];

void MainSystemItemTutorial::updateWait()
{
    bool isChanging;
    if (!mIsChanging) {
        if (mShownItem == mItem) return;
        mChangeAnim.play(1.0f);
        isChanging = true;
    } else {
        isChanging = mChangeAnim.isPlaying();
        if (isChanging) {
            AnimLayout* layout = mLayout;
            s16 index = mChangeAnim.mIndex;
            AnimLayoutTrack* tracks = layout->mTracks;
            if ((u32)layout->mTrackNum > (u32)index) tracks = &tracks[index];
            f32 frame = tracks->mFrame;
            f32 prevFrame = tracks->mPrevFrame;
            f32 endFrame = tracks->mEndFrame;
            if (!(prevFrame <= frame)) {
                if (!(endFrame <= prevFrame)) {
                    if ((!(3.0f > prevFrame) || !(3.0f <= endFrame)) && !(3.0f <= frame)) return;
                } else if (!(3.0f <= frame)) {
                    return;
                }
            } else if (!(prevFrame < 3.0f) || !(frame >= 3.0f)) {
                return;
            }
            showItem();
            return;
        }
    }
    mIsChanging = isChanging;
    return;
}

void MainSystemItemTutorial::appendLevelSuffix(sead::BufferedSafeString* label)
{
    s32 level;
    s8 item = mItem;
    switch (item - 2) {
    case 0: case 1: case 2: case 4: case 5: case 6: case 7: case 8: case 9:
        level = getItemLevel(item);
        if ((u32)level >= 2) {
            if ((u32)level > 2) goto L25;
        } else {
            label->append("_rental", -1);
        }
        break;
    case 10: case 11:
        if ((u32)getItemLevel(item) > 2) goto L25;
        return;
    case 3: default:
        break;
    }
    return;
L25:;
    label->append("_lv2", -1);
}

void MainSystemItemTutorial::setItem(s8 item, bool isImmediate)
{
    mItem = item;
    if (skipOut()) {
        mNextState = 1;
        skipIn();
    }
    if ((u8)mState == 0 && (u8)mNextState == 0) {
        showItem();
        mNextState = 1;
    } else if (isImmediate) {
        showItem();
    }
}

void MainSystemItemTutorial::hide()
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

static void showText(GameTextBox* textBox, MessageWriter* writer, MessageInfo* message)
{
    writer->start(message);
    writer->mDrawnLineNum = 0;
    writer->mDrawnPauseNum = 0;
    textBox->setString(writer->mText, 0, writer->mTextSize / 2);
}

void MainSystemItemTutorial::showItem()
{
    mItemIcon.setItem(mItem, 0);
    ItemIconKind kind = getUsableItemIconKind((ItemId)mItem);
    if ((u32)kind < 32) {
        MessageInfo message;
        sead::FixedSafeString<64> label;
        label.format("is_name_%s", sItemMessageNames[kind]);
        appendLevelSuffix(&label);
        if (sMessageMgr->getMessage(&message, sItemSelectFileName, label)) {
            showText(mNameText, mNameWriter, &message);
            showPane(mLayout, mNameText);
        } else {
            hidePane(mNameText);
        }

        label.format("is_instruction_%s", sItemMessageNames[kind]);
        appendLevelSuffix(&label);
        if (sMessageMgr->getMessage(&message, sItemSelectFileName, label)) {
            showText(mInstructionText, mInstructionWriter, &message);
            showPane(mLayout, mInstructionText);
        } else {
            hidePane(mInstructionText);
        }
    } else {
        hidePane(mNameText);
        hidePane(mInstructionText);
    }
    mShownItem = mItem;
}

void MainSystemItemTutorial::onHidden()
{
    InOutWidget::onHidden();
}

MainSystemItemTutorial::MainSystemItemTutorial()
    : LayoutWindow(0)
{
    s32 layoutName[2];
    mChangeAnim.mMode = 0;
    mChangeAnim.mIndex = -1;
    mChangeAnim.mFrame = 0.0f;
    mChangeAnim.mLayout = NULL;
    mNameWriter = new MessageWriter(0x400, NULL, false);
    mInstructionWriter = new MessageWriter(0x400, NULL, false);
    mNameText = NULL;
    mInstructionText = NULL;
    mShownItem = -1;
    mItem = -1;
    mIsChanging = false;
    sAreTextCommandsDynamic = true;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Gm_MainSystemItemTutorialT");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Change", NULL);
    layout->addTrack(2, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 2;
    mOutMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mChangeAnim.mLayout = layout;
    mChangeAnim.mIndex = 1;
    mChangeAnim.mMode = 0;
    nw::lyt::Pane* pane = mLayout->findPane("T_ItemName_00");
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L73;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L73:;
    mNameText = (GameTextBox*)pane;
    MessageWriter* nameWriter = mNameWriter;
    nameWriter->mTagProcessor = (GameTagProcessor*)((u8*)pane + 0x114);
    field<s32>(pane, 0x128) = (s32)nameWriter;
    nw::lyt::Pane* pane2 = mLayout->findPane("T_ItemText_00");
    if (pane2) {
        s32 runtimeTypeInfo7 = pane2->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo7 == (u32)(s32)&sGameTextBoxTypeInfo) goto L8B;
            runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
        } while (runtimeTypeInfo7 != 0);
    }
    pane2 = NULL;
L8B:;
    mInstructionText = (GameTextBox*)pane2;
    MessageWriter* instructionWriter = mInstructionWriter;
    instructionWriter->mTagProcessor = (GameTagProcessor*)((u8*)pane2 + 0x114);
    field<s32>(pane2, 0x128) = (s32)instructionWriter;
    mItemIcon.create(layout, "L_ItemIcon_00");
    mFlags |= 64;
    sAreTextCommandsDynamic = false;
}
