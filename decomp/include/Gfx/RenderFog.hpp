#pragma once

#include "Types.hpp"

// A fog as the shaders get it.
// 0x218 bytes, as far as is known
class RenderFog
{
public:
    RenderFog() : mIsEnabled(false), mIsDepthFlipped(false), mColor(), mTableCommands() {}
    bool mIsEnabled; // 0
    bool mIsDepthFlipped; // 1
    u8 mColor[3]; // 2
    u8 unk5[0x3];
    u32 mTableCommands[132]; // 8
};
