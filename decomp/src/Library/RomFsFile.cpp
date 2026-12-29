#include "Library/RomFsFile.hpp"

#include "Library/RomFsArchive.hpp"
#include "Library/ServerFile.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nn::fs::RomFsFile::openLinkFile(s32* outFile)
{
    nn::fs::RomFsArchive* archive = mArchive;
    return archive->openLinkFile(outFile);
}

// The archive opens its own file once for each range of priorities.
s32 nn::fs::RomFsFile::setPriority(s32 priority)
{
    nn::fs::RomFsFile* self = this;
    nn::fs::ServerFile* storage;
    s32 linkFile[2];
    s32 result;
    nn::fs::RomFsFile* romFsFile = self;
    nn::fs::RomFsArchive* archive = self->mArchive;
    if (priority == 0) self = (nn::fs::RomFsFile*)2;
    if (priority >= 0) {
        if (priority > 0) self = priority <= 8 ? (nn::fs::RomFsFile*)3 : (nn::fs::RomFsFile*)4;
    } else {
        self = priority >= -8 ? (nn::fs::RomFsFile*)1 : NULL;
    }
    if (!archive->mStoragesByPriority[(s32)self]) {
        field<s32>(linkFile, 0x0) = 0;
        result = archive->openLinkFile((s32*)linkFile);
        if ((s32)((u32)result >> 0x1F) != 0) goto L3F;
        storage = NULL;
        result = archive->createStorage(&storage, field<s32>(linkFile, 0x0));
        if ((s32)((u32)result >> 0x1F) != 0) goto L3F;
        s32 storage2 = (s32)storage;
        s32 priorityResult = vcall<s32>(storage2, 0x18, priority);
        s32 storageIndex = (u32)priorityResult >> 0x1F;
        if (storageIndex != 0) {
            s32 storage3 = (s32)storage;
            vcall<void>(storage3, 0x30);
            result = priorityResult;
            goto L3F;
        }
        if (priority == 0) storageIndex = 2;
        if (priority >= 0) {
            if (priority > 0) storageIndex = priority <= 8 ? 3 : 4;
        } else {
            storageIndex = priority >= -8 ? 1 : 0;
        }
        archive->mStoragesByPriority[storageIndex] = storage;
    }
    result = 0;
L3F:;
    s32 v9 = (u32)result >> 0x1E & 1;
    s32 v10 = (u32)result >> 0x1F;
    if (v10 == 0) romFsFile->mPriority = priority;
    if (v10 == 0) result = 0;
    return result;
}

void nn::fs::RomFsFile::destroy()
{
    close();
    nn::fs::RomFsArchive* archive = mArchive;
    archive->mFileHeap.mLock.enter();
    field<s32>(this, 0x0) = archive->mFileHeap.mFreeUnits;
    archive->mFileHeap.mFreeUnits = (s32)this;
    archive->mFileHeap.mUsedNum--;
    archive->mFileHeap.mLock.leave();
}

s32 nn::fs::RomFsFile::read(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size)
{
    s32 clampedSize = size;
    s32 start = mStart[0];
    s32 startHigh = mStart[1];
    s32 end = mEnd[0];
    s32 v2 = mEnd[1] - startHigh - (((u32)end >= (u32)start) ^ 1);
    s64 length = (s64)v2 << 32 | (u32)(end - start);
    s64 readEnd = ((s64)positionHigh << 32 | (u32)positionLow) + (u32)clampedSize;
    if (length < readEnd) clampedSize = end - start - positionLow;
    s32 storageIndex = mPriority;
    nn::fs::RomFsArchive* archive = mArchive;
    s32 filePriority = storageIndex;
    if (filePriority == 0) storageIndex = 2;
    if (filePriority >= 0) {
        if (filePriority > 0) storageIndex = storageIndex <= 8 ? 3 : 4;
    } else {
        storageIndex = storageIndex >= -8 ? 1 : 0;
    }
    nn::fs::ServerFile* storagesByPriority = archive->mStoragesByPriority[storageIndex];
    return storagesByPriority->read(outSize, positionLow + start, positionHigh + startHigh + ((u32)(positionLow + start) < (u32)start), buffer, clampedSize);
}

// Not possible in a RomFS image.
s32 nn::fs::RomFsFile::flush()
{
    return (s32)(s32)0xE0C046F8;
}

// Not possible in a RomFS image.
s32 nn::fs::RomFsFile::write(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size, bool isFlushed)
{
    return (s32)(s32)0xE0C046F8;
}

void nn::fs::RomFsFile::close()
{

}

s32 nn::fs::RomFsFile::getSize(s32* outSize)
{
    s32 start = mStart[0];
    s32 end = mEnd[0];
    outSize[1] = mEnd[1] - mStart[1] - (((u32)end >= (u32)start) ^ 1);
    *outSize = end - start;
    return 0;
}
