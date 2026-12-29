#pragma once

#include "Types.hpp"

enum TreasureBoxState : u8
{
    cTreasureBoxState_Hidden = 0,
    cTreasureBoxState_Fall = 1,
    cTreasureBoxState_OnActor = 2,
    cTreasureBoxState_Land = 3,
    cTreasureBoxState_Wait = 4,
    cTreasureBoxState_Buried = 5,
    cTreasureBoxState_PlacedInSand = 6,
    cTreasureBoxState_MiniGame = 7,
};
