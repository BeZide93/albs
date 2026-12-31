#include "Sound/MemorySoundArchive.hpp"

#include "Layout/BinaryBlockHeader.hpp"
#include "Library/Sound/GroupInfo.hpp"
#include "Library/Sound/GroupInfoRecord.hpp"
#include "Library/Sound/InternalFileInfo.hpp"
#include "Library/SoundArchiveFileStream.hpp"
#include "Raw.hpp"
#include "Sound/GroupFileItem.hpp"
#include "Sound/GroupFileReader.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Sound/SoundArchiveInfoTables.hpp"
#include "Sound/SoundInfoRecord.hpp"
#include "Sound/SoundMemoryAllocatable.hpp"
#include "Sound/SoundPlayer.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006F0390[];

nw::snd::internal::ArchiveFileStream* nw::snd::MemorySoundArchive::openStream(void* buffer, s32 size, u32 begin, u32 length)
{
    void* stream;
    void* data = mData;
    if (data && (u32)size >= 32) {
        stream = buffer;
        if (stream) {
            field<u8>(stream, 0x4) = 0;
            field<s32>(stream, 0xC) = 0;
            field<s32>(stream, 0x10) = 0;
            field<s32>(stream, 0x14) = (s32)((u8*)data + begin);
            field<s32>(stream, 0x0) = (s32)data_006F0390;
            field<s32>(stream, 0x18) = length;
            field<s32>(stream, 0x1C) = 0;
            return (nw::snd::internal::ArchiveFileStream*)stream;
        }
    } else {
        stream = NULL;
    }
    return (nw::snd::internal::ArchiveFileStream*)stream;
}

nw::snd::MemorySoundArchive::MemorySoundArchive()
{
    mData = NULL;
}

nw::snd::MemorySoundArchive::~MemorySoundArchive()
{

}

bool nw::snd::SoundArchive::readGroupInfo(u32 groupId, nw::snd::GroupInfo* info)
{
    s32 v5;
    s32 v2 = mFileReader->readGroupInfo(groupId, info);
    if (v2 != 0) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook) {
            if (parametersHook->mIsEnabled) parametersHook->readGroupInfo(groupId, info);
            v5 = 1;
            return v5;
        }
    }
    v5 = v2;
    return v5;
}

bool nw::snd::SoundArchive::readFileInfo(u32 fileId, nw::snd::FileInfo* info)
{
    s32 v5;
    s32 v2 = mFileReader->readFileInfo(fileId, info);
    if (v2 != 0) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook) {
            if (parametersHook->mIsEnabled) parametersHook->readFileInfo(fileId, info, 0);
            v5 = 1;
            return v5;
        }
    }
    v5 = v2;
    return v5;
}

void* nw::snd::MemorySoundArchive::openExternalStream(void* buffer, s32 size, const char* path, void* cacheBuffer, u32 cacheSize, s32 priority)
{
    return NULL;
}

void* nw::snd::MemorySoundArchive::getFileAddress(u32 fileId)
{
    nw::snd::GroupInfo groupInfo;
    nw::snd::FileInfo groupFileInfo;
    s32 groupReader[3];
    nw::snd::FileInfo fileInfo;
    nw::snd::internal::GroupItemLocationInfo location;
    void* address;
    fileInfo.mFileSize = -1;
    fileInfo.mOffset = -1;
    fileInfo.mExternalPath = NULL;
    if (!readFileInfo(fileId, &fileInfo)) {
        u32 groupCount = getGroupCount();
        for (s32 i = 0; (u32)i < groupCount; i++) {
            groupInfo.mFileId = -1;
            groupInfo.mFileSize = 0;
            if (readGroupInfo(i | 0x6000000, &groupInfo)) {
                groupFileInfo.mFileSize = -1;
                groupFileInfo.mOffset = -1;
                groupFileInfo.mExternalPath = NULL;
                if (readFileInfo(groupInfo.mFileId, &groupFileInfo)) {
                    void* data = mData;
                    s32 fileBlockOffset = mReader.getFileBlockOffset();
                    new (groupReader) nw::snd::internal::GroupFileReader((nw::ut::BinaryFileHeader*)((u8*)data + fileBlockOffset + groupFileInfo.mOffset));
                    s32 itemCount = field<s32>(field<s32>(groupReader, 0x0), 0x0);
                    for (s32 j = 0; (u32)j < (u32)itemCount; j++) {
                        if (((nw::snd::internal::GroupFileReader*)groupReader)->readItemLocationInfo(&location, j) && (s32)location.mFileId == (s32)fileId) {
                            address = location.mAddress;
                            if (address) return address;
                        }
                    }
                }
            }
        }
        return NULL;
    }
    void* data2 = mData;
    s32 fileBlockOffset3 = mReader.getFileBlockOffset();
    address = (u8*)data2 + fileBlockOffset3 + fileInfo.mOffset;
    return address;
}

