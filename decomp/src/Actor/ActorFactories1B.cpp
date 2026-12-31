#include "Actor/ActorFactories1B.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyDegTail.hpp"
#include "Actor/Enemy/EnemyCreepee.hpp"
#include "Actor/Enemy/EnemyEyegore.hpp"
#include "Actor/Enemy/EnemyFunguin.hpp"
#include "Actor/Enemy/EnemyHipLoop.hpp"
#include "Actor/Enemy/EnemyKodongo.hpp"
#include "Actor/Enemy/EnemyKuChase.hpp"
#include "Actor/Enemy/EnemyOctorok.hpp"
#include "Actor/Enemy/EnemyShooter.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Actor/Enemy/EnemyStalfos.hpp"
#include "Actor/Enemy/EnemyZazakku.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcAttention.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcBirdLift.hpp"
#include "Actor/Npc/NpcBridgeMan.hpp"
#include "Actor/Npc/NpcCommander.hpp"
#include "Actor/Npc/NpcCustomer.hpp"
#include "Actor/Npc/NpcDanpeiUra.hpp"
#include "Actor/Npc/NpcDwarfUra.hpp"
#include "Actor/Npc/NpcFairyBig.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcGuardMan.hpp"
#include "Actor/Npc/NpcKokkoBig.hpp"
#include "Actor/Npc/NpcMobwoman.hpp"
#include "Actor/Npc/NpcStandardTypes.hpp"
#include "Actor/Npc/NpcWoodGirl.hpp"
#include "Actor/Object/AreaWarpHole.hpp"
#include "Actor/Object/AreaWarpTile.hpp"
#include "Actor/Object/MapFloatRoom.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassIceBlock.hpp"
#include "Actor/Object/MassPillarUp.hpp"
#include "Actor/Object/MojArrowWall.hpp"
#include "Actor/Object/MojBoardFall.hpp"
#include "Actor/Object/MojBoardHook.hpp"
#include "Actor/Object/MojCubeBreak.hpp"
#include "Actor/Object/MojDoorGanon.hpp"
#include "Actor/Object/MojDoorHouse.hpp"
#include "Actor/Object/MojIcePillar.hpp"
#include "Actor/Object/MojLightHole.hpp"
#include "Actor/Object/MojQuicksand.hpp"
#include "Actor/Object/MojSignboard.hpp"
#include "Actor/Object/MojSwitchHit.hpp"
#include "Actor/Object/MojTelephone.hpp"
#include "Actor/Object/MojTombBoneA.hpp"
#include "Actor/Object/MojTrapFloat.hpp"
#include "Actor/Object/MojWarpSages.hpp"
#include "Actor/Object/MojWaterExit.hpp"
#include "Actor/Object/MojWaterFlow.hpp"
#include "Actor/Object/ObjFireBall.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjIceBlock.hpp"
#include "Actor/Object/ObjIceFloor.hpp"
#include "Actor/Object/ObjKeySmall.hpp"
#include "Actor/Object/ObjKinSta10.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjRentalItem.hpp"
#include "Actor/Object/ObjSquirrel.hpp"
#include "Actor/Object/ObjTriForce.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/ObjWirtBeam.hpp"
#include "Actor/Object/ObjZoraFire.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "Types.hpp"

extern s32 data_0069E794;
extern s32 data_0069E798;
extern u8 data_006C93BC[];
extern u8 data_006C9474[];
extern u8 data_006C94D8[];
extern u8 data_006C9590[];
extern u8 data_006CEFFC[];
extern u8 data_006CF058[];
extern u8 data_006CF0BC[];
extern u8 data_006CF118[];
extern u8 data_006CF17C[];
extern u8 data_006CF1F0[];
extern u8 data_006CFD24[];
extern u8 data_006CFDB4[];
extern u8 data_006D0100[];
extern u8 data_006D0198[];
extern u8 data_006D01FC[];
extern u8 data_006D02B4[];
extern u8 data_006D0434[];
extern u8 data_006D04EC[];
extern u8 data_006F4638[];

ActorBase* createNpcBirdLift(ActorParam* param)
{
    return new NpcBirdLift(param);
}

NpcCustomer* createNpcCustomer(ActorParam* param)
{
    void* actor = operator new(0x98C);
    if (actor) {
        new (actor) NpcCustomer(param, 4, &sNpcCustomerAnimTable[0], -1);
        field<u8>(actor, 0x911) = 3;
        ((NpcBase*)actor)->setParam(&sNpcCustomerParam);
        field<s32>(actor, 0x8AC) |= 32;
        field<s32>(actor, 0x938) = 0x2222220;
        field<s32>(actor, 0x93C) = 0x6666660;
        field<s32>(actor, 0x940) = 0xB60B60;
        field<s32>(actor, 0x944) = 0x2D82D80;
    }
    return (NpcCustomer*)actor;
}

