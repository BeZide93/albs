#include "Raw.hpp"
#include "Sound/Fader.hpp"
#include "Types.hpp"

void Fader::setBySpeed(f32 target, f32 speed)
{
    s32 frames;
    f32 value = mValue;
    if (value == target) {
        frames = 0;
    } else {
        mTarget = target;
        if (value - target < 0.0f) speed = -speed;
        mStep = speed;
        frames = toUInt((value - target) / speed) + 1;
    }
    mFrames = frames;
}
