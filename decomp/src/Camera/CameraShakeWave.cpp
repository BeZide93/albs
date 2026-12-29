#include "Camera/CameraShakeWaveParts.hpp"

#include "Camera/CameraShakeWave.hpp"
#include "Raw.hpp"
#include "Types.hpp"

CameraShakeWave::CameraShakeWave()
{
    field<s32>(this, 0x0) = 0;
    mAmplitude = 0.0f;
    mFrequency = 0.0f;
    field<s32>(this, 0xC) = 0;
    mFrames = 0;
    mDelay = 0;
    mValue = 0.0f;
}
