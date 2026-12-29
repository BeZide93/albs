#pragma once

#include "System/StateMachine.hpp"
#include "Types.hpp"

struct S_00450E3C;
struct S_00450E3C_138;
struct S_00450E3C_138_0;
struct S_00450E3C_13C;
struct S_00450E3C_13C_0;
class SellKimo;

// 0x140 bytes, as far as is known
struct S_00450E3C
{
    u8 unk0[0x18];
    s32 unk18; // 18
    u8 unk1C[0x58];
    StateMachine<SellKimo> unk74; // 74
    u8 unk98[0xa0];
    S_00450E3C_138* unk138; // 138
    S_00450E3C_13C* unk13C; // 13C
};

// 0x44 bytes, as far as is known
struct S_00450E3C_138_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x44 bytes, as far as is known
struct S_00450E3C_13C_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x4 bytes, as far as is known
struct S_00450E3C_138
{
    S_00450E3C_138_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00450E3C_13C
{
    S_00450E3C_13C_0* unk0; // 0
};
