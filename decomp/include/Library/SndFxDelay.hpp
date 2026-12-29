#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class FxDelayParam; } }

// 0x10 bytes, as far as is known
class nn::snd::FxDelayParam
{
public:
    s32 getWorkBufferSize(); // 003DB7C4

    s32 mDelayTime; // 0
    f32 mFeedbackGain; // 4
    f32 mLowPassFreq; // 8
    bool mIsSurround; // C
    u8 unkD[0x3];
};
