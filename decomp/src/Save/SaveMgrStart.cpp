#include "Library/SaveDataFormatInfo.hpp"
#include "Raw.hpp"
#include "Save/SaveState.hpp"
#include "Save/SaveThread.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Types.hpp"

// Checks the format of the save data; if it is another one, it is formatted anew.
void SaveMgr::start(SaveThread* thread)
{
    s32 directoryNumMax;
    s32 isDuplicateAll[1];
    s32 fileNumMax[2];
    if (mThread) {
        mWasCreated = false;
        if (mNeedsLoad && (u32)mState <= 1) mState = cSaveState_Load;
        mSaveData.deactivateFiles();
        return;
    }
    mThread = thread;
    field<s32>(fileNumMax, 0x0) = 0;
    directoryNumMax = 0;
    field<u8>(isDuplicateAll, 0x0) = 0;
    s32 result = nn::fs::getSaveDataFormatInfo((s32*)fileNumMax, &directoryNumMax, (bool*)isDuplicateAll) & (s32)0x80000000;
    if (result >= 0) {
        result = field<s32>(fileNumMax, 0x0);
        if (result == 4) {
            result = directoryNumMax;
            if (result == 1) {
                result = field<u8>(isDuplicateAll, 0x0);
                if (result != 0) {
                    mState = cSaveState_Mount;
                    return;
                }
            }
        }
    }
    mState = cSaveState_Format;
}
