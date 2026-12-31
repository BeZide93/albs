#include "Raw.hpp"
#include "Resource/ArchiveResource.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::FileDevice* GameResourceMgr::findDevice(const sead::SafeString& path, s32 index)
{
    s32 b18[1];
    sead::FileDevice* fileDevice;
    s32 isLockNeeded = 1;
    if (index < 0 || !mArchives[index]) {
        fileDevice = mFileDevice;
    } else {
        isLockNeeded = 0;
        fileDevice = &mArchives[index]->mFileDevice;
    }
    sead::CriticalSection* criticalSection = NULL;
    if (isLockNeeded != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    field<u8>(b18, 0x0) = 0;
    if (!fileDevice->tryIsExistFile((bool*)b18, path) || field<u8>(b18, 0x0) == 0) fileDevice = NULL;
    if (criticalSection) criticalSection->unlock();
    return fileDevice;
}
