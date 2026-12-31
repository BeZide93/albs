#pragma once

#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00270E38_24_5DC;
struct S_00270E38_7AC4;
struct S_00270E38_7ACC;
struct S_00270E38_7AD4;
struct S_00270E38_7ADC;
struct S_00270E38_7CA8;
struct S_00270E38_7CD8;

// 0x18 bytes, as far as is known
struct S_00270E38_7CA8
{
    u8 unk0[0x14];
    sead::IDisposer* unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_00270E38_7AC4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00270E38_7ACC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00270E38_7AD4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00270E38_7ADC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00270E38_24_5DC
{
    s16 unk0; // 0
    u8 unk2[0x2];
};

// 0x584 bytes, as far as is known
struct S_00270E38_7CD8
{
    u8 unk0[0x50];
    sead::SafeString unk50; // 50
    u8 unk58[0xdc];
    sead::SafeString unk134; // 134
    u8 unk13C[0x21c];
    s32 unk358; // 358
    s32 unk35C; // 35C
    s32 unk360; // 360
    f32 unk364; // 364
    u8 unk368[0x214];
    u8 unk57C; // 57C
    u8 unk57D[0x2];
    s8 unk57F; // 57F
    u8 unk580[0x1];
    s8 unk581; // 581
    u8 unk582[0x2];
};
