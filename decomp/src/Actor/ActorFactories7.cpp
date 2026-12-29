#include "Actor/ActorFactories7.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorFactories1C.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaChangeScene.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Enemy/EnemyAmos.hpp"
#include "Actor/Enemy/EnemyBari.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyBiri.hpp"
#include "Actor/Enemy/EnemyGoo.hpp"
#include "Actor/Enemy/EnemyHyu.hpp"
#include "Actor/Enemy/EnemyKu.hpp"
#include "Actor/Enemy/EnemyPawn.hpp"
#include "Actor/Enemy/EnemyPopo.hpp"
#include "Actor/Enemy/EnemyRopa.hpp"
#include "Actor/Enemy/EnemyRope.hpp"
#include "Actor/Enemy/EnemyStal.hpp"
#include "Actor/Enemy/EnemyTail.hpp"
#include "Actor/Enemy/EnemyZora.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Item/ObjHeart.hpp"
#include "Actor/Npc/NpcBard.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcDwarf.hpp"
#include "Actor/Npc/NpcHilda.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcInpa.hpp"
#include "Actor/Npc/NpcMaple.hpp"
#include "Actor/Npc/NpcStandardTypes.hpp"
#include "Actor/Npc/NpcThief.hpp"
#include "Actor/Npc/NpcZelda.hpp"
#include "Actor/Npc/ObjMaple.hpp"
#include "Actor/Object/MapBlock.hpp"
#include "Actor/Object/MapDungeonParts.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassFire.hpp"
#include "Actor/Object/MassGrass.hpp"
#include "Actor/Object/MassGrassBase.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassLawn.hpp"
#include "Actor/Object/MassPot.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MassTree.hpp"
#include "Actor/Object/MojBeamos.hpp"
#include "Actor/Object/MojCloud.hpp"
#include "Actor/Object/MojDiary.hpp"
#include "Actor/Object/MojFanL.hpp"
#include "Actor/Object/MojFanS.hpp"
#include "Actor/Object/MojLavaUp.hpp"
#include "Actor/Object/MojPebble.hpp"
#include "Actor/Object/MojRaft.hpp"
#include "Actor/Object/MojSwitchTileHagureOctagon.hpp"
#include "Actor/Object/MojWindL.hpp"
#include "Actor/Object/MojWindS.hpp"
#include "Actor/Object/ObjApple.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Object/ObjBombL.hpp"
#include "Actor/Object/ObjBombS.hpp"
#include "Actor/Object/ObjKokko.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Actor/Object/ObjPouch.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/TagDummy.hpp"
#include "Actor/TagHolocaustOnEventChecker.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Field/MapField.hpp"
#include "Field/MapVRBase.hpp"
#include "Field/MapVRHera.hpp"
#include "Field/MapVRSky.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_0069E70C[];
extern f32 data_0069E714;
extern f32 data_0069E718;
extern u8 data_006EA5D0[];
extern u8 data_006EA624[];
extern u8 data_006EA728[];
extern u8 data_006EB244[];
extern u8 data_006EB2C8[];
extern u8 data_006EB468[];
extern u8 data_006EB4BC[];
extern u8 data_006EB520[];
extern u8 data_006EB574[];
extern u8 data_006EB690[];
extern u8 data_006EB74C[];
extern u8 data_006EBAC4[];
extern u8 data_006EBB1C[];
extern u8 data_006EBD10[];
extern u8 data_006EBD94[];
extern u8 data_006EBDF8[];
extern u8 data_006EBE7C[];
extern u8 data_006EC090[];
extern u8 data_006EC0E4[];
extern u8 data_006EC148[];
extern u8 data_006EC19C[];
extern u8 data_006EC200[];
extern u8 data_006EC274[];
extern u8 data_006EC2D8[];
extern u8 data_006EC350[];
extern u8 data_006EC3B4[];
extern u8 data_006EC428[];
extern u8 data_006EC718[];
extern u8 data_006EC76C[];
extern u8 data_006EC7D0[];
extern u8 data_006EC824[];
extern u8 data_006EC8A4[];
extern u8 data_006EC95C[];
extern u8 data_006ED19C[];
extern u8 data_006ED214[];
extern u8 data_006ED408[];
extern u8 data_006ED480[];
extern u8 data_006ED4E4[];
extern u8 data_006ED538[];
extern u8 data_006ED724[];
extern u8 data_006ED778[];
extern u8 data_006EDA18[];
extern u8 data_006EDA9C[];
extern u8 data_006EDBE8[];
extern u8 data_006EDC6C[];
extern u8 data_006EDF88[];
extern u8 data_006EE00C[];
extern u8 data_006EE240[];
extern u8 data_006EE2C4[];
extern u8 data_006EE60C[];
extern u8 data_006EE684[];
extern u8 data_006F4C5C[];

