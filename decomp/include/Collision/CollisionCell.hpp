#pragma once

#include "System/Container.hpp"

// The small bodies that never move in one cell of the grid, by layer.
// 0x48 bytes, as far as is known
class CollisionCell
{
public:
    CollisionCell(); // 0068C53C

    sead::ListImpl mBodies[6]; // 0
};
