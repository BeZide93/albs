#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class FieldSpinData; } }

// 0xc bytes, as far as is known
class nw::eft::FieldSpinData
{
public:
    s32 mRotation; // 0
    s32 mAxis; // 4
    f32 mDiffusionVelocity; // 8
};
