#include "Sound/StreamChannel.hpp"

#include "Library/SndVoiceImpl.hpp"
#include "Sound/MultiVoicePlaying.hpp"

void nw::snd::internal::driver::StreamChannel::appendWaveBuffer(nn::snd::WaveBuffer* waveBuffer, bool isLast)
{
    nw::snd::internal::driver::MultiVoice* voice = mVoice;
    if (!voice) return;
    voice->appendWaveBuffer(0, waveBuffer, isLast);
}

nw::snd::internal::driver::StreamChannel::StreamChannel()
{

}
