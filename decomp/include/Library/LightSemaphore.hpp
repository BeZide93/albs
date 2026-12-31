#pragma once

#include "Types.hpp"

namespace nn { namespace os { class LightSemaphore; } }

// Counts how many may pass. It asks the system only if somebody has to wait.
// 0x8 bytes, as far as is known
class nn::os::LightSemaphore
{
public:
    void acquire(); // 003CD7B4
    s32 release(s32 num); // 003CD868

    s32 mCount; // 0
    s16 mWaitingNum; // 4
    s16 mMaxCount; // 6
};

void func_003CD760(); // 003CD760
void func_003CD92C(); // 003CD92C
