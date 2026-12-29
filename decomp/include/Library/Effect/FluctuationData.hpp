#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class FluctuationData; } }

// 0xc bytes, as far as is known
class nw::eft::FluctuationData
{
public:
    f32 mScale; // 0
    f32 mFrequency; // 4
    s32 mRandomPhase; // 8
};
