#pragma once

#include "Actor/ActorShapeTableGet.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShooterStateBase;
struct S_00673A84;
struct S_00673C08;
struct S_00673C3C;
struct S_00673CFC;
struct S_00673E0C;
struct S_00673E0C_510;
struct S_00673F54;
struct S_00673F8C;
struct S_00673F8C_2D0;
struct S_0067409C;
struct S_00674110;
struct S_00674210;
struct S_00674308;
struct S_00674308_40C;
struct S_00674308_40C_24;
struct S_00674364;
struct S_006743A8;
struct S_006743C0;
struct S_006743D8;
class Shadow;

// 0x980 bytes, as far as is known
struct S_00673A84
{
    s32* unk0; // 0
    u8 unk4[0x2dc];
    s32 unk2E0; // 2E0
    u8 unk2E4[0x628];
    StateMachine<EnemyShooterStateBase> unk90C; // 90C
    u8 unk930[0x3c];
    s32 unk96C; // 96C
    s32 unk970; // 970
    u8 unk974[0x8];
    s32 unk97C; // 97C
};

// 0x990 bytes, as far as is known
struct S_00673C08
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x4f8];
    u8 unk8E0; // 8E0
    u8 unk8E1[0x29];
    u8 unk90A; // 90A
    u8 unk90B[0x82];
    u8 unk98D; // 98D
    u8 unk98E[0x2];
};

// 0x984 bytes, as far as is known
struct S_00673C3C
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    s32 unk3E8; // 3E8
    u8 unk3EC[0x1b0];
    s32 unk59C; // 59C
    u8 unk5A0[0x33c];
    s32 unk8DC; // 8DC
    u8 unk8E0[0x31];
    s8 unk911; // 911
    u8 unk912[0x6a];
    s32 unk97C; // 97C
    s32 unk980; // 980
};

// 0x980 bytes, as far as is known
struct S_00673CFC
{
    u8 unk0[0x97c];
    s32 unk97C; // 97C
};

// 0x97c bytes, as far as is known
struct S_00673E0C
{
    s32* unk0; // 0
    u8 unk4[0x504];
    s16 unk508; // 508
    u8 unk50A[0x6];
    S_00673E0C_510* unk510; // 510
    u8 unk514[0x88];
    s32 unk59C; // 59C
    u8 unk5A0[0x36c];
    StateMachine<EnemyShooterStateBase> unk90C; // 90C
    u8 unk930[0x44];
    s32 unk974; // 974
    s32 unk978; // 978
};

// 0x5 bytes, as far as is known
struct S_00673E0C_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0x990 bytes, as far as is known
struct S_00673F54
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
    u8 unk5A0[0x368];
    u8 unk908; // 908
    u8 unk909; // 909
    u8 unk90A[0x84];
    u8 unk98E; // 98E
    u8 unk98F[0x1];
};

// 0x990 bytes, as far as is known
struct S_00673F8C
{
    u8 unk0[0x30];
    u16 unk30; // 30
    u8 unk32[0x29e];
    S_00673F8C_2D0* unk2D0; // 2D0
    u8 unk2D4[0x94];
    sead::Vector3f unk368; // 368
    u8 unk374[0x5c];
    sead::Vector3f unk3D0; // 3D0
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
    u8 unk3EC[0x1b0];
    s32 unk59C; // 59C
    u8 unk5A0[0x369];
    u8 unk909; // 909
    u8 unk90A[0x72];
    s32 unk97C; // 97C
    u8 unk980[0xe];
    u8 unk98E; // 98E
    u8 unk98F[0x1];
};

// 0x1c8 bytes, as far as is known
struct S_00673F8C_2D0
{
    u8 unk0[0x18];
    ActorShapeTable unk18; // 18
};

// 0x990 bytes, as far as is known
struct S_0067409C
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x50c];
    s32 unk8F4; // 8F4
    u8 unk8F8[0x10];
    u8 unk908; // 908
    u8 unk909[0x86];
    u8 unk98F; // 98F
};

// 0x974 bytes, as far as is known
struct S_00674110
{
    s32* unk0; // 0
    u8 unk4[0x908];
    StateMachine<EnemyShooterStateBase> unk90C; // 90C
    u8 unk930[0x3c];
    s32 unk96C; // 96C
    s32 unk970; // 970
};

// 0x974 bytes, as far as is known
struct S_00674210
{
    s32* unk0; // 0
    u8 unk4[0x908];
    StateMachine<EnemyShooterStateBase> unk90C; // 90C
    u8 unk930[0x3c];
    s32 unk96C; // 96C
    s32 unk970; // 970
};

// 0x900 bytes, as far as is known
struct S_00674308
{
    u8 unk0[0x40c];
    S_00674308_40C* unk40C; // 40C
    u8 unk410[0xc];
    Shadow* unk41C; // 41C
    u8 unk420[0x4dc];
    s32 unk8FC; // 8FC
};

// 0x28 bytes, as far as is known
struct S_00674308_40C
{
    u8 unk0[0x24];
    S_00674308_40C_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_00674308_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x990 bytes, as far as is known
struct S_00674364
{
    u8 unk0[0x2e0];
    s32 unk2E0; // 2E0
    u8 unk2E4[0x2b8];
    s32 unk59C; // 59C
    u8 unk5A0[0x368];
    u8 unk908; // 908
    u8 unk909; // 909
    u8 unk90A[0x84];
    u8 unk98E; // 98E
    u8 unk98F[0x1];
};

// 0x98f bytes, as far as is known
struct S_006743A8
{
    u8 unk0[0x908];
    u8 unk908; // 908
    u8 unk909; // 909
    u8 unk90A[0x84];
    u8 unk98E; // 98E
};

// 0x3e8 bytes, as far as is known
struct S_006743C0
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
};

// 0x990 bytes, as far as is known
struct S_006743D8
{
    u8 unk0[0x2d7];
    u8 unk2D7; // 2D7
    u8 unk2D8[0x631];
    u8 unk909; // 909
    u8 unk90A[0x7a];
    s32 unk984; // 984
    u8 unk988[0x6];
    u8 unk98E; // 98E
    u8 unk98F[0x1];
};

extern u8 data_00725EE0[];
