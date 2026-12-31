#pragma once

#include "Layout/ItemIconTypes.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ItemButton;
class ItemDrag;
struct S_0043D13C_140;
struct S_0043D488_148;
struct S_0044AD64_210;
struct S_0044AD64_230;
struct S_0044AE1C_210;
struct S_0044AE1C_230;
struct S_00476BA8_108;
struct S_00476BA8_110;
struct S_00476BA8_14;
struct S_00476BA8_1C;
struct S_00476BA8_1C_C;
struct S_00476BA8_1F4;
struct S_00476BA8_1F4_1C;
struct S_00476BA8_1F4_1C_0;
struct S_00476BA8_1F4_1C_0_10;
struct S_00476BA8_1F8;
struct S_00476BA8_1F8_1C;
struct S_00476BA8_1F8_1C_0;
struct S_00476BA8_1F8_1C_0_10;
struct S_00476BA8_200;
struct S_00476BA8_208;
struct S_00476BA8_210;
struct S_00476BA8_218;
struct S_00476BA8_FC;
struct S_005190C8_48;
struct S_00556898_14;
struct S_00573738_140;
struct S_00573824_154;
struct S_0066C424;
struct S_0066C5E0;

// 0x60 bytes, as far as is known
struct S_0043D13C_140
{
    u8 unk0[0x5f];
    u8 unk5F; // 5F
};

// 0x5e bytes, as far as is known
struct S_0044AD64_210
{
    u8 unk0[0x5d];
    u8 unk5D; // 5D
};

// 0x5e bytes, as far as is known
struct S_0044AE1C_210
{
    u8 unk0[0x5d];
    u8 unk5D; // 5D
};

// 0x38 bytes, as far as is known
struct S_00476BA8_1C_C
{
    u8 unk0[0x14];
    f32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C[0x19];
    u8 unk35; // 35
    u8 unk36[0x2];
};

// 0x25 bytes, as far as is known
struct S_00476BA8_208
{
    u8 unk0[0x24];
    u8 unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_00476BA8_14
{
    u8 unk0[0x16];
    u16 unk16; // 16
};

// 0x2c bytes, as far as is known
struct S_00476BA8_FC
{
    u8 unk0[0x24];
    sead::SafeString unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_00476BA8_1F4_1C
{
    S_00476BA8_1F4_1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_00476BA8_1F4_1C_0
{
    u8 unk0[0x10];
    S_00476BA8_1F4_1C_0_10* unk10; // 10
};

// 0x48 bytes, as far as is known
struct S_00476BA8_1F4_1C_0_10
{
    u8 unk0[0x48];
};

// 0xb8 bytes, as far as is known
struct S_00476BA8_200
{
    u8 unk0[0x20];
    StateMachine<ItemDrag> unk20; // 20
    ItemIcon unk44; // 44
    u8 unk94[0x18];
    f32 unkAC; // AC
    s32 unkB0; // B0
    u8 unkB4; // B4
    u8 unkB5[0x3];
};

// 0xe8 bytes, as far as is known
struct S_00476BA8_1F8
{
    u8 unk0[0x1c];
    S_00476BA8_1F8_1C* unk1C; // 1C
    u8 unk20[0x18];
    StateMachine<ItemButton> unk38; // 38
    u8 unk5C[0x88];
    s8 unkE4; // E4
    u8 unkE5[0x3];
};

// 0x4 bytes, as far as is known
struct S_00476BA8_1F8_1C
{
    S_00476BA8_1F8_1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_00476BA8_1F8_1C_0
{
    u8 unk0[0x10];
    S_00476BA8_1F8_1C_0_10* unk10; // 10
};

// 0x48 bytes, as far as is known
struct S_00476BA8_1F8_1C_0_10
{
    u8 unk0[0x48];
};

// 0xc bytes, as far as is known
struct S_005190C8_48
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xcf bytes, as far as is known
struct S_00556898_14
{
    u8 unk0[0xce];
    s8 unkCE; // CE
};

// 0x8 bytes, as far as is known
struct S_0066C424
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x20 bytes, as far as is known
struct S_0066C5E0
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0xf bytes, as far as is known
struct S_0043D488_148
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

// 0x18 bytes, as far as is known
struct S_0044AD64_230
{
    u8 unk0[0x16];
    u16 unk16; // 16
};

// 0x18 bytes, as far as is known
struct S_0044AE1C_230
{
    u8 unk0[0x16];
    u16 unk16; // 16
};

// 0x10 bytes, as far as is known
struct S_00476BA8_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_00476BA8_1C_C* unkC; // C
};

// 0x8 bytes, as far as is known
struct S_00476BA8_110
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00476BA8_108
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xe8 bytes, as far as is known
struct S_00476BA8_1F4
{
    u8 unk0[0x1c];
    S_00476BA8_1F4_1C* unk1C; // 1C
    u8 unk20[0x18];
    StateMachine<ItemButton> unk38; // 38
    u8 unk5C[0x88];
    s8 unkE4; // E4
    u8 unkE5[0x3];
};

// 0x9c bytes, as far as is known
struct S_00476BA8_210
{
    u8 unk0[0x18];
    s32 unk18; // 18
    u8 unk1C[0x7c];
    u8 unk98; // 98
    u8 unk99[0x3];
};

// 0x84 bytes, as far as is known
struct S_00476BA8_218
{
    u8 unk0[0x18];
    s32 unk18; // 18
    u8 unk1C[0x64];
    u8 unk80; // 80
    u8 unk81[0x3];
};

// 0xf bytes, as far as is known
struct S_00573738_140
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

// 0x15d bytes, as far as is known
struct S_00573824_154
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
    u8 unkF[0x14d];
    u8 unk15C; // 15C
};
