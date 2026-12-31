#include "Actor/ActorFactories5.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaDropAppleTree.hpp"
#include "Actor/AreaSwitchCylinder.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Actor/Boss/EnemyKnuckleMaster.hpp"
#include "Actor/Boss/EnemySandBossChild.hpp"
#include "Actor/Boss/EnemySandBossChildParts.hpp"
#include "Actor/Boss/ObjJewelRockBullet.hpp"
#include "Actor/Boss/ObjMediumGanonBall.hpp"
#include "Actor/Enemy/EnemyGraveyardPoe.hpp"
#include "Actor/Enemy/EnemyHagureShield.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcBlacksmithWife.hpp"
#include "Actor/Npc/NpcGameGiriGiriUra.hpp"
#include "Actor/Npc/NpcGameStadiumGirl.hpp"
#include "Actor/Npc/NpcGameTreasureUra.hpp"
#include "Actor/Npc/NpcShopManItemLake.hpp"
#include "Actor/Npc/NpcShopManItemStateBase.hpp"
#include "Actor/Npc/NpcShopManItemUra.hpp"
#include "Actor/Npc/NpcShopManMagicUra.hpp"
#include "Actor/Npc/NpcStandardTypes.hpp"
#include "Actor/Npc/NpcZoraQueenSmall.hpp"
#include "Actor/Object/AreaDisableWallIn.hpp"
#include "Actor/Object/AreaDropFairyTree.hpp"
#include "Actor/Object/AreaDropKinStaTree.hpp"
#include "Actor/Object/AreaDropRandom1Tree.hpp"
#include "Actor/Object/AreaDropRandom2Tree.hpp"
#include "Actor/Object/AreaDropRupeeTree.hpp"
#include "Actor/Object/AreaNoCalcWallNrm.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/MassBlockColorBlue.hpp"
#include "Actor/Object/MassBlockColorRed.hpp"
#include "Actor/Object/MassYukaByunGanon.hpp"
#include "Actor/Object/MojBossSandThrough.hpp"
#include "Actor/Object/MojCandleBase.hpp"
#include "Actor/Object/MojCandleWallWind.hpp"
#include "Actor/Object/MojCaveZoraPillar.hpp"
#include "Actor/Object/MojCaveZoraSpring.hpp"
#include "Actor/Object/MojDoorHyruleGate.hpp"
#include "Actor/Object/MojDoorHyruleSmall.hpp"
#include "Actor/Object/MojDoorSwitchEast.hpp"
#include "Actor/Object/MojDoorSwitchGanon.hpp"
#include "Actor/Object/MojDoorSwitchWind.hpp"
#include "Actor/Object/MojFloorBreakDark.hpp"
#include "Actor/Object/MojFloorBreakGanon.hpp"
#include "Actor/Object/MojFloorBreakHera.hpp"
#include "Actor/Object/MojFloorBreakWater.hpp"
#include "Actor/Object/MojHeart.hpp"
#include "Actor/Object/MojJewelRockCandle.hpp"
#include "Actor/Object/MojLiftJumpStandL.hpp"
#include "Actor/Object/MojPushPull.hpp"
#include "Actor/Object/MojQuicksandFlow.hpp"
#include "Actor/Object/MojSagesPlaceStep.hpp"
#include "Actor/Object/MojSignboardStone.hpp"
#include "Actor/Object/MojSwitchSunlight.hpp"
#include "Actor/Object/MojWallBreakHagure.hpp"
#include "Actor/Object/MojWaterMoveStatue.hpp"
#include "Actor/Object/MojWindowSunlight.hpp"
#include "Actor/Object/ObjBoomerangHypha.hpp"
#include "Actor/Object/ObjBoomerangRental.hpp"
#include "Actor/Object/ObjDropRentalItem.hpp"
#include "Actor/Object/ObjFlatLightArrow.hpp"
#include "Actor/Object/ObjMoriblinShield.hpp"
#include "Actor/Object/ObjSalamanderFire.hpp"
#include "Actor/Object/ObjStopGoroNeedle.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/WallBreakBaseTypes.hpp"
#include "Actor/ShopKind.hpp"
#include "Actor/TagActivateChecker.hpp"
#include "Camera/TagCameraAdjuster.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersNpcGameStadium.hpp"
#include "Types.hpp"

