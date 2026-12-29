#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class MessageWriter;
struct S_00444C14;
struct S_00444C68;
struct S_00444C78;
struct S_00444C88;
struct S_00445080;
struct S_0044508C;
struct S_00445118;
class StaffCredit;

// 0x4c0 bytes, as far as is known
struct S_00444C14
{
    u8 unk0[0x74];
    StateMachine<StaffCredit> unk74; // 74
    u8 unk98[0x420];
    u16 unk4B8; // 4B8
    u8 unk4BA[0x1];
    u8 unk4BB; // 4BB
    u8 unk4BC[0x1];
    u8 unk4BD; // 4BD
    u8 unk4BE[0x2];
};

// 0x4ba bytes, as far as is known
struct S_00444C68
{
    u8 unk0[0x4b8];
    u16 unk4B8; // 4B8
};

// 0x4ba bytes, as far as is known
struct S_00444C78
{
    u8 unk0[0x4b8];
    u16 unk4B8; // 4B8
};

// 0x4bc bytes, as far as is known
struct S_00444C88
{
    u8 unk0[0xc4];
    LayoutWindow unkC4; // C4
    u8 unk138[0x37c];
    MessageWriter* unk4B4; // 4B4
    u16 unk4B8; // 4B8
    u8 unk4BA; // 4BA
    u8 unk4BB; // 4BB
};

// 0xa7 bytes, as far as is known
struct S_00445080
{
    u8 unk0[0xa6];
    u8 unkA6; // A6
};

// 0x4bc bytes, as far as is known
struct S_0044508C
{
    u8 unk0[0xc4];
    LayoutWindow unkC4; // C4
    u8 unk138[0x37c];
    MessageWriter* unk4B4; // 4B4
    u8 unk4B8[0x2];
    u8 unk4BA; // 4BA
    u8 unk4BB[0x1];
};

// 0x4bc bytes, as far as is known
struct S_00445118
{
    u8 unk0[0x4b8];
    u16 unk4B8; // 4B8
    u8 unk4BA; // 4BA
    u8 unk4BB; // 4BB
};