ActorBase* createMojSwitchTileHagureOctagon(ActorParam* param)
{
    return new MojSwitchTileHagureOctagon(param);
}

ActorBase* createTagHolocaustOnEventChecker(ActorParam* param)
{
    return new TagHolocaustOnEventChecker(param);
}

ActorBase* createObjPot(ActorParam* param)
{
    return new ObjPot(param);
}

ActorBase* createEnemyKu(ActorParam* param)
{
    return new EnemyKu(param);
}

ActorBase* createMassPot(ActorParam* param)
{
    return new MassPot(param);
}

ActorBase* createMojFanL(ActorParam* param)
{
    return new MojFanL(param);
}

ActorBase* createMojFanS(ActorParam* param)
{
    return new MojFanS(param);
}

ActorBase* createMojRaft(ActorParam* param)
{
    return new MojRaft(param);
}

ActorBase* createNpcBard(ActorParam* param)
{
    return new NpcBard(param);
}

ActorBase* createNpcInpa(ActorParam* param)
{
    return new NpcInpa(param);
}

ActorBase* createObjRock(ActorParam* param)
{
    return new ObjRock(param);
}

AreaLoad* createAreaLoad(ActorParam* param)
{
    void* p = operator new(0x430);
    if (p) {
        new (p) AreaLoad(param);
        field<u8>(p, 0x424) = 0;
        field<s32>(p, 0x428) = 0;
        field<u16>(p, 0x42C) = 0;
        field<u8>(p, 0x42E) = 0;
        sCollisionMgr->removeBody((CollisionBody*)field<s32>(p, 0x40C));
        ((AreaChangeScene*)p)->getDestination((StageLocation*)((u8*)p + 0x424));
    }
    return (AreaLoad*)p;
}

ActorBase* createEnemyBee(ActorParam* param)
{
    return new EnemyBee(param);
}

ActorBase* createEnemyGoo(ActorParam* param)
{
    return new EnemyGoo(param);
}

ActorBase* createEnemyHyu(ActorParam* param)
{
    return new EnemyHyu(param);
}

ActorBase* createMapBlock(ActorParam* param)
{
    return new MapBlock(param);
}

ActorBase* createMapField(ActorParam* param)
{
    return new MapField(param);
}

MapFixed* createMapFixed(ActorParam* param)
{
    void* p = operator new(0x54C);
    if (p) {
        new (p) Actor(param);
        s32 v2 = (s32)((u8*)p + 0x40C);
        field<s32>(v2, 0x0) = 0;
        field<s32>(v2, 0x4) = 0xA;
        field<s32>(v2, 0x8) = 0;
        if (v2 + 0xC != 0) field<s32>(v2, 0x8) = v2 + 0xC;
        __aeabi_vec_ctor_nocookie_nodtor((void*)(v2 + 0xC), (void*)&constructMapEffect, 0x1C, 0xA);
        field<s32>(v2, -0x40C) = (s32)data_006EC090;
        field<s32>(v2, -0xEC) = (s32)data_006EC0E4;
        field<s32>(v2, 0x124) = 0;
        field<s32>(v2, 0x128) = 0;
        field<s32>(v2, 0x12C) = (s32)new CollisionBody();
        new ((void*)(v2 + 0x130)) sead::SafeString("MapActor");
        field<s32>(v2, 0x138) = 0;
        field<u8>(v2, 0x13C) = 0;
        ((MapFixed*)(v2 - 0x40C))->createModel();
        s32 linkCount = param->mLinkCount;
        if (linkCount != 0) linkCount = 1;
        field<u8>(v2, 0x13C) = linkCount;
        p = (void*)(v2 - 0x40C);
    }
    return (MapFixed*)p;
}

