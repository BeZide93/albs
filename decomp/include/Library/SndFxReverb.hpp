#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class FxReverbFilterSize; } }
namespace nn { namespace snd { class FxReverbParam; } }

// 0x24 bytes, as far as is known
class nn::snd::FxReverbParam
{
public:
    void initialize(); // 0010C3D8
    s32 getWorkBufferSize(); // 003DBD18

    s32 mEarlyReflectionTime; // 0
    s32 mFusedTime; // 4
    s32 mPreDelayTime; // 8
    f32 mColoration; // C
    f32 mDamping; // 10
    nn::snd::FxReverbFilterSize* mFilterSize; // 14
    f32 mEarlyGain; // 18
    f32 mFusedGain; // 1C
    bool mUsesHighPassDamping; // 20
    u8 unk21[0x3];
};

extern nn::snd::FxReverbFilterSize sDefaultFxReverbFilterSize;
