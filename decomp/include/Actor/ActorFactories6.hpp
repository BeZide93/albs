#pragma once

#include "Actor/Enemy/TagKyameronGenerator.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorBase;
class ActorParam;
class AreaCameraAddDistance;
class AreaFixedAngleCamera;
class AreaPlayerStateCheck;
class MojCandleFloorHyrule;
class MojCandleWallDokuro;
class MojCandleWallWindOutSide;
class MojDoorWallHideDokuro;
class MojDoorWallHideWater;
class MojWallBreakBigGanon;
class MojWallBreakFieldDark;
class MojWallBreakFieldLight;
class MojWallBreakGateDark;
class MojWallBreakHouseDark;
class NpcMilkBarMasterUra;
class NpcParam;
class NpcShopManFortuneUra;
class NpcShopManGoldenBee;
class NpcShopManItemLakeUra;
class NpcShopManStallkeeper;
struct S_006090E0;
struct S_006091F8;
struct S_0060924C;
struct S_00609340;
struct S_00609428;
struct S_006094D0;
struct S_00609568;
struct S_00609614_484;
struct S_00609614_484_18;
struct S_006096E8;
struct S_006096E8_418;
struct S_006097AC;
struct S_00609844;
struct S_006098F0;
struct S_00609968;
struct S_00609A68;
struct S_00609B30_484;
struct S_00609B30_484_18;
struct S_00609BF4;
struct S_00609C64;
struct S_00609CEC;
struct S_00609D8C;
struct S_00609EC8;
struct S_00609FA0;
struct S_0060A144;
struct S_0060A144_324;
struct S_0060A144_324_C;
struct S_0060A208;
class TagCameraAddDistance;
class TagCaveBombEntrance;
class TagCrossLavaGenerator;

// 0x410 bytes, as far as is known
struct S_006090E0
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

// 0x324 bytes, as far as is known
struct S_006091F8
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x8b0 bytes, as far as is known
struct S_0060924C
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x588];
    s32 unk8AC; // 8AC
};

// 0x41c bytes, as far as is known
struct S_00609428
{
    s32 unk0; // 0
    u8 unk4[0x28];
    s16 unk2C; // 2C
    u8 unk2E[0x1a];
    s32 unk48; // 48
    u8 unk4C[0x2d4];
    s32 unk320; // 320
    u8 unk324[0xe8];
    u8 unk40C; // 40C
    u8 unk40D[0x3];
    s32 unk410; // 410
    s32 unk414; // 414
    s32 unk418; // 418
};

// 0x424 bytes, as far as is known
struct S_006094D0
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0xe8];
    s32 unk40C; // 40C
    s32 unk410; // 410
    S_006094D0* unk414; // 414
    s32 unk418; // 418
    s32 unk41C; // 41C
    s32 unk420; // 420
};

// 0x410 bytes, as far as is known
struct S_00609568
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
struct S_00609614_484
{
    u8 unk0[0x18];
    S_00609614_484_18* unk18; // 18
};

// 0x2a bytes, as far as is known
struct S_00609614_484_18
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x438 bytes, as far as is known
struct S_006096E8
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0xc4];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x2c];
    S_006096E8_418* unk418; // 418
    u8 unk41C[0x8];
    sead::Vector3f unk424; // 424
    u8 unk430[0x6];
    u8 unk436; // 436
    u8 unk437; // 437
};

// 0x64 bytes, as far as is known
struct S_006096E8_418
{
    u8 unk0[0x60];
    f32 unk60; // 60
};

// 0x438 bytes, as far as is known
struct S_006097AC
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x112];
    u8 unk436; // 436
    u8 unk437[0x1];
};

// 0x324 bytes, as far as is known
struct S_00609844
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x410 bytes, as far as is known
struct S_006098F0
{
    s32 unk0; // 0
    u8 unk4[0x2e];
    u16 unk32; // 32
    u8 unk34[0x2ac];
    s32 unk2E0; // 2E0
    u8 unk2E4[0x3c];
    s32 unk320; // 320
    u8 unk324[0xe8];
    u8 unk40C; // 40C
    u8 unk40D[0x3];
};

