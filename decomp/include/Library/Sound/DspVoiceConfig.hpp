#pragma once

#include "Library/SndDspInterfaceVoice.hpp"
#include "Library/Sound/DspBusMix.hpp"
#include "Library/Sound/DspWaveBuffer.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class DspVoiceConfig; } }

// What the program tells the DSP about a voice. The DSP only looks at what mDirtyFlags names.
// 0xc0 bytes, as far as is known
class nn::snd::DspVoiceConfig
{
public:
    u32 mDirtyFlags; // 0
    nn::snd::DspBusMix mMix[3]; // 4
    f32 mRate; // 34
    u8 mInterpolationType; // 38
    u8 mPolyphaseFilter; // 39
    u16 mFilterFlags; // 3A
    u16 mLowPassCoefs[2]; // 3C
    u16 mBiquadCoefs[5]; // 40
    u16 mQueueDirtyFlags; // 4A
    nn::snd::DspWaveBuffer mQueue[4]; // 4C
    u8 unk9C[0x4];
    u8 mIsPlaying; // A0
    u8 unkA1[0x1];
    u16 mSyncCount; // A2
    s32 mPlayPosition; // A4
    u8 unkA8[0x4];
    s32 mAddress; // AC
    s32 mSampleNum; // B0
    u16 mFormat; // B4
    nn::snd::AdpcmContext mAdpcmContext; // B6
    u16 mBufferFlags; // BC
    u16 mBufferId; // BE
};
