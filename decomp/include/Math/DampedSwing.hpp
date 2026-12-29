#pragma once

#include "Actor/Boss/DampedSwing.hpp"
#include "Types.hpp"

// The swings of a joint around its three axes.
// 0x6c bytes, as far as is known
class DampedSwings
{
public:
    DampedSwings(); // 003C34C8
    void update(); // 003C3230
    bool isStopped(s32 axis); // 003C33B0
    void start(); // 003C33F0
    void init(s32 axis, s32* amplitude, s32* minStep, f32 rate, f32 damping, s32* maxStep, s32* stopAmplitude); // 003C3428

    DampedSwing mSwings[3]; // 0
};
