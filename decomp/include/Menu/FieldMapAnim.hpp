#pragma once

#include "Actor/EventPlayer.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class MapSwitchButton;
struct S_004490FC_1B4;
struct S_004490FC_1B4_0;
struct S_004490FC_1B4_0_74;
struct S_004490FC_1B4_0_80;
struct S_004490FC_1B4_0_88;
struct S_004490FC_214;
struct S_004490FC_230;
struct S_004493C4_20C;
struct S_004493C4_210;
struct S_00449680_1B4;
struct S_00449680_1B4_0;
struct S_00449680_1B4_0_74;
struct S_00449680_1B4_0_80;
struct S_00449680_1B4_0_88;
struct S_00449680_214;
struct S_00449680_230;
struct S_00449A00_1B4;
struct S_00449A00_1B4_0;
struct S_00449A00_1C;
struct S_00449A00_1C_C;

// 0x4 bytes, as far as is known
struct S_004490FC_1B4
{
    S_004490FC_1B4_0* unk0; // 0
};

// 0x98 bytes, as far as is known
struct S_004490FC_1B4_0_74
{
    u8 unk0[0x90];
    sead::SafeString unk90; // 90
};

// 0x5e bytes, as far as is known
struct S_004493C4_210
{
    u8 unk0[0x5d];
    u8 unk5D; // 5D
};

// 0x5e bytes, as far as is known
struct S_004493C4_20C
{
    u8 unk0[0x5d];
    u8 unk5D; // 5D
};

// 0x4 bytes, as far as is known
struct S_00449680_1B4
{
    S_00449680_1B4_0* unk0; // 0
};

// 0xbc bytes, as far as is known
struct S_00449680_1B4_0_74
{
    u8 unk0[0xb4];
    sead::SafeString unkB4; // B4
};

// 0x4 bytes, as far as is known
struct S_00449A00_1B4
{
    S_00449A00_1B4_0* unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_00449A00_1C_C
{
    u8 unk0[0x35];
    u8 unk35; // 35
    u8 unk36[0x2];
};

// 0x8c bytes, as far as is known
struct S_004490FC_1B4_0
{
    u8 unk0[0x68];
    s32 unk68; // 68
    u8 unk6C; // 6C
    u8 unk6D; // 6D
    u8 unk6E[0x2];
    s32 unk70; // 70
    S_004490FC_1B4_0_74* unk74; // 74
    EventPlayer* unk78; // 78
    s32 unk7C; // 7C
    S_004490FC_1B4_0_80* unk80; // 80
    u8 unk84[0x4];
    S_004490FC_1B4_0_88* unk88; // 88
};

// 0x8 bytes, as far as is known
struct S_004490FC_1B4_0_88
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_004490FC_1B4_0_80
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x74 bytes, as far as is known
struct S_004490FC_214
{
    u8 unk0[0x50];
    StateMachine<MapSwitchButton> unk50; // 50
};

// 0x18 bytes, as far as is known
struct S_004490FC_230
{
    u8 unk0[0x16];
    u16 unk16; // 16
};

// 0x8c bytes, as far as is known
struct S_00449680_1B4_0
{
    u8 unk0[0x68];
    s32 unk68; // 68
    u8 unk6C; // 6C
    u8 unk6D; // 6D
    u8 unk6E[0x2];
    s32 unk70; // 70
    S_00449680_1B4_0_74* unk74; // 74
    EventPlayer* unk78; // 78
    s32 unk7C; // 7C
    S_00449680_1B4_0_80* unk80; // 80
    u8 unk84[0x4];
    S_00449680_1B4_0_88* unk88; // 88
};

// 0x8 bytes, as far as is known
struct S_00449680_1B4_0_88
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00449680_1B4_0_80
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x74 bytes, as far as is known
struct S_00449680_214
{
    u8 unk0[0x50];
    StateMachine<MapSwitchButton> unk50; // 50
};

// 0x18 bytes, as far as is known
struct S_00449680_230
{
    u8 unk0[0x16];
    u16 unk16; // 16
};

// 0x6d bytes, as far as is known
struct S_00449A00_1B4_0
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
    u8 unkF[0x5d];
    u8 unk6C; // 6C
};

// 0x10 bytes, as far as is known
struct S_00449A00_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_00449A00_1C_C* unkC; // C
};
