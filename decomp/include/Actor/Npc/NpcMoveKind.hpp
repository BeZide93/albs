#pragma once

#include "Types.hpp"

enum NpcMoveKind : u8
{
    cNpcMoveKind_Stand = 0,
    cNpcMoveKind_Walk = 1,
    cNpcMoveKind_Run = 2,
    cNpcMoveKind_WalkRandomly = 3,
};
