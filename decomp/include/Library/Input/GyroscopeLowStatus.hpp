#pragma once

#include "Types.hpp"

namespace nn { namespace hid { class GyroscopeLowStatus; } }

// What the gyroscope measured around its three axes, as it says it.
// 0x6 bytes, as far as is known
class nn::hid::GyroscopeLowStatus
{
public:
    s16 mX; // 0
    s16 mY; // 2
    s16 mZ; // 4
};
