#pragma once

#include "Types.hpp"

namespace sead { class Vector4f; }

// 0x10 bytes, as far as is known
class sead::Vector4f
{
public:
    f32 x; // 0
    f32 y; // 4
    f32 z; // 8
    f32 w; // C
};
