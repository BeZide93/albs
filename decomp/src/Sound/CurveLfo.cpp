#include "Raw.hpp"
#include "Sound/LoadItemInfo.hpp"
#include "Types.hpp"

void nw::snd::internal::CurveLfo::reset()
{
    field<f32>(this, 0x14) = 0.0f;
    field<f32>(this, 0x18) = 1.0f;
    field<s32>(this, 0x10) = 0;
    field<u8>(this, 0x1C) = 0;
    field<u8>(this, 0x1D) = 0;
}

void nw::snd::internal::CurveLfo::update(s32 msec)
{
    u32 delay = mDelay;
    s32 delayCounter = field<s32>(this, 0x10);
    if ((u32)delayCounter < delay) {
        s32 newDelayCounter = delayCounter + msec;
        if ((u32)newDelayCounter <= delay) {
            field<s32>(this, 0x10) = newDelayCounter;
            return;
        }
        msec = msec - (delay - delayCounter);
        field<s32>(this, 0x10) = delay;
    }
    f32 speed = mSpeed;
    if (speed > 0.0f) {
        if (field<u8>(this, 0x1C) == 0) {
            u8 phase = mPhase;
            field<u8>(this, 0x1C) = 1;
            field<f32>(this, 0x14) = (f32)(u32)phase * 0.007874016f;
        }
        f32 counter = field<f32>(this, 0x14) + speed * ((f32)msec * 0.001f);
        field<f32>(this, 0x14) = counter;
        if (counter < 1.0f) {
            field<u8>(this, 0x1D) = 0;
        } else {
            field<u8>(this, 0x1D) = 1;
        }
        field<f32>(this, 0x14) = counter - (f32)toInt(counter);
    }
}

nw::snd::internal::CurveLfo* nw::snd::internal::CurveLfo::construct()
{
    initializeParam();
    field<s32>(this, 0x10) = 0;
    field<f32>(this, 0x14) = 0.0f;
    field<f32>(this, 0x18) = 1.0f;
    field<u8>(this, 0x1C) = 0;
    field<u8>(this, 0x1D) = 0;
    return this;
}
