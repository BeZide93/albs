#include "Actor/ActorFactories2.hpp"

#include "Actor/ActorFactories4.hpp"
#include "Actor/AreaBellReject.hpp"
#include "Actor/AreaChangeClip.hpp"
#include "Actor/AreaSimpleTalk.hpp"
#include "Actor/AreaSwitchCube.hpp"
#include "Actor/Boss/EnemyJewelRock.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumFire.hpp"
#include "Actor/CourseWork.hpp"
#include "Actor/Enemy/EnemyForestPoe.hpp"
#include "Actor/Enemy/EnemyIceBubble.hpp"
#include "Actor/Enemy/EnemyRupeeLike.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcBlacksmith.hpp"
#include "Actor/Npc/NpcDressWoman.hpp"
#include "Actor/Npc/NpcGhostGanon.hpp"
#include "Actor/Npc/NpcMaskPriest.hpp"
#include "Actor/Npc/NpcMiddleLady.hpp"
#include "Actor/Npc/NpcOldLadyUra.hpp"
#include "Actor/Npc/NpcPriestGirl.hpp"
#include "Actor/Npc/NpcSahasrahla.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Npc/NpcWoodcutter.hpp"
#include "Actor/Object/MapFloatAlways.hpp"
#include "Actor/Object/MapSurfaceRoom.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassShrubBase.hpp"
#include "Actor/Object/MassShrubLight.hpp"
#include "Actor/Object/MojCandleFloor.hpp"
#include "Actor/Object/MojDoorChurchS.hpp"
#include "Actor/Object/MojGuruGuruBar.hpp"
#include "Actor/Object/MojJumpStandS.hpp"
#include "Actor/Object/MojRentalHouse.hpp"
#include "Actor/Object/MojRupeePaint.hpp"
#include "Actor/Object/MojStatueHint.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/MojSwitchPull.hpp"
#include "Actor/Object/MojSwitchStep.hpp"
#include "Actor/Object/MojSwitchWater.hpp"
#include "Actor/Object/MojTileTornado.hpp"
#include "Actor/Object/MojTombNormal.hpp"
#include "Actor/Object/MojTombStairs.hpp"
#include "Actor/Object/MojTrialModel.hpp"
#include "Actor/Object/MojWaterModel1.hpp"
#include "Actor/Object/MojWaterModel2.hpp"
#include "Actor/Object/MojWaterModel3.hpp"
#include "Actor/Object/MojWaterModel4.hpp"
#include "Actor/Object/MojWaterModel5.hpp"
#include "Actor/Object/MojWaterModel6.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjDisplay.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjGtEvSwordA.hpp"
#include "Actor/Object/ObjGtEvSwordB.hpp"
#include "Actor/Object/ObjLittleBird.hpp"
#include "Actor/Object/ObjMapleBroom.hpp"
#include "Actor/Object/ObjMedusaBall.hpp"
#include "Actor/Object/ObjMeganeLava.hpp"
#include "Actor/Object/ObjSandNeedle.hpp"
#include "Actor/Object/ObjSandPillar.hpp"
#include "Actor/Object/ObjTainonWall.hpp"
#include "Actor/Object/ObjTurtleTurn.hpp"
#include "Actor/Object/ObjTurtleWall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/ObjWizIceBall.hpp"
#include "Actor/Object/SwitchStepBase.hpp"
#include "Actor/TagLightFocus.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Collision/CollisionShape.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

