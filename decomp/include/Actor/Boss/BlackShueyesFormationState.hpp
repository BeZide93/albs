#pragma once

#include "Types.hpp"

enum BlackShueyesFormationState : u8
{
    cBlackShueyesFormationState_Ring = 0,
    cBlackShueyesFormationState_Stop = 1,
    cBlackShueyesFormationState_Appear = 2,
    cBlackShueyesFormationState_Reappear = 3,
    cBlackShueyesFormationState_ReturnToBoss = 4,
    cBlackShueyesFormationState_TriangleAttackStart = 5,
    cBlackShueyesFormationState_TriangleAttack = 6,
    cBlackShueyesFormationState_TriangleAttackReturn = 7,
    cBlackShueyesFormationState_TriangleAttackEnd = 8,
    cBlackShueyesFormationState_LineUp = 9,
    cBlackShueyesFormationState_Line = 10,
    cBlackShueyesFormationState_BackToRing = 11,
};
