#include "Library/AudioDataHeap.hpp"
#include "Raw.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool SoundMgr::playLocationBgm_004EB908(s32 fadeFrames, bool kind)
{
    sead::FixedSafeString<64> bgmName;
    EnvSoundMgr* envSoundMgr = (EnvSoundMgr*)mEnvSoundMgr->getLocationBgmName(&bgmName, kind);
    if (envSoundMgr) {
        mBgmMgr->play(bgmName, fadeFrames, false, false);
        envSoundMgr = mEnvSoundMgr;
    }
    return (s32)envSoundMgr;
}

void SoundMgr::restoreStageSoundVolume(f32 frames)
{
    mPlayer->setPlayerVolume(0x4000004, toUInt(frames), 1.0f);
    mPlayer->setPlayerVolume(0x4000008, toUInt(frames), 1.0f);
    mPlayer->setPlayerVolume(0x4000009, toUInt(frames), 1.0f);
    mPlayer->setPlayerVolume(0x400000A, toUInt(frames), 1.0f);
}

void SoundMgr::unloadGroups()
{
    mPlayer->mDataHeap->loadState(mHeapLevels[0]);
    mHeapLevels[1] = -1;
    mHeapLevels[2] = -1;
    mHeapLevels[3] = -1;
}
