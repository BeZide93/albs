#include "Resource/SharcArchiveRes.hpp"

#include "Heap/Heap.hpp"
#include "Library/CompareText.hpp"
#include "Raw.hpp"
#include "Resource/SZSDecompressor.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void sead::SharcArchiveRes::doCreate(u8* buffer, u32 size, sead::Heap* heap)
{
    mIsEnabled = prepareArchive(buffer);
}

sead::SharcArchiveRes::~SharcArchiveRes()
{

}

u8* sead::SharcArchiveRes::getFileImpl(const sead::SafeString& path, sead::ArchiveFileInfo* outInfo)
{
    s32 entryId = convertPathToEntryIdImpl(path);
    if (entryId < 0) return NULL;
    return getFileFastImpl(entryId, outInfo);
}

bool sead::SharcArchiveRes::prepareArchive(void* archive)
{
    if (archive) {
        mArchiveHeader = (sead::SharcArchiveHeader*)archive;
        if (memcmp(archive, (void*)"SARC", 4) == 0) {
            sead::SharcArchiveHeader* archiveHeader = mArchiveHeader;
            s32 endian = 1;
            u16 byteOrder = archiveHeader->mByteOrder;
            if ((u8)byteOrder != 0xFF && (u8)byteOrder == 0xFE && (s32)((u32)(byteOrder << 16) >> 0x18) == 0xFF) endian = 0;
            mEndian = endian;
            if (endian == sHostEndian && archiveHeader->mVersion == 0x100 && archiveHeader->mHeaderSize == 0x14) {
                mFatHeader = (sead::SharcFatHeader*)((u8*)archive + 0x14);
                if (memcmp((u8*)archive + 0x14, (void*)"SFAT", 4) == 0) {
                    sead::SharcFatHeader* fatHeader = mFatHeader;
                    if (fatHeader->mHeaderSize == 0xC) {
                        u16 fileNum = fatHeader->mFileNum;
                        if (fileNum < 0x4000) {
                            sead::SharcArchiveHeader* archiveHeader2 = mArchiveHeader;
                            s32 fatEntries = (s32)((u8*)archive + archiveHeader2->mHeaderSize + 0xC);
                            if (fileNum > 0 && fatEntries != 0) {
                                mFatEntryNum = fileNum;
                                mFatEntries = (sead::SharcFatEntry*)fatEntries;
                            }
                            void* fntHeader = (u8*)archive + archiveHeader2->mHeaderSize + fatHeader->mHeaderSize + fatHeader->mFileNum * 16;
                            if (memcmp(fntHeader, (void*)"SFNT", 4) == 0 && field<u16>(fntHeader, 0x4) == 8) {
                                mFntBlock = (u8*)((u8*)fntHeader + 0x8);
                                sead::SharcArchiveHeader* archiveHeader3 = mArchiveHeader;
                                u32 dataBlockOffset = archiveHeader3->mDataBlockOffset;
                                s32 v6 = -(((u32)(s32)((u8*)fntHeader + 0x8) >= (u32)(s32)archiveHeader3) ^ 1);
                                s32 fntOffset = (s32)((u8*)fntHeader + -(s32)archiveHeader3 + 0x8);
                                if (-v6 - ((dataBlockOffset >= (u32)fntOffset) ^ 1) >= 0) {
                                    mDataBlock = (u8*)((u8*)archive + dataBlockOffset);
                                    return true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

u8* sead::SharcArchiveRes::getFileFastImpl(s32 entryId, sead::ArchiveFileInfo* outInfo)
{
    if (entryId >= 0 && mFatEntryNum > entryId) {
        sead::SharcFatEntry* fatEntries = mFatEntries;
        u32 dataStartOffset = fatEntries[entryId].mDataStartOffset;
        if (outInfo) {
            u32 dataEndOffset = fatEntries[entryId].mDataEndOffset;
            if (dataStartOffset > dataEndOffset) return NULL;
            outInfo->mLength = dataEndOffset - dataStartOffset;
            outInfo->mStartOffset = dataStartOffset;
        }
        return &mDataBlock[dataStartOffset];
    }
    return NULL;
}

s32 sead::SharcArchiveRes::convertPathToEntryIdImpl(const sead::SafeString& path)
{
    s32 isDifferent;
    s32 entryId;
    u32 hashKey = mFatHeader->mHashKey;
    const char* pathChars = path.cstr();
    s32 hash = 0;
    s32 index = hash;
    if (*pathChars != 0) {
        do {
            s32 pathChar = (s8)pathChars[index];
            index++;
            hash = hash * hashKey + pathChar;
        } while (pathChars[index] != 0);
    }
    s32 fatEntryNum = mFatEntryNum;
    sead::SharcFatEntry* fatEntries = mFatEntries;
    s32 low = 0;
    s32 high = fatEntryNum;
    for (;;) {
        entryId = (s32)(low + high + ((u32)(low + high) >> 0x1F)) >> 1;
        u32 entryHash = fatEntries[entryId].mHash;
        s32 searchedHash = hash;
        if ((s32)entryHash == searchedHash) break;
        if (entryHash >= (u32)searchedHash) {
            if (high != entryId) {
                high = entryId;
                continue;
            }
        } else if (low != entryId) {
            low = entryId;
            continue;
        }
        return -1;
    }
    if (entryId == -1) return -1;
    u32 nameOffset = fatEntries[entryId].mNameOffset;
    if ((s32)nameOffset != 0) {
        entryId = (s32)(entryId - (nameOffset >> 0x18)) + 1;
        if (fatEntryNum > entryId) {
            do {
                sead::SharcFatEntry* fatEntries2 = mFatEntries;
                sead::SharcFatEntry* sharcFatEntry = &fatEntries2[entryId];
                if ((s32)fatEntries2[entryId].mHash != hash) return -1;
                u8* fntBlock = mFntBlock;
                s32 nameIndex = sharcFatEntry->mNameOffset & 0xFFFFFF;
                if (&fntBlock[nameIndex] > mDataBlock) return -1;
                if (path.isEqual((const char*)&fntBlock[nameIndex * 4])) {
                    isDifferent = 1;
                } else {
                    isDifferent = 0;
                }
                if (isDifferent != 0) break;
                entryId++;
            } while (entryId < fatEntryNum);
        }
    }
    return entryId;
}

sead::SharcArchiveRes::SharcArchiveRes()
{
    mIsEnabled = false;
    mArchiveHeader = NULL;
    mFatHeader = NULL;
    mFntBlock = NULL;
    mFatEntryNum = 0;
    mFatEntries = NULL;
    mDataBlock = NULL;
    mEndian = 1;
}

s32 sead::SharcArchiveRes::getLoadDataAlignment()
{
    return 128;
}
