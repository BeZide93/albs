#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class MessageWriter;
struct S_0044482C;
struct S_00444864;
struct S_00444888;
struct S_00444A34;
class StaffCredit;

// 0x4bc bytes, as far as is known
struct S_0044482C
{
    u8 unk0[0x74];
    StateMachine<StaffCredit> unk74; // 74
    u8 unk98[0x420];
    u16 unk4B8; // 4B8
    u8 unk4BA[0x1];
    u8 unk4BB; // 4BB
};

// 0x4bc bytes, as far as is known
struct S_00444864
{
    u8 unk0[0x74];
    StateMachine<StaffCredit> unk74; // 74
    u8 unk98[0x420];
    u16 unk4B8; // 4B8
    u8 unk4BA[0x2];
};

// 0x4bc bytes, as far as is known
struct S_00444888
{
    u8 unk0[0x74];
    StateMachine<StaffCredit> unk74; // 74
    u8 unk98[0x2c];
    LayoutWindow unkC4; // C4
    u8 unk138[0x37c];
    MessageWriter* unk4B4; // 4B4
    u16 unk4B8; // 4B8
    u8 unk4BA; // 4BA
    u8 unk4BB[0x1];
};

// 0x4c0 bytes, as far as is known
struct S_00444A34
{
    u8 unk0[0x74];
    StateMachine<StaffCredit> unk74; // 74
    u8 unk98[0xd];
    u8 unkA5; // A5
    u8 unkA6; // A6
    u8 unkA7[0x415];
    u8 unk4BC; // 4BC
    u8 unk4BD[0x3];
};
