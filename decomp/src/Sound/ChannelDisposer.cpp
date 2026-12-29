#include "Sound/ChannelDisposer.hpp"

#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/Channel.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Sound/SoundUtil.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::ChannelDisposer::invalidateData(void* start, void* end)
{
    nw::snd::internal::driver::MultiVoice* voice = mChannel->mVoice;
    if (voice) {
        s32 voiceNum = voice->mVoiceNum;
        s32 voiceIndex = 0;
        s32 isUsed = 0;
        if (voiceNum > 0) {
            do {
                s32 voiceOffset = voiceIndex * 0x30;
                for (s32 i = 0; i < 2; i++) {
                    nw::snd::internal::driver::Channel* channel = mChannel;
                    s32 waveBuffer = (s32)((u8*)channel + voiceOffset + i * 24);
                    u8 status = field<u8>(waveBuffer, 0x11);
                    if (status != 0 && status != 3) {
                        s32 dataAddress = field<s32>(waveBuffer, 0x0);
                        if ((u32)(s32)start <= (u32)(nw::snd::internal::Util::getByteBySample(field<s32>(waveBuffer, 0x4), channel->mVoice->getFormat()) + dataAddress) && (u32)field<s32>(waveBuffer, 0x0) <= (u32)(s32)end) {
                            isUsed = 1;
                            break;
                        }
                    }
                }
                voiceIndex++;
            } while (voiceNum > voiceIndex);
            if (isUsed != 0) {
                nw::snd::internal::driver::Channel* usedChannel = mChannel;
                s32 callback = usedChannel->mCallback;
                if (callback != 0) {
                    ((void (*)(s32, s32, s32))callback)((s32)usedChannel, 3, usedChannel->mCallbackArg);
                    mChannel->mCallback = 0;
                }
                nw::snd::internal::driver::Channel* stoppedChannel = mChannel;
                nw::snd::internal::driver::MultiVoice* voice2 = stoppedChannel->mVoice;
                if (voice2) {
                    voice2->stop();
                    stoppedChannel->mVoice->free();
                    s32 callback2 = stoppedChannel->mCallback;
                    stoppedChannel->mVoice = NULL;
                    stoppedChannel->mIsPaused = false;
                    stoppedChannel->mIsActive = false;
                    if (callback2 != 0) ((void (*)(s32, s32, s32))callback2)((s32)stoppedChannel, 0, stoppedChannel->mCallbackArg);
                    if (stoppedChannel->mIsAllocated) {
                        stoppedChannel->mIsAllocated = false;
                        nw::snd::internal::driver::ChannelManager::getInstance()->free(stoppedChannel);
                    }
                }
            }
        }
    }
}

s32 nw::snd::internal::driver::MultiVoice::getFormat()
{
    return mVoices[0] ? mSampleFormat : 1;
}
