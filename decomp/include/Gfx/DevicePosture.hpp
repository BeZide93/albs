#pragma once

#include "Types.hpp"

enum DevicePosture : u8
{
    cDevicePosture_Same = 0,
    cDevicePosture_RotateRight = 1,
    cDevicePosture_RotateLeft = 2,
    cDevicePosture_RotateHalfAround = 3,
    cDevicePosture_FlipX = 4,
    cDevicePosture_FlipY = 5,
};