nw::snd::internal::FileInfoRecord* nw::snd::internal::SoundArchiveInfoBlock::getFileInfo(u32 fileId)
{
    s32 table = (s32)((u8*)this + mFileInfoTableOffset);
    return (u32)field<s32>(table, 0x0) > (fileId & 0xFFFFFF) ? (nw::snd::internal::FileInfoRecord*)(table + field<s32>(table, (fileId & 0xFFFFFF) * 8 + 0x8)) : NULL;
}

nw::snd::internal::GroupInfoRecord* nw::snd::internal::SoundArchiveInfoBlock::getGroupInfo(u32 groupId)
{
    if (6 == (s32)(groupId >> 0x18)) {
        s32 table = (s32)((u8*)this + mGroupInfoTableOffset);
        if ((u32)field<s32>(table, 0x0) > (groupId & 0xFFFFFF)) return (nw::snd::internal::GroupInfoRecord*)(table + field<s32>(table, (groupId & 0xFFFFFF) * 8 + 0x8));
    }
    return NULL;
}

nw::snd::internal::SoundInfoRecord* nw::snd::internal::SoundArchiveInfoBlock::getSoundInfo(u32 soundId)
{
    if (1 == (s32)(soundId >> 0x18)) {
        s32 table = (s32)((u8*)this + mSoundInfoTableOffset);
        if ((u32)field<s32>(table, 0x0) > (soundId & 0xFFFFFF)) return (nw::snd::internal::SoundInfoRecord*)(table + field<s32>(table, (soundId & 0xFFFFFF) * 8 + 0x8));
    }
    return NULL;
}

// The kind of the item stands in the upper 8 bits: 1 sound, 2 sound group, 3 bank, 5 wave archive, 6 group. For a sound group it is the file of its first sound.
u32 nw::snd::internal::SoundArchiveInfoBlock::getItemFileId(u32 itemId)
{
    s32 soundTable;
    s32 soundOffset;
    s32 infoRecord;
    s32 bankTable;
    s32 bankOffset;
    s32 waveArchiveTable;
    s32 waveArchiveOffset;
    s32 groupTable;
    s32 groupOffset;
    s32 soundGroupTable;
    s32 soundGroupOffset;
    s32 firstSoundId;
    s32 groupSoundTable;
    s32 groupSoundOffset;
    s32 fileId = -1;
    switch (itemId >> 0x18) {
    case 1:
        if (1 != (s32)(itemId >> 0x18)) return fileId;
        soundTable = (s32)((u8*)this + mSoundInfoTableOffset);
        if ((u32)field<s32>(soundTable, 0x0) <= (itemId & 0xFFFFFF)) return fileId;
        soundOffset = field<s32>(soundTable, (itemId & 0xFFFFFF) * 8 + 0x8);
        infoRecord = soundTable + soundOffset;
        if (soundTable + soundOffset == 0) return fileId;
        break;
    case 2:
        if (2 != (s32)(itemId >> 0x18)) return fileId;
        soundGroupTable = (s32)((u8*)this + mSoundGroupInfoTableOffset);
        if ((u32)field<s32>(soundGroupTable, 0x0) <= (itemId & 0xFFFFFF)) return fileId;
        soundGroupOffset = field<s32>(soundGroupTable, (itemId & 0xFFFFFF) * 8 + 0x8);
        if (soundGroupTable + soundGroupOffset == 0) return fileId;
        firstSoundId = field<s32>(soundGroupTable, soundGroupOffset);
        if (1 != (s32)((u32)firstSoundId >> 0x18)) return fileId;
        groupSoundTable = (s32)((u8*)this + mSoundInfoTableOffset);
        if ((u32)field<s32>(groupSoundTable, 0x0) <= (u32)(firstSoundId & 0xFFFFFF)) return fileId;
        groupSoundOffset = field<s32>(groupSoundTable, (firstSoundId & 0xFFFFFF) * 8 + 0x8);
        infoRecord = groupSoundTable + groupSoundOffset;
        if (groupSoundTable + groupSoundOffset == 0) return fileId;
        break;
    case 3:
        if (3 != (s32)(itemId >> 0x18)) return fileId;
        bankTable = (s32)((u8*)this + mBankInfoTableOffset);
        if ((u32)field<s32>(bankTable, 0x0) <= (itemId & 0xFFFFFF)) return fileId;
        bankOffset = field<s32>(bankTable, (itemId & 0xFFFFFF) * 8 + 0x8);
        infoRecord = bankTable + bankOffset;
        if (bankTable + bankOffset == 0) return fileId;
        break;
    case 5:
        if (5 != (s32)(itemId >> 0x18)) return fileId;
        waveArchiveTable = (s32)((u8*)this + mWaveArchiveInfoTableOffset);
        if ((u32)field<s32>(waveArchiveTable, 0x0) <= (itemId & 0xFFFFFF)) return fileId;
        waveArchiveOffset = field<s32>(waveArchiveTable, (itemId & 0xFFFFFF) * 8 + 0x8);
        infoRecord = waveArchiveTable + waveArchiveOffset;
        if (waveArchiveTable + waveArchiveOffset == 0) return fileId;
        break;
    case 6:
        if (6 != (s32)(itemId >> 0x18)) return fileId;
        groupTable = (s32)((u8*)this + mGroupInfoTableOffset);
        if ((u32)field<s32>(groupTable, 0x0) <= (itemId & 0xFFFFFF)) return fileId;
        groupOffset = field<s32>(groupTable, (itemId & 0xFFFFFF) * 8 + 0x8);
        infoRecord = groupTable + groupOffset;
        if (groupTable + groupOffset == 0) return fileId;
        break;
    case 0: case 4: default:
        return fileId;
    }
    fileId = field<s32>(infoRecord, 0x0);
    return fileId;
}

