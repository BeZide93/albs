#pragma once

#include "Types.hpp"

// Pointers to the three functions of BlackShueyesBallFormation for one of its states.
// 0x18 bytes, as far as is known
class BlackShueyesFormationStateInfo
{
public:
    s32 mEnter[2]; // 0
    s32 mCalc[2]; // 8
    s32 mExit[2]; // 10
};
