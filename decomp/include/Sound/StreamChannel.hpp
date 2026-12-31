#pragma once

#include "Library/SndVoiceImpl.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoice; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamChannel; } } } }

// 0x340 bytes, as far as is known
class nw::snd::internal::driver::StreamChannel
{
public:
    StreamChannel(); // 00417DC0
    void appendWaveBuffer(nn::snd::WaveBuffer* waveBuffer, bool isLast); // 00417DA0

    void* mBuffer; // 0
    u8 unk4[0x2c];
    nw::snd::internal::driver::MultiVoice* mVoice; // 30
    nn::snd::WaveBuffer mWaveBuffers[32]; // 34
    u8 unk334[0xc];
};