void* nw::snd::internal::SoundArchiveInfoBlock::getSoundGroupInfo(u32 groupId)
{
    if (2 == (s32)(groupId >> 0x18)) {
        s32 table = (s32)((u8*)this + mSoundGroupInfoTableOffset);
        if ((u32)field<s32>(table, 0x0) > (groupId & 0xFFFFFF)) return (void*)(table + field<s32>(table, (groupId & 0xFFFFFF) * 8 + 0x8));
    }
    return NULL;
}

nw::snd::internal::InfoTable* nw::snd::internal::SoundArchiveInfoBlock::getGroupInfoTable()
{
    return (nw::snd::internal::InfoTable*)((u8*)this + mGroupInfoTableOffset);
}

const char* nw::snd::internal::FileInfoRecord::getExternalFilePath()
{
    u16 locationType = mLocationType;
    return locationType != 0 && locationType - 0x2000 != 0x20C && locationType - 0x220C == 1 ? (const char*)((u8*)this + mLocationOffset) : NULL;
}

// 0: inside the archive, 1: a file of its own, 2: nowhere.
s32 nw::snd::internal::FileInfoRecord::getLocationType()
{
    s32 type;
    u16 locationType = mLocationType;
    if (locationType != 0) {
        type = locationType - 0x220C;
        if (type == 0 || type == 1) return type;
    }
    type = 2;
    return type;
}

nw::snd::internal::InternalFileInfo* nw::snd::internal::FileInfoRecord::getInternalFileInfo()
{
    u16 locationType = mLocationType;
    return locationType != 0 && locationType - 0x2000 == 0x20C ? (nw::snd::internal::InternalFileInfo*)((u8*)this + mLocationOffset) : NULL;
}

bool nw::snd::internal::SoundArchiveFileReader::readFileInfo(u32 fileId, nw::snd::FileInfo* info)
{
    s32 fileInfo = (s32)mInfoBlock->getFileInfo(fileId);
    nw::snd::internal::FileInfoRecord* fileInfoRecord = (nw::snd::internal::FileInfoRecord*)fileInfo;
    if (fileInfoRecord) {
        s32 locationType = ((nw::snd::internal::FileInfoRecord*)fileInfo)->getLocationType();
        if (locationType == 0) {
            nw::snd::internal::InternalFileInfo* internalFileInfo = fileInfoRecord->getInternalFileInfo();
            info->mFileSize = internalFileInfo->mSize;
            s32 offset = internalFileInfo->mOffset;
            if (offset != -1) offset += 8;
            info->mOffset = offset;
        } else if (locationType == 1) {
            info->mExternalPath = fileInfoRecord->getExternalFilePath();
        } else if (locationType == 2) {
            fileInfo = 0;
            return fileInfo;
        }
        fileInfo = 1;
    }
    return fileInfo;
}

u32 nw::snd::SoundArchive::getGroupCount()
{
    return mFileReader->getGroupCount();
}

u32 nw::snd::internal::SoundArchiveFileReader::getGroupCount()
{
    nw::snd::internal::InfoTable* groupInfoTable = mInfoBlock->getGroupInfoTable();
    return groupInfoTable->mCount;
}

u32 nw::snd::SoundArchive::getItemFileId(u32 itemId)
{
    return mFileReader->getItemFileId(itemId);
}

u32 nw::snd::internal::SoundArchiveFileReader::getItemFileId(u32 itemId)
{
    return mInfoBlock->getItemFileId(itemId);
}

bool nw::snd::internal::SoundArchiveFileReader::readGroupInfo(u32 groupId, nw::snd::GroupInfo* info)
{
    s32 groupInfo = (s32)mInfoBlock->getGroupInfo(groupId);
    if (groupInfo != 0) {
        s32 v = field<s32>(groupInfo, 0x0);
        u32 size = -1;
        info->mFileId = v;
        nw::snd::internal::FileInfoRecord* fileInfo = mInfoBlock->getFileInfo(v);
        if (fileInfo) {
            s32 locationType = fileInfo->getLocationType();
            if (locationType == 0) {
                nw::snd::internal::InternalFileInfo* internalFileInfo = fileInfo->getInternalFileInfo();
                size = internalFileInfo->mSize;
            } else if (locationType == 1) {
                fileInfo->getExternalFilePath();
            } else if (locationType == 2) {
                return false;
            }
            groupInfo = 1;
            info->mFileSize = size;
            return groupInfo;
        }
        return false;
    }
    return groupInfo;
}