extern u8 data_006E0D98[];
extern u8 data_006E0DF0[];
extern u8 data_006E0E54[];
extern u8 data_006E0EAC[];
extern u8 data_006E0F10[];
extern u8 data_006E0F68[];
extern u8 data_006E0FCC[];
extern u8 data_006E1024[];
extern u8 data_006E1088[];
extern u8 data_006E10E0[];
extern u8 data_006E12D0[];
extern u8 data_006E1354[];
extern u8 data_006E17C4[];
extern u8 data_006E183C[];
extern u8 data_006E1998[];
extern u8 data_006E19EC[];
extern u8 data_006E1BC0[];
extern u8 data_006E1C1C[];
extern u8 data_006E1F78[];
extern u8 data_006E1FCC[];
extern u8 data_006E2030[];
extern u8 data_006E2084[];
extern u8 data_006E21A0[];
extern u8 data_006E21F4[];
extern u8 data_006E2728[];
extern u8 data_006E27E0[];
extern u8 data_006E2960[];
extern u8 data_006E2A1C[];
extern u8 data_006E2B9C[];
extern u8 data_006E2BF4[];
extern u8 data_006E2C58[];
extern u8 data_006E3158[];
extern u8 data_006E32CC[];
extern u8 data_006E3324[];
extern u8 data_006E3388[];
extern u8 data_006E33E0[];
extern u8 data_006E3A60[];
extern u8 data_006E3ABC[];
extern u8 data_006E3B20[];
extern u8 data_006E3B74[];
extern u8 data_006E3BD8[];
extern u8 data_006E3C2C[];
extern u8 data_006E3E00[];
extern u8 data_006E3E54[];
extern u8 data_006E4034[];
extern u8 data_006E40EC[];
extern u8 data_006E426C[];
extern u8 data_006E4324[];
extern u8 data_006E4388[];
extern u8 data_006E4450[];
extern u8 data_006E44B4[];
extern u8 data_006E4570[];
extern u8 data_006E46F4[];
extern u8 data_006E474C[];
extern u8 data_006E47B0[];
extern u8 data_006E4BE0[];
extern u8 data_006E4C38[];
extern u8 data_006E4C9C[];
extern u8 data_006E4CF4[];

AreaDisableWallIn* createAreaDisableWallIn(ActorParam* param)
{
    void* p = operator new(0x424);
    if (p) {
        new (p) AreaDisableWallIn(param);
        field<f32>(p, 0x40C) = 3.40282347e38f;
        field<f32>(p, 0x410) = 3.40282347e38f;
        field<f32>(p, 0x414) = 3.40282347e38f;
        field<f32>(p, 0x418) = -3.40282347e38f;
        field<f32>(p, 0x41C) = -3.40282347e38f;
        field<f32>(p, 0x420) = -3.40282347e38f;
        ((AreaDisableWallIn*)p)->calcBox();
    }
    return (AreaDisableWallIn*)p;
}

ActorBase* createAreaDropAppleTree(ActorParam* param)
{
    return new AreaDropAppleTree(param);
}

ActorBase* createAreaDropFairyTree(ActorParam* param)
{
    return new AreaDropFairyTree(param);
}

ActorBase* createAreaDropRupeeTree(ActorParam* param)
{
    return new AreaDropRupeeTree(param);
}

