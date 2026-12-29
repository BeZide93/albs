#include "Menu/FileSelectBtn.hpp"
#include "Menu/FileStateOne.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Types.hpp"

void FileSelectBtn::enterCancel()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 7;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void FileSelectBtn::enterDecide()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 4;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void FileSelectBtn::executeCopyChoiced()
{
    if (!mAnim.isPlaying()) mStateMachine.change(cState_CopyDest);
}

void FileSelectBtn::executeDeleteDecide()
{

}

void FileSelectBtn::executeDeleteFinish()
{
    s32 a3;                                                 // the declaration lacks this one
    s32 a2;                                                 // the declaration lacks this one
    if ((s32)mStateMachine.mTimer != 8) return;
    mFileState->setFile(mFile, a2, a3);
}

void FileSelectBtn::executeDeleteToWait()
{
    if (!mAnim.isPlaying()) mStateMachine.change(cState_Wait);
}

void FileSelectBtn::enterCopyDest()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0xB;
    mAnim.mMode = 3;
    mAnim.play(1.0f);
}

void FileSelectBtn::enterSelected()
{

}

void FileSelectBtn::enterKeyOnCopy()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0xA;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void FileSelectBtn::enterCopyCancel()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 6;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void FileSelectBtn::enterCopyChoice()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 9;
    mAnim.mMode = 0;
    mAnim.showFirstFrame();
}

void FileSelectBtn::enterCopyDecide()
{
    FileStateOne* fileState = mFileState;
    fileState->mWaitAnim.play(1.0f);
    fileState->mWaitInOutAnim.mLayout = fileState->mLayout;
    fileState->mWaitInOutAnim.mIndex = 2;
    fileState->mWaitInOutAnim.mMode = 0;
    fileState->mWaitInOutAnim.play(1.0f);
}

void FileSelectBtn::enterCopyFinish()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0xC;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
    mFileState->mChangeAnim.play(1.0f);
    FileStateOne* fileState = mFileState;
    fileState->mWaitAnim.stop();
    fileState->mWaitInOutAnim.mLayout = fileState->mLayout;
    fileState->mWaitInOutAnim.mIndex = 4;
    fileState->mWaitInOutAnim.mMode = 0;
    fileState->mWaitInOutAnim.play(1.0f);
    if (field<u8>(sSaveMgr, (s16)mFile * (s16)0x581 * 4 + 0x1742) != 0) {
        FileStateOne* fileState2 = mFileState;
        fileState2->mIsHardMode = true;
        fileState2->mHardModeAnim.mMode = 0;
        fileState2->mHardModeAnim.play(1.0f);
    }
    mNeedsUpdate = true;
}

void FileSelectBtn::enterCopyMaster()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 5;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}
