#pragma once

#include "Types.hpp"

enum EffectVelocityUpdate : u8
{
    cEffectVelocityUpdate_None = 0,
    cEffectVelocityUpdate_Gravity = 1,
    cEffectVelocityUpdate_Resistance = 2,
    cEffectVelocityUpdate_Follow = 3,
    cEffectVelocityUpdate_GravityResistance = 4,
    cEffectVelocityUpdate_GravityFollow = 5,
    cEffectVelocityUpdate_ResistanceFollow = 6,
    cEffectVelocityUpdate_All = 7,
};
