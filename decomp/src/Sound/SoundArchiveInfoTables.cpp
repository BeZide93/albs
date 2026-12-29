#include "Sound/SoundArchiveInfoTables.hpp"

#include "Sound/SoundMemoryAllocatable.hpp"
#include "Types.hpp"

nw::snd::internal::InfoTable* nw::snd::internal::SoundArchiveInfoBlock::getPlayerInfoTable()
{
    return (nw::snd::internal::InfoTable*)((u8*)this + mPlayerInfoTableOffset);
}

void* nw::snd::internal::SoundArchiveInfoBlock::getSoundGroupInfoTable()
{
    return (u8*)this + mSoundGroupInfoTableOffset;
}

nw::snd::internal::InfoTable* nw::snd::internal::SoundArchiveInfoBlock::getWaveArchiveInfoTable()
{
    return (nw::snd::internal::InfoTable*)((u8*)this + mWaveArchiveInfoTableOffset);
}
