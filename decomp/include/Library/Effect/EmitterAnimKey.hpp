#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class EmitterAnimKey; } }

// 0x8 bytes, as far as is known
class nw::eft::EmitterAnimKey
{
public:
    f32 mFrame; // 0
    f32 mValue; // 4
};
