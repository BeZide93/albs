#pragma once

#include "Menu/LayoutAnim.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class SellKimo;

// 0x12c bytes, as far as is known
struct S_00450344
{
    u8 unk0[0x74];
    StateMachine<SellKimo> unk74; // 74
    u8 unk98[0x88];
    LayoutAnim unk120; // 120
};
