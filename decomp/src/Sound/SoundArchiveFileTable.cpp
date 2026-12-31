#include "Sound/SoundArchiveInfoTables.hpp"
#include "Sound/SoundMemoryAllocatable.hpp"
#include "Types.hpp"

nw::snd::internal::InfoTable* nw::snd::internal::SoundArchiveInfoBlock::getFileInfoTable()
{
    return (nw::snd::internal::InfoTable*)((u8*)this + mFileInfoTableOffset);
}
