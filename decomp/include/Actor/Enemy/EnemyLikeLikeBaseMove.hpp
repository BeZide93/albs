#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyLikeLikeStateBase;
struct S_00219548;
struct S_00219630;
struct S_002196D8;
struct S_00219738;

// 0xc bytes, as far as is known
struct S_00219630
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

// 0x918 bytes, as far as is known
struct S_002196D8
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x646];
    u8 unk916; // 916
    u8 unk917[0x1];
};

// 0x918 bytes, as far as is known
struct S_00219548
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    u8 unk14[0x2b8];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x100];
    sead::Vector3f unk3D0; // 3D0
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    S_0013C688 unk3E8; // 3E8
    u8 unk3F0[0x4d8];
    f32 unk8C8; // 8C8
    u8 unk8CC[0xc];
    s32 unk8D8; // 8D8
    sead::Vector3f unk8DC; // 8DC
    u8 unk8E8[0x8];
    StateMachine<EnemyLikeLikeStateBase> unk8F0; // 8F0
    u8 unk914[0x1];
    u8 unk915; // 915
    u8 unk916[0x2];
};

// 0x918 bytes, as far as is known
struct S_00219738
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    S_0013C688 unk3E8; // 3E8
    u8 unk3F0[0x4f2];
    u16 unk8E2; // 8E2
    u8 unk8E4[0x2];
    u16 unk8E6; // 8E6
    u16 unk8E8; // 8E8
    u8 unk8EA[0x2];
    u8 unk8EC; // 8EC
    u8 unk8ED; // 8ED
    u8 unk8EE[0x2];
    StateMachine<EnemyLikeLikeStateBase> unk8F0; // 8F0
    u8 unk914; // 914
    u8 unk915[0x3];
};
