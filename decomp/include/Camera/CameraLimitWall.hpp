#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class RailPoint;

// One side of the polygon: from a rail point to the next one.
// 0x24 bytes, as far as is known
class CameraLimitWall
{
public:
    RailPoint* mPoint; // 0
    sead::Vector3f mNormal; // 4
    f32 mDistance; // 10
    sead::Vector3f mDirection; // 14
    f32 mLength; // 20
};
