#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorBase;
class ActorParam;
class Animator;
class AreaCameraOffset;
class MassYukaPeraDark;
class MassYukaPeraWind;
class MojTreasureBoxS;
class MojWallBreakBigL;
class MojWallBreakBigM;
class MojWallBreakCave;
class MojWallBreakDark;
class MojWallBreakO33A;
class MojWallBreakO33B;
class MojWallBreakO37;
class NpcAnimEntry;
class NpcBardFluteUra;
class NpcBlacksmithUra;
class NpcBridgeManUra;
class NpcCommanderUra;
class NpcDungeonStart;
class NpcGameRaceGoal;
class NpcGameRaceStart;
class NpcGameTreasure;
class NpcKakarikoGirl;
class NpcMiddleLadyUra;
class NpcMiddleManUra;
class NpcMilkBarMaster;
class NpcParam;
class NpcThiefGirlMask;
struct S_00606CC0;
struct S_00606D7C;
struct S_00606DE8;
struct S_00606E54;
struct S_00606EC8;
struct S_00606F68;
struct S_00606FCC;
struct S_00607020;
struct S_006070D0;
struct S_00607124;
struct S_00607188;
struct S_00607354;
struct S_00607690;
struct S_00607710;
struct S_0060783C;
struct S_0060783C_418;
struct S_006078F4;
struct S_006078F4_418;
struct S_006079A0;
struct S_00607A28;
struct S_00607AAC;
struct S_00607B18;
struct S_00607B84;
struct S_00607B84_7A0;
struct S_00607C9C;
struct S_00607D18;
struct S_00607D7C;
struct S_00607E24;
class Shadow;
class TagDisableWallIn;

// 0x324 bytes, as far as is known
struct S_00606D7C
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x914 bytes, as far as is known
struct S_00606DE8
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x5ed];
    u8 unk911; // 911
    u8 unk912[0x2];
};

// 0x8b0 bytes, as far as is known
struct S_00606E54
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x588];
    s32 unk8AC; // 8AC
};

// 0x948 bytes, as far as is known
struct S_00606EC8
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x588];
    s32 unk8AC; // 8AC
    u8 unk8B0[0x61];
    u8 unk911; // 911
    u8 unk912[0x26];
    s32 unk938; // 938
    s32 unk93C; // 93C
    s32 unk940; // 940
    s32 unk944; // 944
};

// 0x324 bytes, as far as is known
struct S_00606F68
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00606FCC
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x99c bytes, as far as is known
struct S_00607020
{
    s32 unk0; // 0
    u8 unk4[0x2d3];
    u8 unk2D7; // 2D7
    u8 unk2D8[0x48];
    s32 unk320; // 320
    u8 unk324[0x674];
    u8 unk998; // 998
    u8 unk999; // 999
    u8 unk99A[0x2];
};

// 0x324 bytes, as far as is known
struct S_006070D0
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00607124
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00607188
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x438 bytes, as far as is known
struct S_0060783C
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0xc4];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x2c];
    S_0060783C_418* unk418; // 418
    u8 unk41C[0x8];
    sead::Vector3f unk424; // 424
    u8 unk430[0x6];
    u8 unk436; // 436
    u8 unk437; // 437
};

// 0x64 bytes, as far as is known
struct S_0060783C_418
{
    u8 unk0[0x60];
    f32 unk60; // 60
};

// 0x438 bytes, as far as is known
struct S_006078F4
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0xc4];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x2c];
    S_006078F4_418* unk418; // 418
    u8 unk41C[0x8];
    sead::Vector3f unk424; // 424
    u8 unk430[0x6];
    u8 unk436; // 436
    u8 unk437; // 437
};

// 0x64 bytes, as far as is known
struct S_006078F4_418
{
    u8 unk0[0x60];
    f32 unk60; // 60
};

// 0x438 bytes, as far as is known
struct S_006079A0
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x112];
    u8 unk436; // 436
    u8 unk437[0x1];
};

