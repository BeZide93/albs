#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace eft { class FieldRandomData; } }

// 0x10 bytes, as far as is known
class nw::eft::FieldRandomData
{
public:
    s32 mInterval; // 0
    sead::Vector3f mVelocity; // 4
};
