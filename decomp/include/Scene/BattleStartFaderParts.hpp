#pragma once

#include "Gfx/GraphicsContext.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

struct S_003AA098_1F8;
struct S_003AA098_1F8_14;
struct S_003AA170;
struct S_003AA2D4_17C;
struct S_003AA5D0;
struct S_003AA5D0_21C;
struct S_003AA5D0_228;
struct S_003AA5D0_22C;
struct S_003AA5D0_230;

// 0x18 bytes, as far as is known
struct S_003AA098_1F8
{
    u8 unk0[0x14];
    S_003AA098_1F8_14* unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_003AA170
{
    s32 unk0; // 0
};

// 0x31c bytes, as far as is known
struct S_003AA5D0
{
    s32 unk0; // 0
    u8 unk4[0x20c];
    StateMachineBase unk210; // 210
    S_003AA5D0* unk224; // 224
    S_003AA5D0_228* unk228; // 228
    S_003AA5D0_22C* unk22C; // 22C
    S_003AA5D0_230* unk230; // 230
    sead::GraphicsContext unk234; // 234
};

// 0x20 bytes, as far as is known
struct S_003AA5D0_21C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x30 bytes, as far as is known
struct S_003AA5D0_228
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x20 bytes, as far as is known
struct S_003AA098_1F8_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x3];
};

// 0x4 bytes, as far as is known
struct S_003AA2D4_17C
{
    s32* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_003AA5D0_230
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_003AA5D0_22C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};
