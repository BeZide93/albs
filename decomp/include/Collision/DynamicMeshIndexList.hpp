#pragma once

#include "Types.hpp"

class DynamicMeshIndex;

// One number for each corner of a mesh; -1 is a corner whose normal has been smoothed.
// 0xc bytes, as far as is known
class DynamicMeshIndexList
{
public:
    s32 mNum; // 0
    s32 mNumMax; // 4
    DynamicMeshIndex* mIndices; // 8
};
