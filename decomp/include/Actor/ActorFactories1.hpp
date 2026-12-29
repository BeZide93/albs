#pragma once

#include "Types.hpp"

class ActorBase;
class ActorParam;
class MapVRSimple;
class NpcAnimEntry;
class NpcBardUra;
class NpcLakeMan;
class NpcMaskMan;
class NpcParam;
class NpcScholar;
struct S_00602B90;
struct S_00602C2C;
struct S_00602CA4;
struct S_00602DA4;
struct S_006031E8;

// 0x8b0 bytes, as far as is known
struct S_00602B90
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x588];
    s32 unk8AC; // 8AC
};

// 0x914 bytes, as far as is known
struct S_00602C2C
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0x588];
    s32 unk8AC; // 8AC
    u8 unk8B0[0x61];
    u8 unk911; // 911
    u8 unk912[0x2];
};

// 0x324 bytes, as far as is known
struct S_00602CA4
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x324 bytes, as far as is known
struct S_00602DA4
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
};

// 0x418 bytes, as far as is known
struct S_006031E8
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0xe8];
    s32 unk40C; // 40C
    s32 unk410; // 410
    s32 unk414; // 414
};

namespace nngx { s32 updateClientVertexSource(s32 attribute); } // 006026E0
ActorBase* createEnemyCoppi(ActorParam* param); // 00602770
ActorBase* createEnemyGeeze(ActorParam* param); // 0060279C
ActorBase* createEnemyGhini(ActorParam* param); // 006027D8
ActorBase* createEnemyGibdo(ActorParam* param); // 00602814
ActorBase* createEnemyGiibo(ActorParam* param); // 00602840
ActorBase* createEnemyGooze(ActorParam* param); // 0060286C
ActorBase* createEnemyHinox(ActorParam* param); // 006028A8
ActorBase* createEnemyHover(ActorParam* param); // 006028E4
ActorBase* createEnemyKeese(ActorParam* param); // 0060290C
ActorBase* createEnemyLynel(ActorParam* param); // 00602938
ActorBase* createEnemyPamet(ActorParam* param); // 00602960
ActorBase* createEnemyPeace(ActorParam* param); // 0060298C
ActorBase* createMapDungeon(ActorParam* param); // 006029C4
ActorBase* createMojBarrier(ActorParam* param); // 006029F0
ActorBase* createMojCurtain(ActorParam* param); // 00602A1C
ActorBase* createMojDoorKey(ActorParam* param); // 00602A48
ActorBase* createMojDoorOre(ActorParam* param); // 00602A74
ActorBase* createMojIceCube(ActorParam* param); // 00602AA0
ActorBase* createMojLiftIce(ActorParam* param); // 00602ACC
ActorBase* createMojMokuzou(ActorParam* param); // 00602AF8
ActorBase* createMojOutFanL(ActorParam* param); // 00602B20
ActorBase* createMojOutFanS(ActorParam* param); // 00602B58
NpcBardUra* createNpcBardUra(ActorParam* param); // 00602B90
ActorBase* createNpcClimber(ActorParam* param); // 00602C00
NpcLakeMan* createNpcLakeMan(ActorParam* param); // 00602C2C
NpcMaskMan* createNpcMaskMan(ActorParam* param); // 00602CA4
ActorBase* createNpcOldLady(ActorParam* param); // 00602D08
NpcScholar* createNpcScholar(ActorParam* param); // 00602DA4
ActorBase* createNpcSoldier(ActorParam* param); // 00602E08
ActorBase* createObjBombIce(ActorParam* param); // 00602E34
ActorBase* createObjCrystal(ActorParam* param); // 00602E70
ActorBase* createObjEyeBall(ActorParam* param); // 00602E98
ActorBase* createObjGoroIwa(ActorParam* param); // 00602EC0
ActorBase* createObjHonekko(ActorParam* param); // 00602EEC
ActorBase* createObjJavelin(ActorParam* param); // 00602F24
ActorBase* createObjPendant(ActorParam* param); // 00602F50
ActorBase* createObjPicture(ActorParam* param); // 00602F7C
ActorBase* createObjSandRod(ActorParam* param); // 00602FA8
ActorBase* createObjTornade(ActorParam* param); // 00602FD0
ActorBase* createAreaThunder(ActorParam* param); // 00602FFC
ActorBase* createEnemyBubble(ActorParam* param); // 00603028
ActorBase* createEnemyClione(ActorParam* param); // 00603054
ActorBase* createEnemyCrowly(ActorParam* param); // 0060307C
ActorBase* createEnemyGapura(ActorParam* param); // 006030A8
ActorBase* createEnemyKuLand(ActorParam* param); // 006030D4
ActorBase* createEnemyLeever(ActorParam* param); // 006030FC
ActorBase* createEnemyMedium(ActorParam* param); // 00603128
ActorBase* createEnemyOmugai(ActorParam* param); // 00603154
ActorBase* createEnemyTainon(ActorParam* param); // 00603180
ActorBase* createEnemyTendol(ActorParam* param); // 006031BC
MapVRSimple* createMapVRSimple(ActorParam* param); // 006031E8
ActorBase* createMassFloorBg(ActorParam* param); // 00603280
ActorBase* createMassTileIce(ActorParam* param); // 006032A8
ActorBase* createMojBossSand(ActorParam* param); // 006032D4
ActorBase* createMojDoorBoss(ActorParam* param); // 00603300
ActorBase* createMojEyeStand(ActorParam* param); // 00603328
ActorBase* createMojPillarUp(ActorParam* param); // 00603354
ActorBase* createMojSunlight(ActorParam* param); // 0060337C
ActorBase* createNpcBardLute(ActorParam* param); // 006033A4

extern NpcAnimEntry sNpcStandardTalkAnimTable[2];
extern NpcAnimEntry sNpcOldLadyAnimTable[5];
extern NpcAnimEntry sNpcLakeManAnimTable[4];
extern NpcParam sNpcOldLadyParam;
extern NpcParam sNpcLakeManParam;
extern NpcParam sNpcMaskManParam;
extern NpcParam sNpcScholarParam;
extern NpcParam sNpcBardUraParam;
