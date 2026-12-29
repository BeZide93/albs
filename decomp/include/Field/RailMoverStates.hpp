#pragma once

#include "Actor/EventPlayer.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachineEnemyRupeeLike.hpp"
#include "Types.hpp"

class ActorParam;
struct S_002745BC;
struct S_002745BC_54;
struct S_002745BC_8;
struct S_00274704;
struct S_00274730;
struct S_00274730_54;
struct S_00274730_8;
struct S_00274878;
struct S_002748A4;
struct S_002748A4_4;
struct S_002748A4_8;
struct S_002748A4_8_9C;
struct S_002748A4_8_A8;
struct S_00274C28;
struct S_00274C28_0;
struct S_00274C28_0_AC;
struct S_00274C28_0_AC_28;
struct S_00274C28_54;
struct S_00274C28_8;
struct S_00274C28_8_9C;
struct S_00274D0C;
struct S_00274D0C_4;
struct S_00274D0C_8;
struct S_00274D0C_8_9C;
struct S_00274D0C_8_A8;
struct S_00275068;
struct S_00275068_0;
struct S_00275068_0_AC;
struct S_00275068_54;
struct S_00275068_8;
struct S_00275068_8_A8;
struct S_00275158;
struct S_00275158_54;
struct S_00275158_8;
struct S_002752C8;
struct S_002752C8_54;
struct S_002752C8_8;
namespace xlink { class EventELink; }

// 0x6c bytes, as far as is known
struct S_002745BC
{
    u8 unk0[0x8];
    S_002745BC_8* unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C; // 1C
    u8 unk1D; // 1D
    u8 unk1E[0x2];
    u16 unk20; // 20
    u8 unk22[0x32];
    S_002745BC_54* unk54; // 54
    const char* unk58; // 58
    xlink::EventELink* unk5C; // 5C
    s32 unk60; // 60
    u8 unk64[0x4];
    s8 unk68; // 68
    u8 unk69[0x3];
};

// 0x88 bytes, as far as is known
struct S_00274704
{
    u8 unk0[0x34];
    ActorParam* unk34; // 34
    u8 unk38[0x2c];
    S_00660CE8 unk64; // 64
};

// 0x6c bytes, as far as is known
struct S_00274730
{
    u8 unk0[0x8];
    S_00274730_8* unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C; // 1C
    u8 unk1D; // 1D
    u8 unk1E[0x2];
    u16 unk20; // 20
    u8 unk22[0x32];
    S_00274730_54* unk54; // 54
    const char* unk58; // 58
    xlink::EventELink* unk5C; // 5C
    s32 unk60; // 60
    u8 unk64[0x4];
    s8 unk68; // 68
    u8 unk69[0x3];
};

// 0x88 bytes, as far as is known
struct S_00274878
{
    u8 unk0[0x34];
    ActorParam* unk34; // 34
    u8 unk38[0x2c];
    S_00660CE8 unk64; // 64
};

// 0x78 bytes, as far as is known
struct S_002748A4
{
    u8 unk0[0x4];
    S_002748A4_4* unk4; // 4
    S_002748A4_8* unk8; // 8
    S_002748A4_8* unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C; // 1C
    u8 unk1D; // 1D
    u8 unk1E[0x2];
    u16 unk20; // 20
    u8 unk22[0xa];
    f32 unk2C; // 2C
    u8 unk30[0x4];
    ActorParam* unk34; // 34
    s8 unk38; // 38
    u8 unk39; // 39
    s8 unk3A; // 3A
    s8 unk3B; // 3B
    sead::Vector3f unk3C; // 3C
    sead::Matrix34f unk48; // 48
};

// 0xb4 bytes, as far as is known
struct S_002748A4_8
{
    u8 unk0[0x40];
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    u8 unk50[0x44];
    s32 unk94; // 94
    u8 unk98[0x4];
    S_002748A4_8_9C* unk9C; // 9C
    s32 unkA0; // A0
    u8 unkA4[0x4];
    S_002748A4_8_A8* unkA8; // A8
    u8 unkAC[0x5];
    u8 unkB1; // B1
    u8 unkB2[0x2];
};

