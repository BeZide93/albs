#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorBase;
class ActorParam;
class Animator;
class AreaDisableWallIn;
class AreaNoCalcWallNrm;
class MojDoorHyruleGate;
class MojWallBreakHagure;
class NpcAnimEntry;
class NpcBlacksmithWife;
class NpcGameStadiumGirl;
class NpcGameTreasureUra;
class NpcParam;
class NpcShopManItemLake;
class NpcShopManItemUra;
struct S_00608304;
struct S_00608408;
struct S_00608408_484;
struct S_00608408_484_18;
struct S_00608704;
struct S_006087D0;
struct S_00608C84;
struct S_00608D34;
struct S_00608D88;
struct S_00608DE4;
struct S_00608E44;

// 0x410 bytes, as far as is known
struct S_00608304
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0xac];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x20];
    s32 unk40C; // 40C
};

// 0x1c bytes, as far as is known
struct S_00608408_484
{
    u8 unk0[0x18];
    S_00608408_484_18* unk18; // 18
};

// 0x2a bytes, as far as is known
struct S_00608408_484_18
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x990 bytes, as far as is known
struct S_00608704
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x47c];
    s32 unk7A0; // 7A0
    u8 unk7A4[0x8];
    Animator* unk7AC; // 7AC
    u8 unk7B0[0xa3];
    u8 unk853; // 853
    u8 unk854[0x1];
    u8 unk855; // 855
    u8 unk856[0x136];
    s32 unk98C; // 98C
};

// 0x8b0 bytes, as far as is known
struct S_006087D0
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x588];
    s32 unk8AC; // 8AC
};

// 0x324 bytes, as far as is known
struct S_00608C84
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00608D34
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00608D88
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0xa00 bytes, as far as is known
struct S_00608DE4
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x6d8];
    u16 unk9FC; // 9FC
    u8 unk9FE[0x2];
};

// 0x324 bytes, as far as is known
struct S_00608E44
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x488 bytes, as far as is known
struct S_00608408
{
    s32 unk0; // 0
    u8 unk4[0x32];
    u16 unk36; // 36
    u8 unk38[0x29f];
    u8 unk2D7; // 2D7
    u8 unk2D8[0x48];
    s32 unk320; // 320
    u8 unk324[0x158];
    s32 unk47C; // 47C
    u8 unk480[0x4];
    S_00608408_484* unk484; // 484
};

