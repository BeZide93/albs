#include "Actor/ActorFactories1.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/ActorFactories7.hpp"
#include "Actor/AreaThunder.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Enemy/EnemyBubble.hpp"
#include "Actor/Enemy/EnemyClione.hpp"
#include "Actor/Enemy/EnemyCoppi.hpp"
#include "Actor/Enemy/EnemyCrowly.hpp"
#include "Actor/Enemy/EnemyGapura.hpp"
#include "Actor/Enemy/EnemyGeeze.hpp"
#include "Actor/Enemy/EnemyGhini.hpp"
#include "Actor/Enemy/EnemyGibdo.hpp"
#include "Actor/Enemy/EnemyGiibo.hpp"
#include "Actor/Enemy/EnemyGooze.hpp"
#include "Actor/Enemy/EnemyHinox.hpp"
#include "Actor/Enemy/EnemyHover.hpp"
#include "Actor/Enemy/EnemyKeese.hpp"
#include "Actor/Enemy/EnemyKuLand.hpp"
#include "Actor/Enemy/EnemyLeever.hpp"
#include "Actor/Enemy/EnemyLynel.hpp"
#include "Actor/Enemy/EnemyOmugai.hpp"
#include "Actor/Enemy/EnemyPamet.hpp"
#include "Actor/Enemy/EnemyPeace.hpp"
#include "Actor/Enemy/EnemyTainon.hpp"
#include "Actor/Enemy/EnemyTendol.hpp"
#include "Actor/Enemy/ObjJavelin.hpp"
#include "Actor/Npc/NpcBardLute.hpp"
#include "Actor/Npc/NpcBardUra.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcClimber.hpp"
#include "Actor/Npc/NpcLakeMan.hpp"
#include "Actor/Npc/NpcMaskMan.hpp"
#include "Actor/Npc/NpcOldLady.hpp"
#include "Actor/Npc/NpcScholar.hpp"
#include "Actor/Npc/NpcSoldier.hpp"
#include "Actor/Object/MapDungeon.hpp"
#include "Actor/Object/MassFloorBg.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/MojBarrier.hpp"
#include "Actor/Object/MojBossSand.hpp"
#include "Actor/Object/MojCurtain.hpp"
#include "Actor/Object/MojDoorBoss.hpp"
#include "Actor/Object/MojDoorKey.hpp"
#include "Actor/Object/MojDoorOre.hpp"
#include "Actor/Object/MojEyeStand.hpp"
#include "Actor/Object/MojIceCube.hpp"
#include "Actor/Object/MojLiftIce.hpp"
#include "Actor/Object/MojMokuzou.hpp"
#include "Actor/Object/MojOutFanL.hpp"
#include "Actor/Object/MojOutFanS.hpp"
#include "Actor/Object/MojPillarUp.hpp"
#include "Actor/Object/MojSunlight.hpp"
#include "Actor/Object/ObjBombIce.hpp"
#include "Actor/Object/ObjCrystal.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjGoroIwa.hpp"
#include "Actor/Object/ObjHonekko.hpp"
#include "Actor/Object/ObjPendant.hpp"
#include "Actor/Object/ObjPicture.hpp"
#include "Actor/Object/ObjSandRod.hpp"
#include "Actor/Object/ObjTornade.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Field/MapVRBase.hpp"
#include "Field/MapVRSimple.hpp"
#include "Library/Applet.hpp"
#include "Library/Gfx/GlState.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006C58F4[];
extern u8 data_006C5978[];
extern u8 data_006C59DC[];
extern u8 data_006C5A60[];
extern u8 data_006C5C94[];
extern u8 data_006C5D18[];
extern u8 data_006C5D7C[];
extern u8 data_006C5E00[];
extern u8 data_006C6204[];
extern u8 data_006C6288[];
extern u8 data_006C6A8C[];
extern u8 data_006C6AE0[];
extern u8 data_006C6B44[];
extern u8 data_006C6B98[];
extern u8 data_006C6BFC[];
extern u8 data_006C6CB4[];
extern u8 data_006C6E34[];
extern u8 data_006C6EEC[];
extern u8 data_006C6F50[];
extern u8 data_006C7008[];
extern u8 data_006C706C[];
extern u8 data_006C7124[];
extern u8 data_006C7188[];
extern u8 data_006C7240[];
extern u8 data_006C73C0[];
extern u8 data_006C7438[];
extern u8 data_006C76E8[];
extern u8 data_006C7760[];
extern u8 data_006C86EC[];
extern u8 data_006C8770[];
extern u8 data_006C8924[];
extern u8 data_006C8978[];
extern u8 data_006C91A0[];
extern u8 data_006C925C[];

