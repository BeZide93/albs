#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Sound/SoundArchiveInfoTables.hpp"
#include "Sound/SoundInfoRecord.hpp"
#include "Types.hpp"

bool nw::snd::internal::SoundArchiveFileReader::readSoundUserParam(u32 soundId, s32 index, u32* out)
{
    nw::snd::internal::SoundInfoRecord* soundInfo = mInfoBlock->getSoundInfo(soundId);
    if (!soundInfo) return (s32)soundInfo;
    return soundInfo->readUserParam(index, out);
}