// 0x324 bytes, as far as is known
struct S_00607A28
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00607AAC
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00607B18
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x138 bytes, as far as is known
struct S_00607B84_7A0
{
    u8 unk0[0x134];
    f32 unk134; // 134
};

// 0x99c bytes, as far as is known
struct S_00607C9C
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x674];
    u8 unk998; // 998
    u8 unk999[0x3];
};

// 0x324 bytes, as far as is known
struct S_00607D18
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00607D7C
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00607E24
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x53c bytes, as far as is known
struct S_00606CC0
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x168];
    u8 unk48C; // 48C
    u8 unk48D[0xab];
    Shadow* unk538; // 538
};

// 0x420 bytes, as far as is known
struct S_00607354
{
    s32 unk0; // 0
    u8 unk4[0x28];
    s16 unk2C; // 2C
    s16 unk2E; // 2E
    u8 unk30[0x29c];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x50];
    s32 unk320; // 320
    u8 unk324[0xe8];
    u8 unk40C; // 40C
    u8 unk40D[0x3];
    s32 unk410; // 410
    f32 unk414; // 414
    f32 unk418; // 418
    f32 unk41C; // 41C
};

// 0x624 bytes, as far as is known
struct S_00607690
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x2f8];
    s32 unk61C; // 61C
    s32 unk620; // 620
};

// 0x624 bytes, as far as is known
struct S_00607710
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x2f8];
    s32 unk61C; // 61C
    s32 unk620; // 620
};

// 0x854 bytes, as far as is known
struct S_00607B84
{
    s32 unk0; // 0
    u8 unk4[0x2e];
    s16 unk32; // 32
    u8 unk34[0x2ec];
    s32 unk320; // 320
    u8 unk324[0x47c];
    S_00607B84_7A0* unk7A0; // 7A0
    u8 unk7A4[0x8];
    Animator* unk7AC; // 7AC
    u8 unk7B0[0x78];
    s32 unk828; // 828
    u8 unk82C[0x27];
    u8 unk853; // 853
};

