#pragma once

#include "Math/Vector.hpp"

// 0x24 bytes, as far as is known
class DynamicMeshTriangle
{
public:
    DynamicMeshTriangle(); // 006881E0

    sead::Vector3f mPoints[3]; // 0
};