extern u8 sAreaSimpleTalkActions[3];
extern u8 data_006D40E8[];
extern u8 data_006D415C[];
extern u8 data_006D4A28[];
extern u8 data_006D4A7C[];
extern u8 data_006D4D24[];
extern u8 data_006D4D78[];
extern u8 data_006D4DDC[];
extern u8 data_006D4E6C[];
extern u8 data_006D4ED0[];
extern u8 data_006D4F60[];
extern u8 data_006D4FC4[];
extern u8 data_006D5018[];
extern u8 data_006D5134[];
extern u8 data_006D51EC[];
extern u8 data_006D5250[];
extern u8 data_006D5308[];
extern u8 data_006D5488[];
extern u8 data_006D5540[];
extern u8 data_006D55A4[];
extern u8 data_006D565C[];
extern u8 data_006D56C0[];
extern u8 data_006D5778[];
extern u8 data_006D5B30[];
extern u8 data_006D5BE8[];
extern u8 data_006D6224[];
extern u8 data_006D6280[];
extern u8 data_006D676C[];
extern u8 data_006D67C8[];
extern u8 data_006D69E8[];
extern u8 data_006D6A3C[];
extern u8 data_006D6CF0[];
extern u8 data_006D6D44[];
extern u8 data_006D6DA8[];
extern u8 data_006D6E00[];
extern u8 data_006D6E64[];
extern u8 data_006D6EFC[];
extern u8 data_006D701C[];
extern u8 data_006D7074[];
extern u8 data_006D7134[];
extern u8 data_006D71B8[];
extern u8 data_006D7924[];
extern u8 data_006D7980[];
extern u8 data_006D7AB8[];
extern u8 data_006D7B14[];
extern u8 data_006D7B78[];
extern u8 data_006D7BEC[];
extern u8 data_006D7C50[];
extern u8 data_006D7CC4[];
extern u8 data_006D8254[];
extern u8 data_006D82A8[];
extern u8 data_006D830C[];
extern u8 data_006D8360[];
extern u8 data_006D83C4[];
extern u8 data_006D8418[];
extern u8 data_006D847C[];
extern u8 data_006D84D0[];
extern u8 data_006D8534[];
extern u8 data_006D8588[];
extern u8 data_006D85EC[];
extern u8 data_006D8640[];

// These functions make an actor from its parameters; its ActorProfile points to them.
ActorBase* createMojJumpStandS(ActorParam* param)
{
    return new MojJumpStandS(param);
}

ActorBase* createMojRupeePaint(ActorParam* param)
{
    return new MojRupeePaint(param);
}

ActorBase* createMojStatueHint(ActorParam* param)
{
    return new MojStatueHint(param);
}

ActorBase* createMojSwitchPull(ActorParam* param)
{
    return new MojSwitchPull(param);
}

MojSwitchStep* createMojSwitchStep(ActorParam* param)
{
    void* p = operator new(0x5BC);
    if (p) {
        new (p) SwitchStepBase(param);
        f32 radius = 0.42f;
        s32 v2 = (s32)((u8*)p + 0x400);
        field<s32>(p, 0x320) = (s32)data_006D4D78;
        field<s32>(p, 0x0) = (s32)data_006D4D24;
        void* actor = p;
        field<f32>(v2, 0xC) = radius;
        if ((u16)param->mArgs[3] == 1) radius = 1.0f;
        field<f32>(v2, 0x10) = radius;
        field<f32>(v2, 0x14) = 0.5f;
        field<u16>(v2, 0x18) = 5;
        ((SwitchStepBase*)actor)->initFromFlag();
        p = actor;
    }
    return (MojSwitchStep*)p;
}

ActorBase* createMojTombNormal(ActorParam* param)
{
    return new MojTombNormal(param);
}

ActorBase* createMojTombStairs(ActorParam* param)
{
    return new MojTombStairs(param);
}

ActorBase* createMojTrialModel(ActorParam* param)
{
    void* p = operator new(0x410);
    if (p) {
        new (p) MojTrialModel(param);
        field<s32>(p, 0x40C) = 0;
    }
    return (ActorBase*)p;
}

NpcBlacksmith* createNpcBlacksmith(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcBlacksmith(param, 4, &sNpcStandardWalkAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcBlacksmithParam);
    }
    return (NpcBlacksmith*)p;
}

NpcDressWoman* createNpcDressWoman(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcDressWoman(param, 3, &sNpcStandardStepAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcDressWomanParam);
    }
    return (NpcDressWoman*)p;
}

ActorBase* createNpcGhostGanon(ActorParam* param)
{
    return new NpcGhostGanon(param);
}

NpcMaskPriest* createNpcMaskPriest(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcMaskPriest(param, 4, &sNpcMaskPriestAnimTable[0], -1);
        field<u8>(p, 0x911) = 3;
        ((NpcBase*)p)->setParam(&sNpcMaskPriestParam);
        field<s32>(p, 0x938) = 0x38E38E0;
        field<s32>(p, 0x93C) = 0xE38E380;
        field<s32>(p, 0x940) = 0xB60B60;
        field<s32>(p, 0x944) = 0x2D82D80;
    }
    return (NpcMaskPriest*)p;
}

NpcMiddleLady* createNpcMiddleLady(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcMiddleLady(param, 4, &sNpcStandardWalkAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcMiddleLadyParam);
    }
    return (NpcMiddleLady*)p;
}

