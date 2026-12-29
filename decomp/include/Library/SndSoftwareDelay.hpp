#pragma once

#include "Sound/AudioFxNwDelay.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class AuxBusData; } }
namespace nn { namespace snd { class SoftwareDelay; } }

// An echo that the CPU works out, a frame of 160 samples at a time.
// 0x58 bytes, as far as is known
class nn::snd::SoftwareDelay
{
public:
    SoftwareDelay(); // 003E00A8
    void finalize(); // 003DFF20
    void process(nn::snd::AuxBusData* samples); // 003DFDD8
    void reset(); // 003DFD30
    bool setParam(nn::snd::DelayParam* param); // 003DFF78
    bool assignWorkBuffer(s32 buffer, s32 size); // 003DFED0
    void releaseWorkBuffer(); // 003DFEF0
    s32 getWorkBufferSize(); // 003DFF04

    u8 unk0[0x4];
    nn::snd::DelayParam mParam; // 4
    s32 mWorkBuffer; // 14
    s32 mWorkBufferSize; // 18
    s32* mLines[4]; // 1C
    s32 mFilterStates[4]; // 2C
    s32 mDelayFrames; // 3C
    s32 mCurrentFrame; // 40
    s32 mFeedbackCoef; // 44
    s32 mInputCoef; // 48
    s32 mDampingCoef; // 4C
    s32 mMaxDelayTime; // 50
    bool mIsMaxSurround; // 54
    u8 mChannelNum; // 55
    bool mIsInitialized; // 56
    u8 unk57[0x1];
};