// 0x4 bytes, as far as is known
struct S_002748A4_8_9C
{
    S_002748A4_8* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002748A4_8_A8
{
    S_002748A4_8* unk0; // 0
};

// 0x6c bytes, as far as is known
struct S_00274C28
{
    S_00274C28_0* unk0; // 0
    u8 unk4[0x4];
    S_00274C28_8* unk8; // 8
    s32 unkC; // C
    u8 unk10[0x14];
    S_00274C28_8* unk24; // 24
    s32 unk28; // 28
    f32 unk2C; // 2C
    u8 unk30; // 30
    u8 unk31[0x23];
    S_00274C28_54* unk54; // 54
    const char* unk58; // 58
    xlink::EventELink* unk5C; // 5C
    s32 unk60; // 60
    u8 unk64[0x4];
    s8 unk68; // 68
    u8 unk69[0x3];
};

// 0xb0 bytes, as far as is known
struct S_00274C28_0
{
    u8 unk0[0xac];
    S_00274C28_0_AC* unkAC; // AC
};

// 0x4 bytes, as far as is known
struct S_00274C28_8_9C
{
    s32 unk0; // 0
};

// 0x78 bytes, as far as is known
struct S_00274D0C
{
    u8 unk0[0x4];
    S_00274D0C_4* unk4; // 4
    S_00274D0C_8* unk8; // 8
    S_00274D0C_8* unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C; // 1C
    u8 unk1D; // 1D
    u8 unk1E[0x2];
    u16 unk20; // 20
    u8 unk22[0xa];
    f32 unk2C; // 2C
    u8 unk30[0x4];
    ActorParam* unk34; // 34
    s8 unk38; // 38
    u8 unk39; // 39
    s8 unk3A; // 3A
    s8 unk3B; // 3B
    sead::Vector3f unk3C; // 3C
    sead::Matrix34f unk48; // 48
};

// 0xb4 bytes, as far as is known
struct S_00274D0C_8
{
    u8 unk0[0x40];
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    u8 unk50[0x44];
    s32 unk94; // 94
    u8 unk98[0x4];
    S_00274D0C_8_9C* unk9C; // 9C
    s32 unkA0; // A0
    u8 unkA4[0x4];
    S_00274D0C_8_A8* unkA8; // A8
    u8 unkAC[0x4];
    u8 unkB0; // B0
    u8 unkB1[0x3];
};

// 0x4 bytes, as far as is known
struct S_00274D0C_8_A8
{
    S_00274D0C_8* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00274D0C_8_9C
{
    S_00274D0C_8* unk0; // 0
};

// 0x6c bytes, as far as is known
struct S_00275068
{
    S_00275068_0* unk0; // 0
    u8 unk4[0x4];
    S_00275068_8* unk8; // 8
    s32 unkC; // C
    u8 unk10[0x14];
    S_00275068_8* unk24; // 24
    s32 unk28; // 28
    f32 unk2C; // 2C
    u8 unk30; // 30
    u8 unk31[0x23];
    S_00275068_54* unk54; // 54
    const char* unk58; // 58
    xlink::EventELink* unk5C; // 5C
    s32 unk60; // 60
    u8 unk64[0x4];
    s8 unk68; // 68
    u8 unk69[0x3];
};

// 0xb0 bytes, as far as is known
struct S_00275068_0
{
    u8 unk0[0xac];
    S_00275068_0_AC* unkAC; // AC
};

// 0xac bytes, as far as is known
struct S_00275068_8
{
    u8 unk0[0xa0];
    s32 unkA0; // A0
    u8 unkA4[0x4];
    S_00275068_8_A8* unkA8; // A8
};

// 0x4 bytes, as far as is known
struct S_00275068_8_A8
{
    s32 unk0; // 0
};

// 0x6c bytes, as far as is known
struct S_00275158
{
    u8 unk0[0x8];
    S_00275158_8* unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C; // 1C
    u8 unk1D; // 1D
    u8 unk1E[0x2];
    u16 unk20; // 20
    u8 unk22[0x16];
    s8 unk38; // 38
    u8 unk39[0x1b];
    S_00275158_54* unk54; // 54
    const char* unk58; // 58
    xlink::EventELink* unk5C; // 5C
    s32 unk60; // 60
    u8 unk64[0x4];
    s8 unk68; // 68
    u8 unk69[0x3];
};

// 0x6c bytes, as far as is known
struct S_002752C8
{
    u8 unk0[0x8];
    S_002752C8_8* unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C; // 1C
    u8 unk1D; // 1D
    u8 unk1E[0x2];
    u16 unk20; // 20
    u8 unk22[0x16];
    s8 unk38; // 38
    u8 unk39[0x1b];
    S_002752C8_54* unk54; // 54
    const char* unk58; // 58
    xlink::EventELink* unk5C; // 5C
    s32 unk60; // 60
    u8 unk64[0x4];
    s8 unk68; // 68
    u8 unk69[0x3];
};

// 0x50 bytes, as far as is known
struct S_002745BC_8
{
    u8 unk0[0x40];
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
};

// 0x44 bytes, as far as is known
struct S_002745BC_54
{
    u8 unk0[0x4];
    EventPlayer unk4; // 4
};

// 0x50 bytes, as far as is known
struct S_00274730_8
{
    u8 unk0[0x40];
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
};

// 0x44 bytes, as far as is known
struct S_00274730_54
{
    u8 unk0[0x4];
    EventPlayer unk4; // 4
};

// 0x18 bytes, as far as is known
struct S_002748A4_4
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x2c bytes, as far as is known
struct S_00274C28_0_AC
{
    u8 unk0[0x20];
    s32 unk20; // 20
    u8 unk24[0x4];
    S_00274C28_0_AC_28* unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_00274C28_0_AC_28
{
    S_00274C28_8* unk0; // 0
};

// 0xa0 bytes, as far as is known
struct S_00274C28_8
{
    u8 unk0[0x94];
    s32 unk94; // 94
    u8 unk98[0x4];
    S_00274C28_8_9C* unk9C; // 9C
};

// 0x44 bytes, as far as is known
struct S_00274C28_54
{
    u8 unk0[0x4];
    EventPlayer unk4; // 4
};

// 0x18 bytes, as far as is known
struct S_00274D0C_4
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x2c bytes, as far as is known
struct S_00275068_0_AC
{
    u8 unk0[0x20];
    s32 unk20; // 20
    u8 unk24[0x4];
    s32 unk28; // 28
};

// 0x44 bytes, as far as is known
struct S_00275068_54
{
    u8 unk0[0x4];
    EventPlayer unk4; // 4
};

// 0x50 bytes, as far as is known
struct S_00275158_8
{
    u8 unk0[0x40];
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
};

// 0x44 bytes, as far as is known
struct S_00275158_54
{
    u8 unk0[0x4];
    EventPlayer unk4; // 4
};

// 0x50 bytes, as far as is known
struct S_002752C8_8
{
    u8 unk0[0x40];
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
};

// 0x44 bytes, as far as is known
struct S_002752C8_54
{
    u8 unk0[0x4];
    EventPlayer unk4; // 4
};
