#pragma once

#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyLikeLikeStateBase;
struct S_00219AC0;
struct S_00219B28;
struct S_00219B88;
struct S_00219C08;

// 0x914 bytes, as far as is known
struct S_00219AC0
{
    u8 unk0[0x8e2];
    u16 unk8E2; // 8E2
    u8 unk8E4[0xc];
    StateMachine<EnemyLikeLikeStateBase> unk8F0; // 8F0
};

// 0x914 bytes, as far as is known
struct S_00219B28
{
    u8 unk0[0x8e2];
    u16 unk8E2; // 8E2
    u8 unk8E4[0xc];
    StateMachine<EnemyLikeLikeStateBase> unk8F0; // 8F0
};

// 0x918 bytes, as far as is known
struct S_00219B88
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x4fa];
    u16 unk8E2; // 8E2
    u8 unk8E4[0x31];
    u8 unk915; // 915
    u8 unk916[0x2];
};

// 0x918 bytes, as far as is known
struct S_00219C08
{
    u8 unk0[0x8e2];
    u16 unk8E2; // 8E2
    u8 unk8E4[0x31];
    u8 unk915; // 915
    u8 unk916; // 916
    u8 unk917[0x1];
};
