#pragma once

#include "Camera/CameraShakeWave.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// 0x44 bytes
class CameraShake : public sead::IDisposer
{
public:
    CameraShake(); // 00351CF8
    ~CameraShake(); // 00351D3C
    void calc(); // 00351CB0
    void stop(); // 00351C7C
    void getOffset(sead::Vector3f* out); // 00554E8C
    void start(s32 kind); // 00351BF8

    u8 mActiveWaves; // 10
    u8 unk11[0x3];
    CameraShakeWave mWaves[2]; // 14
};
