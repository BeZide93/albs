#pragma once

#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyGoozeBase;
struct S_00261CD0;
struct S_00261D50;
struct S_00261E28;
struct S_00261E28_510;

// 0x8f0 bytes, as far as is known
struct S_00261CD0
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x4fc];
    s32 unk8E4; // 8E4
    s32 unk8E8; // 8E8
    f32 unk8EC; // 8EC
};

// 0x40c bytes, as far as is known
struct S_00261D50
{
    u8 unk0[0x3dc];
    sead::Matrix34f unk3DC; // 3DC
};

// 0x8e0 bytes, as far as is known
struct S_00261E28
{
    u8 unk0[0x508];
    s16 unk508; // 508
    u8 unk50A[0x6];
    S_00261E28_510* unk510; // 510
    u8 unk514[0x254];
    u8 unk768; // 768
    u8 unk769[0x153];
    StateMachine<EnemyGoozeBase> unk8BC; // 8BC
};

// 0x5 bytes, as far as is known
struct S_00261E28_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

extern sead::Vector3f sEnemyGoozeReactionSphereOffset;
