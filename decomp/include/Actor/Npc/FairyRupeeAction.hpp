#pragma once

#include "Types.hpp"

enum FairyRupeeAction : s8
{
    cFairyRupeeAction_None = -1,
    cFairyRupeeAction_Heal = 0,
    cFairyRupeeAction_Disappear = 1,
    cFairyRupeeAction_SetHeal1 = 3,
    cFairyRupeeAction_SetHeal3 = 4,
    cFairyRupeeAction_SetHeal5 = 5,
    cFairyRupeeAction_SetHeal8 = 6,
    cFairyRupeeAction_SetHealAll = 7,
    cFairyRupeeAction_Pay50 = 8,
    cFairyRupeeAction_Pay200 = 9,
    cFairyRupeeAction_RemoveFairies = 10,
};
