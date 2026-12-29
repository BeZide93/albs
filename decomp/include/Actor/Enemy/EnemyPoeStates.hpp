#pragma once

#include "Actor/Enemy/EnemyPartsShow.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyPoe;
struct S_001AB7E8;
struct S_001AB7E8_40C;
struct S_001AB87C;
struct S_001AB87C_40C;
struct S_001ABBC0;
struct S_001ABBC0_40C;
struct S_001ABC80;
struct S_001ABC80_510;
struct S_001ABCBC;
struct S_001ABDE0;
struct S_001ABDE0_40C;
struct S_001AC0AC;
struct S_001AC0AC_920;
struct S_001AC1D8;
struct S_001AC1D8_920;
struct S_001AC42C;
struct S_001AC47C;
struct S_001AC4CC;
struct S_001AC6B0;
struct S_001AC794;
struct S_001AC92C;
struct S_001AC92C_958;
struct S_001ACB24;
struct S_001ACE40;
struct S_001ACEA4;

// 0x9bc bytes, as far as is known
struct S_001AB7E8
{
    u8 unk0[0x40c];
    S_001AB7E8_40C* unk40C; // 40C
    u8 unk410[0x4ac];
    StateMachine<EnemyPoe> unk8BC; // 8BC
    u8 unk8E0[0x64];
    s32 unk944; // 944
    s32 unk948; // 948
    f32 unk94C; // 94C
    u8 unk950[0x68];
    f32 unk9B8; // 9B8
};

// 0x9bc bytes, as far as is known
struct S_001AB87C
{
    u8 unk0[0x3d0];
    f32 unk3D0; // 3D0
    u8 unk3D4[0x4];
    f32 unk3D8; // 3D8
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x24];
    S_001AB87C_40C* unk40C; // 40C
    u8 unk410[0x20];
    s32 unk430; // 430
    u8 unk434[0x488];
    StateMachine<EnemyPoe> unk8BC; // 8BC
    u8 unk8E0[0x18];
    f32 unk8F8; // 8F8
    u8 unk8FC[0x4];
    f32 unk900; // 900
    f32 unk904; // 904
    u8 unk908[0x4];
    f32 unk90C; // 90C
    f32 unk910; // 910
    u8 unk914[0x4];
    f32 unk918; // 918
    f32 unk91C; // 91C
    u8 unk920[0x98];
    f32 unk9B8; // 9B8
};

// 0x9bc bytes, as far as is known
struct S_001ABBC0
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x24];
    S_001ABBC0_40C* unk40C; // 40C
    u8 unk410[0x18c];
    s32 unk59C; // 59C
    u8 unk5A0[0x8];
    S_004FCD5C unk5A8; // 5A8
    u8 unk654[0x364];
    f32 unk9B8; // 9B8
};

// 0x8e0 bytes, as far as is known
struct S_001ABC80
{
    u8 unk0[0x508];
    s16 unk508; // 508
    u8 unk50A[0x6];
    S_001ABC80_510* unk510; // 510
    u8 unk514[0x3a8];
    StateMachine<EnemyPoe> unk8BC; // 8BC
};

// 0x5 bytes, as far as is known
struct S_001ABC80_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0x980 bytes, as far as is known
struct S_001ABCBC
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    u8 unk14[0x1e];
    s16 unk32; // 32
    u8 unk34[0x39c];
    f32 unk3D0; // 3D0
    u8 unk3D4[0x4];
    f32 unk3D8; // 3D8
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x4d4];
    StateMachine<EnemyPoe> unk8BC; // 8BC
    u8 unk8E0[0x40];
    s32 unk920; // 920
    s32 unk924; // 924
    u8 unk928[0x28];
    sead::Matrix34f unk950; // 950
};

// 0x9bc bytes, as far as is known
struct S_001ABDE0
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x24];
    S_001ABDE0_40C* unk40C; // 40C
    u8 unk410[0x18c];
    s32 unk59C; // 59C
    u8 unk5A0[0x8];
    S_004FCD5C unk5A8; // 5A8
    u8 unk654[0x2f0];
    s32 unk944; // 944
    s32 unk948; // 948
    f32 unk94C; // 94C
    u8 unk950[0x68];
    f32 unk9B8; // 9B8
};