AreaNoCalcWallNrm* createAreaNoCalcWallNrm(ActorParam* param)
{
    void* p = operator new(0x438);
    if (p) {
        new (p) Actor(param);
        void* actor_ = p;
        field<s32>(actor_, 0x320) = (s32)data_006E0DF0;
        field<s32>(actor_, 0x0) = (s32)data_006E0D98;
        field<f32>(actor_, 0x40C) = 3.40282347e38f;
        field<f32>(actor_, 0x410) = 3.40282347e38f;
        field<f32>(actor_, 0x414) = 3.40282347e38f;
        field<f32>(actor_, 0x418) = -3.40282347e38f;
        field<f32>(actor_, 0x41C) = -3.40282347e38f;
        field<f32>(actor_, 0x420) = -3.40282347e38f;
        ((AreaDisableWallIn*)actor_)->calcBox();
        p = actor_;
        field<s32>(actor_, 0x0) = (s32)data_006E1088;
        field<s32>(actor_, 0x320) = (s32)data_006E10E0;
        field<s32>(actor_, 0x424) = 0;
    }
    return (AreaNoCalcWallNrm*)p;
}

ActorBase* createEnemyBlackShueyes(ActorParam* param)
{
    return new EnemyBlackShueyes(param);
}

ActorBase* createEnemyGraveyardPoe(ActorParam* param)
{
    return new EnemyGraveyardPoe(param);
}

ActorBase* createEnemyHagureShield(ActorParam* param)
{
    return new EnemyHagureShield(param);
}

ActorBase* createMassBlockColorRed(ActorParam* param)
{
    return new MassBlockColorRed(param);
}

ActorBase* createMassYukaByunGanon(ActorParam* param)
{
    return new MassYukaByunGanon(param);
}

ActorBase* createMojCandleWallWind(ActorParam* param)
{
    void* p = operator new(0x418);
    if (p) {
        new (p) MojCandleWallWind(param);
        ((MojCandleBase*)p)->addCollisionBody(0.2f);
        ActorModel* actorModel = ((Actor*)p)->createModel(0, 0, 0, true, 0, 0);
        field<s32>(p, 0x40C) = (s32)actorModel;
        actorModel->mFlags |= 0x40000000;
        makeMatrixY(&actorModel->mMatrix, field<s32>(p, 0x3E8), (sead::Vector3f*)((u8*)p + 0x3D0));
        ((ActorModel*)field<s32>(p, 0x40C))->updateMatrix();
    }
    return (ActorBase*)p;
}

ActorBase* createMojCaveZoraPillar(ActorParam* param)
{
    return new MojCaveZoraPillar(param);
}

ActorBase* createMojCaveZoraSpring(ActorParam* param)
{
    return new MojCaveZoraSpring(param);
}

MojDoorHyruleGate* createMojDoorHyruleGate(ActorParam* param)
{
    void* p = operator new(0x498);
    if (p) {
        new (p) DoorBase(param);
        void* actor = p;
        u16 flagNum = field<u16>(actor, 0x36);
        field<s32>(actor, 0x0) = (s32)data_006E1BC0;
        field<s32>(actor, 0x320) = (s32)data_006E1C1C;
        if (flagNum != 0 && ((ActorBase*)actor)->isFlagOn(0)) {
            field<u8>(actor, 0x2D7) = 1;
        } else {
            field<s32>(actor, 0x47C) = (s32)((Actor*)actor)->createModel(0, 0, 0, true, 0, 0);
            ((DoorBase*)actor)->updateModelMatrix();
            ((DoorBase*)actor)->initShape(0);
            ((DoorBase*)actor)->createCollisionBody(0.4f, 0.0f, 0.0f);
            field<u16>(field<s32>(field<s32>(actor, 0x484), 0x18), 0x28) = 0xE4;
        }
        p = actor;
    }
    return (MojDoorHyruleGate*)p;
}

ActorBase* createMojDoorSwitchEast(ActorParam* param)
{
    return new MojDoorSwitchEast(param);
}

ActorBase* createMojDoorSwitchWind(ActorParam* param)
{
    return new MojDoorSwitchWind(param);
}

ActorBase* createMojFloorBreakDark(ActorParam* param)
{
    return new MojFloorBreakDark(param, true);
}

ActorBase* createMojFloorBreakHera(ActorParam* param)
{
    return new MojFloorBreakHera(param, true);
}

ActorBase* createMojHeart(ActorParam* param)
{
    return new MojHeart(param);
}

ActorBase* createMojLiftJumpStandL(ActorParam* param)
{
    return new MojLiftJumpStandL(param);
}

