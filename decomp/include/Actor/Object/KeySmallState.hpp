#pragma once

#include "Types.hpp"

enum KeySmallState : u8
{
    cKeySmallState_Wait = 0,
    cKeySmallState_Hidden = 1,
    cKeySmallState_Fall = 2,
    cKeySmallState_Landed = 3,
    cKeySmallState_Pulled = 4,
};
