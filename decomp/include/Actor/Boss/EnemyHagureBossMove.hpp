#pragma once

#include "Types.hpp"

struct S_002A752C_;
struct S_002A87FC;
struct S_002A87FC_;
struct S_002A87FC__;
struct S_002A87FC___;
struct S_002A87FC____;
struct S_002A87FC____0;

// 0x74 bytes, as far as is known
struct S_002A87FC____
{
    u8 unk0[0x54];
    s32 unk54; // 54
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
    f32 unk64; // 64
    f32 unk68; // 68
    f32 unk6C; // 6C
    s32 unk70; // 70
};

// 0x4 bytes, as far as is known
struct S_002A87FC__
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_002A87FC____0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x88 bytes, as far as is known
struct S_002A87FC
{
    u8 unk0[0x80];
    s32 unk80; // 80
    s32 unk84; // 84
};

// 0x88 bytes, as far as is known
struct S_002A87FC_
{
    u8 unk0[0x80];
    s32 unk80; // 80
    f32 unk84; // 84
};

// 0x4 bytes, as far as is known
struct S_002A87FC___
{
    S_002A87FC____0* unk0; // 0
};

// 0x34 bytes, as far as is known
struct S_002A752C_
{
    u8 unk0[0x32];
    u16 unk32; // 32
};

extern s32 sEnemyHagureBossWarpTurnMinStep;
extern s32 sEnemyHagureBossWarpTurnMaxStep;
extern s32 sEnemyHagureBossFindTurnEndSpeed;
extern s32 sEnemyHagureBossFindTurnMinStep;
extern s32 sEnemyHagureBossSeekTurnSpeed;
extern s32 sEnemyHagureBossSeekViewMargin;
extern s32 sEnemyHagureBossAttack3Margin;
