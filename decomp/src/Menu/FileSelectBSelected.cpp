#include "Actor/ActorCallbacks4.hpp"
#include "Layout/FileSelectLayoutMgr.hpp"
#include "Layout/GameLayout.hpp"
#include "Library/GxCommands.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectB.hpp"
#include "Menu/FileSelectBBackButton.hpp"
#include "Menu/FileSelectBButton.hpp"
#include "Menu/FileSelectBStartButton.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Types.hpp"

extern u16 sFileSelectSageFlags[8];
extern s32 sFileSelectEmblemItems[3];

void FileSelectB::enterModeSelected()
{
    mHeadLineLabel.mStringTop = sHeadLineSelectedLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    mButtons[3]->requestClose();
    mButtons[4]->requestClose();
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
}

void FileSelectB::enterStartCopyFull()
{
    mHeadLineLabel.mStringTop = sHeadLineCopyFullLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    s32 selectedFile = mSelectedFile;
    nw::lyt::Pane* fileStatePane = mFiles[safeIndex(selectedFile, 3)]->mLayout->findPane("L_FileStateOne_00");
    mLayout->setPaneVisible(fileStatePane, 0);
    mDecideAnim.mLayout = mLayout;
    mDecideAnim.mIndex = 0xF;
    mDecideAnim.mMode = 0;
    mDecideAnim.play(1.0f);
    mFileFullAnim.mLayout = mLayout;
    mFileFullAnim.mIndex = 0x1C;
    mFileFullAnim.mMode = 0;
    mFileFullAnim.play(1.0f);
    FileSelectBStartButton* startButton = mStartButton;
    if ((u8)startButton->mState == 3 && (u8)startButton->mNextState == 3) startButton->requestOut();
    FileSelectBBackButton* backButton = mBackButton;
    if ((u8)backButton->mState == 3 && (u8)backButton->mNextState == 3) backButton->requestOut();
    for (s32 i = 0; i < 6; i++) {
        FileSelectBButton* button = mButtons[safeIndex(i, 6)];
        if ((u8)button->mState == 3 && (u8)button->mNextState == 3) mButtons[safeIndex(i, 6)]->requestOut();
    }
    FileSelectBButton* buttons2 = mButtons[0];
    if ((u8)buttons2->mState == 0 && (u8)buttons2->mNextState == 0) buttons2->mNextState = 1;
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
}

void FileSelectB::executeDeleteFinishToWait()
{
    bool v = mDecideAnim.isPlaying();
    if (!v && !mTwoButtonsAnim.isPlaying() && !mThreeButtonsAnim.isPlaying()) {
        s32 selectedFile = mSelectedFile;
        FileSelectBtn** p = &mFiles[safeIndex(selectedFile, 3)];
        if ((u8)(*p)->mStateMachine.mState == 0 && !mDeleteAnim.isPlaying()) mStateMachine.change(0);
    }
}

void FileSelectB::enterAnimToSelected()
{
    SaveMgr* sSaveMgr2 = sSaveMgr;
    if (!sSaveMgr2->mSaveData.mIsHardModeUnlocked || !sSaveMgr2->mSaveData.mFiles[mSelectedFile].isNew() || !sSaveMgr->mSaveData.mFiles[mSelectedFile].mPlayerInfo.isNameEmpty()) {
        mHeadLineLabel.mStringTop = sHeadLineSelectedLabel.mStringTop;
        s8 state = mHeadLineStateMachine.mState;
        if (state != 0) {
            if (state == 2) goto L37;
            goto L39;
        }
    } else {
        mHeadLineLabel.mStringTop = sHeadLineNewFileLabel.mStringTop;
        s8 state2 = mHeadLineStateMachine.mState;
        if (state2 != 0) {
            if (state2 == 2) goto L37;
            goto L39;
        }
    }
    mHeadLineStateMachine.change(1);
    goto L39;
L37:;
    enterHeadLineIn();
L39:;
    mDecideAnim.mLayout = mLayout;
    mDecideAnim.mIndex = 0xD;
    mDecideAnim.mMode = 0;
    mDecideAnim.play(1.0f);
    s32 selectedFile = mSelectedFile;
    mFiles[safeIndex(selectedFile, 3)]->mStateMachine.change(FileSelectBtn::cState_Decide);
    bool v8 = sSaveMgr->mSaveData.mFiles[mSelectedFile].isNew();
    if (v8 && sSaveMgr->mSaveData.mFiles[mSelectedFile].mPlayerInfo.isNameEmpty()) {
        nw::lyt::Pane* pane5 = mLayout->findPane(sSageIconPaneName);
        mLayout->setPaneVisible(pane5, 0);
        nw::lyt::Pane* pane6 = mLayout->findPane(sEmblemIconPaneName);
        mLayout->setPaneVisible(pane6, 0);
        return;
    }
    s32 hasSage = 0;
    s32 sage = hasSage;
    do {
        u32* eventFlags = &sSaveMgr->mSaveData.mFiles[mSelectedFile].mEventFlags[0];
        s32 eventFlagIndex = getEventFlagIndex(sFileSelectSageFlags[sage]);
        if ((s32)(eventFlags[((u32)eventFlagIndex >> 5)] & lsl(1, eventFlagIndex & 0x1F)) == 0) {
            mIconAnims[safeIndex(sage, 0xB)].showFirstFrame();
        } else {
            mIconAnims[safeIndex(sage, 0xB)].showLastFrame();
            hasSage = 1;
        }
        sage++;
    } while (sage < 8);
    AnimLayout* layout = mLayout;
    if (hasSage != 0) {
        nw::lyt::Pane* pane3 = layout->findPane(sSageIconPaneName);
        mLayout->setPaneVisible(pane3, 1);
        nw::lyt::Pane* pane4 = mLayout->findPane(sEmblemIconPaneName);
        mLayout->setPaneVisible(pane4, 0);
        return;
    }
    nw::lyt::Pane* pane = layout->findPane(sSageIconPaneName);
    mLayout->setPaneVisible(pane, 0);
    nw::lyt::Pane* pane2 = mLayout->findPane(sEmblemIconPaneName);
    mLayout->setPaneVisible(pane2, 1);
    for (s32 i = 8; i < 0xB; i++) {
        if (sSaveMgr->mSaveData.mFiles[mSelectedFile].mPlayer.mItemLevels[sFileSelectCheckOnTracks[i + 2]] == 0) {
            mIconAnims[safeIndex(i, 0xB)].showFirstFrame();
        } else {
            mIconAnims[safeIndex(i, 0xB)].showLastFrame();
        }
    }
}