MapVRSky* createMapVRSky(ActorParam* param)
{
    void* actor_;
    void* p = operator new(0x418);
    if (!p) {
        actor_ = NULL;
    } else {
        new (p) Actor(param);
        actor_ = p;
        field<s32>(actor_, 0x0) = (s32)data_006EE49C;
        field<s32>(actor_, 0x320) = (s32)data_006EE4F0;
        field<s32>(actor_, 0x40C) = bits(param->mPosition.y);
        sSceneMgr->setClearing(false);
        field<s32>(actor_, 0x0) = (s32)data_006EC148;
        field<s32>(actor_, 0x320) = (s32)data_006EC19C;
        field<s32>(actor_, 0x410) = (s32)((MapVRBase*)actor_)->createModel(param, 0, 0);
        field<s32>(actor_, 0x414) = 0;
    }
    return (MapVRSky*)actor_;
}

MassFire* createMassFire(ActorParam* param)
{
    void* p = operator new(0x64C);
    if (p) {
        new (p) MassBase(param);
        void* actor = p;
        field<s32>(actor, 0x320) = (s32)data_006EC274;
        field<s32>(actor, 0x0) = (s32)data_006EC200;
        field<f32>(actor, 0x61C) = 0.5f;
        field<s32>(actor, 0x620) = 0;
        field<s32>(actor, 0x624) = 0;
        field<s32>(actor, 0x628) = (s32)new HitInfo();
        copy<2>((u8*)actor + 0x634, (void*)data_0069E70C);
        field<s32>(actor, 0x62C) = (s32)data_006F4C5C;
        field<s32>(actor, 0x630) = (s32)actor;
        f32 hitFunction = data_0069E714;
        f32 hitFunctionAdjust = data_0069E718;
        field<s32>(actor, 0x640) = (s32)actor;
        field<f32>(actor, 0x644) = hitFunction;
        field<f32>(actor, 0x648) = hitFunctionAdjust;
        field<s32>(actor, 0x63C) = (s32)data_006F4C5C;
        ((MassFire*)actor)->createUnits();
        field<s32>(actor, 0x2E0) |= 2;
        p = actor;
    }
    return (MassFire*)p;
}

MassLawn* createMassLawn(ActorParam* param)
{
    void* p = operator new(0x650);
    if (p) {
        new (p) MassGrassBase(param);
        void* actor = p;
        field<s32>(actor, 0x320) = (s32)data_006EC350;
        field<s32>(actor, 0x0) = (s32)data_006EC2D8;
        field<s32>(actor, 0x64C) = 0;
        ((MassBase*)actor)->createModels(param, 0, 0, 0);
        ((MassLawn*)actor)->createUnits();
        field<u8>(actor, 0x648) = 0;
        p = actor;
        field<u8>(actor, 0x649) = 1;
    }
    return (MassLawn*)p;
}

MassRock* createMassRock(ActorParam* param)
{
    void* p = operator new(0x634);
    if (p) {
        new (p) MassRock(param);
        field<s32>(p, 0x620) = 0;
        field<s32>(p, 0x624) = 0;
        field<s32>(p, 0x628) = 0;
        field<s32>(p, 0x62C) = 0;
        field<s32>(p, 0x630) = 0;
        ((MassBase*)p)->createModels(param, 0, 0, 0);
        ((MassRock*)p)->createHoleModels();
        ((MassBase*)p)->MassBase::initModelMaterial();
        ((MassRock*)p)->createUnits();
        ((MassRock*)p)->chooseRupeeRocks();
    }
    return (MassRock*)p;
}

ActorBase* createMassTree(ActorParam* param)
{
    return new MassTree(param);
}

ActorBase* createMojCloud(ActorParam* param)
{
    return new MojCloud(param);
}

ActorBase* createMojDiary(ActorParam* param)
{
    return new MojDiary(param);
}

ActorBase* createMojWindL(ActorParam* param)
{
    return new MojWindL(param);
}

ActorBase* createMojWindS(ActorParam* param)
{
    return new MojWindS(param);
}

