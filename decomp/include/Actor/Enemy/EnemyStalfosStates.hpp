#pragma once

#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyStalfos;

// 0x8e0 bytes, as far as is known
struct S_001B23F0
{
    u8 unk0[0x8bc];
    StateMachine<EnemyStalfos> unk8BC; // 8BC
};