s32 nngx::updateClientVertexSource(s32 attribute)
{
    nngx::GlState* state = sGlState;
    if (attribute == 16) {
        state->mElementSource = 0;
        state->mElementAddress = 0;
        return 0;
    }
    s32 source = (s32)((u8*)state + attribute * 4 + 0x6A0);
    nngx::VertexAttribute* vertexAttribute = &state->mVertexAttributes[attribute];
    s32 pointer = vertexAttribute->mPointer;
    field<s32>(source, 0x4) = pointer;
    field<s32>(source, 0x4C) = pointer;
    s32 type = vertexAttribute->mType;
    s32 typeSize = type == 0x1400 || type - 0x1400 == 1 ? 1 : (type - 0x1401 == 1 ? 2 : (type - 0x1401 != 5 ? 0 : 4));
    s32 stride = vertexAttribute->mStride;
    if (stride == 0) stride = vertexAttribute->mSize * typeSize;
    field<s32>(source, 0x8C) = stride;
    return typeSize;
}

ActorBase* createEnemyCoppi(ActorParam* param)
{
    return new EnemyCoppi((const char*)param);
}

ActorBase* createEnemyGeeze(ActorParam* param)
{
    return new EnemyGeeze(param);
}

ActorBase* createEnemyGhini(ActorParam* param)
{
    return new EnemyGhini(param);
}

ActorBase* createEnemyGibdo(ActorParam* param)
{
    return new EnemyGibdo(param);
}

ActorBase* createEnemyGiibo(ActorParam* param)
{
    return new EnemyGiibo(param);
}

ActorBase* createEnemyGooze(ActorParam* param)
{
    return new EnemyGooze(param);
}

ActorBase* createEnemyHinox(ActorParam* param)
{
    return new EnemyHinox(param);
}

ActorBase* createEnemyHover(ActorParam* param)
{
    return new EnemyHover(param);
}

ActorBase* createEnemyKeese(ActorParam* param)
{
    return new EnemyKeese(param);
}

ActorBase* createEnemyLynel(ActorParam* param)
{
    return new EnemyLynel(param);
}

ActorBase* createEnemyPamet(ActorParam* param)
{
    return new EnemyPamet(param);
}

ActorBase* createEnemyPeace(ActorParam* param)
{
    return new EnemyPeace(param);
}

ActorBase* createMapDungeon(ActorParam* param)
{
    return new MapDungeon(param);
}

ActorBase* createMojBarrier(ActorParam* param)
{
    return new MojBarrier(param);
}

ActorBase* createMojCurtain(ActorParam* param)
{
    return new MojCurtain(param);
}

ActorBase* createMojDoorKey(ActorParam* param)
{
    return new MojDoorKey(param);
}

ActorBase* createMojDoorOre(ActorParam* param)
{
    return new MojDoorOre(param);
}

ActorBase* createMojIceCube(ActorParam* param)
{
    return new MojIceCube(param);
}

ActorBase* createMojLiftIce(ActorParam* param)
{
    return new MojLiftIce(param);
}

ActorBase* createMojMokuzou(ActorParam* param)
{
    return new MojMokuzou(param);
}

ActorBase* createMojOutFanL(ActorParam* param)
{
    return new MojOutFanL(param);
}

ActorBase* createMojOutFanS(ActorParam* param)
{
    return new MojOutFanS(param);
}

NpcBardUra* createNpcBardUra(ActorParam* param)
{
    void* actor = operator new(0x98C);
    if (actor) {
        new (actor) NpcBardUra(param, 2, &sNpcStandardTalkAnimTable[0], -1);
        ((NpcBase*)actor)->setParam(&sNpcBardUraParam);
        field<s32>(actor, 0x8AC) |= 16;
    }
    return (NpcBardUra*)actor;
}

ActorBase* createNpcClimber(ActorParam* param)
{
    return new NpcClimber(param);
}

NpcLakeMan* createNpcLakeMan(ActorParam* param)
{
    void* actor = operator new(0x98C);
    if (actor) {
        new (actor) NpcLakeMan(param, 4, &sNpcLakeManAnimTable[0], -1);
        field<u8>(actor, 0x911) = 3;
        ((NpcBase*)actor)->setParam(&sNpcLakeManParam);
        field<s32>(actor, 0x8AC) |= 32;
    }
    return (NpcLakeMan*)actor;
}

NpcMaskMan* createNpcMaskMan(ActorParam* param)
{
    void* actor = operator new(0x98C);
    if (actor) {
        new (actor) NpcMaskMan(param, 3, &sNpcStandardStepAnimTable[0], -1);
        ((NpcBase*)actor)->setParam(&sNpcMaskManParam);
    }
    return (NpcMaskMan*)actor;
}

