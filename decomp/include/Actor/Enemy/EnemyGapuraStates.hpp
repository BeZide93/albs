#pragma once

#include "Actor/Enemy/BlockedDirections.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EaseOutAngle;
class EnemyGapura;
struct S_00156FA0;
struct S_00156FF4;
struct S_00157038;
struct S_00157038_8E4;
struct S_001573C8;
struct S_001573C8_420;
struct S_0015749C;
struct S_0015749C_510;
struct S_0015755C;
struct S_0015755C_A24;
struct S_0015762C;
struct S_00157764;
struct S_001577F8;
struct S_001578B8;
struct S_001578B8_A24;
struct S_00157964;
struct S_00157964_420;
struct S_00157A24;
struct S_00157A24_A24;
struct S_00157AF0;
struct S_00157AF0_420;

// 0xa30 bytes, as far as is known
struct S_00156FA0
{
    u8 unk0[0x3e8];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x4d0];
    StateMachine<EnemyGapura> unk8BC; // 8BC
    u8 unk8E0[0x144];
    EaseOutAngle* unkA24; // A24
    u8 unkA28[0x4];
    s32 unkA2C; // A2C
};

// 0xa30 bytes, as far as is known
struct S_00156FF4
{
    u8 unk0[0x8bc];
    StateMachine<EnemyGapura> unk8BC; // 8BC
    u8 unk8E0[0x14c];
    s32 unkA2C; // A2C
};

// 0x40c bytes, as far as is known
struct S_00157038
{
    u8 unk0[0x3d0];
    S_003241A4_ unk3D0; // 3D0
    sead::Matrix34f unk3DC; // 3DC
};

// 0xa34 bytes, as far as is known
struct S_001573C8
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x38];
    S_001573C8_420* unk420; // 420
    u8 unk424[0x178];
    s32 unk59C; // 59C
    u8 unk5A0[0x344];
    s32 unk8E4; // 8E4
    s32 unk8E8; // 8E8
    f32 unk8EC; // 8EC
    u8 unk8F0[0x140];
    u8 unkA30; // A30
    u8 unkA31[0x3];
};

// 0x23 bytes, as far as is known
struct S_001573C8_420
{
    u8 unk0[0x22];
    u8 unk22; // 22
};

// 0x8e0 bytes, as far as is known
struct S_0015749C
{
    u8 unk0[0x508];
    s16 unk508; // 508
    u8 unk50A[0x6];
    S_0015749C_510* unk510; // 510
    u8 unk514[0x3a8];
    StateMachine<EnemyGapura> unk8BC; // 8BC
};

// 0xa2c bytes, as far as is known
struct S_0015755C
{
    u8 unk0[0x3e8];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x634];
    s32 unkA20; // A20
    S_0015755C_A24* unkA24; // A24
    u8 unkA28[0x1];
    u8 unkA29; // A29
    u8 unkA2A[0x2];
};

// 0x40c bytes, as far as is known
struct S_0015762C
{
    u8 unk0[0x3dc];
    sead::Matrix34f unk3DC; // 3DC
};

// 0x50c bytes, as far as is known
struct S_00157764
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x120];
    s16 unk508; // 508
    u8 unk50A[0x2];
};

// 0xa2c bytes, as far as is known
struct S_001577F8
{
    u8 unk0[0x3e8];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x634];
    s32 unkA20; // A20
    u8 unkA24[0x5];
    u8 unkA29; // A29
    u8 unkA2A[0x2];
};

// 0xa44 bytes, as far as is known
struct S_001578B8
{
    u8 unk0[0x3dc];
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
    u8 unk3EC[0x4d0];
    StateMachine<EnemyGapura> unk8BC; // 8BC
    u8 unk8E0[0x144];
    S_001578B8_A24* unkA24; // A24
    u8 unkA28[0x18];
    f32 unkA40; // A40
};

// 0x14 bytes, as far as is known
struct S_001578B8_A24
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
};

// 0x8c4 bytes, as far as is known
struct S_00157964
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    s32 unk3E8; // 3E8
    u8 unk3EC[0x34];
    S_00157964_420* unk420; // 420
    u8 unk424[0x49d];
    u8 unk8C1; // 8C1
    u8 unk8C2[0x2];
};

// 0x23 bytes, as far as is known
struct S_00157964_420
{
    u8 unk0[0x22];
    u8 unk22; // 22
};

// 0xa44 bytes, as far as is known
struct S_00157A24
{
    u8 unk0[0x3dc];
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
    u8 unk3EC[0x638];
    S_00157A24_A24* unkA24; // A24
    u8 unkA28[0x18];
    f32 unkA40; // A40
};

// 0xa38 bytes, as far as is known
struct S_00157AF0
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    s32 unk3E8; // 3E8
    u8 unk3EC[0x34];
    S_00157AF0_420* unk420; // 420
    u8 unk424[0x610];
    s32 unkA34; // A34
};

// 0x23 bytes, as far as is known
struct S_00157AF0_420
{
    u8 unk0[0x22];
    u8 unk22; // 22
};

// 0x4 bytes, as far as is known
struct S_00157038_8E4
{
    u8 unk0[0x4];
};

// 0x6 bytes, as far as is known
struct S_0015749C_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
    u8 unk5; // 5
};

// 0x1c bytes, as far as is known
struct S_0015755C_A24
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
};

// 0x14 bytes, as far as is known
struct S_00157A24_A24
{
    s32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
};
