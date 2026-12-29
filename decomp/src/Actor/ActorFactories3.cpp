#include "Actor/ActorFactories3.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/AreaChangeScene.hpp"
#include "Actor/AreaDropBeeTree.hpp"
#include "Actor/AreaFixedCamera.hpp"
#include "Actor/AreaGroundColor.hpp"
#include "Actor/AreaRockChecker.hpp"
#include "Actor/AreaSwitchCheck.hpp"
#include "Actor/Boss/EnemyHagureBoss.hpp"
#include "Actor/Boss/EnemyHagureHead.hpp"
#include "Actor/Boss/EnemyWirtShield.hpp"
#include "Actor/Enemy/EnemyBubbleRope.hpp"
#include "Actor/Enemy/EnemyFallMaster.hpp"
#include "Actor/Enemy/EnemyJellyGiibo.hpp"
#include "Actor/Enemy/EnemyLightGhini.hpp"
#include "Actor/Enemy/EnemySalamander.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemyWizrobeIce.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcCrossOldMan.hpp"
#include "Actor/Npc/NpcCustomerUra.hpp"
#include "Actor/Npc/NpcDungeonGoal.hpp"
#include "Actor/Npc/NpcFortuneGirl.hpp"
#include "Actor/Npc/NpcGameOctorok.hpp"
#include "Actor/Npc/NpcGameStadium.hpp"
#include "Actor/Npc/NpcItemHusband.hpp"
#include "Actor/Npc/NpcKakarikoBoy.hpp"
#include "Actor/Npc/NpcMediumGanon.hpp"
#include "Actor/Npc/NpcMobWomanUra.hpp"
#include "Actor/Npc/NpcMountaineer.hpp"
#include "Actor/Npc/NpcShopManBomb.hpp"
#include "Actor/Npc/NpcShopManItem.hpp"
#include "Actor/Npc/NpcShopManItemStateBase.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MapLoruleCastle.hpp"
#include "Actor/Object/MapSurfaceFixed.hpp"
#include "Actor/Object/MapSurfaceFloor.hpp"
#include "Actor/Object/MojBarrierIbara.hpp"
#include "Actor/Object/MojBeltConveyor.hpp"
#include "Actor/Object/MojNeedleRoller.hpp"
#include "Actor/Object/MojSoliderPaint.hpp"
#include "Actor/Object/MojSwitchCandle.hpp"
#include "Actor/Object/MojSwitchTongue.hpp"
#include "Actor/Object/MojTreasureBoxBase.hpp"
#include "Actor/Object/MojTreasureBoxL.hpp"
#include "Actor/Object/MojWaterModel7.hpp"
#include "Actor/Object/MojWaterModel8.hpp"
#include "Actor/Object/ObjCreepeeBomb.hpp"
#include "Actor/Object/ObjCrystalBall.hpp"
#include "Actor/Object/ObjDemonBase.hpp"
#include "Actor/Object/ObjDemonPurple.hpp"
#include "Actor/Object/ObjDemonYellow.hpp"
#include "Actor/Object/ObjIceFloating.hpp"
#include "Actor/Object/ObjMagicBottle.hpp"
#include "Actor/Object/ObjOctorokRock.hpp"
#include "Actor/Object/ObjOmugaiShell.hpp"
#include "Actor/Object/ObjRupeeSilver.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/ObjWizFireBall.hpp"
#include "Actor/ShopKind.hpp"
#include "Actor/TagCameraFocus.hpp"
#include "Actor/TagCameraTrail.hpp"
#include "Actor/TagCaveSparkle.hpp"
#include "Actor/TagRupeeAppear.hpp"
#include "Actor/TagSoundPlayer.hpp"
#include "Actor/TagSwitchPause.hpp"
#include "Actor/TagSwitchTimer.hpp"
#include "Camera/TagTowerCamera.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Vector.hpp"
#include "Minigame/MiniGameRSPeace.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersNpcGameStadium.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "Types.hpp"

