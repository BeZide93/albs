#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CameraShakeParam;
class CameraShakeWave;

// One direction of a shake: a sine that dies down over its frames.
// 0x18 bytes, as far as is known
class CameraShakeWave
{
public:
    CameraShakeWave(); // 00394FA0
    bool calc(); // 00394E74
    void stop(); // 00394E3C
    void start(CameraShakeParam* param); // 00394E58

    u16 mDuration; // 0
    u8 unk2[0x2];
    f32 mAmplitude; // 4
    f32 mFrequency; // 8
    u8 mPriority; // C
    bool mIsCosine; // D
    u8 unkE[0x2];
    u16 mFrames; // 10
    u16 mDelay; // 12
    f32 mValue; // 14
};

bool limitMinLength(sead::Vector3f* vector, f32 length); // 004D84E8

extern s32 sShakePhasePerFrame;
