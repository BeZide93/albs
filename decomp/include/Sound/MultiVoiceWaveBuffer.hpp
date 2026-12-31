#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class AdpcmParam; } }

// 0x20 bytes, as far as is known
class nn::snd::AdpcmParam
{
public:
    s16 mCoefs[16]; // 0
};
