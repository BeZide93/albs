#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Library/Crc32.hpp"
#include "Math/Crc.hpp"
#include "Menu/CtpkFile.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Save/SaveState.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "System/BitFlag32.hpp"
#include "System/SleepState.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

bool SaveMgr::save(s32 entrance)
{
    if (!mFile->mIsInactive) {
        if (sSleepMgr->mState != cSleepState_None || !mThread || !mIsMounted || (u32)mState > 1) return false;
        mLastSaveFrame = sStageMgr->mFrame;
        if (storeFile(entrance)) {
            sead::BitFlag32* flags = &mSaveData.mFileFlags[mFileNum];
            flags->mBits |= 1;
        }
        SaveFile* file = mFile;
        mSavedLifeMax = file->mPlayer.mLifeMax;
        ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
        if (sShadowLinkMgr2) {
            sShadowLinkMgr2->save(&file->mShadowLinkList);
            SaveFile* file2 = mFile;
            s32 checksum = file2->mShadowLinkList.mChecksum;
            file2->mShadowLinkList.mChecksum = calcCrc32(&file2->mShadowLinkList, 0x5FC);
            if (file2->mShadowLinkList.mChecksum != checksum) {
                sead::BitFlag32* flags2 = &mSaveData.mFileFlags[mFileNum];
                flags2->mBits |= 2;
            }
        }
        if ((s32)(mSaveData.mFileFlags[mFileNum].mBits & 3) != 0) {
            mState = cSaveState_Save;
            return true;
        }
    }
    return true;
}
