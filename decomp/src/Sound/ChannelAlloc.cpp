#include "Sound/AudioRenderer.hpp"
#include "Sound/Channel.hpp"
#include "Sound/MultiVoiceManagerAlloc.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Sound/WaveSoundPlayer.hpp"
#include "Types.hpp"

nw::snd::internal::driver::Channel* nw::snd::internal::driver::Channel::alloc(s32 voiceNum, s32 priority, s32 callback, nw::snd::internal::driver::WaveSoundPlayer* callbackArg)
{
    nw::snd::internal::driver::Channel* channel = nw::snd::internal::driver::ChannelManager::getInstance()->alloc();
    nw::snd::internal::driver::Channel* newChannel = channel;
    if (newChannel) {
        newChannel->mIsAllocated = true;
        nw::snd::internal::driver::MultiVoice* voice = nw::snd::internal::driver::MultiVoiceManager::getInstance()->alloc(voiceNum, priority, (s32)&nw::snd::internal::driver::Channel::voiceCallback, (s32)newChannel);
        if (!voice) {
            nw::snd::internal::driver::ChannelManager::getInstance()->free(newChannel);
            return NULL;
        }
        newChannel->mVoice = voice;
        newChannel->initialize(callback, (s32)callbackArg);
        channel = newChannel;
    }
    return channel;
}
