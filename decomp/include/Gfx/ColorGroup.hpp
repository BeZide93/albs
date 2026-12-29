#pragma once

#include "Types.hpp"

// 0x8 bytes, as far as is known
class ColorGroup
{
public:
    ColorGroup(); // 0016A4F8

    s32 mNum; // 0
    void* mColors; // 4
};
