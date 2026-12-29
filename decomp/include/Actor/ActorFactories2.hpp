#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorBase;
class ActorParam;
class AreaSimpleTalk;
class MassHammerStop;
class MassShrubLight;
class MojSwitchStep;
class NpcAnimEntry;
class NpcBlacksmith;
class NpcDressWoman;
class NpcMaskPriest;
class NpcMiddleLady;
class NpcOldLadyUra;
class NpcParam;
class NpcWoodcutter;
struct S_006050B4;
struct S_00605118;
struct S_006051A8;
struct S_00605238;
struct S_0060529C;
struct S_006053A4;
struct S_00605794;

// 0x324 bytes, as far as is known
struct S_006050B4
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00605118
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x948 bytes, as far as is known
struct S_006051A8
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x5ed];
    u8 unk911; // 911
    u8 unk912[0x26];
    s32 unk938; // 938
    s32 unk93C; // 93C
    s32 unk940; // 940
    s32 unk944; // 944
};

// 0x324 bytes, as far as is known
struct S_00605238
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x948 bytes, as far as is known
struct S_0060529C
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x614];
    s32 unk938; // 938
    s32 unk93C; // 93C
    s32 unk940; // 940
    s32 unk944; // 944
};

// 0x324 bytes, as far as is known
struct S_006053A4
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x788 bytes, as far as is known
struct S_00605794
{
    s32 unk0; // 0
    u8 unk4[0x14];
    f32 unk18; // 18
    u8 unk1C[0x10];
    u16 unk2C; // 2C
    u8 unk2E[0x2f2];
    s32 unk320; // 320
    u8 unk324[0xac];
    sead::SafeString* unk3D0; // 3D0
    f32 unk3D4; // 3D4
    s32 unk3D8; // 3D8
    u8 unk3DC[0x30];
    s32 unk40C; // 40C
    u8 unk410[0x376];
    u8 unk786; // 786
    u8 unk787[0x1];
};

ActorBase* createMojJumpStandS(ActorParam* param); // 00604EC4
ActorBase* createMojRupeePaint(ActorParam* param); // 00604F00
ActorBase* createMojStatueHint(ActorParam* param); // 00604F2C
ActorBase* createMojSwitchPull(ActorParam* param); // 00604F54
MojSwitchStep* createMojSwitchStep(ActorParam* param); // 00604F80
ActorBase* createMojTombNormal(ActorParam* param); // 00605004
ActorBase* createMojTombStairs(ActorParam* param); // 0060503C
ActorBase* createMojTrialModel(ActorParam* param); // 00605074
NpcBlacksmith* createNpcBlacksmith(ActorParam* param); // 006050B4
NpcDressWoman* createNpcDressWoman(ActorParam* param); // 00605118
ActorBase* createNpcGhostGanon(ActorParam* param); // 0060517C
NpcMaskPriest* createNpcMaskPriest(ActorParam* param); // 006051A8
NpcMiddleLady* createNpcMiddleLady(ActorParam* param); // 00605238
NpcOldLadyUra* createNpcOldLadyUra(ActorParam* param); // 0060529C
ActorBase* createNpcPriestGirl(ActorParam* param); // 00605324
ActorBase* createNpcSahasrahla(ActorParam* param); // 00605350
ActorBase* createNpcShadowLink(ActorParam* param); // 0060537C
NpcWoodcutter* createNpcWoodcutter(ActorParam* param); // 006053A4
ActorBase* createObjBowOfLight(ActorParam* param); // 00605408
ActorBase* createObjDisplay(ActorParam* param); // 00605434
ActorBase* createObjFirePillar(ActorParam* param); // 00605460
ActorBase* createObjGtEvSwordA(ActorParam* param); // 00605488
ActorBase* createObjGtEvSwordB(ActorParam* param); // 006054B0
ActorBase* createObjLittleBird(ActorParam* param); // 006054D8
ActorBase* createObjMapleBroom(ActorParam* param); // 00605504
ActorBase* createObjMediumFire(ActorParam* param); // 00605530
ActorBase* createObjMedusaBall(ActorParam* param); // 0060555C
ActorBase* createObjMeganeLava(ActorParam* param); // 00605598
ActorBase* createObjSandNeedle(ActorParam* param); // 006055C4
ActorBase* createObjSandPillar(ActorParam* param); // 006055F0
ActorBase* createObjTainonWall(ActorParam* param); // 0060561C
ActorBase* createObjTurtleTurn(ActorParam* param); // 00605648
ActorBase* createObjTurtleWall(ActorParam* param); // 00605670
ActorBase* createObjWizIceBall(ActorParam* param); // 0060569C
ActorBase* createTagLightFocus(ActorParam* param); // 006056D8
ActorBase* createAreaBellReject(ActorParam* param); // 0060571C
ActorBase* createAreaChangeClip(ActorParam* param); // 00605758
AreaSimpleTalk* createAreaSimpleTalk(ActorParam* param); // 00605794
ActorBase* createAreaSwitchCube(ActorParam* param); // 0060584C
ActorBase* createEnemyForestPoe(ActorParam* param); // 00605888
ActorBase* createEnemyIceBubble(ActorParam* param); // 006058C4
ActorBase* createEnemyJewelRock(ActorParam* param); // 006058EC
ActorBase* createEnemyRupeeLike(ActorParam* param); // 00605918
ActorBase* createMapFloatAlways(ActorParam* param); // 00605940
ActorBase* createMapSurfaceRoom(ActorParam* param); // 006059A8
MassHammerStop* createMassHammerStop(ActorParam* param); // 006059E4
MassShrubLight* createMassShrubLight(ActorParam* param); // 00605ABC
ActorBase* createMojCandleFloor(ActorParam* param); // 00605BC0
ActorBase* createMojDoorChurchS(ActorParam* param); // 00605BEC
ActorBase* createMojGuruGuruBar(ActorParam* param); // 00605C18
ActorBase* createMojRentalHouse(ActorParam* param); // 00605C40
ActorBase* createMojSwitchColor(ActorParam* param); // 00605C6C
ActorBase* createMojSwitchWater(ActorParam* param); // 00605C94
ActorBase* createMojTileTornado(ActorParam* param); // 00605CC0
ActorBase* createMojWaterModel1(ActorParam* param); // 00605CEC
ActorBase* createMojWaterModel2(ActorParam* param); // 00605D24
ActorBase* createMojWaterModel3(ActorParam* param); // 00605D5C
ActorBase* createMojWaterModel4(ActorParam* param); // 00605D94
ActorBase* createMojWaterModel5(ActorParam* param); // 00605DCC
ActorBase* createMojWaterModel6(ActorParam* param); // 00605E04

extern NpcAnimEntry sNpcStandardWalkAnimTable[4];
extern NpcAnimEntry sNpcMaskPriestAnimTable[4];
extern NpcParam sNpcOldLadyUraParam;
extern NpcParam sNpcMiddleLadyParam;
extern NpcParam sNpcWoodcutterParam;
extern NpcParam sNpcBlacksmithParam;
extern NpcParam sNpcDressWomanParam;
extern NpcParam sNpcMaskPriestParam;
