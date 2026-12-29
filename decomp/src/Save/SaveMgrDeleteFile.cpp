#include "Save/SaveState.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "System/BitFlag32.hpp"
#include "Types.hpp"

bool SaveMgr::deleteFile(s32 file)
{
    if (!mThread || !mIsMounted || (u32)mState > 1) return false;
    mSaveData.resetFile(file);
    mFileNum = file;
    mFile = &mSaveData.mFiles[file];
    sead::BitFlag32* flags = &mSaveData.mFileFlags[file];
    flags->mBits |= 7;
    mState = cSaveState_Save;
    mKeepsLastFile = true;
    return true;
}
