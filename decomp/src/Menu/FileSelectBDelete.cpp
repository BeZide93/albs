#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Menu/FileSelectB.hpp"
#include "Menu/FileSelectBButton.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/FileStateOne.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void FileSelectB::executeAnimToDelete()
{
    if (!mDecideAnim.isPlaying() && !mDeleteAnim.isPlaying()) mStateMachine.change(0xA);
}

void FileSelectB::executeDeleteCancel()
{
    if (!mDecideAnim.isPlaying() && !mDeleteAnim.isPlaying()) mStateMachine.change(6);
}

void FileSelectB::executeDeleteDecide()
{
    s32 selectedFile = mSelectedFile;
    bool v = mFiles[safeIndex(selectedFile, 3)]->mAnim.isPlaying();
    if (!v && sSaveMgr->deleteFile(mSelectedFile)) mStateMachine.change(0xD);
}

void FileSelectB::executeDeleteFinish()
{
    if (field<u8>(sWindowFocusMgr, 0xA4) == 0) {
        FileSelectBButton* buttons = mButtons[0];
        if (!buttons->mIsDecided && !buttons->mIsKeyDecided) {
            s32 selectedFile = mSelectedFile;
            bool v = mFiles[safeIndex(selectedFile, 3)]->mFileState->mChangeAnim.isPlaying();
            if (!v) mIsKeyControl = true;
            setWindowFocusEnabled(sWindowFocusMgr, true);
        }
    }
    updateTouch();
    u8 padIndex = mPadIndex;
    if (mIsKeyControl && (s32)(sPadMgr->mPads[padIndex].mBase.mPadTrig & 1) != 0) {
        decideButton();
        return;
    }
    if (mButtons[0]->mIsDecided) {
        closeButtons();
        mStateMachine.change(0xF);
        sSoundMgr->playSE(sead::SafeString("SE_S_DECIDE"), NULL);
    }
}
