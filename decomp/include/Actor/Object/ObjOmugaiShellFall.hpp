#pragma once

#include "System/StateMachine.hpp"
#include "Types.hpp"

class ObjOmugaiShell;

// 0x518 bytes, as far as is known
struct S_00289FCC
{
    u8 unk0[0x4f4];
    StateMachine<ObjOmugaiShell> unk4F4; // 4F4
};
