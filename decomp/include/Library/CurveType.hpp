#pragma once

#include "Types.hpp"

enum CurveType : u8
{
    cCurveType_Linear = 0,
    cCurveType_Hermit = 1,
    cCurveType_Step = 2,
    cCurveType_Sin = 3,
    cCurveType_Cos = 4,
    cCurveType_SinPow2 = 5,
    cCurveType_Linear2D = 6,
    cCurveType_Hermit2D = 7,
    cCurveType_Step2D = 8,
    cCurveType_NonuniformSpline = 9,
    cCurveType_Hermit2DSmooth = 10,
};
