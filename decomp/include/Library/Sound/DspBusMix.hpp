#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class DspBusMix; } }

// 0x10 bytes, as far as is known
class nn::snd::DspBusMix
{
public:
    f32 mFrontLeft; // 0
    f32 mFrontRight; // 4
    f32 mRearLeft; // 8
    f32 mRearRight; // C
};
