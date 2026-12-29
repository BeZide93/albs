#pragma once

#include "Gfx/Color4u8.hpp"

// A color that replaces one of a material's constant colors, if it is used.
// 0x5 bytes, as far as is known
class ConstantColor
{
public:
    ConstantColor(); // 0038793C

    sead::Color4u8 mColor; // 0
    bool mIsUsed; // 4
};
