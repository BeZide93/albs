#pragma once

#include "Math/Vector.hpp"

namespace sead { class BoundBox2f; }

// 0x10 bytes, as far as is known
class sead::BoundBox2f
{
public:
    sead::Vector2f mMin; // 0
    sead::Vector2f mMax; // 8
};
