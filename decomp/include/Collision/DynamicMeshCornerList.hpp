#pragma once

#include "Types.hpp"

class DynamicMeshCorner;

// The corners that lie where another corner lies, for DynamicMesh::smoothNormals.
// 0xc bytes, as far as is known
class DynamicMeshCornerList
{
public:
    s32 mNum; // 0
    s32 mNumMax; // 4
    DynamicMeshCorner* mCorners; // 8
};
