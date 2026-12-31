#include "Layout/FileSelectLayoutMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/FileStateOne.hpp"

void FileSelectBtn::enterCopyChoiced()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0xB;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void FileSelectBtn::enterDeleteDecide()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 8;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
    FileStateOne* fileState = mFileState;
    fileState->mWaitAnim.play(1.0f);
    fileState->mWaitInOutAnim.mLayout = fileState->mLayout;
    fileState->mWaitInOutAnim.mIndex = 2;
    fileState->mWaitInOutAnim.mMode = 0;
    fileState->mWaitInOutAnim.play(1.0f);
}

void FileSelectBtn::enterDeleteFinish()
{
    sFileSelectLayoutMgr->hideFile();
    mFileState->mChangeAnim.play(1.0f);
    FileStateOne* fileState = mFileState;
    fileState->mWaitAnim.stop();
    fileState->mWaitInOutAnim.mLayout = fileState->mLayout;
    fileState->mWaitInOutAnim.mIndex = 4;
    fileState->mWaitInOutAnim.mMode = 0;
    fileState->mWaitInOutAnim.play(1.0f);
    FileStateOne* fileState2 = mFileState;
    if (!fileState2->mIsHardMode) return;
    fileState2->mIsHardMode = false;
    fileState2->mHardModeAnim.mMode = 2;
    fileState2->mHardModeAnim.play(1.0f);
}

void FileSelectBtn::enterDeleteToWait()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0xD;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}
