#pragma once

#include "Library/SndDspInterfaceVoice.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class DspWaveBuffer; } }

// A waiting piece of a wave, as the DSP reads it. The DSP has 16-bit words: 32-bit integers have their halves the other way around.
// 0x14 bytes, as far as is known
class nn::snd::DspWaveBuffer
{
public:
    s32 mAddress; // 0
    s32 mSampleNum; // 4
    nn::snd::AdpcmContext mAdpcmContext; // 8
    bool mHasAdpcmContext; // E
    bool mIsLoop; // F
    u16 mId; // 10
    u8 unk12[0x2];
};
