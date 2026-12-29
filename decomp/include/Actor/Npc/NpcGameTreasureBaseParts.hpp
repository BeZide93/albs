#pragma once

#include "System/Container.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

struct S_00373364_9F0;
struct S_00373468_0;
struct S_00373468_9B8;
struct S_0048C3DC_8;
struct S_0066739C;

// 0xbc bytes, as far as is known
struct S_00373468_0
{
    u8 unk0[0xb4];
    s32 unkB4; // B4
    s32 unkB8; // B8
};

// 0x8 bytes, as far as is known
struct S_00373468_9B8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0048C3DC_8
{
    s32 unk0; // 0
};

// 0x20 bytes, as far as is known
struct S_0066739C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x4 bytes, as far as is known
struct S_00373364_9F0
{
    u8 unk0[0x4];
};

void shufflePtrArray(sead::PtrArrayImpl* array, sead::Random* random); // 0048C3DC

extern s32 cActorId_MojTreasureBoxS;