MojTreasureBoxS* createMojTreasureBoxS(ActorParam* param); // 00606CC0
ActorBase* createMojVolcanicRock(ActorParam* param); // 00606D50
MojWallBreakO37* createMojWallBreakO37(ActorParam* param); // 00606D7C
NpcBardFluteUra* createNpcBardFluteUra(ActorParam* param); // 00606DE8
NpcBridgeManUra* createNpcBridgeManUra(ActorParam* param); // 00606E54
NpcCommanderUra* createNpcCommanderUra(ActorParam* param); // 00606EC8
NpcDungeonStart* createNpcDungeonStart(ActorParam* param); // 00606F68
ActorBase* createNpcGameGiriGiri(ActorParam* param); // 00606FCC
NpcGameRaceGoal* createNpcGameRaceGoal(ActorParam* param); // 00607020
NpcGameTreasure* createNpcGameTreasure(ActorParam* param); // 006070D0
NpcKakarikoGirl* createNpcKakarikoGirl(ActorParam* param); // 00607124
NpcMiddleManUra* createNpcMiddleManUra(ActorParam* param); // 00607188
ActorBase* createNpcShopManMagic(ActorParam* param); // 006071EC
ActorBase* createNpcTurtleMother(ActorParam* param); // 00607218
ActorBase* createNpcZoraQueenBig(ActorParam* param); // 00607244
ActorBase* createObjPictureZelda(ActorParam* param); // 00607270
ActorBase* createObjVolcanicBomb(ActorParam* param); // 0060729C
ActorBase* createTagCameraOffset(ActorParam* param); // 006072C8
AreaCameraOffset* createAreaCameraOffset(ActorParam* param); // 00607354
ActorBase* createAreaDropBombTree(ActorParam* param); // 00607424
ActorBase* createAreaDropOnSwitch(ActorParam* param); // 00607460
ActorBase* createAreaSwitchSphere(ActorParam* param); // 0060749C
ActorBase* createEnemyBigIceGimos(ActorParam* param); // 006074D8
ActorBase* createEnemyHinoxCharge(ActorParam* param); // 00607504
ActorBase* createEnemyIronSoldier(ActorParam* param); // 0060752C
ActorBase* createEnemyMediumGanon(ActorParam* param); // 00607568
ActorBase* createEnemySoldierBomb(ActorParam* param); // 00607594
ActorBase* createEnemyStalfosBone(ActorParam* param); // 006075BC
ActorBase* createEnemyWizrobeFire(ActorParam* param); // 006075E8
ActorBase* createMassYukaByunHera(ActorParam* param); // 00607620
ActorBase* createMassYukaByunSand(ActorParam* param); // 00607658
MassYukaPeraDark* createMassYukaPeraDark(ActorParam* param); // 00607690
MassYukaPeraWind* createMassYukaPeraWind(ActorParam* param); // 00607710
ActorBase* createMiniGameRSCrowly(ActorParam* param); // 00607790
ActorBase* createMojDoorBossGanon(ActorParam* param); // 006077BC
ActorBase* createMojDoorHolocaust(ActorParam* param); // 006077E8
ActorBase* createMojLoruleBarrier(ActorParam* param); // 00607810
MojWallBreakBigL* createMojWallBreakBigL(ActorParam* param); // 0060783C
MojWallBreakBigM* createMojWallBreakBigM(ActorParam* param); // 006078F4
MojWallBreakCave* createMojWallBreakCave(ActorParam* param); // 006079A0
MojWallBreakDark* createMojWallBreakDark(ActorParam* param); // 00607A28
MojWallBreakO33A* createMojWallBreakO33A(ActorParam* param); // 00607AAC
MojWallBreakO33B* createMojWallBreakO33B(ActorParam* param); // 00607B18
NpcBlacksmithUra* createNpcBlacksmithUra(ActorParam* param); // 00607B84
ActorBase* createNpcFairyBigRupee(ActorParam* param); // 00607C70
NpcGameRaceStart* createNpcGameRaceStart(ActorParam* param); // 00607C9C
NpcMiddleLadyUra* createNpcMiddleLadyUra(ActorParam* param); // 00607D18
NpcMilkBarMaster* createNpcMilkBarMaster(ActorParam* param); // 00607D7C
ActorBase* createNpcShopManKinSta(ActorParam* param); // 00607DD0
ActorBase* createNpcShopManRental(ActorParam* param); // 00607DF8
NpcThiefGirlMask* createNpcThiefGirlMask(ActorParam* param); // 00607E24
ActorBase* createNpcZoraAttendant(ActorParam* param); // 00607E88
ActorBase* createObjEnemyFireBall(ActorParam* param); // 00607EB0
ActorBase* createObjMediumSummons(ActorParam* param); // 00607EDC
ActorBase* createObjMediumThunder(ActorParam* param); // 00607F04
ActorBase* createObjTriForceBrave(ActorParam* param); // 00607F30
ActorBase* createObjTurtleBullied(ActorParam* param); // 00607F58
ActorBase* createTagCameraVsGanon(ActorParam* param); // 00607F84
TagDisableWallIn* createTagDisableWallIn(ActorParam* param); // 00607FD4
ActorBase* createTagRupeeFountain(ActorParam* param); // 00608020

extern sead::SafeString sNpcGameRaceSubModelExtraAnimNames[1];
extern NpcAnimEntry sNpcStandardStepAnimTable[3];
extern NpcAnimEntry sNpcBlacksmithUraAnimTable[5];
extern NpcParam sNpcGameRaceStartParam;
extern NpcParam sNpcMilkBarMasterParam;
extern NpcParam sNpcBlacksmithUraParam;
extern NpcParam sNpcMiddleLadyUraParam;
extern NpcParam sNpcThiefGirlMaskParam;