NpcDwarfUra* createNpcDwarfUra(ActorParam* param)
{
    void* memory = operator new(0x98C);
    if (memory) {
        new (memory) NpcStandard(param, 5, &sNpcDwarfUraAnimTable[0], -1);
        void* actor = memory;
        field<s32>(memory, 0x0) = (s32)data_006C94D8;
        field<s32>(memory, 0x320) = (s32)data_006C9590;
        if (!((ActorBase*)memory)->isFlagOn(0)) {
            field<u8>(actor, 0x855) = 4;
            field<u8>(actor, 0x853) = 4;
            ((NpcBase*)actor)->NpcBase::playAnim(4, 0);
            ((Animator*)field<s32>(actor, 0x7AC))->update();
            ((Animator*)field<s32>(actor, 0x7AC))->apply((ActorModel*)field<s32>(actor, 0x7A0), 0);
            field<s32>(actor, 0x8AC) |= 0x410;
        }
        ((NpcBase*)actor)->setParam(&sNpcDwarfUraParam);
        memory = actor;
    }
    return (NpcDwarfUra*)memory;
}

ActorBase* createNpcFairyBig(ActorParam* param)
{
    return new NpcFairyBig(param);
}

ActorBase* createNpcFollower(ActorParam* param)
{
    return new NpcFollower(param);
}

ActorBase* createNpcGuardMan(ActorParam* param)
{
    return new NpcGuardMan(param);
}

ActorBase* createNpcKokkoBig(ActorParam* param)
{
    return new NpcKokkoBig(param);
}

ActorBase* createNpcMobwoman(ActorParam* param)
{
    return new NpcMobwoman(param);
}

ActorBase* createNpcWoodGirl(ActorParam* param)
{
    return new NpcWoodGirl(param);
}

ActorBase* createObjFireBall(ActorParam* param)
{
    return new ObjFireBall(param);
}

ActorBase* createObjHookShot(ActorParam* param)
{
    return new ObjHookShot(param);
}

ActorBase* createObjIceBlock(ActorParam* param)
{
    return new ObjIceBlock(param);
}

ActorBase* createObjIceFloor(ActorParam* param)
{
    return new ObjIceFloor(param);
}

ActorBase* createObjKeySmall(ActorParam* param)
{
    return new ObjKeySmall(param);
}

ActorBase* createObjKinSta10(ActorParam* param)
{
    return new ObjKinSta10(param);
}

ActorBase* createObjPotMagic(ActorParam* param)
{
    return new ObjPotMagic(param);
}

ActorBase* createObjRentalItem(ActorParam* param)
{
    return new ObjRentalItem(param);
}

ActorBase* createObjSquirrel(ActorParam* param)
{
    return new ObjSquirrel(param);
}

ActorBase* createObjTriForce(ActorParam* param)
{
    return new ObjTriForce(param);
}

ActorBase* createObjWirtBeam(ActorParam* param)
{
    return new ObjWirtBeam(param);
}

ActorBase* createObjZoraFire(ActorParam* param)
{
    return new ObjZoraFire(param);
}

ActorBase* createAreaWarpHole(ActorParam* param)
{
    return new AreaWarpHole(param);
}

ActorBase* createAreaWarpTile(ActorParam* param)
{
    return new AreaWarpTile(param);
}

ActorBase* createEnemyCreepee(ActorParam* param)
{
    return new EnemyCreepee(param);
}

ActorBase* createEnemyDegTail(ActorParam* param)
{
    return new EnemyDegTail(param);
}

ActorBase* createEnemyEyegore(ActorParam* param)
{
    return new EnemyEyegore(param);
}

ActorBase* createEnemyFunguin(ActorParam* param)
{
    return new EnemyFunguin(param);
}

ActorBase* createEnemyHipLoop(ActorParam* param)
{
    return new EnemyHipLoop(param);
}

ActorBase* createEnemyKodongo(ActorParam* param)
{
    return new EnemyKodongo(param);
}

ActorBase* createEnemyKuChase(ActorParam* param)
{
    return new EnemyKuChase(param);
}

ActorBase* createEnemyOctorok(ActorParam* param)
{
    return new EnemyOctorok(param);
}

ActorBase* createEnemyShooter(ActorParam* param)
{
    return new EnemyShooter(param);
}

ActorBase* createEnemySoldier(ActorParam* param)
{
    return new EnemySoldier(param);
}

ActorBase* createEnemyStalfos(ActorParam* param)
{
    return new EnemyStalfos(param);
}

ActorBase* createEnemyZazakku(ActorParam* param)
{
    return new EnemyZazakku(param);
}

