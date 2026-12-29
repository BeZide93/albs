#pragma once

#include "Types.hpp"

class FrescoSegment;

// The segments that the steps along the wall add to, in WallTracer and on the stack.
// 0xc bytes, as far as is known
class FrescoSegmentArray
{
public:
    s32 mNum; // 0
    s32 mMax; // 4
    FrescoSegment* mSegments; // 8
};
