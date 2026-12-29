#pragma once

#include "Types.hpp"

enum ShadowLinkBattleState : u8
{
    cShadowLinkBattleState_None = 0,
    cShadowLinkBattleState_Fight = 1,
    cShadowLinkBattleState_TimeUp = 2,
    cShadowLinkBattleState_Win = 3,
    cShadowLinkBattleState_Lose = 4,
    cShadowLinkBattleState_Draw = 5,
    cShadowLinkBattleState_End = 6,
};
