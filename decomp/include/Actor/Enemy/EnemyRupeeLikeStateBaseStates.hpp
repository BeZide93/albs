#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyRupeeLikeStateBase;
struct S_00655504;
struct S_0065558C;
struct S_006556A8;
struct S_006556E0;
struct S_00655724;
struct S_00655890;
struct S_006558F8;
struct S_006558F8_510;
struct S_00655B0C;
struct S_00655BF0;
struct S_00655C4C;
struct S_00655CB8;
struct S_00655D04;
struct S_00655D28;

// 0x918 bytes, as far as is known
struct S_00655504
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x614];
    u16 unk8E4; // 8E4
    u8 unk8E6[0x2e];
    u8 unk914; // 914
    u8 unk915[0x1];
    u8 unk916; // 916
    u8 unk917[0x1];
};

// 0x8e8 bytes, as far as is known
struct S_0065558C
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x100];
    f32 unk3D0; // 3D0
    u8 unk3D4[0x4];
    f32 unk3D8; // 3D8
    u8 unk3DC[0x4e0];
    f32 unk8BC; // 8BC
    u8 unk8C0[0x4];
    f32 unk8C4; // 8C4
    u8 unk8C8[0x1c];
    u16 unk8E4; // 8E4
    u8 unk8E6[0x2];
};

// 0x918 bytes, as far as is known
struct S_006556A8
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x4fa];
    u16 unk8E2; // 8E2
    u8 unk8E4[0x2];
    u16 unk8E6; // 8E6
    u8 unk8E8[0x4];
    u8 unk8EC; // 8EC
    u8 unk8ED[0x29];
    u8 unk916; // 916
    u8 unk917[0x1];
};

// 0x8e4 bytes, as far as is known
struct S_006556E0
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x4f4];
    s32 unk8DC; // 8DC
    u16 unk8E0; // 8E0
    u8 unk8E2[0x2];
};

// 0x914 bytes, as far as is known
struct S_00655724
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x4];
    f32 unk3E0; // 3E0
    u8 unk3E4[0x4];
    S_0013C688 unk3E8; // 3E8
    u8 unk3F0[0x4f2];
    u16 unk8E2; // 8E2
    u8 unk8E4[0xc];
    StateMachine<EnemyRupeeLikeStateBase> unk8F0; // 8F0
};

// 0x8e4 bytes, as far as is known
struct S_00655890
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x4f0];
    s32 unk8D8; // 8D8
    u8 unk8DC[0x4];
    u16 unk8E0; // 8E0
    u8 unk8E2[0x2];
};

// 0x914 bytes, as far as is known
struct S_006558F8
{
    u8 unk0[0x508];
    s16 unk508; // 508
    u8 unk50A[0x6];
    S_006558F8_510* unk510; // 510
    u8 unk514[0x3dc];
    StateMachine<EnemyRupeeLikeStateBase> unk8F0; // 8F0
};

// 0x5 bytes, as far as is known
struct S_006558F8_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0x914 bytes, as far as is known
struct S_00655B0C
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x4];
    f32 unk3E0; // 3E0
    u8 unk3E4[0x4e8];
    f32 unk8CC; // 8CC
    u8 unk8D0[0x8];
    s32 unk8D8; // 8D8
    s32 unk8DC; // 8DC
    u8 unk8E0[0x4];
    u16 unk8E4; // 8E4
    u8 unk8E6[0xa];
    StateMachine<EnemyRupeeLikeStateBase> unk8F0; // 8F0
};

// 0x8e8 bytes, as far as is known
struct S_00655BF0
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x614];
    u16 unk8E4; // 8E4
    u8 unk8E6[0x2];
};

// 0x8e4 bytes, as far as is known
struct S_00655C4C
{
    u8 unk0[0x3d0];
    s32 unk3D0; // 3D0
    s32 unk3D4; // 3D4
    s32 unk3D8; // 3D8
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x4d4];
    s32 unk8BC; // 8BC
    s32 unk8C0; // 8C0
    s32 unk8C4; // 8C4
    u8 unk8C8[0x1a];
    u16 unk8E2; // 8E2
};

// 0x3e8 bytes, as far as is known
struct S_00655CB8
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x10c];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
};

// 0x8e4 bytes, as far as is known
struct S_00655D04
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x4fa];
    u16 unk8E2; // 8E2
};

// 0x8e0 bytes, as far as is known
struct S_00655D28
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x4e4];
    f32 unk8CC; // 8CC
    u8 unk8D0[0x8];
    s32 unk8D8; // 8D8
    s32 unk8DC; // 8DC
};