NpcOldLadyUra* createNpcOldLadyUra(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcOldLadyUra(param, 3, &sNpcStandardStepAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcOldLadyUraParam);
        field<s32>(p, 0x938) = 0x38E38E0;
        field<s32>(p, 0x93C) = 0xE38E380;
        field<s32>(p, 0x940) = 0xB60B60;
        field<s32>(p, 0x944) = 0x2D82D80;
    }
    return (NpcOldLadyUra*)p;
}

ActorBase* createNpcPriestGirl(ActorParam* param)
{
    return new NpcPriestGirl(param);
}

ActorBase* createNpcSahasrahla(ActorParam* param)
{
    return new NpcSahasrahla(param);
}

ActorBase* createNpcShadowLink(ActorParam* param)
{
    return new NpcShadowLink(param);
}

NpcWoodcutter* createNpcWoodcutter(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcWoodcutter(param, 4, &sNpcStandardWalkAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcWoodcutterParam);
    }
    return (NpcWoodcutter*)p;
}

ActorBase* createObjBowOfLight(ActorParam* param)
{
    return new ObjBowOfLight(param);
}

ActorBase* createObjDisplay(ActorParam* param)
{
    return new ObjDisplay(param);
}

ActorBase* createObjFirePillar(ActorParam* param)
{
    return new ObjFirePillar(param);
}

ActorBase* createObjGtEvSwordA(ActorParam* param)
{
    return new ObjGtEvSwordA(param);
}

ActorBase* createObjGtEvSwordB(ActorParam* param)
{
    return new ObjGtEvSwordB(param);
}

ActorBase* createObjLittleBird(ActorParam* param)
{
    return new ObjLittleBird(param);
}

ActorBase* createObjMapleBroom(ActorParam* param)
{
    return new ObjMapleBroom(param);
}

ActorBase* createObjMediumFire(ActorParam* param)
{
    return new ObjMediumFire(param);
}

ActorBase* createObjMedusaBall(ActorParam* param)
{
    return new ObjMedusaBall(param);
}

ActorBase* createObjMeganeLava(ActorParam* param)
{
    return new ObjMeganeLava(param);
}

ActorBase* createObjSandNeedle(ActorParam* param)
{
    return new ObjSandNeedle(param);
}

ActorBase* createObjSandPillar(ActorParam* param)
{
    return new ObjSandPillar(param);
}

ActorBase* createObjTainonWall(ActorParam* param)
{
    return new ObjTainonWall(param);
}

ActorBase* createObjTurtleTurn(ActorParam* param)
{
    return new ObjTurtleTurn(param);
}

ActorBase* createObjTurtleWall(ActorParam* param)
{
    return new ObjTurtleWall(param);
}

ActorBase* createObjWizIceBall(ActorParam* param)
{
    return new ObjWizIceBall(param);
}

ActorBase* createTagLightFocus(ActorParam* param)
{
    return new TagLightFocus(param);
}

ActorBase* createAreaBellReject(ActorParam* param)
{
    return new AreaBellReject(param);
}

ActorBase* createAreaChangeClip(ActorParam* param)
{
    return new AreaChangeClip(param);
}

AreaSimpleTalk* createAreaSimpleTalk(ActorParam* param)
{
    f32 x;
    void* p = operator new(0x788);
    if (p) {
        new (p) TalkActor(param, 0xB);
        u16 kindArg = field<u16>(p, 0x2C);
        field<s32>(p, 0x0) = (s32)data_006D6E64;
        field<u8>(p, 0x786) = 0xB;
        void* actor = p;
        field<s32>(p, 0x320) = (s32)data_006D6EFC;
        s32 kind = (u8)kindArg;
        if (kind >= 3) kind = 0;
        field<u8>(actor, 0x786) = sAreaSimpleTalkActions[kind];
        ((InteractActor*)actor)->createInteractShape(0);
        CollisionShape* collisionShape = (CollisionShape*)field<s32>(actor, 0x40C);
        f32 centerY = field<f32>(actor, 0x3D4) + field<f32>(actor, 0x18) * 0.5f;
        f32 centerZ = field<f32>(actor, 0x3D8);
        collisionShape->mPosition.x = field<f32>(actor, 0x3D0);
        collisionShape->mPosition.y = centerY;
        collisionShape->mPosition.z = centerZ;
        collisionShape->update();
        ((InteractActor*)actor)->registerInteractCollider();
        p = actor;
    }
    return (AreaSimpleTalk*)p;
}

ActorBase* createAreaSwitchCube(ActorParam* param)
{
    return new AreaSwitchCube(param);
}

ActorBase* createEnemyForestPoe(ActorParam* param)
{
    return new EnemyForestPoe(param);
}

