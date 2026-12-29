#include "Library/RomFsArchiveParts.hpp"

#include "Library/RomArchiveMount.hpp"
#include "Library/RomFsArchive.hpp"
#include "Library/RomFsArchiveInit.hpp"
#include "Library/ServerFile.hpp"
#include "Library/UnitHeap.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nn::fs::RomFsArchive::RomFsArchive()
{
    mPriority = 0;
    mStorage = NULL;
    mTables.mDirectories.mBucketOffset[0] = 0;
    mTables.mDirectories.mBucketOffset[1] = 0;
    mTables.mDirectories.mBucketNum = 0;
    mTables.mDirectories.mBucketStorage = NULL;
    mTables.mDirectories.mEntryOffset[0] = 0;
    mTables.mDirectories.mEntryOffset[1] = 0;
    mTables.mDirectories.mEntrySize = 0;
    mTables.mDirectories.mEntryStorage = NULL;
    field<s32>(this, 0x40) = 0;
    field<s32>(this, 0x44) = 0;
    mTables.mFiles.mBucketOffset[0] = 0;
    mTables.mFiles.mBucketOffset[1] = 0;
    mTables.mFiles.mBucketNum = 0;
    mTables.mFiles.mBucketStorage = NULL;
    mTables.mFiles.mEntryOffset[0] = 0;
    mTables.mFiles.mEntryOffset[1] = 0;
    mTables.mFiles.mEntrySize = 0;
    mTables.mFiles.mEntryStorage = NULL;
    field<s32>(this, 0x68) = 0;
    field<s32>(this, 0x6C) = 0;
    mFileHeap.mNode.mPrev = NULL;
    mFileHeap.mNode.mNext = NULL;
    mFileHeap.mParent = NULL;
    mFileHeap.mChildren = NULL;
    mFileHeap.mOptions = 0;
    mFileHeap.mFreeUnits = 0;
    mFileHeap.mLock.mLock = 0;
    mFileHeap.mLock.mOwner = 0;
    mFileHeap.mLock.mLockCount = -1;
    mDirectoryHeap.mNode.mPrev = NULL;
    field<s32>(this, 0xB8) = (s32)data_006EFCEC;
    mDirectoryHeap.mNode.mNext = NULL;
    mDirectoryHeap.mParent = NULL;
    mDirectoryHeap.mChildren = NULL;
    mDirectoryHeap.mOptions = 0;
    mDirectoryHeap.mFreeUnits = 0;
    mDirectoryHeap.mLock.mLock = 0;
    mDirectoryHeap.mLock.mOwner = 0;
    mDirectoryHeap.mLock.mLockCount = -1;
    mStoragesByPriority[0] = NULL;
    field<s32>(this, 0xF4) = (s32)data_006EFCEC;
    mStoragesByPriority[1] = NULL;
    mStoragesByPriority[2] = NULL;
    mStoragesByPriority[3] = NULL;
    mStoragesByPriority[4] = NULL;
}

// Wraps an open file; closes it if there is no room left.
s32 nn::fs::RomFsArchive::createStorage(nn::fs::ServerFile** out, s32 file)
{
    s32 v3;
    void* p = sFileStorageUnitHeap.allocate();
    if (!p) {
        s32 v2 = ::svc<0x23, 0x1>(v3, file);
        return (s32)(s32)0xD8604659;
    }
    field<s32>(p, 0x0) = (s32)data_006EFAFC;
    field<s32>(p, 0x4) = file;
    *out = (nn::fs::ServerFile*)p;
    return 0;
}

void nn::fs::RomFsArchive::destroy()
{
    vcall<void>(this, 0x34);
    nn::fnd::UnitHeap* sArchiveHeap2 = sArchiveHeap;
    sArchiveHeap2->mLock.enter();
    field<s32>(this, 0x0) = sArchiveHeap2->mFreeUnits;
    sArchiveHeap2->mFreeUnits = (s32)this;
    sArchiveHeap2->mUsedNum--;
    sArchiveHeap2->mLock.leave();
}
