#pragma once

#include "Collision/ClipCrossing.hpp"
#include "Types.hpp"

// 0x54 bytes, as far as is known
class ClipCrossingList
{
public:
    s32 mNum; // 0
    s32 mNumMax; // 4
    ClipCrossing* mCrossings; // 8
    ClipCrossing mBuffer[9]; // C
};
