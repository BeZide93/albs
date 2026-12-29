#include "Sound/MultiVoicePlaying.hpp"

#include "Library/SndVoicePlayPosition.hpp"
#include "Library/SndVoiceState.hpp"
#include "Types.hpp"

s32 nw::snd::internal::driver::MultiVoice::getPlayPosition()
{
    nn::snd::Voice* voices = mVoices[0];
    if (!voices) return (s32)voices;
    return voices->getPlayPosition();
}

bool nw::snd::internal::driver::MultiVoice::isPlaying()
{
    nn::snd::Voice* voices = mVoices[0];
    if (voices) voices = voices->mState == cSndVoiceState_Play ? (nn::snd::Voice*)1 : NULL;
    return (s32)voices;
}
