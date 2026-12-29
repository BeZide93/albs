#pragma once

#include "Types.hpp"

enum H3dCurveFormat : u8
{
    cH3dCurveFormat_Hermite128 = 0,
    cH3dCurveFormat_Hermite64 = 1,
    cH3dCurveFormat_Hermite48 = 2,
    cH3dCurveFormat_UnifiedHermite96 = 3,
    cH3dCurveFormat_UnifiedHermite48 = 4,
    cH3dCurveFormat_UnifiedHermite32 = 5,
    cH3dCurveFormat_StepLinear64 = 6,
    cH3dCurveFormat_StepLinear32 = 7,
};