ActorBase* createEnemyIceBubble(ActorParam* param)
{
    return new EnemyIceBubble(param);
}

ActorBase* createEnemyJewelRock(ActorParam* param)
{
    return new EnemyJewelRock(param);
}

ActorBase* createEnemyRupeeLike(ActorParam* param)
{
    return new EnemyRupeeLike(param);
}

ActorBase* createMapFloatAlways(ActorParam* param)
{
    return new MapFloatAlways(param, true, "MapActor");
}

ActorBase* createMapSurfaceRoom(ActorParam* param)
{
    return new MapSurfaceRoom(param);
}

MassHammerStop* createMassHammerStop(ActorParam* param)
{
    void* p = operator new(0x62C);
    if (p) {
        new (p) MassBase(param);
        void* actor = p;
        field<s32>(actor, 0x320) = (s32)data_006D7BEC;
        field<s32>(actor, 0x0) = (s32)data_006D7B78;
        field<f32>(actor, 0x61C) = 0.5f;
        field<f32>(actor, 0x620) = 0.0f;
        field<s32>(actor, 0x624) = 0;
        field<s32>(actor, 0x628) = 0;
        sActorMgr->mCourseWork->mHammerStopFlags.initStage(param);
        ((MassBase*)actor)->createModels(param, 0, 0, 0);
        ((MassHammerStop*)actor)->createStops();
        ((MassHammerStop*)actor)->restoreStops();
        s32 firstModel = field<s32>(field<s32>(actor, 0x628), 0x4);
        if (firstModel != 0) field<f32>(actor, 0x620) = field<f32>(firstModel, 0x134);
        p = actor;
    }
    return (MassHammerStop*)p;
}

MassShrubLight* createMassShrubLight(ActorParam* param)
{
    sead::Random random;
    sead::Random defaultRandom;
    void* p = operator new(0x634);
    if (p) {
        new (p) MassBase(param);
        void* actor = p;
        field<s32>(p, 0x0) = (s32)data_006D40E8;
        field<s32>(p, 0x320) = (s32)data_006D415C;
        field<s32>(p, 0x61C) = 0;
        field<s32>(p, 0x620) = 0;
        field<s32>(p, 0x624) = 0;
        field<f32>(actor, 0x628) = 0.5f;
        field<s32>(actor, 0x62C) = 0;
        field<s32>(actor, 0x630) = 0;
        f32 seed = field<f32>(actor, 0x3D0) + field<f32>(actor, 0x3D4) + field<f32>(actor, 0x3D8);
        if (seed < 0.0f) seed = -seed;
        defaultRandom.init();
        random.init(toUInt(seed));
        ((MassBase*)actor)->createModels(param, 0, 0, 0);
        ((MassShrubBase*)actor)->createTopModels();
        ((MassShrubBase*)actor)->createUnits();
        p = actor;
        field<s32>(actor, 0x0) = (s32)data_006D7C50;
        field<s32>(actor, 0x320) = (s32)data_006D7CC4;
    }
    return (MassShrubLight*)p;
}

ActorBase* createMojCandleFloor(ActorParam* param)
{
    return new MojCandleFloor(param);
}

ActorBase* createMojDoorChurchS(ActorParam* param)
{
    return new MojDoorChurchS(param);
}

ActorBase* createMojGuruGuruBar(ActorParam* param)
{
    return new MojGuruGuruBar(param);
}

ActorBase* createMojRentalHouse(ActorParam* param)
{
    return new MojRentalHouse(param);
}

ActorBase* createMojSwitchColor(ActorParam* param)
{
    return new MojSwitchColor(param);
}

ActorBase* createMojSwitchWater(ActorParam* param)
{
    return new MojSwitchWater(param);
}

ActorBase* createMojTileTornado(ActorParam* param)
{
    return new MojTileTornado(param);
}

ActorBase* createMojWaterModel1(ActorParam* param)
{
    return new MojWaterModel1(param);
}

ActorBase* createMojWaterModel2(ActorParam* param)
{
    return new MojWaterModel2(param);
}

ActorBase* createMojWaterModel3(ActorParam* param)
{
    return new MojWaterModel3(param);
}

ActorBase* createMojWaterModel4(ActorParam* param)
{
    return new MojWaterModel4(param);
}

ActorBase* createMojWaterModel5(ActorParam* param)
{
    return new MojWaterModel5(param);
}

ActorBase* createMojWaterModel6(ActorParam* param)
{
    return new MojWaterModel6(param);
}
