#pragma once

#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemySoldier;
struct S_0065B158;

// 0x8 bytes, as far as is known
struct S_0065B158
{
    s32 unk0; // 0
    s32 unk4; // 4
};

void exitState(StateMachine<EnemySoldier>* machine, s32 next); // 0065B098
void enterState(StateMachine<EnemySoldier>* machine); // 0065B104