// 0x334 bytes, as far as is known
struct S_00609968
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x30c];
    S_0038F58C unk320; // 320
    s32 unk32C; // 32C
    u8 unk330; // 330
    u8 unk331[0x3];
};

// 0x410 bytes, as far as is known
struct S_00609A68
{
    s32 unk0; // 0
    u8 unk4[0x2dc];
    s32 unk2E0; // 2E0
    u8 unk2E4[0x3c];
    s32 unk320; // 320
    u8 unk324[0xe8];
    s32 unk40C; // 40C
};

// 0x1c bytes, as far as is known
struct S_00609B30_484
{
    u8 unk0[0x18];
    S_00609B30_484_18* unk18; // 18
};

// 0x2a bytes, as far as is known
struct S_00609B30_484_18
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x438 bytes, as far as is known
struct S_00609BF4
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x112];
    u8 unk436; // 436
    u8 unk437[0x1];
};

// 0x438 bytes, as far as is known
struct S_00609C64
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x112];
    u8 unk436; // 436
    u8 unk437[0x1];
};

// 0x324 bytes, as far as is known
struct S_00609CEC
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x8b0 bytes, as far as is known
struct S_00609D8C
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x588];
    s32 unk8AC; // 8AC
};

// 0x338 bytes, as far as is known
struct S_00609EC8
{
    s32 unk0; // 0
    u8 unk4[0x334];
};

// 0x438 bytes, as far as is known
struct S_00609FA0
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x112];
    u8 unk436; // 436
    u8 unk437[0x1];
};

// 0x620 bytes, as far as is known
struct S_0060A144_324
{
    u8 unk0[0xc];
    S_0060A144_324_C* unkC; // C
    S_0060A144_324_C* unk10; // 10
    s32 unk14; // 14
    u8 unk18[0x600];
    u16 unk618; // 618
    u8 unk61A; // 61A
    u8 unk61B; // 61B
    u8 unk61C; // 61C
    u8 unk61D[0x3];
};

// 0x940 bytes, as far as is known
struct S_0060A144
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    S_0060A144_324 unk320; // 320
};

// 0x5f4 bytes, as far as is known
struct S_0060A144_324_C
{
    s32 unk0; // 0
    u8 unk4[0x5ec];
    s32 unk5F0; // 5F0
};

// 0x410 bytes, as far as is known
struct S_0060A208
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

// 0x2d8 bytes, as far as is known
struct S_00609340
{
    s32 unk0; // 0
    u8 unk4[0x2d3];
    u8 unk2D7; // 2D7
};

