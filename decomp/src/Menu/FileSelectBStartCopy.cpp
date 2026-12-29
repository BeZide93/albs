#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/FileSelectLayoutMgr.hpp"
#include "Layout/GameLayout.hpp"
#include "Library/GxCommands.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectB.hpp"
#include "Menu/FileSelectBButton.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBStartButton.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/FileStateOne.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void FileSelectB::enterCopyFull()
{
    selectButton(0, false);
    mIsKeyControl = true;
    setWindowFocusEnabled(sWindowFocusMgr, true);
}

void FileSelectB::enterCopyWait()
{
    selectButton(0, false);
    mIsKeyControl = true;
    setWindowFocusEnabled(sWindowFocusMgr, true);
}

void FileSelectB::enterDeleting()
{

}

void FileSelectB::executeModeSelected()
{
    s32 selectedFile = mSelectedFile;
    FileStateOne* fileState = mFiles[safeIndex(selectedFile, 3)]->mFileState;
    bool v = fileState->mHardModeAnim.isPlaying();
    if (!v || fileState->mHardModeAnim.getRate() == 0.0f) {
        FileSelectBButton* buttons = mButtons[3];
        if ((u8)buttons->mState == 0 && (u8)buttons->mNextState == 0) {
            FileSelectBButton* buttons2 = mButtons[4];
            if ((u8)buttons2->mState == 0 && (u8)buttons2->mNextState == 0) mStateMachine.change(5);
        }
    }
}

void FileSelectB::enterStartCopy()
{
    mHeadLineLabel.mStringTop = sHeadLineCopyWaitLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    if ((u8)mStateMachine.mPrevState == 6) {
        mHeadLineAnim.mMode = 0;
        mHeadLineAnim.play(1.0f);
        s32 selectedFile = mSelectedFile;
        mFiles[safeIndex(selectedFile, 3)]->mStateMachine.change(FileSelectBtn::cState_CopyMaster);
        mCopyAnim.mLayout = mLayout;
        mCopyAnim.mIndex = 0x1E;
        mCopyAnim.mMode = 1;
        mCopyAnim.play(1.0f);
        s32 copyFile = mCopyFile;
        GameLayout* layout = mFiles[safeIndex(copyFile, 3)]->mLayout->mLayout;
        nw::lyt::Pane* pane = mLayout->findPane(sFileSelectBPaneNames[copyFile]);
        pane->removeChild(layout->mRootPane);
        s32 copyFile2 = mCopyFile;
        GameLayout* layout2 = mFiles[safeIndex(copyFile2, 3)]->mLayout->mLayout;
        nw::lyt::Pane* pane2 = mLayout->findPane(sCopyFileOnePaneName);
        pane2->appendChild(layout2->mRootPane);
        s32 copyFile3 = mCopyFile;
        FileSelectBtn* targetFile = mFiles[safeIndex(copyFile3, 3)];
        if ((u8)targetFile->mState == 0 && (u8)targetFile->mNextState == 0) {
            mFiles[safeIndex(copyFile3, 3)]->mNextState = 1;
            s32 copyFile4 = mCopyFile;
            mFiles[safeIndex(copyFile4, 3)]->mStateMachine.change(FileSelectBtn::cState_CopyDest);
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
    } else {
        s32 copyFile5 = mCopyFile;
        mFiles[safeIndex(copyFile5, 3)]->mStateMachine.change(FileSelectBtn::cState_CopyChoiced);
        s32 copyFile6 = mCopyFile;
        if (copyFile6 == 2 || (mSelectedFile == 2 && copyFile6 == 1)) {
            mCopyAnim.mLayout = mLayout;
            mCopyAnim.mIndex = 0x1F;
            mCopyAnim.mMode = 0;
            mCopyAnim.play(1.0f);
        }
        for (s32 j = 0; j < 3; j++) {
            if (mSelectedFile != j && mCopyFile != j) {
                FileSelectBtn* otherFile = mFiles[safeIndex(j, 3)];
                s8 state2 = otherFile->mState;
                if (state2 == 1 || (state2 == 3 && (u8)otherFile->mNextState == 3)) mFiles[safeIndex(j, 3)]->requestOut();
            }
        }
    }
    FileSelectBButton* buttons2 = mButtons[0];
    if ((u8)buttons2->mState == 0 && (u8)buttons2->mNextState == 0) buttons2->mNextState = 1;
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
}

void FileSelectB::executeStartCopyFull()
{
    if (!mDecideAnim.isPlaying() && !mFileFullAnim.isPlaying()) mStateMachine.change(0x12);
}
