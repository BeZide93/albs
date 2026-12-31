#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// Turns a position in the world into one on the picture of the map.
// 0xc bytes, as far as is known
class MapPlacement
{
public:
    sead::Vector2f mOffset; // 0
    f32 mScale; // 8
};
