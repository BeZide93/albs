#pragma once

#include "Types.hpp"

// The first triangle of each segment in the mesh that WallTracer::trace makes.
// 0xc bytes, as far as is known
class TriangleStartArray
{
public:
    s32 mNum; // 0
    s32 mMax; // 4
    s32* mValues; // 8
};
