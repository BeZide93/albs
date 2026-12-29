#pragma once

#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class DspConfig; } }

// What the program tells the DSP about the whole output. The DSP only looks at what mDirtyFlags names.
// 0xc4 bytes, as far as is known
class nn::snd::DspConfig
{
public:
    u32 mDirtyFlags; // 0
    f32 mMasterVolume; // 4
    f32 mAuxReturnVolumes[2]; // 8
    u16 mOutputBufferNum; // 10
    u8 unk12[0x4];
    u16 mOutputMode; // 16
    u16 mClippingMode; // 18
    u16 mIsHeadphoneConnected; // 1A
    u16 mSurroundDepth; // 1C
    u16 mSpeakerPosition; // 1E
    u8 unk20[0x2];
    u16 mRearRatio; // 22
    u16 mIsAuxFrontBypass[2]; // 24
    u16 mIsAuxEnabled[2]; // 28
    nn::snd::FxDelayConfig mDelays[2]; // 2C
    nn::snd::FxReverbConfig mReverbs[2]; // 54
    u16 mSyncMode; // BC
    u8 unkBE[0x2];
    u32 mDirtyFlags2; // C0
};