ActorBase* createMapFloatRoom(ActorParam* param)
{
    return new MapFloatRoom(param, true, "MapActor");
}

ActorBase* createMapPartsMove(ActorParam* param)
{
    void* actor = operator new(0x490);
    if (actor) {
        new (actor) MapPartsMoveBase(param, true, "MapParts");
        field<s32>(actor, 0x2E0) |= 1;
        field<s32>(actor, 0x0) = (s32)data_006CF0BC;
        field<s32>(actor, 0x320) = (s32)data_006CF118;
    }
    return (ActorBase*)actor;
}

MassIceBlock* createMassIceBlock(ActorParam* param)
{
    void* memory = operator new(0x63C);
    if (memory) {
        new (memory) MassBase(param);
        void* actor = memory;
        field<s32>(actor, 0x320) = (s32)data_006CF1F0;
        field<s32>(actor, 0x0) = (s32)data_006CF17C;
        field<f32>(actor, 0x61C) = 0.5f;
        field<s32>(actor, 0x620) = 0;
        field<s32>(actor, 0x624) = 0;
        field<s32>(actor, 0x628) = (s32)new HitInfo();
        s32 v3 = data_0069E794;
        field<s32>(actor, 0x638) = data_0069E798;
        field<s32>(actor, 0x634) = v3;
        field<s32>(actor, 0x62C) = (s32)data_006F4638;
        field<s32>(actor, 0x630) = (s32)actor;
        ((MassBase*)actor)->createModels(param, 0, 0, 0);
        ((MassIceBlock*)actor)->createUnits();
        memory = actor;
    }
    return (MassIceBlock*)memory;
}

ActorBase* createMassPillarUp(ActorParam* param)
{
    return new MassPillarUp(param);
}

ActorBase* createMojArrowWall(ActorParam* param)
{
    return new MojArrowWall(param);
}

ActorBase* createMojBoardFall(ActorParam* param)
{
    return new MojBoardFall(param);
}

ActorBase* createMojBoardHook(ActorParam* param)
{
    return new MojBoardHook(param);
}

ActorBase* createMojCubeBreak(ActorParam* param)
{
    return new MojCubeBreak(param);
}

ActorBase* createMojDoorGanon(ActorParam* param)
{
    return new MojDoorGanon(param);
}

ActorBase* createMojDoorHouse(ActorParam* param)
{
    return new MojDoorHouse(param);
}

ActorBase* createMojIcePillar(ActorParam* param)
{
    return new MojIcePillar(param);
}

ActorBase* createMojLightHole(ActorParam* param)
{
    return new MojLightHole(param);
}

ActorBase* createMojQuicksand(ActorParam* param)
{
    return new MojQuicksand(param);
}

ActorBase* createMojSignboard(ActorParam* param)
{
    return new MojSignboard(param);
}

ActorBase* createMojSwitchHit(ActorParam* param)
{
    return new MojSwitchHit(param);
}

ActorBase* createMojTelephone(ActorParam* param)
{
    return new MojTelephone(param);
}

ActorBase* createMojTombBoneA(ActorParam* param)
{
    return new MojTombBoneA(param);
}

ActorBase* createMojTrapFloat(ActorParam* param)
{
    return new MojTrapFloat(param);
}

ActorBase* createMojWarpSages(ActorParam* param)
{
    return new MojWarpSages(param);
}

ActorBase* createMojWaterExit(ActorParam* param)
{
    return new MojWaterExit(param);
}

ActorBase* createMojWaterFlow(ActorParam* param)
{
    return new MojWaterFlow(param);
}

NpcAttention* createNpcAttention(ActorParam* param)
{
    void* actor = operator new(0x788);
    if (actor) {
        new (actor) NpcAttention(param, 0xC);
        ((TalkActor*)actor)->deleteUnlessFlagged();
    }
    return (NpcAttention*)actor;
}

NpcBridgeMan* createNpcBridgeMan(ActorParam* param)
{
    void* actor = operator new(0x98C);
    if (actor) {
        new (actor) NpcBridgeMan(param, 2, &sNpcStandardTalkAnimTable[0], -1);
        field<s32>(actor, 0x8AC) |= 16;
        ((NpcBase*)actor)->setParam(&sNpcBridgeManParam);
    }
    return (NpcBridgeMan*)actor;
}

ActorBase* createNpcCommander(ActorParam* param)
{
    return new NpcCommander(param);
}

NpcDanpeiUra* createNpcDanpeiUra(ActorParam* param)
{
    void* actor = operator new(0x98C);
    if (actor) {
        new (actor) NpcDanpeiUra(param, 4, &sNpcStandardWalkAnimTable[0], -1);
        ((NpcBase*)actor)->setParam(&sNpcDanpeiUraParam);
    }
    return (NpcDanpeiUra*)actor;
}
