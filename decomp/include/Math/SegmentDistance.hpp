#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class Segment3f;

// A line from one point to another.
// 0x18 bytes, as far as is known
class Segment3f
{
public:
    sead::Vector3f mStart; // 0
    sead::Vector3f mEnd; // C
};

f32 calcSegmentDistanceSq(sead::Vector3f* point, Segment3f* segment, f32* outRate); // 0049EF80
