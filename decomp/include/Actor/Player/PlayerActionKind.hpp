#pragma once

#include "Types.hpp"

enum PlayerActionKind : u8
{
    cPlayerAction_None = 0,
    cPlayerAction_OpenBox = 1,
    cPlayerAction_OpenDoor = 2,
    cPlayerAction_OpenDoorFailure = 3,
    cPlayerAction_Grab = 4,
    cPlayerAction_GrabHeavy = 5,
    cPlayerAction_Lift = 6,
    cPlayerAction_Throw = 7,
    cPlayerAction_EnterWall = 8,
    cPlayerAction_LeaveWall = 9,
    cPlayerAction_Swim = 10,
    cPlayerAction_Talk = 11,
    cPlayerAction_Read = 12,
    cPlayerAction_Look = 13,
    cPlayerAction_Check = 14,
    cPlayerAction_Grasp = 15,
    cPlayerAction_Touch = 16,
    cPlayerAction_Start = 17,
    cPlayerAction_Pullup = 18,
    cPlayerAction_GraspPull = 19,
    cPlayerAction_CantGrab = 20,
    cPlayerAction_TakeAlong = 21,
    cPlayerAction_TakeAlongBandolero = 22,
    cPlayerAction_KeepWait = 23,
    cPlayerAction_GetItem = 24,
    cPlayerAction_Swing = 25,
    cPlayerAction_GetPouch = 26,
    cPlayerAction_CheckKinSta = 27,
};