extern u8 data_006D86A4[];
extern u8 data_006D86F8[];
extern u8 data_006D875C[];
extern u8 data_006D87B0[];
extern u8 data_006D8930[];
extern u8 data_006D89E8[];
extern u8 data_006D8A4C[];
extern u8 data_006D8B04[];
extern u8 data_006D8C88[];
extern u8 data_006D8D44[];
extern u8 data_006D8EC4[];
extern u8 data_006D8F7C[];
extern u8 data_006D8FE0[];
extern u8 data_006D9098[];
extern u8 data_006D90FC[];
extern u8 data_006D91B4[];
extern u8 data_006D9218[];
extern u8 data_006D92D0[];
extern u8 data_006D9334[];
extern u8 data_006D93EC[];
extern u8 data_006D9B08[];
extern u8 data_006D9BC4[];
extern u8 data_006D9D98[];
extern u8 data_006D9DFC[];
extern u8 data_006D9E60[];
extern u8 data_006D9EC4[];
extern u8 data_006DA304[];
extern u8 data_006DA360[];
extern u8 data_006DA6F8[];
extern u8 data_006DA95C[];
extern u8 data_006DA9B0[];
extern u8 data_006DABE4[];
extern u8 data_006DAC3C[];
extern u8 data_006DAED8[];
extern u8 data_006DAF30[];
extern u8 data_006DAFA0[];
extern u8 data_006DB024[];
extern u8 data_006DB428[];
extern u8 data_006DB4AC[];
extern u8 data_006DB8B0[];
extern u8 data_006DB934[];
extern u8 data_006DBC88[];
extern u8 data_006DBCDC[];
extern u8 data_006DBD40[];
extern u8 data_006DBD9C[];
extern u8 data_006DC414[];
extern u8 data_006DC470[];

ActorBase* createMojWaterModel7(ActorParam* param)
{
    return new MojWaterModel7(param);
}

ActorBase* createMojWaterModel8(ActorParam* param)
{
    return new MojWaterModel8(param);
}

ActorBase* createNpcCrossOldMan(ActorParam* param)
{
    return new NpcCrossOldMan(param);
}

NpcCustomerUra* createNpcCustomerUra(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcCustomerUra(param, 4, &sNpcCustomerUraAnimTable[0], -1);
        field<u8>(p, 0x911) = 3;
        ((NpcBase*)p)->setParam(&sNpcCustomerUraParam);
    }
    return (NpcCustomerUra*)p;
}

NpcDungeonGoal* createNpcDungeonGoal(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcDungeonGoal(param, 3, &sNpcStandardStepAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcDungeonGoalParam);
    }
    return (NpcDungeonGoal*)p;
}

NpcFortuneGirl* createNpcFortuneGirl(ActorParam* param)
{
    void* p = operator new(0xA2C);
    if (p) {
        new (p) NpcFortuneGirl(param);
        ((NpcBase*)p)->setParam(&sNpcFortuneGirlParam);
    }
    return (NpcFortuneGirl*)p;
}

ActorBase* createNpcGameOctorok(ActorParam* param)
{
    return new NpcGameOctorok(param);
}

NpcGameStadium* createNpcGameStadium(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcGameStadium(param, 0, 5);
        ((NpcBase*)p)->setParam(&sNpcGameStadiumParam);
    }
    return (NpcGameStadium*)p;
}

NpcItemHusband* createNpcItemHusband(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcItemHusband(param, 4, &sNpcItemHusbandAnimTable[0], -1);
        field<u8>(p, 0x911) = 3;
        ((NpcBase*)p)->setParam(&sNpcItemHusbandParam);
    }
    return (NpcItemHusband*)p;
}

NpcKakarikoBoy* createNpcKakarikoBoy(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcKakarikoBoy(param, 4, &sNpcStandardWalkAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcKakarikoBoyParam);
    }
    return (NpcKakarikoBoy*)p;
}

NpcMediumGanon* createNpcMediumGanon(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcMediumGanon(param, 4, &sNpcStandardWalkAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcMediumGanonParam);
    }
    return (NpcMediumGanon*)p;
}

NpcMobWomanUra* createNpcMobWomanUra(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcMobWomanUra(param, 3, &sNpcMobWomanUraAnimTable[0], -1);
        field<u8>(p, 0x911) = 2;
        ((NpcBase*)p)->setParam(&sNpcMobWomanUraParam);
    }
    return (NpcMobWomanUra*)p;
}

ActorBase* createNpcMountaineer(ActorParam* param)
{
    return new NpcMountaineer(param);
}

ActorBase* createNpcShopManBomb(ActorParam* param)
{
    return new NpcShopManBomb(param);
}

