#pragma once

#include "Types.hpp"

namespace nn { namespace math { class SinCosSample; } }

// 0x10 bytes, as far as is known
class nn::math::SinCosSample
{
public:
    f32 mSin; // 0
    f32 mCos; // 4
    f32 mSinStep; // 8
    f32 mCosStep; // C
};
