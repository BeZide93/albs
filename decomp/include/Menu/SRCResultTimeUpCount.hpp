#pragma once

#include "System/StateMachine.hpp"
#include "Types.hpp"

class SRCResultTimeUp;
struct S_0055BF20;

// 0xe8 bytes, as far as is known
struct S_00484438
{
    u8 unk0[0x74];
    StateMachine<SRCResultTimeUp> unk74; // 74
    u8 unk98[0x4c];
    S_0055BF20* unkE4; // E4
};
