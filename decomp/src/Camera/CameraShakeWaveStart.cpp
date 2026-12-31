#include "Camera/CameraShakeWaveStart.hpp"

#include "Camera/CameraShakeWave.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CameraShakeWave::stop()
{
    mValue = 0.0f;
    mFrames = 0;
    mDelay = 0;
}

void CameraShakeWave::start(CameraShakeParam* param)
{
    f32 amplitude = param->mAmplitude;
    f32 frequency = param->mFrequency;
    f32 x = field<f32>(param, 0xC);
    field<f32>(this, 0x0) = field<f32>(param, 0x0);
    mAmplitude = amplitude;
    mFrequency = frequency;
    field<f32>(this, 0xC) = x;
    mFrames = param->mDuration;
    mDelay = param->mDelay;
}
