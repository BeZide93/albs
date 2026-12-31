#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

bool nw::snd::SoundArchive::readWaveArchiveInfo(u32 waveArchiveId, nw::snd::WaveArchiveInfo* info)
{
    s32 result;
    s32 isRead = mFileReader->readWaveArchiveInfo(waveArchiveId, info);
    if (isRead != 0) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook) {
            if (parametersHook->mIsEnabled) parametersHook->readWaveArchiveInfo(waveArchiveId, info);
            result = 1;
            return result;
        }
    }
    result = isRead;
    return result;
}
