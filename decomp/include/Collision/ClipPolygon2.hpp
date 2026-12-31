#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// What is left of a triangle after a cut: up to nine corners.
// 0x78 bytes, as far as is known
class ClipPolygon
{
public:
    ClipPolygon(); // 0068C570

    s32 mNum; // 0
    s32 mNumMax; // 4
    sead::Vector3f* mCorners; // 8
    sead::Vector3f mBuffer[9]; // C
};
