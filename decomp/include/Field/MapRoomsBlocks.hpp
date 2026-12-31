#pragma once

#include "Types.hpp"

class MapRooms;
class MassBlock;
struct S_00276E6C;
struct S_00276E6C__638;
struct S_00276EAC_630;
struct S_00276EAC_638;

// 0x28 bytes, as far as is known
struct S_00276E6C
{
    s32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_00276EAC_638
{
    MassBlock* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00276EAC_630
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00276E6C__638
{
    S_00276E6C* unk0; // 0
};

MassBlock* findMassBlock(MapRooms* room, s32 id); // 00276E6C
