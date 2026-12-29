#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_002E2074_;
struct S_002E2074_7C;
struct S_002E26E8_0;
struct S_00328724_10;
struct S_00328724_10_0;
struct S_00328724_18;
struct S_0032FDA8;
struct S_00351D40_14;
struct S_00351D40_18;
struct S_00438580_1C;

// 0x4 bytes, as far as is known
struct S_002E2074_
{
    s32 unk0; // 0
};

// 0x28 bytes, as far as is known
struct S_002E2074_7C
{
    u8 unk0[0x24];
    S_002E2074_ unk24; // 24
};

// 0x40 bytes, as far as is known
struct S_00328724_10_0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// 0x4 bytes, as far as is known
struct S_00328724_18
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0032FDA8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00351D40_18
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_002E26E8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00328724_10
{
    S_00328724_10_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00351D40_14
{
    u8 unk0[0x4];
};

// 0x71 bytes, as far as is known
struct S_00438580_1C
{
    u8 unk0[0x70];
    u8 unk70; // 70
};

extern sead::SafeString sSRCJudgeTPaneNames[3];
