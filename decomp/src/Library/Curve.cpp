#include "Library/Curve.hpp"

#include "Types.hpp"

extern void* sCurveFunctions[11];

f32 sead::hostio::Curve::interpolateToF32(f32 rate)
{
    return ((f32 (*)(s32, s32, f32))sCurveFunctions[mInfo.mCurveType])((s32)&mInfo, (s32)mFloats, rate);
}
