#include "Sound/AudioPlayer.hpp"
#include "Sound/AudioPlayerSetupArg.hpp"
#include "Sound/AudioStopper.hpp"
#include "Sound/AudioStopperCtr.hpp"
#include "Sound/AudioTaskParts.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/StartInfo.hpp"
#include "Types.hpp"

s32 sead::AudioPlayer::setupSound(nw::snd::SoundHandle* handle, u32 soundId, bool isHeld, nw::snd::StartInfo* startInfo)
{
    s32 result;
    sead::AudioStopper* audioStopper = sAudioSystem->unk18;
    if (audioStopper->isStopping()) {
        result = 128;
    } else {
        result = (u8)((nw::snd::SoundArchivePlayer&)*this).nw::snd::SoundArchivePlayer::setupSound(handle, soundId, isHeld, startInfo);
    }
    return result;
}
