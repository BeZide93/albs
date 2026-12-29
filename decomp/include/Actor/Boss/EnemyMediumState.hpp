#pragma once

#include "Types.hpp"

enum EnemyMediumState
{
    cEnemyMediumState_StartEventEndWait = 0,
    cEnemyMediumState_EndEventEndWait = 1,
    cEnemyMediumState_StartWait = 2,
    cEnemyMediumState_Wait = 3,
    cEnemyMediumState_ChantToWall = 4,
    cEnemyMediumState_ToWall = 5,
    cEnemyMediumState_WallIn = 6,
    cEnemyMediumState_WallWait = 7,
    cEnemyMediumState_WallWaitForWallMove = 8,
    cEnemyMediumState_WallWaitForWallOut = 9,
    cEnemyMediumState_WallMove = 10,
    cEnemyMediumState_WallOut = 11,
    cEnemyMediumState_ChantFireMagic = 12,
    cEnemyMediumState_FireMagic = 13,
    cEnemyMediumState_ChantThunderMagic = 14,
    cEnemyMediumState_ThunderMagic = 15,
    cEnemyMediumState_ChantSoldierMagic = 16,
    cEnemyMediumState_SoldierMagic = 17,
    cEnemyMediumState_Flinch = 18,
    cEnemyMediumState_FlinchRevival = 19,
    cEnemyMediumState_Reaction = 20,
    cEnemyMediumState_Die = 21,
    cEnemyMediumState_Hide = 22,
    cEnemyMediumState_Dummy = 23,
    cEnemyMediumState_Guard = 24,
    cEnemyMediumState_PrepareAngry = 25,
    cEnemyMediumState_ToWallForAngry = 26,
    cEnemyMediumState_AngryWait = 27,
    cEnemyMediumState_Angry = 28,
    cEnemyMediumState_AngryEnd = 29,
    cEnemyMediumState_EventHide = 30,
};
