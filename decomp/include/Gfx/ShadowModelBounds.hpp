#pragma once

#include "Math/Vector.hpp"

namespace sead { class BoundBox3f; }

// 0x1c bytes, as far as is known
class ShadowModelBounds
{
public:
    sead::BoundBox3f* mBox; // 0
    sead::Vector3f mCenter; // 4
    sead::Vector3f mHalfSize; // 10
};
