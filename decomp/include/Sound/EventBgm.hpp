#pragma once

#include "Types.hpp"

// Music that events can start by its number; entry 0 is the music of the place.
// 0xc bytes, as far as is known
class EventBgm
{
public:
    const char* mName; // 0
    s32 mStopFrames; // 4
    s32 mStartDelay; // 8
};
