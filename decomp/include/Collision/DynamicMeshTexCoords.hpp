#pragma once

#include "Math/Vector.hpp"

// 0x18 bytes, as far as is known
class DynamicMeshTexCoords
{
public:
    DynamicMeshTexCoords(); // 006881DC

    sead::Vector2f mPoints[3]; // 0
};
