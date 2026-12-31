#pragma once

#include "Sound/MultiVoiceWaveBuffer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class WaveChannelInfo; } } }

// 0x30 bytes, as far as is known
class nw::snd::internal::WaveChannelInfo
{
public:
    void* mData; // 0
    nn::snd::AdpcmParam mAdpcmParam; // 4
    u16 mPredictorScale; // 24
    s16 mHistory1; // 26
    s16 mHistory2; // 28
    u16 mLoopPredictorScale; // 2A
    s16 mLoopHistory1; // 2C
    s16 mLoopHistory2; // 2E
};
