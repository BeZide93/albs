#pragma once

#include "Scene/TitleTriforce.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorBase;
class ActorParam;
class EnemyParam;
class MassGrassHole;
class NpcGossipMan;
class NpcMaskWoman;
class NpcMiddleMan;
class NpcMobManUra;
class NpcPriestUra;
class ObjDemonBlue;
struct S_00604128;
struct S_006041B8;
struct S_0060421C;
struct S_00604280;
struct S_006042E4;
struct S_00604598;
struct S_00604598_;
struct S_00604598_2D0;
class TagEnvEffect;

// 0x324 bytes, as far as is known
struct S_00604128
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_006041B8
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_0060421C
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00604280
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_006042E4
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x2a bytes, as far as is known
struct S_00604598_
{
    u8 unk0[0x28];
    s16 unk28; // 28
};

// 0x14 bytes, as far as is known
struct S_00604598_2D0
{
    u8 unk0[0xc];
    sead::SafeString unkC; // C
};

// 0x4b8 bytes, as far as is known
struct S_00604598
{
    s32 unk0; // 0
    u8 unk4[0x2cc];
    S_00604598_2D0* unk2D0; // 2D0
    u8 unk2D4[0x4c];
    TitleTriforce unk320; // 320
};

ActorBase* createNpcGameKokko(ActorParam* param); // 006040D0
ActorBase* createNpcGameTower(ActorParam* param); // 006040FC
NpcGossipMan* createNpcGossipMan(ActorParam* param); // 00604128
ActorBase* createNpcHintGhost(ActorParam* param); // 0060418C
NpcMaskWoman* createNpcMaskWoman(ActorParam* param); // 006041B8
NpcMiddleMan* createNpcMiddleMan(ActorParam* param); // 0060421C
NpcMobManUra* createNpcMobManUra(ActorParam* param); // 00604280
NpcPriestUra* createNpcPriestUra(ActorParam* param); // 006042E4
ActorBase* createNpcSahasGirl(ActorParam* param); // 00604348
ActorBase* createNpcZeldaDemo(ActorParam* param); // 00604374
ActorBase* createObjBoomerang(ActorParam* param); // 006043A0
ObjDemonBlue* createObjDemonBlue(ActorParam* param); // 006043E4
ActorBase* createObjGrassLift(ActorParam* param); // 00604440
ActorBase* createObjJewelMask(ActorParam* param); // 0060446C
ActorBase* createObjLynelFire(ActorParam* param); // 00604498
ActorBase* createObjRupeeGold(ActorParam* param); // 006044C0
ActorBase* createObjScarecrow(ActorParam* param); // 006044EC
ActorBase* createObjShockWave(ActorParam* param); // 00604514
ActorBase* createObjSwordBeam(ActorParam* param); // 00604540
ActorBase* createPlayerObject(ActorParam* param); // 0060456C
TagEnvEffect* createTagEnvEffect(ActorParam* param); // 00604598
ActorBase* createTagEventTalk(ActorParam* param); // 00604654
ActorBase* createTagItemEvent(ActorParam* param); // 00604680
ActorBase* createAreaEventTalk(ActorParam* param); // 00604710
ActorBase* createAreaFirstSave(ActorParam* param); // 00604738
ActorBase* createEnemyBombZako(ActorParam* param); // 00604760
ActorBase* createEnemyBuzzBlob(ActorParam* param); // 0060478C
ActorBase* createEnemyDeadRock(ActorParam* param); // 006047B8
ActorBase* createEnemyDeguRock(ActorParam* param); // 006047E4
ActorBase* createEnemyDeviland(ActorParam* param); // 00604810
ActorBase* createEnemyGigabari(ActorParam* param); // 0060483C
ActorBase* createEnemyGueldMan(ActorParam* param); // 0060487C
ActorBase* createEnemyHockBock(ActorParam* param); // 006048A8
ActorBase* createEnemyIceHinox(ActorParam* param); // 006048D0
ActorBase* createEnemyIronBall(ActorParam* param); // 0060490C
ActorBase* createEnemyKatabari(ActorParam* param); // 00604938
ActorBase* createEnemyKatabiri(ActorParam* param); // 00604978
ActorBase* createEnemyKyameron(ActorParam* param); // 006049B8
ActorBase* createEnemyLikeLike(ActorParam* param); // 006049E0
ActorBase* createEnemyMoldworm(ActorParam* param); // 00604A0C
ActorBase* createEnemyNuranuru(ActorParam* param); // 00604A34
ActorBase* createEnemySandBoss(ActorParam* param); // 00604A5C
ActorBase* createEnemyTektight(ActorParam* param); // 00604A88
ActorBase* createEnemyTogegoma(ActorParam* param); // 00604AB4
ActorBase* createEnemyWirtBody(ActorParam* param); // 00604AE0
ActorBase* createMapFloatFloor(ActorParam* param); // 00604B0C
ActorBase* createMapPartsFixed(ActorParam* param); // 00604B80
ActorBase* createMapSagesPlace(ActorParam* param); // 00604BE0
MassGrassHole* createMassGrassHole(ActorParam* param); // 00604C0C
ActorBase* createMiniGameRSMgr(ActorParam* param); // 00604CC8
ActorBase* createMiniGameRSObj(ActorParam* param); // 00604CF4
ActorBase* createMiniGameRSPot(ActorParam* param); // 00604D20
ActorBase* createMojBlockBound(ActorParam* param); // 00604D4C
ActorBase* createMojCandleWall(ActorParam* param); // 00604D78
ActorBase* createMojCrossBoard(ActorParam* param); // 00604DA4
ActorBase* createMojDoorChurch(ActorParam* param); // 00604DD0
ActorBase* createMojDoorHyrule(ActorParam* param); // 00604DF8
ActorBase* createMojDoorSwitch(ActorParam* param); // 00604E20
ActorBase* createMojHeartPaint(ActorParam* param); // 00604E5C
ActorBase* createMojJumpStandL(ActorParam* param); // 00604E88

extern EnemyParam sEnemyKatabiriParam;
extern EnemyParam sEnemyKatabariParam;
