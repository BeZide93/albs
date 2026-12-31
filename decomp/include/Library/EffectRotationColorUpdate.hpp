#pragma once

#include "Types.hpp"

enum EffectRotationColorUpdate : u8
{
    cEffectRotationColorUpdate_None = 0,
    cEffectRotationColorUpdate_Rotation = 1,
    cEffectRotationColorUpdate_Color = 2,
    cEffectRotationColorUpdate_SubColor = 3,
    cEffectRotationColorUpdate_RotationColor = 4,
    cEffectRotationColorUpdate_RotationSubColor = 5,
    cEffectRotationColorUpdate_BothColors = 6,
};