ActorBase* createMojPushPull(ActorParam* param)
{
    return new MojPushPull(param);
}

ActorBase* createMojSagesPlaceStep(ActorParam* param)
{
    return new MojSagesPlaceStep(param);
}

ActorBase* createMojSignboardStone(ActorParam* param)
{
    return new MojSignboardStone(param);
}

ActorBase* createMojSwitchSunlight(ActorParam* param)
{
    return new MojSwitchSunlight(param);
}

ActorBase* createMojWindowSunlight(ActorParam* param)
{
    return new MojWindowSunlight(param);
}

NpcBlacksmithWife* createNpcBlacksmithWife(ActorParam* param)
{
    void* p = operator new(0x994);
    if (p) {
        new (p) NpcStandard(param, 6, &sNpcBlacksmithWifeAnimTable[0], -1);
        void* actor = p;
        field<s32>(p, 0x320) = (s32)data_006E27E0;
        field<s32>(p, 0x98C) = 0;
        field<s32>(p, 0x0) = (s32)data_006E2728;
        if (((ActorBase*)p)->isFlagOn(0) && !((ActorBase*)actor)->isFlagOn(1)) {
            field<u8>(actor, 0x853) = 4;
            field<u8>(actor, 0x855) = 5;
            ((NpcBase*)actor)->NpcBase::playAnim(4, 0);
            ((Animator*)field<s32>(actor, 0x7AC))->update();
            ((Animator*)field<s32>(actor, 0x7AC))->apply((ActorModel*)field<s32>(actor, 0x7A0), 0);
        }
        ((NpcBase*)actor)->setParam(&sNpcBlacksmithWifeParam);
        p = actor;
    }
    return (NpcBlacksmithWife*)p;
}

NpcShopManItemUra* createNpcShopManItemUra(ActorParam* param)
{
    void* p = operator new(0x9D8);
    if (p) {
        new (p) NpcShopManItemUra(param, cShopKind_Item);
        ((NpcBase*)p)->initAnim(2, 0, "\223\271\213\357\211\256\201\151\210\305\201\152" /* 道具屋（闇） */, &sNpcShopManItemTalkAnimTable[0]);
        ((NpcShopManItemStateBase*)p)->initStates();
        ((NpcBase*)p)->setParam(&sNpcShopManItemUraParam);
        field<s32>(p, 0x8AC) |= 16;
    }
    return (NpcShopManItemUra*)p;
}

ActorBase* createNpcZoraQueenSmall(ActorParam* param)
{
    return new NpcZoraQueenSmall(param);
}

ActorBase* createObjBoomerangHypha(ActorParam* param)
{
    return new ObjBoomerangHypha(param);
}

ActorBase* createObjDropRentalItem(ActorParam* param)
{
    return new ObjDropRentalItem(param);
}

ActorBase* createObjFlatLightArrow(ActorParam* param)
{
    return new ObjFlatLightArrow(param);
}

ActorBase* createObjMoriblinShield(ActorParam* param)
{
    return new ObjMoriblinShield(param);
}

ActorBase* createObjSalamanderFire(ActorParam* param)
{
    return new ObjSalamanderFire(param);
}

ActorBase* createObjStopGoroNeedle(ActorParam* param)
{
    return new ObjStopGoroNeedle(param);
}

ActorBase* createTagCameraAdjuster(ActorParam* param)
{
    void* p = operator new(0x328);
    if (p) {
        new (p) TagCameraAdjuster(param);
        if (param->mLinks[0] > 0) field<u8>(p, 0x325) = 1;
    }
    return (ActorBase*)p;
}

ActorBase* createAreaDropKinStaTree(ActorParam* param)
{
    return new AreaDropKinStaTree(param);
}

ActorBase* createAreaSwitchCylinder(ActorParam* param)
{
    return new AreaSwitchCylinder(param);
}

ActorBase* createEnemyKnuckleMaster(ActorParam* param)
{
    return new EnemyKnuckleMaster(param);
}