ActorBase* createAreaDropRandom3Tree(ActorParam* param); // 0060904C
ActorBase* createAreaEventTalk_00609088(ActorParam* param); // 00609088
ActorBase* createEnemyHockBockBullet(ActorParam* param); // 006090B4
MojCandleWallDokuro* createMojCandleWallDokuro(ActorParam* param); // 006090E0
ActorBase* createMojColiseumAudience(ActorParam* param); // 0060918C
ActorBase* createMojFloorBreakDokuro(ActorParam* param); // 006091B8
NpcMilkBarMasterUra* createNpcMilkBarMasterUra(ActorParam* param); // 006091F8
NpcShopManGoldenBee* createNpcShopManGoldenBee(ActorParam* param); // 0060924C
ActorBase* createObjBlackShueyesBall(ActorParam* param); // 006092BC
ActorBase* createObjEventStoneBeauty(ActorParam* param); // 006092E8
ActorBase* createTagCameraFocusEnemy(ActorParam* param); // 00609314
TagCaveBombEntrance* createTagCaveBombEntrance(ActorParam* param); // 00609340
ActorBase* createTagHolocaustChecker(ActorParam* param); // 006093CC
ActorBase* createTagOverwriteRestart(ActorParam* param); // 006093F8
AreaFixedAngleCamera* createAreaFixedAngleCamera(ActorParam* param); // 00609428
AreaPlayerStateCheck* createAreaPlayerStateCheck(ActorParam* param); // 006094D0
MojCandleFloorHyrule* createMojCandleFloorHyrule(ActorParam* param); // 00609568
MojDoorWallHideWater* createMojDoorWallHideWater(ActorParam* param); // 00609614
ActorBase* createMojLiftJumpStandCave(ActorParam* param); // 006096AC
MojWallBreakBigGanon* createMojWallBreakBigGanon(ActorParam* param); // 006096E8
MojWallBreakGateDark* createMojWallBreakGateDark(ActorParam* param); // 006097AC
ActorBase* createNpcBlacksmithWifeUra(ActorParam* param); // 0060981C
NpcShopManFortuneUra* createNpcShopManFortuneUra(ActorParam* param); // 00609844
ActorBase* createObjGtEvBottleMessage(ActorParam* param); // 00609898
ActorBase* createObjPictureSahasPupil(ActorParam* param); // 006098C4
TagCameraAddDistance* createTagCameraAddDistance(ActorParam* param); // 006098F0
ActorBase* createTagKyameronGenerator(ActorParam* param); // 00609968
ActorBase* createTagMiniGameTowerGoal(ActorParam* param); // 006099E4
ActorBase* createTagSageRoomCameraMgr(ActorParam* param); // 00609A10
ActorBase* createTagSwitchSoundPlayer(ActorParam* param); // 00609A3C
AreaCameraAddDistance* createAreaCameraAddDistance(ActorParam* param); // 00609A68
ActorBase* createAreaEventTalkEpilogue(ActorParam* param); // 00609AD8
ActorBase* createMojDoorWallHideCastle(ActorParam* param); // 00609B04
MojDoorWallHideDokuro* createMojDoorWallHideDokuro(ActorParam* param); // 00609B30
ActorBase* createMojHyruleSoliderPaint(ActorParam* param); // 00609BC8
MojWallBreakFieldDark* createMojWallBreakFieldDark(ActorParam* param); // 00609BF4
MojWallBreakHouseDark* createMojWallBreakHouseDark(ActorParam* param); // 00609C64
NpcShopManItemLakeUra* createNpcShopManItemLakeUra(ActorParam* param); // 00609CEC
NpcShopManStallkeeper* createNpcShopManStallkeeper(ActorParam* param); // 00609D8C
ActorBase* createNpcTreasureHunterDark(ActorParam* param); // 00609E38
ActorBase* createObjMediumGanonFireObj(ActorParam* param); // 00609E74
ActorBase* createObjMediumGanonTrident(ActorParam* param); // 00609E9C
TagCrossLavaGenerator* createTagCrossLavaGenerator(ActorParam* param); // 00609EC8
ActorBase* createTagMiniGameTowerStart(ActorParam* param); // 00609F10
ActorBase* createEnemyIronSoldierSilver(ActorParam* param); // 00609F38
ActorBase* createMassBlockColorWidthRed(ActorParam* param); // 00609F74
MojWallBreakFieldLight* createMojWallBreakFieldLight(ActorParam* param); // 00609FA0
ActorBase* createNpcTreasureHunterGrave(ActorParam* param); // 0060A010
ActorBase* createNpcTreasureHunterLight(ActorParam* param); // 0060A04C
ActorBase* createMassBlockColorWidthBlue(ActorParam* param); // 0060A088
ActorBase* createMojSwitchTileEastSquare(ActorParam* param); // 0060A0B4
ActorBase* createObjMediumGanonBallChild(ActorParam* param); // 0060A0F0
ActorBase* createObjMediumGanonMagicDark(ActorParam* param); // 0060A118
ActorBase* createTagDoorOpenCloseChecker(ActorParam* param); // 0060A144
MojCandleWallWindOutSide* createMojCandleWallWindOutSide(ActorParam* param); // 0060A208
ActorBase* createMojSwitchTileEastOctagon(ActorParam* param); // 0060A2B4
ActorBase* createMojSwitchTileSandOctagon(ActorParam* param); // 0060A2F0
ActorBase* createMojSwitchTileGanonOctagon(ActorParam* param); // 0060A32C
ActorBase* createTagActivateOnEventChecker(ActorParam* param); // 0060A368
ActorBase* createMojSwitchTileDokuroOctagon(ActorParam* param); // 0060A398

extern NpcParam sNpcMilkBarMasterUraParam;
