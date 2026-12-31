#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// Where an EnemyTail's head was some frames ago.
// 0x14 bytes, as far as is known
class EnemyTailTrailPoint
{
public:
    EnemyTailTrailPoint(); // 0050151C

    sead::Vector3f mPosition; // 0
    s32 mAngle; // C
    f32 mHeight; // 10
};
