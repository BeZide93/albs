#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class ReverbFilterSize; } }
namespace nw { namespace snd { class FxReverbParam; } }

// Times are in milliseconds.
// 0x24 bytes, as far as is known
class nw::snd::FxReverbParam
{
public:
    u32 mEarlyReflectionTime; // 0
    u32 mFusedTime; // 4
    u32 mPreDelayTime; // 8
    f32 mColoration; // C
    f32 mDamping; // 10
    nn::snd::ReverbFilterSize* mFilterSize; // 14
    f32 mEarlyGain; // 18
    f32 mFusedGain; // 1C
    bool mIsSurround; // 20
    bool mUsesHighPassDamping; // 21
    u8 unk22[0x2];
};