NpcDwarf* createNpcDwarf(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcStandard(param, 5, &sNpcDwarfAnimTable[0], -1);
        void* actor = p;
        field<s32>(p, 0x0) = (s32)data_006EC8A4;
        field<s32>(p, 0x320) = (s32)data_006EC95C;
        if (!((ActorBase*)p)->isFlagOn(0)) {
            field<u8>(actor, 0x855) = 4;
            field<u8>(actor, 0x853) = 4;
            ((NpcBase*)actor)->NpcBase::playAnim(4, 0);
            ((Animator*)field<s32>(actor, 0x7AC))->update();
            ((Animator*)field<s32>(actor, 0x7AC))->apply((ActorModel*)field<s32>(actor, 0x7A0), 0);
            field<s32>(actor, 0x8AC) |= 0x410;
        }
        ((NpcBase*)actor)->setParam(&sNpcDwarfParam);
        p = actor;
    }
    return (NpcDwarf*)p;
}

ActorBase* createNpcHilda(ActorParam* param)
{
    return new NpcHilda(param);
}

ActorBase* createNpcHinox(ActorParam* param)
{
    return new NpcHinox(param);
}

ActorBase* createNpcMaple(ActorParam* param)
{
    return new NpcMaple(param);
}

ActorBase* createNpcThief(ActorParam* param)
{
    return new NpcThief(param);
}

ActorBase* createNpcZelda(ActorParam* param)
{
    return new NpcZelda(param);
}

ActorBase* createObjApple(ActorParam* param)
{
    return new ObjApple(param);
}

ActorBase* createObjArrow(ActorParam* param)
{
    return new ObjArrow(param);
}

ActorBase* createObjBombL(ActorParam* param)
{
    return new ObjBombL(param);
}

ActorBase* createObjBombS(ActorParam* param)
{
    return new ObjBombS(param);
}

ActorBase* createObjFairy(ActorParam* param)
{
    return new ObjFairy(param);
}

ActorBase* createObjHeart(ActorParam* param)
{
    return new ObjHeart(param);
}

ActorBase* createObjKokko(ActorParam* param)
{
    return new ObjKokko(param);
}

ActorBase* createObjMaple(ActorParam* param)
{
    return new ObjMaple(param);
}

ActorBase* createObjPouch(ActorParam* param)
{
    return new ObjPouch(param);
}

ActorBase* createObjRupee(ActorParam* param)
{
    return new ObjRupee(param);
}

ActorBase* createTagDummy(ActorParam* param)
{
    return new TagDummy(param);
}

ActorBase* createEnemyAmos(ActorParam* param)
{
    return new EnemyAmos(param);
}

ActorBase* createEnemyBari(ActorParam* param)
{
    return new EnemyBari(param, &sEnemyKatabariParam);
}

ActorBase* createEnemyBiri(ActorParam* param)
{
    return new EnemyBiri(param, &sEnemyKatabiriParam);
}

ActorBase* createEnemyPawn(ActorParam* param)
{
    return new EnemyPawn(param);
}

ActorBase* createEnemyPopo(ActorParam* param)
{
    return new EnemyPopo(param);
}

ActorBase* createEnemyRopa(ActorParam* param)
{
    return new EnemyRopa(param);
}

ActorBase* createEnemyRope(ActorParam* param)
{
    return new EnemyRope(param);
}

ActorBase* createEnemyStal(ActorParam* param)
{
    return new EnemyStal(param);
}

ActorBase* createEnemyTail(ActorParam* param)
{
    return new EnemyTail(param);
}

ActorBase* createEnemyZora(ActorParam* param)
{
    return new EnemyZora(param);
}

ActorBase* createMapVRHera(ActorParam* param)
{
    return new MapVRHera(param);
}

MassGrass* createMassGrass(ActorParam* param)
{
    void* p = operator new(0x650);
    if (p) {
        new (p) MassGrass(param);
        field<s32>(p, 0x64C) = 0;
        ((MassBase*)p)->createModels(param, 0, 0, 0);
        ((MassGrass*)p)->createUnits();
    }
    return (MassGrass*)p;
}

ActorBase* createMassRupee(ActorParam* param)
{
    return new MassRupee(param);
}

ActorBase* createMojBeamos(ActorParam* param)
{
    return new MojBeamos(param);
}

ActorBase* createMojLavaUp(ActorParam* param)
{
    return new MojLavaUp(param);
}

ActorBase* createMojPebble(ActorParam* param)
{
    return new MojPebble(param);
}