void FileSelectB::executeDeleteCommandDecide()
{
    if (!mDeleteAnim.isPlaying()) mStateMachine.change(0xC);
}

void FileSelectB::enterStartCopyChoice()
{
    mHeadLineLabel.mStringTop = sHeadLineCopyChoiceLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    mHeadLineAnim.mMode = 0;
    mHeadLineAnim.play(1.0f);
    s32 selectedFile = mSelectedFile;
    mFiles[safeIndex(selectedFile, 3)]->mStateMachine.change(FileSelectBtn::cState_CopyMaster);
    mCopyAnim.mLayout = mLayout;
    mCopyAnim.mIndex = 0x1E;
    mCopyAnim.mMode = 1;
    mCopyAnim.play(1.0f);
    s32 otherFile = 3 - mCopyFile - mSelectedFile;
    GameLayout* layout = mFiles[safeIndex(otherFile, 3)]->mLayout->mLayout;
    nw::lyt::Pane* pane = mLayout->findPane(sFileSelectBPaneNames[otherFile]);
    pane->removeChild(layout->mRootPane);
    GameLayout* layout2 = mFiles[safeIndex(otherFile, 3)]->mLayout->mLayout;
    nw::lyt::Pane* pane2 = mLayout->findPane(sCopyFileOnePaneName);
    pane2->appendChild(layout2->mRootPane);
    FileSelectBtn* otherButton = mFiles[safeIndex(otherFile, 3)];
    if ((u8)otherButton->mState == 0 && (u8)otherButton->mNextState == 0) {
        mFiles[safeIndex(otherFile, 3)]->mNextState = 1;
        mFiles[safeIndex(otherFile, 3)]->mStateMachine.change(FileSelectBtn::cState_CopyChoice);
    }
    s32 copyFile = mCopyFile;
    GameLayout* layout3 = mFiles[safeIndex(copyFile, 3)]->mLayout->mLayout;
    nw::lyt::Pane* pane3 = mLayout->findPane(sFileSelectBPaneNames[copyFile]);
    pane3->removeChild(layout3->mRootPane);
    s32 copyFile2 = mCopyFile;
    GameLayout* layout4 = mFiles[safeIndex(copyFile2, 3)]->mLayout->mLayout;
    nw::lyt::Pane* pane4 = mLayout->findPane(sCopyFileTwoPaneName);
    pane4->appendChild(layout4->mRootPane);
    s32 copyFile3 = mCopyFile;
    FileSelectBtn* copyButton = mFiles[safeIndex(copyFile3, 3)];
    if ((u8)copyButton->mState == 0 && (u8)copyButton->mNextState == 0) {
        mFiles[safeIndex(copyFile3, 3)]->mNextState = 1;
        s32 copyFile4 = mCopyFile;
        mFiles[safeIndex(copyFile4, 3)]->mStateMachine.change(FileSelectBtn::cState_CopyChoice);
    }
    mDecideAnim.mLayout = mLayout;
    mDecideAnim.mIndex = 0xF;
    mDecideAnim.mMode = 0;
    mDecideAnim.play(1.0f);
    FileSelectBStartButton* startButton = mStartButton;
    if ((u8)startButton->mState == 3 && (u8)startButton->mNextState == 3) startButton->requestOut();
    for (s32 i = 0; i < 6; i++) {
        FileSelectBButton* button = mButtons[safeIndex(i, 6)];
        if ((u8)button->mState == 3 && (u8)button->mNextState == 3) mButtons[safeIndex(i, 6)]->requestOut();
    }
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
}
