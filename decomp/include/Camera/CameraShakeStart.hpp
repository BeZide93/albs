#pragma once

#include "Camera/CameraShakeWave.hpp"
#include "Types.hpp"

// 0x2c bytes, as far as is known
struct S_00351BF8
{
    u8 unk0[0x10];
    u8 unk10; // 10
    u8 unk11[0x3];
    CameraShakeWave unk14; // 14
};