NpcShopManItem* createNpcShopManItem(ActorParam* param)
{
    void* p = operator new(0x9D8);
    if (p) {
        new (p) NpcShopManItem(param, cShopKind_Item);
        ((NpcBase*)p)->initAnim(3, 0, "\223\271\213\357\211\256\201\151\214\365\201\152" /* 道具屋（光） */, &sNpcShopManItemStepAnimTable[0]);
        ((NpcShopManItemStateBase*)p)->initStates();
        ((NpcBase*)p)->setParam(&sNpcShopManItemParam);
    }
    return (NpcShopManItem*)p;
}

ActorBase* createObjCreepeeBomb(ActorParam* param)
{
    return new ObjCreepeeBomb(param);
}

ActorBase* createObjCrystalBall(ActorParam* param)
{
    return new ObjCrystalBall(param);
}

ObjDemonPurple* createObjDemonPurple(ActorParam* param)
{
    void* p = operator new(0x510);
    if (p) {
        new (p) ObjDemonBase(param);
        void* actor = p;
        field<s32>(actor, 0x0) = (s32)data_006D9D98;
        field<u8>(actor, 0x4F9) = 0;
        field<s32>(actor, 0x320) = (s32)data_006D9DFC;
        if (((ObjDemonBase*)actor)->isFirst()) ((ActorBase*)actor)->registerEventReceiver();
        p = actor;
    }
    return (ObjDemonPurple*)p;
}

ObjDemonYellow* createObjDemonYellow(ActorParam* param)
{
    void* p = operator new(0x510);
    if (p) {
        new (p) ObjDemonBase(param);
        void* actor = p;
        field<s32>(actor, 0x0) = (s32)data_006D9E60;
        field<u8>(actor, 0x4F9) = 2;
        field<s32>(actor, 0x320) = (s32)data_006D9EC4;
        if (((ObjDemonBase*)actor)->isFirst()) ((ActorBase*)actor)->registerEventReceiver();
        p = actor;
    }
    return (ObjDemonYellow*)p;
}

ActorBase* createObjIceFloating(ActorParam* param)
{
    return new ObjIceFloating(param);
}

ActorBase* createObjMagicBottle(ActorParam* param)
{
    return new ObjMagicBottle(param);
}

ActorBase* createObjOctorokRock(ActorParam* param)
{
    return new ObjOctorokRock(param);
}

ActorBase* createObjOmugaiShell(ActorParam* param)
{
    return new ObjOmugaiShell(param);
}

ActorBase* createObjRupeeSilver(ActorParam* param)
{
    return new ObjRupeeSilver(param);
}

ActorBase* createObjWizFireBall(ActorParam* param)
{
    return new ObjWizFireBall(param);
}

ActorBase* createTagCameraFocus(ActorParam* param)
{
    return new TagCameraFocus(param);
}

ActorBase* createTagCameraTrail(ActorParam* param)
{
    return new TagCameraTrail(param);
}

ActorBase* createTagCaveSparkle(ActorParam* param)
{
    return new TagCaveSparkle(param);
}

ActorBase* createTagRupeeAppear(ActorParam* param)
{
    void* p = operator new(0x330);
    if (p) {
        new (p) TagRupeeAppear(param);
        copy<3>((u8*)p + 0x320, (void*)&sead::Vector3f::zero);
        field<u8>(p, 0x32C) = 0;
    }
    return (ActorBase*)p;
}

ActorBase* createTagSoundPlayer(ActorParam* param)
{
    return new TagSoundPlayer(param);
}

ActorBase* createTagSwitchPause(ActorParam* param)
{
    return new TagSwitchPause(param);
}

ActorBase* createTagSwitchTimer(ActorParam* param)
{
    return new TagSwitchTimer(param);
}

ActorBase* createTagTowerCamera(ActorParam* param)
{
    void* p = operator new(0x410);
    if (p) {
        new (p) TagTowerCamera(param);
        field<u16>(p, 0x40C) = field<u16>(p, 0x2C);
        field<s32>(p, 0x2E0) |= 2;
    }
    return (ActorBase*)p;
}

ActorBase* createAreaChangeScene(ActorParam* param)
{
    return new AreaChangeScene(param);
}

ActorBase* createAreaDropBeeTree(ActorParam* param)
{
    return new AreaDropBeeTree(param);
}

ActorBase* createAreaFixedCamera(ActorParam* param)
{
    return new AreaFixedCamera(param);
}

ActorBase* createAreaGroundColor(ActorParam* param)
{
    return new AreaGroundColor(param);
}

ActorBase* createAreaRockChecker(ActorParam* param)
{
    return new AreaRockChecker(param);
}

