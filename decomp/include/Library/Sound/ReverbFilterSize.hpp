#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class ReverbFilterSize; } }

// 0xc bytes, as far as is known
class nn::snd::ReverbFilterSize
{
public:
    s32 mCombLengths[2]; // 0
    s32 mAllPassLength; // 8
};
