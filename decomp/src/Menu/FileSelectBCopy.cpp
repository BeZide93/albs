#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/FileSelectLayoutMgr.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/GxCommands.hpp"
#include "Menu/FileSelectB.hpp"
#include "Menu/FileSelectBButton.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/FileStateOne.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void FileSelectB::executeAnimToSelected()
{
    bool v = mDecideAnim.isPlaying();
    if (!v) {
        s32 selectedFile = mSelectedFile;
        FileSelectBtn** p = &mFiles[safeIndex(selectedFile, 3)];
        if ((u8)(*p)->mStateMachine.mState == 3) {
            bool v3 = sSaveMgr->mSaveData.mFiles[selectedFile].isNew();
            if (!v3 || !sSaveMgr->mSaveData.mFiles[mSelectedFile].mPlayerInfo.isNameEmpty()) {
                mStateMachine.change(6);
                return;
            }
            if (!sSaveMgr->mSaveData.mIsHardModeUnlocked) {
                mStateMachine.change(5);
                return;
            }
            mStateMachine.change(3);
        }
    }
}

void FileSelectB::enterAnimToWait()
{
    mHeadLineLabel.mStringTop = sHeadLineWaitLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    mDecideAnim.mLayout = mLayout;
    mDecideAnim.mIndex = 0xE;
    mDecideAnim.mMode = 0;
    mDecideAnim.play(1.0f);
    s32 selectedFile = mSelectedFile;
    mFiles[safeIndex(selectedFile, 3)]->mStateMachine.change(FileSelectBtn::cState_Cancel);
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
    if (!mIsHardMode) return;
    mIsHardMode = false;
    s32 selectedFile2 = mSelectedFile;
    FileStateOne* fileState = mFiles[safeIndex(selectedFile2, 3)]->mFileState;
    fileState->mIsHardMode = false;
    fileState->mHardModeAnim.mMode = 2;
    fileState->mHardModeAnim.play(1.0f);
}

void FileSelectB::enterCopyCancel()
{
    mHeadLineLabel.mStringTop = sHeadLineSelectedLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    mHeadLineAnim.mMode = 2;
    mHeadLineAnim.play(1.0f);
    s32 selectedFile = mSelectedFile;
    mFiles[safeIndex(selectedFile, 3)]->mStateMachine.change(FileSelectBtn::cState_CopyCancel);
    s32 copyFile = mCopyFile;
    FileSelectBtn* targetFile = mFiles[safeIndex(copyFile, 3)];
    s8 state2 = targetFile->mState;
    if (state2 == 1 || (state2 == 3 && (u8)targetFile->mNextState == 3)) mFiles[safeIndex(copyFile, 3)]->requestOut();
    if (mCopyTargetNum == 2) {
        s32 otherFile = 3 - mSelectedFile - mCopyFile;
        FileSelectBtn* otherButton = mFiles[safeIndex(otherFile, 3)];
        s8 state3 = otherButton->mState;
        if (state3 == 1 || (state3 == 3 && (u8)otherButton->mNextState == 3)) mFiles[safeIndex(otherFile, 3)]->requestOut();
    }
    mDecideAnim.mLayout = mLayout;
    mDecideAnim.mIndex = 0xF;
    mDecideAnim.mMode = 2;
    mDecideAnim.play(1.0f);
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
}

void FileSelectB::enterCopyChoice()
{
    for (s32 i = 0; i < 3; i++) {
        if (mSelectedFile != i) {
            FileSelectBtn* file = mFiles[safeIndex(i, 3)];
            file->mTouchArea->reset();
            TouchArea* touchArea = file->mTouchArea;
            touchArea->mFlags |= 64;
        }
    }
    mIsKeyControl = true;
    setWindowFocusEnabled(sWindowFocusMgr, true);
    selectFile(3 - mCopyFile - mSelectedFile);
}

void FileSelectB::enterCopyDecide()
{
    mHeadLineLabel.mStringTop = sHeadLineCopyingLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    s32 copyFile = mCopyFile;
    mFiles[safeIndex(copyFile, 3)]->mStateMachine.change(FileSelectBtn::cState_CopyDecide);
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
}

void FileSelectB::enterCopyFinish()
{
    mHeadLineLabel.mStringTop = sHeadLineCopyFinishLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    s32 selectedFile = mSelectedFile;
    FileSelectBtn* sourceFile = mFiles[safeIndex(selectedFile, 3)];
    s8 state2 = sourceFile->mState;
    if (state2 == 1 || (state2 == 3 && (u8)sourceFile->mNextState == 3)) mFiles[safeIndex(selectedFile, 3)]->requestOut();
    mCopyAnim.mLayout = mLayout;
    mCopyAnim.mIndex = 0x1E;
    mCopyAnim.mMode = 0;
    mCopyAnim.play(1.0f);
    s32 copyFile = mCopyFile;
    mFiles[safeIndex(copyFile, 3)]->mStateMachine.change(FileSelectBtn::cState_CopyFinish);
    FileSelectBButton* buttons = mButtons[0];
    if ((u8)buttons->mState == 0 && (u8)buttons->mNextState == 0) buttons->mNextState = 1;
    selectButton(0, false);
}

void FileSelectB::enterDeleteWait()
{
    selectButton(7, false);
    mIsKeyControl = true;
    setWindowFocusEnabled(sWindowFocusMgr, true);
    mCommandFrames = 0;
}
