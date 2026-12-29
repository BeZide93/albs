#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// A place on the closed path over the lake: how far it is from one point of the path to the next.
// 0x14 bytes, as far as is known
class NpcTurtleMotherPathPoint
{
public:
    sead::Vector3f mPosition; // 0
    s32 mIndex; // C
    f32 mRate; // 10
};
