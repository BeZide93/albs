#include "Sound/SoundArchiveItems.hpp"

#include "Raw.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Sound/SoundArchiveInfoTables.hpp"
#include "Sound/SoundArchiveStringBlock.hpp"
#include "Sound/SoundInfoRecord.hpp"
#include "Sound/SoundMemoryAllocatable.hpp"
#include "Types.hpp"

u32 nw::snd::SoundArchive::getFileCount()
{
    return mFileReader->getFileCount();
}

u32 nw::snd::internal::SoundArchiveFileReader::getFileCount()
{
    nw::snd::internal::InfoTable* fileInfoTable = mInfoBlock->getFileInfoTable();
    return fileInfoTable->mCount;
}

const char* nw::snd::SoundArchive::getItemLabel(u32 itemId)
{
    return mFileReader->getItemLabel(itemId);
}

const char* nw::snd::internal::SoundArchiveFileReader::getItemLabel(u32 itemId)
{
    nw::snd::internal::SoundArchiveStringBlock* stringBlock = mStringBlock;
    if (stringBlock) {
        s32 itemStringId = mInfoBlock->getItemStringId(itemId);
        if (itemStringId != -1) return mStringBlock->getString(itemStringId);
        stringBlock = NULL;
    }
    return (const char*)stringBlock;
}

s32 nw::snd::SoundArchive::getSoundType(u32 soundId)
{
    return mFileReader->getSoundType(soundId);
}

s32 nw::snd::internal::SoundArchiveFileReader::getSoundType(u32 soundId)
{
    nw::snd::internal::SoundInfoRecord* soundInfo = mInfoBlock->getSoundInfo(soundId);
    if (!soundInfo) return (s32)soundInfo;
    return soundInfo->getSoundType();
}

bool nw::snd::internal::SoundArchiveFileReader::readBankInfo(u32 bankId, u32* outFileId)
{
    s32 bankInfo = (s32)mInfoBlock->getBankInfo(bankId);
    if (bankInfo != 0) {
        *outFileId = field<s32>(bankInfo, 0x0);
        bankInfo = 1;
    }
    return bankInfo;
}
