#pragma once

#include "Actor/Object/ObjRock.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class HitAttr;
class ObjBombL;
struct S_004E4C00;
struct S_004E4C00_4A8;
struct S_004E4C24;
struct S_004E4C5C;
struct S_004E4CA0;
struct S_004E4CA0_620;
struct S_004E4D80;
struct S_004E4D80_620;
struct S_004E4DE8;
struct S_004E4E80;
struct S_004E4E80_47C;
struct S_004E4E80_47C_14;
struct S_004E4E80_480;
struct S_004E4E80_480_14;
struct S_004E4FA4;
struct S_004E4FA4_47C;
struct S_004E4FA4_47C_14;
struct S_004E5050;
class Shadow;

// 0x4b0 bytes, as far as is known
struct S_004E4C00
{
    u8 unk0[0x2d7];
    u8 unk2D7; // 2D7
    u8 unk2D8[0x1d0];
    S_004E4C00_4A8* unk4A8; // 4A8
    s32 unk4AC; // 4AC
};

// 0x674 bytes, as far as is known
struct S_004E4C24
{
    u8 unk0[0x478];
    s32 unk478; // 478
    u8 unk47C[0x50];
    Shadow* unk4CC; // 4CC
    u8 unk4D0[0xd9];
    u8 unk5A9; // 5A9
    u8 unk5AA[0x63];
    u8 unk60D; // 60D
    u8 unk60E[0x63];
    u8 unk671; // 671
    u8 unk672[0x2];
};

// 0x524 bytes, as far as is known
struct S_004E4C5C
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x90];
    s32 unk478; // 478
    u8 unk47C[0x50];
    Shadow* unk4CC; // 4CC
    u8 unk4D0[0x50];
    f32 unk520; // 520
};

// 0x674 bytes, as far as is known
struct S_004E4CA0
{
    u8 unk0[0x478];
    s32 unk478; // 478
    sead::Vector3f* unk47C; // 47C
    u8 unk480[0x28];
    s32 unk4A8; // 4A8
    s32 unk4AC; // 4AC
    f32 unk4B0; // 4B0
    u8 unk4B4[0x18];
    Shadow* unk4CC; // 4CC
    u8 unk4D0[0xd9];
    u8 unk5A9; // 5A9
    u8 unk5AA[0x63];
    u8 unk60D; // 60D
    u8 unk60E[0x12];
    S_004E4CA0_620* unk620; // 620
    u8 unk624[0x4d];
    u8 unk671; // 671
    u8 unk672[0x2];
};

// 0x674 bytes, as far as is known
struct S_004E4D80
{
    u8 unk0[0x478];
    s32 unk478; // 478
    u8 unk47C[0x50];
    Shadow* unk4CC; // 4CC
    u8 unk4D0[0x58];
    f32 unk528; // 528
    u8 unk52C[0x7d];
    u8 unk5A9; // 5A9
    u8 unk5AA[0x63];
    u8 unk60D; // 60D
    u8 unk60E[0x12];
    S_004E4D80_620* unk620; // 620
    u8 unk624[0x4d];
    u8 unk671; // 671
    u8 unk672[0x2];
};

// 0x540 bytes, as far as is known
struct S_004E4DE8
{
    u8 unk0[0x2d7];
    u8 unk2D7; // 2D7
    u8 unk2D8[0xf8];
    sead::Vector3f unk3D0; // 3D0
    sead::Vector3f unk3DC; // 3DC
    u8 unk3E8[0x144];
    FallMotion unk52C; // 52C
};

// 0x4d0 bytes, as far as is known
struct S_004E4E80
{
    u8 unk0[0x36];
    u16 unk36; // 36
    u8 unk38[0x440];
    s32 unk478; // 478
    S_004E4E80_47C* unk47C; // 47C
    S_004E4E80_480* unk480; // 480
    u8 unk484[0x3c];
    s32 unk4C0; // 4C0
    s32 unk4C4; // 4C4
    f32 unk4C8; // 4C8
    Shadow* unk4CC; // 4CC
};

// 0x18 bytes, as far as is known
struct S_004E4E80_47C
{
    u8 unk0[0x14];
    S_004E4E80_47C_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_004E4E80_47C_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x18 bytes, as far as is known
struct S_004E4E80_480
{
    u8 unk0[0x14];
    S_004E4E80_480_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_004E4E80_480_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x4a8 bytes, as far as is known
struct S_004E4FA4
{
    u8 unk0[0x47c];
    S_004E4FA4_47C* unk47C; // 47C
    u8 unk480[0x4];
    StateMachine<ObjBombL> unk484; // 484
};

// 0x18 bytes, as far as is known
struct S_004E4FA4_47C
{
    u8 unk0[0x14];
    S_004E4FA4_47C_14* unk14; // 14
};

// 0x6cc bytes, as far as is known
struct S_004E5050
{
    u8 unk0[0x2e0];
    s32 unk2E0; // 2E0
    u8 unk2E4[0xc0];
    HitAttr* unk3A4; // 3A4
    u8 unk3A8[0xd0];
    s32 unk478; // 478
    u8 unk47C[0x2c];
    s32 unk4A8; // 4A8
    s32 unk4AC; // 4AC
    f32 unk4B0; // 4B0
    u8 unk4B4[0x18];
    Shadow* unk4CC; // 4CC
    u8 unk4D0[0x78];
    Collider unk548; // 548
    u8 unk5AC[0x61];
    u8 unk60D; // 60D
    u8 unk60E[0x63];
    u8 unk671; // 671
    u8 unk672[0x58];
    u8 unk6CA; // 6CA
    u8 unk6CB[0x1];
};

// 0x4 bytes, as far as is known
struct S_004E4C00_4A8
{
    u8 unk0[0x4];
};

// 0x68 bytes, as far as is known
struct S_004E4CA0_620
{
    u8 unk0[0x58];
    f32 unk58; // 58
    u8 unk5C[0x4];
    f32 unk60; // 60
    f32 unk64; // 64
};

// 0x68 bytes, as far as is known
struct S_004E4D80_620
{
    u8 unk0[0x58];
    f32 unk58; // 58
    u8 unk5C[0x4];
    f32 unk60; // 60
    f32 unk64; // 64
};

// 0x20 bytes, as far as is known
struct S_004E4FA4_47C_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x3];
};
