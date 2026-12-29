#pragma once

#include "Types.hpp"

namespace nn { namespace os { class Tick; } }

// 0x8 bytes, as far as is known
class nn::os::Tick
{
public:
    s64 mTick; // 0
};
