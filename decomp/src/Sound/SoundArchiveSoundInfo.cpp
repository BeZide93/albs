#include "Sound/SoundArchiveSoundInfo.hpp"

#include "Save/SaveFilePlayer.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

bool nw::snd::SoundArchive::readSoundInfo(u32 soundId, nw::snd::SoundInfo* info)
{
    s32 result;
    s32 isRead = mFileReader->readSoundInfo(soundId, info);
    if (isRead != 0) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook) {
            if (parametersHook->mIsEnabled) parametersHook->readSoundInfo(soundId, info);
            result = 1;
            return result;
        }
    }
    result = isRead;
    return result;
}

bool nw::snd::SoundArchive::readPlayerInfo(u32 playerId, nw::snd::PlayerInfo* info)
{
    s32 result;
    s32 isRead = mFileReader->readPlayerInfo(playerId, info);
    if (isRead != 0) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook) {
            if (parametersHook->mIsEnabled) parametersHook->readPlayerInfo(playerId, info);
            result = 1;
            return result;
        }
    }
    result = isRead;
    return result;
}

bool SoundMgr::readSound3DInfo(s32 soundId, nw::snd::Sound3DInfo* info)
{
    return mPlayer->mDataMgr->getArchive()->readSound3DInfo(soundId, info);
}

bool nw::snd::SoundArchive::readSound3DInfo(u32 soundId, nw::snd::Sound3DInfo* info)
{
    s32 result;
    s32 isRead = mFileReader->readSound3DInfo(soundId, info);
    if (isRead != 0) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook) {
            if (parametersHook->mIsEnabled) parametersHook->readSound3DInfo(soundId, info);
            result = 1;
            return result;
        }
    }
    result = isRead;
    return result;
}
