#pragma once

#include "Types.hpp"

// 0x10 bytes, as far as is known
class CameraShakeParam
{
public:
    u16 mDuration; // 0
    u16 mDelay; // 2
    f32 mAmplitude; // 4
    f32 mFrequency; // 8
    u8 mPriority; // C
    bool mIsVertical; // D
    u8 unkE[0x2];
};
