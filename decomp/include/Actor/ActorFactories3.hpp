#pragma once

#include "Types.hpp"

class ActorBase;
class ActorParam;
class MapSurfaceFixed;
class MojTreasureBoxL;
class NpcCustomerUra;
class NpcDungeonGoal;
class NpcFortuneGirl;
class NpcGameStadium;
class NpcItemHusband;
class NpcKakarikoBoy;
class NpcMediumGanon;
class NpcMobWomanUra;
class NpcParam;
class NpcShopManItem;
class ObjDemonPurple;
class ObjDemonYellow;
struct S_00605ED8;
struct S_00605F44;
struct S_00605FA8;
struct S_00606028;
struct S_00606084;
struct S_006060F0;
struct S_00606154;
struct S_006061B8;
struct S_00606278;
struct S_00606C44;
class Shadow;

// 0x914 bytes, as far as is known
struct S_00605ED8
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x5ed];
    u8 unk911; // 911
    u8 unk912[0x2];
};

// 0x324 bytes, as far as is known
struct S_00605F44
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00605FA8
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00606028
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x914 bytes, as far as is known
struct S_00606084
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x5ed];
    u8 unk911; // 911
    u8 unk912[0x2];
};

// 0x324 bytes, as far as is known
struct S_006060F0
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00606154
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x914 bytes, as far as is known
struct S_006061B8
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x5ed];
    u8 unk911; // 911
    u8 unk912[0x2];
};

// 0x324 bytes, as far as is known
struct S_00606278
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x53c bytes, as far as is known
struct S_00606C44
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x214];
    Shadow* unk538; // 538
};

ActorBase* createMojWaterModel7(ActorParam* param); // 00605E3C
ActorBase* createMojWaterModel8(ActorParam* param); // 00605E74
ActorBase* createNpcCrossOldMan(ActorParam* param); // 00605EAC
NpcCustomerUra* createNpcCustomerUra(ActorParam* param); // 00605ED8
NpcDungeonGoal* createNpcDungeonGoal(ActorParam* param); // 00605F44
NpcFortuneGirl* createNpcFortuneGirl(ActorParam* param); // 00605FA8
ActorBase* createNpcGameOctorok(ActorParam* param); // 00605FFC
NpcGameStadium* createNpcGameStadium(ActorParam* param); // 00606028
NpcItemHusband* createNpcItemHusband(ActorParam* param); // 00606084
NpcKakarikoBoy* createNpcKakarikoBoy(ActorParam* param); // 006060F0
NpcMediumGanon* createNpcMediumGanon(ActorParam* param); // 00606154
NpcMobWomanUra* createNpcMobWomanUra(ActorParam* param); // 006061B8
ActorBase* createNpcMountaineer(ActorParam* param); // 00606224
ActorBase* createNpcShopManBomb(ActorParam* param); // 00606250
NpcShopManItem* createNpcShopManItem(ActorParam* param); // 00606278
ActorBase* createObjCreepeeBomb(ActorParam* param); // 00606318
ActorBase* createObjCrystalBall(ActorParam* param); // 00606344
ObjDemonPurple* createObjDemonPurple(ActorParam* param); // 00606370
ObjDemonYellow* createObjDemonYellow(ActorParam* param); // 006063CC
ActorBase* createObjIceFloating(ActorParam* param); // 00606428
ActorBase* createObjMagicBottle(ActorParam* param); // 00606450
ActorBase* createObjOctorokRock(ActorParam* param); // 00606478
ActorBase* createObjOmugaiShell(ActorParam* param); // 006064A4
ActorBase* createObjRupeeSilver(ActorParam* param); // 006064D0
ActorBase* createObjWizFireBall(ActorParam* param); // 006064FC
ActorBase* createTagCameraFocus(ActorParam* param); // 00606538
ActorBase* createTagCameraTrail(ActorParam* param); // 00606564
ActorBase* createTagCaveSparkle(ActorParam* param); // 0060658C
ActorBase* createTagRupeeAppear(ActorParam* param); // 006065B4
ActorBase* createTagSoundPlayer(ActorParam* param); // 00606600
ActorBase* createTagSwitchPause(ActorParam* param); // 00606628
ActorBase* createTagSwitchTimer(ActorParam* param); // 00606654
ActorBase* createTagTowerCamera(ActorParam* param); // 00606680
ActorBase* createAreaChangeScene(ActorParam* param); // 006066D4
ActorBase* createAreaDropBeeTree(ActorParam* param); // 00606700
ActorBase* createAreaFixedCamera(ActorParam* param); // 0060673C
ActorBase* createAreaGroundColor(ActorParam* param); // 00606768
ActorBase* createAreaRockChecker(ActorParam* param); // 00606794
ActorBase* createAreaSwitchCheck(ActorParam* param); // 006067C0
ActorBase* createEnemyBubbleRope(ActorParam* param); // 00606810
ActorBase* createEnemyFallMaster(ActorParam* param); // 00606848
ActorBase* createEnemyHagureBoss(ActorParam* param); // 00606874
ActorBase* createEnemyHagureHead(ActorParam* param); // 006068A0
ActorBase* createEnemyJellyGiibo(ActorParam* param); // 006068C8
ActorBase* createEnemyLightGhini(ActorParam* param); // 006068F0
ActorBase* createEnemySalamander(ActorParam* param); // 0060692C
ActorBase* createEnemyShadowLink(ActorParam* param); // 00606958
ActorBase* createEnemyWirtShield(ActorParam* param); // 00606984
ActorBase* createEnemyWizrobeIce(ActorParam* param); // 006069AC
ActorBase* createMapLoruleCastle(ActorParam* param); // 006069E4
MapSurfaceFixed* createMapSurfaceFixed(ActorParam* param); // 00606A10
ActorBase* createMapSurfaceFloor(ActorParam* param); // 00606ADC
ActorBase* createMiniGameRSPeace(ActorParam* param); // 00606B18
ActorBase* createMojBarrierIbara(ActorParam* param); // 00606B44
ActorBase* createMojBeltConveyor(ActorParam* param); // 00606B70
ActorBase* createMojNeedleRoller(ActorParam* param); // 00606B98
ActorBase* createMojSoliderPaint(ActorParam* param); // 00606BC4
ActorBase* createMojSwitchCandle(ActorParam* param); // 00606BEC
ActorBase* createMojSwitchTongue(ActorParam* param); // 00606C18
MojTreasureBoxL* createMojTreasureBoxL(ActorParam* param); // 00606C44

extern NpcParam sNpcShopManItemParam;
