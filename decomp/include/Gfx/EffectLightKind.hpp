#pragma once

#include "Types.hpp"

enum EffectLightKind : s8
{
    cEffectLightKind_None = -1,
    cEffectLightKind_HitSwordA = 0,
    cEffectLightKind_HitSwordB = 1,
    cEffectLightKind_ReboundSwordA = 2,
    cEffectLightKind_ReboundSwordB = 3,
    cEffectLightKind_ReboundShield = 4,
    cEffectLightKind_HitStamp = 5,
    cEffectLightKind_GetEvent = 6,
    cEffectLightKind_RodFire = 7,
    cEffectLightKind_RodFireSnow = 8,
    cEffectLightKind_Kandelaar = 9,
    cEffectLightKind_TreasureBox = 11,
    cEffectLightKind_TreasureFocus = 12,
    cEffectLightKind_RodFireBall = 13,
    cEffectLightKind_RodFireBallSnow = 14,
    cEffectLightKind_Flash = 15,
};
