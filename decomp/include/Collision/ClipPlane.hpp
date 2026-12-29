#pragma once

#include "Math/Vector.hpp"

// One of the six planes that the triangles of a wall painting are cut along: a point on it and its normal, which points inward.
// 0x18 bytes, as far as is known
class ClipPlane
{
public:
    ClipPlane(); // 0043560C

    sead::Vector3f mPosition; // 0
    sead::Vector3f mNormal; // C
};
