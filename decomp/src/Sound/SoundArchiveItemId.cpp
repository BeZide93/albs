#include "Sound/SoundArchiveItemId.hpp"

#include "Raw.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Sound/SoundArchiveStringBlock.hpp"
#include "Types.hpp"

s64 func_0056B544(void*, s32, void*);
s64 func_0056D3EC(void*, void*);

s32 nw::snd::MemorySoundArchive::getItemId(const char* name)
{
    s64 q1;
    q1 = func_0056D3EC(mFileReader, (void*)name);
    s32 itemId = (s32)q1;
    s32 itemId2 = (s32)(q1 >> 32);
    return itemId;
}

s32 nw::snd::internal::SoundArchiveFileReader::getItemId(const char* name)
{
    s64 q1;
    nw::snd::internal::SoundArchiveStringBlock* stringBlock = mStringBlock;
    if (!stringBlock) return -1;
    q1 = func_0056B544(stringBlock, 1, (void*)name);
    s32 itemId = (s32)q1;
    s32 itemId2 = (s32)(q1 >> 32);
    return itemId;
}