// 0x928 bytes, as far as is known
struct S_001AC0AC
{
    u8 unk0[0x3d0];
    f32 unk3D0; // 3D0
    u8 unk3D4[0x4];
    f32 unk3D8; // 3D8
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x4d4];
    StateMachine<EnemyPoe> unk8BC; // 8BC
    u8 unk8E0[0x18];
    f32 unk8F8; // 8F8
    u8 unk8FC[0x4];
    f32 unk900; // 900
    f32 unk904; // 904
    u8 unk908[0x4];
    f32 unk90C; // 90C
    f32 unk910; // 910
    u8 unk914[0x4];
    f32 unk918; // 918
    f32 unk91C; // 91C
    S_001AC0AC_920* unk920; // 920
    s32 unk924; // 924
};

// 0x9a8 bytes, as far as is known
struct S_001AC1D8
{
    u8 unk0[0x3d0];
    f32 unk3D0; // 3D0
    f32 unk3D4; // 3D4
    f32 unk3D8; // 3D8
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x18c];
    f32 unk574; // 574
    u8 unk578[0x344];
    StateMachine<EnemyPoe> unk8BC; // 8BC
    u8 unk8E0[0x18];
    f32 unk8F8; // 8F8
    f32 unk8FC; // 8FC
    f32 unk900; // 900
    f32 unk904; // 904
    f32 unk908; // 908
    f32 unk90C; // 90C
    f32 unk910; // 910
    f32 unk914; // 914
    f32 unk918; // 918
    f32 unk91C; // 91C
    S_001AC1D8_920* unk920; // 920
    s32 unk924; // 924
    u8 unk928[0x4];
    s32 unk92C; // 92C
    s32 unk930; // 930
    u8 unk934[0x70];
    s32 unk9A4; // 9A4
};

// 0x418 bytes, as far as is known
struct S_001AC42C
{
    u8 unk0[0x3e8];
    sead::Matrix34f unk3E8; // 3E8
};

// 0x418 bytes, as far as is known
struct S_001AC47C
{
    u8 unk0[0x3e8];
    sead::Matrix34f unk3E8; // 3E8
};

// 0x9a4 bytes, as far as is known
struct S_001AC4CC
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    u8 unk14[0x1c];
    s16 unk30; // 30
    s16 unk32; // 32
    u8 unk34[0x39c];
    s32 unk3D0; // 3D0
    s32 unk3D4; // 3D4
    s32 unk3D8; // 3D8
    s32 unk3DC; // 3DC
    s32 unk3E0; // 3E0
    s32 unk3E4; // 3E4
    u8 unk3E8[0x1b4];
    s32 unk59C; // 59C
    u8 unk5A0[0x8];
    S_004FCD5C unk5A8; // 5A8
    u8 unk654[0x2bc];
    s32 unk910; // 910
    s32 unk914; // 914
    s32 unk918; // 918
    u8 unk91C[0x38];
    s32 unk954; // 954
    u8 unk958[0x4];
    s32 unk95C; // 95C
    s32 unk960; // 960
    s32 unk964; // 964
    s32 unk968; // 968
    s32 unk96C; // 96C
    s32 unk970; // 970
    u8 unk974[0x2c];
    s32 unk9A0; // 9A0
};

// 0x960 bytes, as far as is known
struct S_001AC6B0
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    u8 unk14[0x1e];
    s16 unk32; // 32
    u8 unk34[0x39c];
    f32 unk3D0; // 3D0
    f32 unk3D4; // 3D4
    f32 unk3D8; // 3D8
    u8 unk3DC[0x534];
    f32 unk910; // 910
    f32 unk914; // 914
    f32 unk918; // 918
    f32 unk91C; // 91C
    s32 unk920; // 920
    s32 unk924; // 924
    f32 unk928; // 928
    u8 unk92C[0x24];
    s32 unk950; // 950
    s32 unk954; // 954
    u8 unk958[0x4];
    s32 unk95C; // 95C
};

