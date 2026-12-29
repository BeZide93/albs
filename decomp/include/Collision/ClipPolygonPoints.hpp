#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// The texture coordinates of a ClipPolygon's corners.
// 0x54 bytes, as far as is known
class ClipPolygonPoints
{
public:
    ClipPolygonPoints(); // 0068C554

    s32 mNum; // 0
    s32 mNumMax; // 4
    sead::Vector2f* mPoints; // 8
    sead::Vector2f mBuffer[9]; // C
};
