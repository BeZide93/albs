#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class SinCosSample; } }

// 0x10 bytes, as far as is known
class nw::eft::SinCosSample
{
public:
    f32 mSin; // 0
    f32 mSinStep; // 4
    f32 mCos; // 8
    f32 mCosStep; // C
};
