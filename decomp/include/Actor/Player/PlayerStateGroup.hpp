#pragma once

#include "Types.hpp"

enum PlayerStateGroup : u8
{
    cPlayerStateGroup_Move = 0,
    cPlayerStateGroup_Damage = 1,
    cPlayerStateGroup_Sword = 2,
    cPlayerStateGroup_Shield = 3,
    cPlayerStateGroup_FireRod = 4,
    cPlayerStateGroup_Bow = 5,
    cPlayerStateGroup_Hammer = 6,
    cPlayerStateGroup_Tornade = 7,
    cPlayerStateGroup_Swim = 8,
    cPlayerStateGroup_Dash = 9,
    cPlayerStateGroup_Boomerang = 10,
    cPlayerStateGroup_HookShot = 11,
    cPlayerStateGroup_SandRod = 12,
    cPlayerStateGroup_IceRod = 13,
    cPlayerStateGroup_StageChange = 14,
    cPlayerStateGroup_PreWall = 15,
    cPlayerStateGroup_Carry = 16,
    cPlayerStateGroup_PushPull = 17,
    cPlayerStateGroup_Door = 18,
    cPlayerStateGroup_GetDemo = 19,
    cPlayerStateGroup_Demo = 20,
    cPlayerStateGroup_Talk = 21,
    cPlayerStateGroup_Die = 22,
    cPlayerStateGroup_Item = 23,
    cPlayerStateGroup_RS = 24,
};
