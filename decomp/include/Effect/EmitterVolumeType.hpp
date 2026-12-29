#pragma once

#include "Types.hpp"

enum EmitterVolumeType
{
    cEmitterVolumeType_Point = 0,
    cEmitterVolumeType_Circle = 1,
    cEmitterVolumeType_CircleSameDivide = 2,
    cEmitterVolumeType_FillCircle = 3,
    cEmitterVolumeType_Sphere = 4,
    cEmitterVolumeType_SphereSameDivide = 5,
    cEmitterVolumeType_SphereSameDivide64 = 6,
    cEmitterVolumeType_FillSphere = 7,
    cEmitterVolumeType_Cylinder = 8,
    cEmitterVolumeType_FillCylinder = 9,
    cEmitterVolumeType_Box = 10,
    cEmitterVolumeType_FillBox = 11,
    cEmitterVolumeType_Line = 12,
    cEmitterVolumeType_LineSameDivide = 13,
    cEmitterVolumeType_Rectangle = 14,
};
