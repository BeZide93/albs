#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class InterleaveInfo; } }

// 0x70 bytes, as far as is known
class nn::gr::InterleaveInfo
{
public:
    InterleaveInfo(); // 003CD328
    void clear(); // 003CD2EC

    s32 mAddress; // 0
    u8 mDataTypes[12]; // 4
    s32 mSizes[12]; // 10
    s32 mRegisters[12]; // 40
};