// 0x920 bytes, as far as is known
struct S_001AC794
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    u8 unk14[0x1a];
    s16 unk2E; // 2E
    u8 unk30[0x3a0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x518];
    s32 unk8F4; // 8F4
    sead::Vector3f unk8F8; // 8F8
    sead::Vector3f unk904; // 904
    s32 unk910; // 910
    s32 unk914; // 914
    s32 unk918; // 918
    f32 unk91C; // 91C
};

// 0x96c bytes, as far as is known
struct S_001AC92C
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    u8 unk14[0x1c];
    s16 unk30; // 30
    s16 unk32; // 32
    u8 unk34[0x39c];
    s32 unk3D0; // 3D0
    s32 unk3D4; // 3D4
    s32 unk3D8; // 3D8
    u8 unk3DC[0x518];
    s32 unk8F4; // 8F4
    sead::Vector3f unk8F8; // 8F8
    sead::Vector3f unk904; // 904
    f32 unk910; // 910
    s32 unk914; // 914
    s32 unk918; // 918
    f32 unk91C; // 91C
    s32 unk920; // 920
    s32 unk924; // 924
    f32 unk928; // 928
    u8 unk92C[0x2c];
    S_001AC92C_958* unk958; // 958
    s32 unk95C; // 95C
    s32 unk960; // 960
    s32 unk964; // 964
    s32 unk968; // 968
};

// 0x8 bytes, as far as is known
struct S_001AC92C_958
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x9a8 bytes, as far as is known
struct S_001ACB24
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    u8 unk14[0x1c];
    u16 unk30; // 30
    s16 unk32; // 32
    u8 unk34[0x39c];
    s32 unk3D0; // 3D0
    s32 unk3D4; // 3D4
    s32 unk3D8; // 3D8
    u8 unk3DC[0x51c];
    sead::Vector3f unk8F8; // 8F8
    sead::Vector3f unk904; // 904
    s32 unk910; // 910
    s32 unk914; // 914
    s32 unk918; // 918
    f32 unk91C; // 91C
    s32 unk920; // 920
    s32 unk924; // 924
    f32 unk928; // 928
    s32 unk92C; // 92C
    s32 unk930; // 930
    u8 unk934[0x20];
    s32 unk954; // 954
    u8 unk958[0x4];
    s32 unk95C; // 95C
    u8 unk960[0x3c];
    s32 unk99C; // 99C
    s32 unk9A0; // 9A0
    s32 unk9A4; // 9A4
};

// 0x960 bytes, as far as is known
struct S_001ACE40
{
    u8 unk0[0x32];
    s16 unk32; // 32
    u8 unk34[0x3a8];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x50c];
    s32 unk8F4; // 8F4
    u8 unk8F8[0x40];
    s32 unk938; // 938
    s32 unk93C; // 93C
    f32 unk940; // 940
    u8 unk944[0x10];
    s32 unk954; // 954
    u8 unk958[0x4];
    s32 unk95C; // 95C
};

// 0x960 bytes, as far as is known
struct S_001ACEA4
{
    u8 unk0[0x32];
    s16 unk32; // 32
    u8 unk34[0x3a8];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x50c];
    s32 unk8F4; // 8F4
    u8 unk8F8[0x40];
    s32 unk938; // 938
    s32 unk93C; // 93C
    f32 unk940; // 940
    u8 unk944[0x10];
    s32 unk954; // 954
    u8 unk958[0x4];
    s32 unk95C; // 95C
};

// 0x15c bytes, as far as is known
struct S_001AB7E8_40C
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x15c bytes, as far as is known
struct S_001AB87C_40C
{
    u8 unk0[0x158];
    s32 unk158; // 158
};

// 0x15c bytes, as far as is known
struct S_001ABBC0_40C
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x15c bytes, as far as is known
struct S_001ABDE0_40C
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x4 bytes, as far as is known
struct S_001AC0AC_920
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001AC1D8_920
{
    u8 unk0[0x4];
};

extern s32 cActorId_EnemyGhini;
