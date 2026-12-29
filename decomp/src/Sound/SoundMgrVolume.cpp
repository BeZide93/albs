#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

void SoundMgr::setStageSoundVolume(s32 frames, f32 volume)
{
    mPlayer->setPlayerVolume(0x4000004, frames, volume);
    mPlayer->setPlayerVolume(0x4000008, frames, volume);
    mPlayer->setPlayerVolume(0x4000009, frames, volume);
    mPlayer->setPlayerVolume(0x400000A, frames, volume);
}

void SoundMgr::set3DFxSend(s32 frames, f32 value)
{
    m3DMgr->setFxSend_00256870(frames, value);
}
