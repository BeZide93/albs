#include "Library/RomFsArchiveInit.hpp"

#include "Actor/EventPlayerFunctions.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/RomFsArchive.hpp"
#include "Library/ServerFile.hpp"
#include "Library/UnitHeap.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_00704940[];
extern s32 data_007149A4;
extern nn::fnd::UnitHeap sArchiveUnitHeap;

// Reads the header at the start of the image; with a cache, the tables are read into the work buffer.
s32 nn::fs::RomFsArchive::initialize(nn::fs::ServerFile* storage, s32 maxFiles, s32 maxDirectories, s32 workBuffer, s32 workBufferSize, bool isCacheUsed)
{
    s32 b80;
    s32 readSize;
    s32 header[10];
    s32 b50[11];
    s32 neededSize;
    s32 v = workBuffer;
    s32 result = storage->read(&readSize, 0, 0, header, 0x28);
    if ((s32)((u32)result >> 0x1F) == 0) {
        s32 readSize2 = readSize;
        if (readSize2 != 0x28) {
            result = (s32)(s32)0xC8A04554;
        } else {
            s32 v4 = 0;
            if (isCacheUsed) {
                s32 v5 = storage->read(&b80, 0, 0, b50, 0x28);
                neededSize = -1;
                if ((v5 & (s32)0x80000000) < 0 || b80 != 0x28) goto L36;
                s32 v8 = field<s32>(b50, 0x8) + field<s32>(b50, 0x10);
                s32 v9 = field<s32>(b50, 0x18) + field<s32>(b50, 0x20);
                v4 = v9 + v8;
                if (v9 + v8 < 0) goto L36;
            }
            neededSize = (maxFiles << 5) + maxDirectories * 0x18 + v4;
        L36:;
            if ((u32)neededSize > (u32)workBufferSize) {
                result = (s32)(s32)0xD8604659;
            } else {
                if (!isCacheUsed) {
                    s32 v10 = field<s32>(header, 0x8);
                    mDirectoryBuckets.mOffset = field<s32>(header, 0x4);
                    mDirectoryBuckets.mMemory = NULL;
                    mDirectoryBuckets.mSize = v10;
                    mDirectoryBuckets.mArchive = this;
                    s32 v11 = field<s32>(header, 0x10);
                    mDirectoryEntries.mOffset = field<s32>(header, 0xC);
                    mDirectoryEntries.mMemory = NULL;
                    mDirectoryEntries.mSize = v11;
                    mDirectoryEntries.mArchive = this;
                    s32 v12 = field<s32>(header, 0x18);
                    mFileBuckets.mOffset = field<s32>(header, 0x14);
                    mFileBuckets.mMemory = NULL;
                    mFileBuckets.mSize = v12;
                    mFileBuckets.mArchive = this;
                    s32 v13 = field<s32>(header, 0x20);
                    mFileEntries.mOffset = field<s32>(header, 0x1C);
                    mFileEntries.mMemory = NULL;
                    mFileEntries.mSize = v13;
                    mFileEntries.mArchive = this;
                } else {
                    result = storage->read(&readSize, readSize2, readSize2 >> 0x1F, (void*)v, field<s32>(header, 0x8));
                    if ((s32)((u32)result >> 0x1F) != 0) return result;
                    s32 v15 = field<s32>(header, 0x8);
                    b80 = v;
                    void* p = (void*)(v15 + v);
                    s32 v16 = readSize2 + readSize;
                    result = storage->read(&readSize, v16, v16 >> 0x1F, p, field<s32>(header, 0x10));
                    if ((s32)((u32)result >> 0x1F) != 0) return result;
                    void* p2 = (u8*)p + field<s32>(header, 0x10);
                    s32 v18 = v16 + readSize;
                    result = storage->read(&readSize, v18, v18 >> 0x1F, p2, field<s32>(header, 0x18));
                    if ((s32)((u32)result >> 0x1F) != 0) return result;
                    void* p3 = (u8*)p2 + field<s32>(header, 0x18);
                    s32 v20 = v18 + readSize;
                    result = storage->read(&readSize, v20, v20 >> 0x1F, p3, field<s32>(header, 0x20));
                    if ((s32)((u32)result >> 0x1F) != 0) return result;
                    s32 v22 = b80;
                    s32 v23 = field<s32>(header, 0x8);
                    v = (s32)((u8*)p3 + field<s32>(header, 0x20));
                    mDirectoryBuckets.mArchive = NULL;
                    mDirectoryBuckets.mMemory = (u8*)v22;
                    mDirectoryBuckets.mSize = v23;
                    mDirectoryBuckets.mOffset = (s32)this;
                    s32 v24 = field<s32>(header, 0x10);
                    mDirectoryEntries.mArchive = NULL;
                    mDirectoryEntries.mSize = v24;
                    mDirectoryEntries.mMemory = (u8*)p;
                    mDirectoryEntries.mOffset = (s32)this;
                    s32 v25 = field<s32>(header, 0x18);
                    mFileBuckets.mArchive = NULL;
                    mFileBuckets.mSize = v25;
                    mFileBuckets.mMemory = (u8*)p2;
                    mFileBuckets.mOffset = (s32)this;
                    s32 v26 = field<s32>(header, 0x20);
                    mFileEntries.mArchive = NULL;
                    mFileEntries.mSize = v26;
                    mFileEntries.mMemory = (u8*)p3;
                    mFileEntries.mOffset = (s32)this;
                }
                s32 directoryHashSize = field<s32>(header, 0x8);
                s32 fileHashSize = field<s32>(header, 0x18);
                s32 directoryEntrySize = field<s32>(header, 0x10);
                s32 fileEntrySize = field<s32>(header, 0x20);
                mTables.mDirectories.mBucketStorage = &mDirectoryBuckets;
                mTables.mDirectories.mBucketOffset[0] = 0;
                mTables.mDirectories.mBucketNum = (u32)directoryHashSize >> 2;
                mTables.mDirectories.mBucketOffset[1] = 0;
                mTables.mDirectories.mEntryStorage = &mDirectoryEntries;
                mTables.mDirectories.mEntrySize = directoryEntrySize;
                mTables.mDirectories.mEntryOffset[0] = 0;
                mTables.mDirectories.mEntryOffset[1] = 0;
                mTables.mFiles.mBucketOffset[0] = 0;
                mTables.mFiles.mBucketStorage = &mFileBuckets;
                mTables.mFiles.mEntryStorage = &mFileEntries;
                mTables.mFiles.mBucketOffset[1] = 0;
                mTables.mFiles.mBucketNum = (u32)fileHashSize >> 2;
                mTables.mFiles.mEntryOffset[0] = 0;
                mTables.mFiles.mEntryOffset[1] = 0;
                mTables.mFiles.mEntrySize = fileEntrySize;
                mFileHeap.initialize(32, v, maxFiles << 5, 4, 0);
                mFileHeap.mLock.initialize();
                mDirectoryHeap.initialize(0x18, v + (maxFiles << 5), maxDirectories * 0x18, 4, 0);
                mDirectoryHeap.mLock.initialize();
                mBodyOffset = field<s32>(header, 0x24);
                s32 v39 = func_0010FC68((sead::Vector3f*)&mPriority);
                if ((s32)((u32)v39 >> 0x1F) != 0) nn::err::throwFatalErr(v39, 0x10F5C8);
                s32 priority = mPriority;
                s32 v43 = priority;
                if (v43 == 0) priority = 2;
                if (v43 >= 0) {
                    if (v43 > 0) priority = priority <= 8 ? 3 : 4;
                } else {
                    priority = priority >= -8 ? 1 : 0;
                }
                mStoragesByPriority[priority] = storage;
                result = 0;
                mStorage = storage;
            }
        }
    }
    return result;
}

