#pragma once

#include "Actor/AreaLoad.hpp"
#include "Types.hpp"

class ActorBase;
class ActorParam;
class Animator;
class MapFixed;
class MapVRSky;
class MassFire;
class MassGrass;
class MassLawn;
class MassRock;
class NpcAnimEntry;
class NpcDwarf;
class NpcParam;
struct S_0060A600;
struct S_0060A774;
struct S_0060A858;
struct S_0060ABE8;

// 0x430 bytes, as far as is known
struct S_0060A600
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0xe8];
    s32 unk40C; // 40C
    u8 unk410[0x14];
    StageLocation unk424; // 424
};

// 0x59 bytes, as far as is known
struct S_0060A774
{
    u8 unk0[0x58];
    u8 unk58; // 58
};

// 0x8b0 bytes, as far as is known
struct S_0060ABE8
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

// 0x418 bytes, as far as is known
struct S_0060A858
{
    s32 unk0; // 0
    u8 unk4[0x31c];
    s32 unk320; // 320
    u8 unk324[0xe8];
    s32 unk40C; // 40C
    s32 unk410; // 410
    s32 unk414; // 414
};

ActorBase* createMojSwitchTileHagureOctagon(ActorParam* param); // 0060A3D4
ActorBase* createTagHolocaustOnEventChecker(ActorParam* param); // 0060A410
ActorBase* createObjPot(ActorParam* param); // 0060A444
ActorBase* createEnemyKu(ActorParam* param); // 0060A470
ActorBase* createMassPot(ActorParam* param); // 0060A4A8
ActorBase* createMojFanL(ActorParam* param); // 0060A4D4
ActorBase* createMojFanS(ActorParam* param); // 0060A50C
ActorBase* createMojRaft(ActorParam* param); // 0060A544
ActorBase* createNpcBard(ActorParam* param); // 0060A56C
ActorBase* createNpcInpa(ActorParam* param); // 0060A5A8
ActorBase* createObjRock(ActorParam* param); // 0060A5D4
AreaLoad* createAreaLoad(ActorParam* param); // 0060A600
ActorBase* createEnemyBee(ActorParam* param); // 0060A67C
ActorBase* createEnemyGoo(ActorParam* param); // 0060A6A8
ActorBase* createEnemyHyu(ActorParam* param); // 0060A6E0
ActorBase* createMapBlock(ActorParam* param); // 0060A71C
ActorBase* createMapField(ActorParam* param); // 0060A748
MapFixed* createMapFixed(ActorParam* param); // 0060A774
MapVRSky* createMapVRSky(ActorParam* param); // 0060A858
MassFire* createMassFire(ActorParam* param); // 0060A8F0
MassLawn* createMassLawn(ActorParam* param); // 0060A9C4
MassRock* createMassRock(ActorParam* param); // 0060AA40
ActorBase* createMassTree(ActorParam* param); // 0060AAF8
ActorBase* createMojCloud(ActorParam* param); // 0060AB24
ActorBase* createMojDiary(ActorParam* param); // 0060AB4C
ActorBase* createMojWindL(ActorParam* param); // 0060AB78
ActorBase* createMojWindS(ActorParam* param); // 0060ABB0
NpcDwarf* createNpcDwarf(ActorParam* param); // 0060ABE8
ActorBase* createNpcHilda(ActorParam* param); // 0060ACA4
ActorBase* createNpcHinox(ActorParam* param); // 0060ACD0
ActorBase* createNpcMaple(ActorParam* param); // 0060ACFC
ActorBase* createNpcThief(ActorParam* param); // 0060AD24
ActorBase* createNpcZelda(ActorParam* param); // 0060AD50
ActorBase* createObjApple(ActorParam* param); // 0060AD78
ActorBase* createObjArrow(ActorParam* param); // 0060ADA4
ActorBase* createObjBombL(ActorParam* param); // 0060ADD0
ActorBase* createObjBombS(ActorParam* param); // 0060ADF8
ActorBase* createObjFairy(ActorParam* param); // 0060AE34
ActorBase* createObjHeart(ActorParam* param); // 0060AE60
ActorBase* createObjKokko(ActorParam* param); // 0060AE8C
ActorBase* createObjMaple(ActorParam* param); // 0060AEC4
ActorBase* createObjPouch(ActorParam* param); // 0060AF00
ActorBase* createObjRupee(ActorParam* param); // 0060AF28
ActorBase* createTagDummy(ActorParam* param); // 0060AF54
ActorBase* createEnemyAmos(ActorParam* param); // 0060AF90
ActorBase* createEnemyBari(ActorParam* param); // 0060AFB8
ActorBase* createEnemyBiri(ActorParam* param); // 0060AFF8
ActorBase* createEnemyPawn(ActorParam* param); // 0060B038
ActorBase* createEnemyPopo(ActorParam* param); // 0060B064
ActorBase* createEnemyRopa(ActorParam* param); // 0060B090
ActorBase* createEnemyRope(ActorParam* param); // 0060B0BC
ActorBase* createEnemyStal(ActorParam* param); // 0060B0F4
ActorBase* createEnemyTail(ActorParam* param); // 0060B120
ActorBase* createEnemyZora(ActorParam* param); // 0060B14C
ActorBase* createMapVRHera(ActorParam* param); // 0060B184
MassGrass* createMassGrass(ActorParam* param); // 0060B1AC
ActorBase* createMassRupee(ActorParam* param); // 0060B21C
ActorBase* createMojBeamos(ActorParam* param); // 0060B248
ActorBase* createMojLavaUp(ActorParam* param); // 0060B274
ActorBase* createMojPebble(ActorParam* param); // 0060B2A0

extern u8 data_006EE49C[];
extern u8 data_006EE4F0[];
extern NpcAnimEntry sNpcDwarfAnimTable[5];
extern NpcParam sNpcDwarfParam;