ActorBase* createAreaSwitchCheck(ActorParam* param)
{
    void* p = operator new(0x428);
    if (p) {
        new (p) AreaSwitchCheck(param);
        field<u16>(p, 0x424) = (u16)param->mArgs[0];
        field<u16>(p, 0x426) = (u16)param->mArgs[1];
    }
    return (ActorBase*)p;
}

ActorBase* createEnemyBubbleRope(ActorParam* param)
{
    return new EnemyBubbleRope(param);
}

ActorBase* createEnemyFallMaster(ActorParam* param)
{
    return new EnemyFallMaster(param);
}

ActorBase* createEnemyHagureBoss(ActorParam* param)
{
    return new EnemyHagureBoss(param);
}

ActorBase* createEnemyHagureHead(ActorParam* param)
{
    return new EnemyHagureHead(param);
}

ActorBase* createEnemyJellyGiibo(ActorParam* param)
{
    return new EnemyJellyGiibo(param);
}

ActorBase* createEnemyLightGhini(ActorParam* param)
{
    return new EnemyLightGhini(param);
}

ActorBase* createEnemySalamander(ActorParam* param)
{
    return new EnemySalamander(param);
}

ActorBase* createEnemyShadowLink(ActorParam* param)
{
    return new EnemyShadowLink(param);
}

ActorBase* createEnemyWirtShield(ActorParam* param)
{
    return new EnemyWirtShield(param);
}

ActorBase* createEnemyWizrobeIce(ActorParam* param)
{
    return new EnemyWizrobeIce(param);
}

ActorBase* createMapLoruleCastle(ActorParam* param)
{
    return new MapLoruleCastle(param);
}

MapSurfaceFixed* createMapSurfaceFixed(ActorParam* param)
{
    void* p = operator new(0x54C);
    if (p) {
        new (p) MapFixed(param, "MapActor");
        void* actor = p;
        s32 i = 0;
        field<s32>(actor, 0x0) = (s32)data_006DBC88;
        field<s32>(actor, 0x320) = (s32)data_006DBCDC;
        for (;;) {
            s32 model = field<s32>(actor, 0x530);
            s32 drawableNum = field<s32>(model, 0x5C);
            s32 index = i;
            if (drawableNum <= index) break;
            Drawable* drawable = (u32)drawableNum > (u32)index ? (Drawable*)field<s32>(field<s32>(model, 0x64), i * 4) : NULL;
            bool writesDepth = isWritingDepth(drawable);
            if (!writesDepth) {
                u32 sortKey = drawable->mSortKey;
                drawable->mPriority = 0x73;
                drawable->mSortKey = sortKey & ~0x7F80000 | 0x3980000;
            }
            i++;
        }
        p = actor;
    }
    return (MapSurfaceFixed*)p;
}

ActorBase* createMapSurfaceFloor(ActorParam* param)
{
    return new MapSurfaceFloor(param);
}

ActorBase* createMiniGameRSPeace(ActorParam* param)
{
    return new MiniGameRSPeace(param);
}

ActorBase* createMojBarrierIbara(ActorParam* param)
{
    return new MojBarrierIbara(param);
}

ActorBase* createMojBeltConveyor(ActorParam* param)
{
    return new MojBeltConveyor(param);
}

ActorBase* createMojNeedleRoller(ActorParam* param)
{
    return new MojNeedleRoller(param);
}

ActorBase* createMojSoliderPaint(ActorParam* param)
{
    return new MojSoliderPaint(param);
}

ActorBase* createMojSwitchCandle(ActorParam* param)
{
    return new MojSwitchCandle(param);
}

ActorBase* createMojSwitchTongue(ActorParam* param)
{
    return new MojSwitchTongue(param);
}

MojTreasureBoxL* createMojTreasureBoxL(ActorParam* param)
{
    void* p = operator new(0x53C);
    if (p) {
        new (p) MojTreasureBoxBase(param, "TreasureBoxL");
        void* actor = p;
        field<s32>(actor, 0x320) = (s32)data_006DC470;
        field<s32>(actor, 0x0) = (s32)data_006DC414;
        Shadow* shadow = ((Actor*)actor)->createShadow(0);
        field<s32>(actor, 0x538) = (s32)shadow;
        if (shadow) {
            shadow->updateScale();
            ((Shadow*)field<s32>(actor, 0x538))->followActor();
        }
        p = actor;
    }
    return (MojTreasureBoxL*)p;
}
