#pragma once

#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShooter;
class HitAttr;
struct S_001AF0AC;
struct S_002F9008;
struct S_002F928C;
struct S_00672780_40C;
struct S_00672780_40C_24;
struct S_006733C4;
struct S_006733C4_420;
struct S_006733C4_924;
struct S_006733C4_928;
struct S_006733C4_92C;

// 0x4 bytes, as far as is known
struct S_002F9008
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002F928C
{
    s32 unk0; // 0
};

// 0x28 bytes, as far as is known
struct S_00672780_40C
{
    u8 unk0[0x24];
    S_00672780_40C_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_00672780_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x994 bytes, as far as is known
struct S_006733C4
{
    s32 unk0; // 0
    u8 unk4[0x50];
    s16 unk54; // 54
    u8 unk56[0x276];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x50];
    s32 unk320; // 320
    u8 unk324[0x7c];
    HitAttr* unk3A0; // 3A0
    u8 unk3A4[0x48];
    s32 unk3EC; // 3EC
    u8 unk3F0[0x30];
    S_006733C4_420* unk420; // 420
    s32 unk424; // 424
    u8 unk428[0x174];
    s32 unk59C; // 59C
    u8 unk5A0[0x1dd];
    u8 unk77D; // 77D
    u8 unk77E; // 77E
    u8 unk77F; // 77F
    u8 unk780[0x84];
    s32 unk804; // 804
    u8 unk808[0x104];
    StateMachineBase unk90C; // 90C
    S_001AF0AC* unk920; // 920
    S_006733C4_924* unk924; // 924
    S_006733C4_928* unk928; // 928
    S_006733C4_92C* unk92C; // 92C
    s32 unk930; // 930
    S_006733C4* unk934; // 934
    s32 unk938; // 938
    s32 unk93C; // 93C
    s32 unk940; // 940
    S_006733C4* unk944; // 944
    s32 unk948; // 948
    s32 unk94C; // 94C
    s32 unk950; // 950
    S_006733C4* unk954; // 954
    s32 unk958; // 958
    s32 unk95C; // 95C
    u8 unk960[0x1c];
    s32 unk97C; // 97C
    s32 unk980; // 980
    s32 unk984; // 984
    s32 unk988; // 988
    u8 unk98C; // 98C
    u8 unk98D; // 98D
    u8 unk98E; // 98E
    u8 unk98F; // 98F
    u8 unk990; // 990
    u8 unk991[0x3];
};

// 0x62 bytes, as far as is known
struct S_006733C4_420
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x48 bytes, as far as is known
struct S_006733C4_924
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x40];
};

// 0x48 bytes, as far as is known
struct S_006733C4_928
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
};

// 0x48 bytes, as far as is known
struct S_006733C4_92C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
};

void exitState(StateMachine<EnemyShooter>* machine, s32 next); // 0065AE94
void enterState(StateMachine<EnemyShooter>* machine); // 0065AF00

extern s32 sSoldierViewAngle;
extern sead::Vector3f sSoldierWalkSteps[4];
