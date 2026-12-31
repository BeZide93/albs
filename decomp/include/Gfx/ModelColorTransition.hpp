#pragma once

#include "Actor/Object/MojSwitchColor.hpp"
#include "Gfx/Color4u8.hpp"
#include "Types.hpp"

// One color on its way to another.
// 0x14 bytes, as far as is known
class ModelColorTransition
{
public:
    ModelColorTransition(); // 0026F0F0

    s8 mColor; // 0
    s8 mNextColor; // 1
    bool mIsDefault; // 2
    u8 unk3[0x1];
    Timer mTimer; // 4
    sead::Color4u8 mValue; // 10
};
