#pragma once

#include "Gfx/Color4u8.hpp"

// 0x10 bytes, as far as is known
class LightColors
{
public:
    LightColors(); // 003FC2D0

    sead::Color4u8 mAmbient; // 0
    sead::Color4u8 mDiffuse; // 4
    sead::Color4u8 mSpecular0; // 8
    sead::Color4u8 mSpecular1; // C
};