// Memory for one archive; there is room for 16.
nn::fs::RomFsArchive* nn::fs::RomFsArchive::allocate()
{
    sArchiveHeapLock.enter();
    if ((data_007149A4 & 1) == 0 && __cxa_guard_acquire((s32*)&data_007149A4) != 0) {
        sArchiveUnitHeap.mNode.mPrev = NULL;
        sArchiveUnitHeap.mNode.mNext = NULL;
        sArchiveUnitHeap.mParent = NULL;
        sArchiveUnitHeap.mChildren = NULL;
        sArchiveUnitHeap.mOptions = 0;
        sArchiveUnitHeap.mFreeUnits = 0;
        sArchiveUnitHeap.mLock.mLock = 0;
        (s32&)sArchiveUnitHeap = (s32)data_006EFCEC;
        sArchiveUnitHeap.mLock.mLockCount = -1;
        sArchiveUnitHeap.mLock.mOwner = 0;
        sArchiveUnitHeap.initialize(0x130, (s32)data_00704940, 0x1300, 4, 0);
        sArchiveUnitHeap.mLock.initialize();
    }
    sArchiveHeap = &sArchiveUnitHeap;
    void* p = sArchiveUnitHeap.allocate();
    sArchiveHeapLock.leave();
    return (nn::fs::RomFsArchive*)p;
}
