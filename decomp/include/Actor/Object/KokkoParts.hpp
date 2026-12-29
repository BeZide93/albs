#pragma once

#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class MiniGameMgr;
struct S_001CFBC4;
struct S_001CFFF0_5E4;
struct S_001CFFF0_5E4_0;
struct S_001D0150;
struct S_001D039C_5E4;
struct S_001D039C_5E4_0;
struct S_001D039C_5E8;
struct S_001D05EC_2C;
struct S_001D085C_5A8;
struct S_001D0B14_4F8;
struct S_001D0B14_4F8_14;
struct S_001D0C54;
struct S_001D27C4_320;
struct S_001D2830_5E4;
struct S_001D2830_5E4_0;
struct S_0065C6DC;

// 0xd6 bytes, as far as is known
struct S_001CFBC4
{
    u8 unk0[0xd4];
    u16 unkD4; // D4
};

// 0x44 bytes, as far as is known
struct S_001CFFF0_5E4_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x44 bytes, as far as is known
struct S_001D039C_5E4_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x28 bytes, as far as is known
struct S_001D039C_5E8
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_001D0B14_4F8
{
    u8 unk0[0x14];
    S_001D0B14_4F8_14* unk14; // 14
};

// 0x38 bytes, as far as is known
struct S_001D27C4_320
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x44 bytes, as far as is known
struct S_001D2830_5E4_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x20 bytes, as far as is known
struct S_0065C6DC
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x4 bytes, as far as is known
struct S_001CFFF0_5E4
{
    S_001CFFF0_5E4_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001D0150
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_001D0150* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001D039C_5E4
{
    S_001D039C_5E4_0* unk0; // 0
};

// 0x2 bytes, as far as is known
struct S_001D05EC_2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

// 0x4 bytes, as far as is known
struct S_001D085C_5A8
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_001D0B14_4F8_14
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

// 0x4 bytes, as far as is known
struct S_001D0C54
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001D2830_5E4
{
    S_001D2830_5E4_0* unk0; // 0
};

extern s32 cActorId_ObjKokko;
extern s32 cActorId_ObjHonekko;
extern s32 cActorId_ObjKokkoBig;
extern s32 cActorId_ObjKokkoMiniGame;
extern MiniGameMgr* sMiniGameMgr;
extern u8 sKokkoFlashColor[4];
extern s32 sKokkoTurnSpeedMin;
extern s32 sKokkoTurnSpeedMax;
extern s32 sKokkoWallAngle;
extern s32 sKokkoAttackTurnSpeedMin;
extern s32 sKokkoAttackTurnSpeedMax;
extern sead::SafeString sKokkoStartLabel;
extern sead::SafeString sKokkoGameLabel;
extern sead::Random* sGlobalRandom;
extern sead::SafeString sObjKokkoAnimNames[9];
