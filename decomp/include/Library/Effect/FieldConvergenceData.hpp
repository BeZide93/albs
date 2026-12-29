#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace eft { class FieldConvergenceData; } }

// 0x14 bytes, as far as is known
class nw::eft::FieldConvergenceData
{
public:
    s32 mType; // 0
    sead::Vector3f mPosition; // 4
    f32 mRate; // 10
};
