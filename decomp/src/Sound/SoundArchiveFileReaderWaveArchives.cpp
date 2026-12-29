#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Sound/SoundArchiveInfoTables.hpp"
#include "Sound/SoundMemoryAllocatable.hpp"
#include "Types.hpp"

u32 nw::snd::internal::SoundArchiveFileReader::getWaveArchiveCount()
{
    nw::snd::internal::InfoTable* waveArchiveInfoTable = mInfoBlock->getWaveArchiveInfoTable();
    return waveArchiveInfoTable->mCount;
}