ActorBase* createEnemySandBossChild(ActorParam* param)
{
    return new EnemySandBossChild(param);
}

ActorBase* createMassBlockColorBlue(ActorParam* param)
{
    return new MassBlockColorBlue(param);
}

ActorBase* createMojBossSandThrough(ActorParam* param)
{
    return new MojBossSandThrough(param);
}

ActorBase* createMojDoorHyruleSmall(ActorParam* param)
{
    return new MojDoorHyruleSmall(param);
}

ActorBase* createMojDoorSwitchGanon(ActorParam* param)
{
    return new MojDoorSwitchGanon(param);
}

ActorBase* createMojFloorBreakGanon(ActorParam* param)
{
    return new MojFloorBreakGanon(param, true);
}

ActorBase* createMojFloorBreakWater(ActorParam* param)
{
    return new MojFloorBreakWater(param, false);
}

ActorBase* createMojJewelRockCandle(ActorParam* param)
{
    return new MojJewelRockCandle(param);
}

ActorBase* createMojQuicksand_00608C5C(ActorParam* param)
{
    return new MojQuicksand_(param);
}

MojWallBreakHagure* createMojWallBreakHagure(ActorParam* param)
{
    sead::Vector3f offset;
    f32 x;
    void* p = operator new(0x458);
    if (p) {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = -0.5f;
        new (p) MojWallBreakHagure(param, 0, true, offset, false, false);
        ((WallBreakBase*)p)->initState();
    }
    return (MojWallBreakHagure*)p;
}

ActorBase* createMojWaterMoveStatue(ActorParam* param)
{
    return new MojWaterMoveStatue(param);
}

ActorBase* createNpcGameGiriGiriUra(ActorParam* param)
{
    void* p = operator new(0x9D4);
    if (p) {
        new (p) NpcGameGiriGiriUra(param);
        ((NpcBase*)p)->setParam(&sNpcGameGiriGiriUraParam);
    }
    return (ActorBase*)p;
}

NpcGameStadiumGirl* createNpcGameStadiumGirl(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcGameStadiumGirl(param, 0, -1);
        ((NpcBase*)p)->setParam(&sNpcGameStadiumGirlParam);
    }
    return (NpcGameStadiumGirl*)p;
}

NpcGameTreasureUra* createNpcGameTreasureUra(ActorParam* param)
{
    void* p = operator new(0xA00);
    if (p) {
        new (p) NpcGameTreasureUra(param);
        ((NpcBase*)p)->setParam(&sNpcGameTreasureUraParam);
    }
    return (NpcGameTreasureUra*)p;
}

NpcShopManItemLake* createNpcShopManItemLake(ActorParam* param)
{
    void* p = operator new(0x9D8);
    if (p) {
        new (p) NpcShopManItemLake(param, cShopKind_Item);
        ((NpcBase*)p)->initAnim(3, 0, "\223\271\213\357\211\256:\214\316\201\151\214\365\201\152" /* 道具屋:湖（光） */, &sNpcShopManItemStepAnimTable[0]);
        ((NpcShopManItemStateBase*)p)->initStates();
        ((NpcBase*)p)->setParam(&sNpcShopManItemLakeParam);
    }
    return (NpcShopManItemLake*)p;
}

ActorBase* createNpcShopManMagicUra(ActorParam* param)
{
    return new NpcShopManMagicUra(param);
}

ActorBase* createObjBoomerangRental(ActorParam* param)
{
    return new ObjBoomerangRental(param);
}

ActorBase* createObjJewelRockBullet(ActorParam* param)
{
    return new ObjJewelRockBullet(param);
}

ActorBase* createObjMediumGanonBall(ActorParam* param)
{
    return new ObjMediumGanonBall(param);
}

ActorBase* createTagActivateChecker(ActorParam* param)
{
    return new TagActivateChecker(param);
}

ActorBase* createAreaDropRandom1Tree(ActorParam* param)
{
    return new AreaDropRandom1Tree(param);
}

ActorBase* createAreaDropRandom2Tree(ActorParam* param)
{
    return new AreaDropRandom2Tree(param);
}