ActorBase* createNpcOldLady(ActorParam* param)
{
    void* actor = operator new(0x98C);
    if (actor) {
        new (actor) NpcOldLady(param, 5, &sNpcOldLadyAnimTable[0], 4);
        ((NpcBase*)actor)->setParam(&sNpcOldLadyParam);
        field<f32>(actor, 0x8B8) = 0.08f;
        field<s32>(actor, 0x938) = 0x38E38E0;
        field<s32>(actor, 0x93C) = 0xE38E380;
        field<s32>(actor, 0x940) = 0xB60B60;
        field<s32>(actor, 0x944) = 0x2D82D80;
    }
    return (ActorBase*)actor;
}

NpcScholar* createNpcScholar(ActorParam* param)
{
    void* actor = operator new(0x98C);
    if (actor) {
        new (actor) NpcScholar(param, 3, &sNpcStandardStepAnimTable[0], -1);
        ((NpcBase*)actor)->setParam(&sNpcScholarParam);
    }
    return (NpcScholar*)actor;
}

ActorBase* createNpcSoldier(ActorParam* param)
{
    return new NpcSoldier(param);
}

ActorBase* createObjBombIce(ActorParam* param)
{
    return new ObjBombIce(param);
}

ActorBase* createObjCrystal(ActorParam* param)
{
    return new ObjCrystal(param);
}

ActorBase* createObjEyeBall(ActorParam* param)
{
    return new ObjEyeBall(param);
}

ActorBase* createObjGoroIwa(ActorParam* param)
{
    return new ObjGoroIwa(param);
}

ActorBase* createObjHonekko(ActorParam* param)
{
    return new ObjHonekko(param);
}

ActorBase* createObjJavelin(ActorParam* param)
{
    return new ObjJavelin(param);
}

ActorBase* createObjPendant(ActorParam* param)
{
    return new ObjPendant(param);
}

ActorBase* createObjPicture(ActorParam* param)
{
    return new ObjPicture(param);
}

ActorBase* createObjSandRod(ActorParam* param)
{
    return new ObjSandRod(param);
}

ActorBase* createObjTornade(ActorParam* param)
{
    return new ObjTornade(param);
}

ActorBase* createAreaThunder(ActorParam* param)
{
    return new AreaThunder(param);
}

ActorBase* createEnemyBubble(ActorParam* param)
{
    return new EnemyBubble(param);
}

ActorBase* createEnemyClione(ActorParam* param)
{
    return new EnemyClione(param);
}

ActorBase* createEnemyCrowly(ActorParam* param)
{
    return new EnemyCrowly(param);
}

ActorBase* createEnemyGapura(ActorParam* param)
{
    return new EnemyGapura(param);
}

ActorBase* createEnemyKuLand(ActorParam* param)
{
    return new EnemyKuLand(param);
}

ActorBase* createEnemyLeever(ActorParam* param)
{
    return new EnemyLeever(param);
}

ActorBase* createEnemyMedium(ActorParam* param)
{
    return new EnemyMedium(param);
}

ActorBase* createEnemyOmugai(ActorParam* param)
{
    return new EnemyOmugai(param);
}

ActorBase* createEnemyTainon(ActorParam* param)
{
    return new EnemyTainon(param);
}

ActorBase* createEnemyTendol(ActorParam* param)
{
    return new EnemyTendol(param);
}

MapVRSimple* createMapVRSimple(ActorParam* param)
{
    void* actor_;
    void* memory = operator new(0x418);
    if (!memory) {
        actor_ = NULL;
    } else {
        new (memory) Actor(param);
        actor_ = memory;
        field<s32>(actor_, 0x0) = (s32)data_006EE49C;
        field<s32>(actor_, 0x320) = (s32)data_006EE4F0;
        field<s32>(actor_, 0x40C) = bits(param->mPosition.y);
        sSceneMgr->setClearing(false);
        field<s32>(actor_, 0x0) = (s32)data_006C8924;
        field<s32>(actor_, 0x320) = (s32)data_006C8978;
        field<s32>(actor_, 0x410) = (s32)((MapVRBase*)actor_)->createModel(param, 0, 0);
        field<s32>(actor_, 0x414) = param->mArgs[0];
    }
    return (MapVRSimple*)actor_;
}

ActorBase* createMassFloorBg(ActorParam* param)
{
    return new MassFloorBg(param);
}

ActorBase* createMassTileIce(ActorParam* param)
{
    return new MassTileIce(param);
}

ActorBase* createMojBossSand(ActorParam* param)
{
    return new MojBossSand(param);
}

ActorBase* createMojDoorBoss(ActorParam* param)
{
    return new MojDoorBoss(param);
}

ActorBase* createMojEyeStand(ActorParam* param)
{
    return new MojEyeStand(param);
}

ActorBase* createMojPillarUp(ActorParam* param)
{
    return new MojPillarUp(param);
}

ActorBase* createMojSunlight(ActorParam* param)
{
    return new MojSunlight(param);
}

ActorBase* createNpcBardLute(ActorParam* param)
{
    return new NpcBardLute(param);
}
