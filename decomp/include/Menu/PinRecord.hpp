#pragma once

#include "Types.hpp"

// Where a pin sticks in the map and which color it has (0: not placed), as the save file keeps it.
// 0x6 bytes, as far as is known
class PinRecord
{
public:
    s16 mX; // 0
    s16 mY; // 2
    u8 mColor; // 4
    u8 unk5[0x1];
};