AreaDisableWallIn* createAreaDisableWallIn(ActorParam* param); // 0060804C
ActorBase* createAreaDropAppleTree(ActorParam* param); // 006080C8
ActorBase* createAreaDropFairyTree(ActorParam* param); // 00608104
ActorBase* createAreaDropRupeeTree(ActorParam* param); // 00608140
AreaNoCalcWallNrm* createAreaNoCalcWallNrm(ActorParam* param); // 0060817C
ActorBase* createEnemyBlackShueyes(ActorParam* param); // 00608214
ActorBase* createEnemyGraveyardPoe(ActorParam* param); // 0060823C
ActorBase* createEnemyHagureShield(ActorParam* param); // 00608278
ActorBase* createMassBlockColorRed(ActorParam* param); // 006082A0
ActorBase* createMassYukaByunGanon(ActorParam* param); // 006082CC
ActorBase* createMojCandleWallWind(ActorParam* param); // 00608304
ActorBase* createMojCaveZoraPillar(ActorParam* param); // 006083B0
ActorBase* createMojCaveZoraSpring(ActorParam* param); // 006083DC
MojDoorHyruleGate* createMojDoorHyruleGate(ActorParam* param); // 00608408
ActorBase* createMojDoorSwitchEast(ActorParam* param); // 006084EC
ActorBase* createMojDoorSwitchWind(ActorParam* param); // 00608518
ActorBase* createMojFloorBreakDark(ActorParam* param); // 00608544
ActorBase* createMojFloorBreakHera(ActorParam* param); // 00608584
ActorBase* createMojHeart(ActorParam* param); // 006085C4
ActorBase* createMojLiftJumpStandL(ActorParam* param); // 006085F0
ActorBase* createMojPushPull(ActorParam* param); // 0060862C
ActorBase* createMojSagesPlaceStep(ActorParam* param); // 00608658
ActorBase* createMojSignboardStone(ActorParam* param); // 00608680
ActorBase* createMojSwitchSunlight(ActorParam* param); // 006086AC
ActorBase* createMojWindowSunlight(ActorParam* param); // 006086D8
NpcBlacksmithWife* createNpcBlacksmithWife(ActorParam* param); // 00608704
NpcShopManItemUra* createNpcShopManItemUra(ActorParam* param); // 006087D0
ActorBase* createNpcZoraQueenSmall(ActorParam* param); // 0060887C
ActorBase* createObjBoomerangHypha(ActorParam* param); // 006088A8
ActorBase* createObjDropRentalItem(ActorParam* param); // 006088EC
ActorBase* createObjFlatLightArrow(ActorParam* param); // 00608918
ActorBase* createObjMoriblinShield(ActorParam* param); // 00608944
ActorBase* createObjSalamanderFire(ActorParam* param); // 00608970
ActorBase* createObjStopGoroNeedle(ActorParam* param); // 0060899C
ActorBase* createTagCameraAdjuster(ActorParam* param); // 006089C8
ActorBase* createAreaDropKinStaTree(ActorParam* param); // 00608A20
ActorBase* createAreaSwitchCylinder(ActorParam* param); // 00608A5C
ActorBase* createEnemyKnuckleMaster(ActorParam* param); // 00608A98
ActorBase* createEnemySandBossChild(ActorParam* param); // 00608AC4
ActorBase* createMassBlockColorBlue(ActorParam* param); // 00608AF0
ActorBase* createMojBossSandThrough(ActorParam* param); // 00608B1C
ActorBase* createMojDoorHyruleSmall(ActorParam* param); // 00608B48
ActorBase* createMojDoorSwitchGanon(ActorParam* param); // 00608B74
ActorBase* createMojFloorBreakGanon(ActorParam* param); // 00608BB0
ActorBase* createMojFloorBreakWater(ActorParam* param); // 00608BF0
ActorBase* createMojJewelRockCandle(ActorParam* param); // 00608C30
ActorBase* createMojQuicksand_00608C5C(ActorParam* param); // 00608C5C
MojWallBreakHagure* createMojWallBreakHagure(ActorParam* param); // 00608C84
ActorBase* createMojWaterMoveStatue(ActorParam* param); // 00608D08
ActorBase* createNpcGameGiriGiriUra(ActorParam* param); // 00608D34
NpcGameStadiumGirl* createNpcGameStadiumGirl(ActorParam* param); // 00608D88
NpcGameTreasureUra* createNpcGameTreasureUra(ActorParam* param); // 00608DE4
NpcShopManItemLake* createNpcShopManItemLake(ActorParam* param); // 00608E44
ActorBase* createNpcShopManMagicUra(ActorParam* param); // 00608EE4
ActorBase* createObjBoomerangRental(ActorParam* param); // 00608F10
ActorBase* createObjJewelRockBullet(ActorParam* param); // 00608F54
ActorBase* createObjMediumGanonBall(ActorParam* param); // 00608F80
ActorBase* createTagActivateChecker(ActorParam* param); // 00608FAC
ActorBase* createAreaDropRandom1Tree(ActorParam* param); // 00608FD4
ActorBase* createAreaDropRandom2Tree(ActorParam* param); // 00609010

extern NpcAnimEntry sNpcShopManItemTalkAnimTable[2];
extern NpcAnimEntry sNpcShopManItemStepAnimTable[3];
extern NpcParam sNpcShopManItemUraParam;
extern NpcParam sNpcShopManItemLakeParam;
