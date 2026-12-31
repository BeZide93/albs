#include "Sound/SoundArchiveFileBlocks.hpp"

#include "Library/Sound/BlockReference.hpp"
#include "Raw.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Sound/SoundArchiveInfoTables.hpp"
#include "Types.hpp"

static const nw::snd::internal::BlockReference* findBlock(const nw::snd::internal::BlockReference* blocks, s32 num, u32 type)
{
    for (s32 i = 0; i < num; i++) {
        if (blocks[i].mType == type) return &blocks[i];
    }
    return NULL;
}

s32 nw::snd::internal::SoundArchiveFileReader::getInfoBlockSize()
{
    return findBlock(mBlocks, 3, 0x2001)->mSize;
}

s32 nw::snd::internal::SoundArchiveFileReader::getFileBlockOffset()
{
    return findBlock(mBlocks, 3, 0x2002)->mOffset;
}

s32 nw::snd::internal::SoundArchiveFileReader::getInfoBlockOffset()
{
    return findBlock(mBlocks, 3, 0x2001)->mOffset;
}

s32 nw::snd::internal::SoundArchiveFileReader::getStringBlockSize()
{
    return findBlock(mBlocks, 3, 0x2000)->mSize;
}

s32 nw::snd::internal::SoundArchiveFileReader::getStringBlockOffset()
{
    return findBlock(mBlocks, 3, 0x2000)->mOffset;
}

u32 nw::snd::internal::PlayerInfoRecord::getHeapSize()
{
    u32 option;
    s32 option2 = mOptions.getValue(&option, 1);
    if (option2 != 0) option2 = option;
    return option2;
}

void* nw::snd::internal::SoundArchiveInfoBlock::getBankInfo(u32 bankId)
{
    if (3 == (s32)(bankId >> 0x18)) {
        s32 table = (s32)((u8*)this + mBankInfoTableOffset);
        if ((u32)field<s32>(table, 0x0) > (bankId & 0xFFFFFF)) return (void*)(table + field<s32>(table, (bankId & 0xFFFFFF) * 8 + 0x8));
    }
    return NULL;
}
