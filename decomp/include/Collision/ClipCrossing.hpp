#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// A corner that a cut has made on an edge of the polygon.
// 0x8 bytes, as far as is known
class ClipCrossing
{
public:
    s32 mCorner; // 0
    sead::Vector3f* mPosition; // 4
};
