#pragma once

#include "Math/CurveDataInfo.hpp"
#include "Types.hpp"

namespace sead { namespace hostio { class Curve; } }

// A curve through some points: what kind it is, and its values. It gives the value for a rate from 0 to 1.
// 0xc bytes, as far as is known
class sead::hostio::Curve
{
public:
    virtual f32 interpolateToF32(f32 rate); // 00691D68 v00

    f32* mFloats; // 4
    sead::hostio::CurveDataInfo mInfo; // 8
};
