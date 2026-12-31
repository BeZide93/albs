#pragma once

#include "Types.hpp"

class DynamicMeshTriangle;

// 0xc bytes, as far as is known
class DynamicMeshTriangleList
{
public:
    s32 mNum; // 0
    s32 mNumMax; // 4
    DynamicMeshTriangle* mTriangles; // 8
};
