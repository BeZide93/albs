#pragma once

#include "Types.hpp"

class ActorBase;
class ActorParam;
class Animator;
class MassIceBlock;
class NpcAttention;
class NpcBridgeMan;
class NpcCustomer;
class NpcDanpeiUra;
class NpcDwarfUra;
struct S_0060340C;
struct S_006034A8;
struct S_00603F7C;
struct S_00603FCC;
struct S_0060406C;

// 0x948 bytes, as far as is known
struct S_0060340C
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

// 0x8b0 bytes, as far as is known
struct S_006034A8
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
    u8 unk856[0x56];
    s32 unk8AC; // 8AC
};

// 0x324 bytes, as far as is known
struct S_00603F7C
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x8b0 bytes, as far as is known
struct S_00603FCC
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x588];
    s32 unk8AC; // 8AC
};

// 0x324 bytes, as far as is known
struct S_0060406C
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

ActorBase* createNpcBirdLift(ActorParam* param); // 006033E0
NpcCustomer* createNpcCustomer(ActorParam* param); // 0060340C
NpcDwarfUra* createNpcDwarfUra(ActorParam* param); // 006034A8
ActorBase* createNpcFairyBig(ActorParam* param); // 00603564
ActorBase* createNpcFollower(ActorParam* param); // 00603590
ActorBase* createNpcGuardMan(ActorParam* param); // 006035BC
ActorBase* createNpcKokkoBig(ActorParam* param); // 006035E8
ActorBase* createNpcMobwoman(ActorParam* param); // 00603614
ActorBase* createNpcWoodGirl(ActorParam* param); // 00603640
ActorBase* createObjFireBall(ActorParam* param); // 00603668
ActorBase* createObjHookShot(ActorParam* param); // 00603694
ActorBase* createObjIceBlock(ActorParam* param); // 006036BC
ActorBase* createObjIceFloor(ActorParam* param); // 006036E8
ActorBase* createObjKeySmall(ActorParam* param); // 00603714
ActorBase* createObjKinSta10(ActorParam* param); // 00603740
ActorBase* createObjPotMagic(ActorParam* param); // 0060376C
ActorBase* createObjRentalItem(ActorParam* param); // 00603798
ActorBase* createObjSquirrel(ActorParam* param); // 006037C0
ActorBase* createObjTriForce(ActorParam* param); // 006037EC
ActorBase* createObjWirtBeam(ActorParam* param); // 00603818
ActorBase* createObjZoraFire(ActorParam* param); // 00603844
ActorBase* createAreaWarpHole(ActorParam* param); // 00603870
ActorBase* createAreaWarpTile(ActorParam* param); // 0060389C
ActorBase* createEnemyCreepee(ActorParam* param); // 006038C4
ActorBase* createEnemyDegTail(ActorParam* param); // 006038F0
ActorBase* createEnemyEyegore(ActorParam* param); // 00603918
ActorBase* createEnemyFunguin(ActorParam* param); // 00603944
ActorBase* createEnemyHipLoop(ActorParam* param); // 0060396C
ActorBase* createEnemyKodongo(ActorParam* param); // 00603998
ActorBase* createEnemyKuChase(ActorParam* param); // 006039C0
ActorBase* createEnemyOctorok(ActorParam* param); // 006039EC
ActorBase* createEnemyShooter(ActorParam* param); // 00603A18
ActorBase* createEnemySoldier(ActorParam* param); // 00603A44
ActorBase* createEnemyStalfos(ActorParam* param); // 00603A70
ActorBase* createEnemyZazakku(ActorParam* param); // 00603A9C
ActorBase* createMapFloatRoom(ActorParam* param); // 00603AC4
ActorBase* createMapPartsMove(ActorParam* param); // 00603B2C
MassIceBlock* createMassIceBlock(ActorParam* param); // 00603B98
ActorBase* createMassPillarUp(ActorParam* param); // 00603C64
ActorBase* createMojArrowWall(ActorParam* param); // 00603C90
ActorBase* createMojBoardFall(ActorParam* param); // 00603CB8
ActorBase* createMojBoardHook(ActorParam* param); // 00603CE4
ActorBase* createMojCubeBreak(ActorParam* param); // 00603D10
ActorBase* createMojDoorGanon(ActorParam* param); // 00603D3C
ActorBase* createMojDoorHouse(ActorParam* param); // 00603D64
ActorBase* createMojIcePillar(ActorParam* param); // 00603D90
ActorBase* createMojLightHole(ActorParam* param); // 00603DBC
ActorBase* createMojQuicksand(ActorParam* param); // 00603DE4
ActorBase* createMojSignboard(ActorParam* param); // 00603E10
ActorBase* createMojSwitchHit(ActorParam* param); // 00603E3C
ActorBase* createMojTelephone(ActorParam* param); // 00603E68
ActorBase* createMojTombBoneA(ActorParam* param); // 00603E94
ActorBase* createMojTrapFloat(ActorParam* param); // 00603ECC
ActorBase* createMojWarpSages(ActorParam* param); // 00603EF8
ActorBase* createMojWaterExit(ActorParam* param); // 00603F24
ActorBase* createMojWaterFlow(ActorParam* param); // 00603F50
NpcAttention* createNpcAttention(ActorParam* param); // 00603F7C
NpcBridgeMan* createNpcBridgeMan(ActorParam* param); // 00603FCC
ActorBase* createNpcCommander(ActorParam* param); // 00604040
NpcDanpeiUra* createNpcDanpeiUra(ActorParam* param); // 0060406C
