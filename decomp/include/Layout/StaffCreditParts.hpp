#pragma once

#include "System/StateMachine.hpp"
#include "Types.hpp"

class StaffCredit;

// 0x4bc bytes, as far as is known
struct S_00444B08
{
    u8 unk0[0x74];
    StateMachine<StaffCredit> unk74; // 74
    u8 unk98[0x422];
    u8 unk4BA; // 4BA
    u8 unk4BB[0x1];
};
