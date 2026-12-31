#include "Actor/ActorFactories6.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AreaPlayerStateCheck.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjBlackShueyesBall.hpp"
#include "Actor/Boss/ObjMediumGanonBallChild.hpp"
#include "Actor/Boss/ObjMediumGanonFireObj.hpp"
#include "Actor/Boss/ObjMediumGanonMagicDark.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/EnemyHockBockBullet.hpp"
#include "Actor/Enemy/EnemyIronSoldierSilver.hpp"
#include "Actor/Enemy/TagKyameronGenerator.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcBlacksmithWifeUra.hpp"
#include "Actor/Npc/NpcMilkBarMasterUra.hpp"
#include "Actor/Npc/NpcShopManFortuneUra.hpp"
#include "Actor/Npc/NpcShopManGoldenBee.hpp"
#include "Actor/Npc/NpcShopManItemLakeUra.hpp"
#include "Actor/Npc/NpcShopManItemStateBase.hpp"
#include "Actor/Npc/NpcShopManStallkeeper.hpp"
#include "Actor/Npc/NpcTreasureHunterDark.hpp"
#include "Actor/Npc/NpcTreasureHunterGrave.hpp"
#include "Actor/Npc/NpcTreasureHunterLight.hpp"
#include "Actor/Object/AreaDropRandom3Tree.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/MassBlockColorWidthBlue.hpp"
#include "Actor/Object/MassBlockColorWidthRed.hpp"
#include "Actor/Object/MojCandleBase.hpp"
#include "Actor/Object/MojCandleFloorHyrule.hpp"
#include "Actor/Object/MojCandleWallDokuro.hpp"
#include "Actor/Object/MojCandleWallWindOutSide.hpp"
#include "Actor/Object/MojColiseumAudience.hpp"
#include "Actor/Object/MojDoorWallHideCastle.hpp"
#include "Actor/Object/MojDoorWallHideDokuro.hpp"
#include "Actor/Object/MojDoorWallHideWater.hpp"
#include "Actor/Object/MojFloorBreakDokuro.hpp"
#include "Actor/Object/MojHyruleSoliderPaint.hpp"
#include "Actor/Object/MojLiftJumpStandCave.hpp"
#include "Actor/Object/MojSwitchTileDokuroOctagon.hpp"
#include "Actor/Object/MojSwitchTileEastOctagon.hpp"
#include "Actor/Object/MojSwitchTileEastSquare.hpp"
#include "Actor/Object/MojSwitchTileGanonOctagon.hpp"
#include "Actor/Object/MojSwitchTileSandOctagon.hpp"
#include "Actor/Object/MojWallBreakBigGanon.hpp"
#include "Actor/Object/MojWallBreakFieldDark.hpp"
#include "Actor/Object/MojWallBreakFieldLight.hpp"
#include "Actor/Object/MojWallBreakGateDark.hpp"
#include "Actor/Object/MojWallBreakHouseDark.hpp"
#include "Actor/Object/ObjEventStoneBeauty.hpp"
#include "Actor/Object/ObjGtEvBottleMessage.hpp"
#include "Actor/Object/ObjPictureSahasPupil.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/TagCrossLavaGenerator.hpp"
#include "Actor/Object/TagMiniGameTowerStart.hpp"
#include "Actor/Object/WallBreakBaseTypes.hpp"
#include "Actor/ShopKind.hpp"
#include "Actor/TagActivateOnEventChecker.hpp"
#include "Actor/TagCameraFocusEnemy.hpp"
#include "Actor/TagCaveBombEntrance.hpp"
#include "Actor/TagDoorOpenCloseChecker.hpp"
#include "Actor/TagHolocaustChecker.hpp"
#include "Actor/TagOverwriteRestart.hpp"
#include "Actor/TagSwitchSoundPlayer.hpp"
#include "Camera/AreaCameraAddDistance.hpp"
#include "Camera/AreaFixedAngleCamera.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/TagCameraAddDistance.hpp"
#include "Camera/TagSageRoomCameraMgr.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/AreaEventTalkEpilogue.hpp"
#include "Event/AreaEventTalkScripted.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapField.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Angle.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/TagMiniGameTowerGoal.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "Types.hpp"

extern s32 data_006944B4;
extern s32 data_006944B8;
extern u8 data_006944BC[];
extern u8 data_006E4D58[];
extern u8 data_006E4DB0[];
extern u8 data_006E5050[];
extern u8 data_006E50A4[];
extern u8 data_006E51C0[];
extern u8 data_006E5214[];
extern u8 data_006E54C0[];
extern u8 data_006E5578[];
extern u8 data_006E55DC[];
extern u8 data_006E5694[];
extern u8 data_006E5A10[];
extern u8 data_006E5A88[];
extern u8 data_006E5DA4[];
extern u8 data_006E5DF8[];
extern u8 data_006E5E5C[];
extern u8 data_006E5EB0[];
extern u8 data_006E6360[];
extern u8 data_006E63B4[];
extern u8 data_006E6418[];
extern u8 data_006E6474[];
extern u8 data_006E64D8[];
extern u8 data_006E652C[];
extern u8 data_006E659C[];
extern u8 data_006E65F0[];
extern u8 data_006E6654[];
extern u8 data_006E66A8[];
extern u8 data_006E6988[];
extern u8 data_006E6A44[];
extern u8 data_006E6E44[];
extern u8 data_006E6E98[];
extern u8 data_006E6EFC[];
extern u8 data_006E7288[];
extern u8 data_006E72DC[];
extern u8 data_006E766C[];
extern u8 data_006E76C8[];
extern u8 data_006E77E4[];
extern u8 data_006E7838[];
extern u8 data_006E789C[];
extern u8 data_006E78F0[];
extern u8 data_006E7954[];
extern u8 data_006E7A10[];
extern u8 data_006E7A74[];
extern u8 data_006E7B30[];
extern u8 data_006E7CB4[];
extern u8 data_006E7D70[];
extern u8 data_006E8038[];
extern u8 data_006E8274[];
extern u8 data_006E82F8[];
extern u8 data_006E8564[];
extern u8 data_006E85B8[];
extern u8 data_006E8684[];
extern u8 data_006E8740[];
extern u8 data_006E87A4[];
extern u8 data_006E8860[];
extern u8 data_006E8D54[];
extern u8 data_006E8DA8[];
extern u8 data_006E96D0[];
extern u8 data_006E9724[];
extern u8 data_006E9788[];
extern u8 data_006E97DC[];
extern u8 data_006E9840[];
extern u8 data_006E9894[];
extern u8 data_006E9CCC[];
extern u8 data_006E9D20[];
extern u8 data_006E9DFC[];
extern u8 data_006EA518[];
extern u8 data_006EA56C[];
extern u8 data_006F4B78[];

ActorBase* createAreaDropRandom3Tree(ActorParam* param)
{
    return new AreaDropRandom3Tree(param);
}

ActorBase* createAreaEventTalk_00609088(ActorParam* param)
{
    return new AreaEventTalk_(param);
}

ActorBase* createEnemyHockBockBullet(ActorParam* param)
{
    return new EnemyHockBockBullet(param);
}

MojCandleWallDokuro* createMojCandleWallDokuro(ActorParam* param)
{
    void* p = operator new(0x418);
    if (p) {
        new (p) MojCandleWallDokuro(param);
        ((MojCandleBase*)p)->addCollisionBody(0.2f);
        ActorModel* actorModel = ((Actor*)p)->createModel(0, 0, 0, true, 0, 0);
        field<s32>(p, 0x40C) = (s32)actorModel;
        actorModel->mFlags |= 0x40000000;
        makeMatrixY(&actorModel->mMatrix, field<s32>(p, 0x3E8), (sead::Vector3f*)((u8*)p + 0x3D0));
        ((ActorModel*)field<s32>(p, 0x40C))->updateMatrix();
    }
    return (MojCandleWallDokuro*)p;
}

ActorBase* createMojColiseumAudience(ActorParam* param)
{
    return new MojColiseumAudience(param);
}

ActorBase* createMojFloorBreakDokuro(ActorParam* param)
{
    return new MojFloorBreakDokuro(param, true);
}

NpcMilkBarMasterUra* createNpcMilkBarMasterUra(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcMilkBarMasterUra(param);
        ((NpcBase*)p)->setParam(&sNpcMilkBarMasterUraParam);
    }
    return (NpcMilkBarMasterUra*)p;
}

NpcShopManGoldenBee* createNpcShopManGoldenBee(ActorParam* param)
{
    void* p = operator new(0x98C);
    if (p) {
        new (p) NpcShopManGoldenBee(param, 2, &sNpcStandardTalkAnimTable[0], -1);
        ((NpcBase*)p)->setParam(&sNpcShopManGoldenBeeParam);
        field<s32>(p, 0x8AC) |= 16;
    }
    return (NpcShopManGoldenBee*)p;
}

ActorBase* createObjBlackShueyesBall(ActorParam* param)
{
    return new ObjBlackShueyesBall(param);
}

ActorBase* createObjEventStoneBeauty(ActorParam* param)
{
    return new ObjEventStoneBeauty(param);
}

ActorBase* createTagCameraFocusEnemy(ActorParam* param)
{
    return new TagCameraFocusEnemy(param);
}

TagCaveBombEntrance* createTagCaveBombEntrance(ActorParam* param)
{
    void* p = operator new(0x320);
    if (p) {
        new (p) ActorBase(param);
        void* actor = p;
        field<s32>(actor, 0x0) = (s32)data_006E5A10;
        s16 links = param->mLinks[0];
        if (links > 0) {
            ActorBase* linkedActor = sActorMgr->mTable.findByPlacementId(links, 0);
            if (linkedActor) {
                s32 actorId = ((Actor*)linkedActor)->getActorId();
                if (actorId == cActorId_MapField) ((MapField*)linkedActor)->resetMaterialAlphas();
            }
        }
        field<u8>(actor, 0x2D7) = 1;
        p = actor;
    }
    return (TagCaveBombEntrance*)p;
}

ActorBase* createTagHolocaustChecker(ActorParam* param)
{
    return new TagHolocaustChecker(param);
}

ActorBase* createTagOverwriteRestart(ActorParam* param)
{
    return new TagOverwriteRestart(param);
}

AreaFixedAngleCamera* createAreaFixedAngleCamera(ActorParam* param)
{
    void* p = operator new(0x41C);
    if (p) {
        new (p) AreaFixedAngleCamera(param);
        field<s32>(p, 0x410) = (s32)((Actor*)p)->createShape(0);
        field<s32>(p, 0x414) = degToAngle((f32)field<s16>(p, 0x2C) * 0.01f);
        field<s32>(p, 0x418) = field<s32>(p, 0x48);
        ((CollisionShape*)field<s32>(p, 0x410))->update();
    }
    return (AreaFixedAngleCamera*)p;
}

AreaPlayerStateCheck* createAreaPlayerStateCheck(ActorParam* param)
{
    void* p = operator new(0x424);
    if (p) {
        new (p) AreaPlayerStateCheck(param);
        field<s32>(p, 0x40C) = (s32)((Actor*)p)->createShape(0);
        field<s32>(p, 0x414) = 0;
        copy<2>((u8*)p + 0x418, (void*)data_006944BC);
        field<s32>(p, 0x420) = 0;
        field<s32>(p, 0x410) = (s32)data_006F4B78;
        ((CollisionShape*)field<s32>(p, 0x40C))->update();
        s32 functionAddress = data_006944B4;
        s32 functionAdjust = data_006944B8;
        field<s32>(p, 0x414) = (s32)p;
        field<s32>(p, 0x418) = functionAddress;
        field<s32>(p, 0x41C) = functionAdjust;
    }
    return (AreaPlayerStateCheck*)p;
}

MojCandleFloorHyrule* createMojCandleFloorHyrule(ActorParam* param)
{
    void* p = operator new(0x418);
    if (p) {
        new (p) MojCandleFloorHyrule(param);
        ((MojCandleBase*)p)->addCollisionBody(0.0f);
        ActorModel* actorModel = ((Actor*)p)->createModel(0, 0, 0, true, 0, 0);
        field<s32>(p, 0x40C) = (s32)actorModel;
        actorModel->mFlags |= 0x40000000;
        makeMatrixY(&actorModel->mMatrix, field<s32>(p, 0x3E8), (sead::Vector3f*)((u8*)p + 0x3D0));
        ((ActorModel*)field<s32>(p, 0x40C))->updateMatrix();
    }
    return (MojCandleFloorHyrule*)p;
}

MojDoorWallHideWater* createMojDoorWallHideWater(ActorParam* param)
{
    void* p = operator new(0x4F4);
    if (p) {
        new (p) MojDoorWallHideWater(param);
        ((DoorBase*)p)->updateModelMatrix();
        ((DoorBase*)p)->initShape(0);
        ((DoorBase*)p)->createCollisionBody(0.25f, 0.0f, 0.0f);
        field<u16>(field<s32>(field<s32>(p, 0x484), 0x18), 0x28) = 0xA3;
        ((DoorBase*)p)->updateModelMatrix();
    }
    return (MojDoorWallHideWater*)p;
}

ActorBase* createMojLiftJumpStandCave(ActorParam* param)
{
    return new MojLiftJumpStandCave(param);
}

MojWallBreakBigGanon* createMojWallBreakBigGanon(ActorParam* param)
{
    sead::Vector3f offset;
    sead::Vector3f centerOffset;
    f32 x;
    void* p = operator new(0x458);
    if (p) {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 1.25f;
        new (p) MojWallBreakBigGanon(param, 3, false, offset, false, false);
        field<u8>(p, 0x436) = 0;
        field<u8>(p, 0x437) = 1;
        ((WallBreakBase*)p)->initState();
        makeVector(&centerOffset, field<s32>(p, 0x3E8), field<f32>(field<s32>(p, 0x418), 0x60));
        centerOffset.y = 0.0f;
        ((sead::Vector3f*)((u8*)p + 0x424))->setAdd(*(sead::Vector3f*)((u8*)p + 0x424), centerOffset);
    }
    return (MojWallBreakBigGanon*)p;
}

MojWallBreakGateDark* createMojWallBreakGateDark(ActorParam* param)
{
    void* p = operator new(0x458);
    if (p) {
        new (p) MojWallBreakGateDark(param, 1, false, sead::Vector3f::zero, false, true);
        field<u8>(p, 0x436) = 0;
        ((WallBreakBase*)p)->initState();
    }
    return (MojWallBreakGateDark*)p;
}

ActorBase* createNpcBlacksmithWifeUra(ActorParam* param)
{
    return new NpcBlacksmithWifeUra(param);
}

NpcShopManFortuneUra* createNpcShopManFortuneUra(ActorParam* param)
{
    void* p = operator new(0xA2C);
    if (p) {
        new (p) NpcShopManFortuneUra(param);
        ((NpcBase*)p)->setParam(&sNpcShopManFortuneUraParam);
    }
    return (NpcShopManFortuneUra*)p;
}

ActorBase* createObjGtEvBottleMessage(ActorParam* param)
{
    return new ObjGtEvBottleMessage(param);
}

ActorBase* createObjPictureSahasPupil(ActorParam* param)
{
    return new ObjPictureSahasPupil(param);
}

TagCameraAddDistance* createTagCameraAddDistance(ActorParam* param)
{
    void* p = operator new(0x410);
    if (p) {
        new (p) TagCameraAddDistance(param);
        field<s32>(p, 0x2E0) |= 2;
        field<u8>(p, 0x40C) = field<u16>(p, 0x32) & 1;
        ((TagCameraAddDistance*)p)->apply();
        sCameraMgr->mIsZoomResetRequested = true;
    }
    return (TagCameraAddDistance*)p;
}

ActorBase* createTagKyameronGenerator(ActorParam* param)
{
    void* p = operator new(0x334);
    if (p) {
        new (p) TagKyameronGenerator(param);
        void* actor = p;
        field<s32>(p, 0x320) = field<s32>(p, 0x8);
        field<s32>(p, 0x324) = field<s32>(p, 0xC);
        field<s32>(p, 0x328) = field<s32>(actor, 0x10);
        if ((u16)param->mArgs[1] == 1) {
            field<u8>(actor, 0x330) = 1;
            ((TagKyameronGenerator*)actor)->updateSpawnHeight();
        }
        p = actor;
    }
    return (ActorBase*)p;
}

ActorBase* createTagMiniGameTowerGoal(ActorParam* param)
{
    return new TagMiniGameTowerGoal(param);
}

ActorBase* createTagSageRoomCameraMgr(ActorParam* param)
{
    return new TagSageRoomCameraMgr(param);
}

ActorBase* createTagSwitchSoundPlayer(ActorParam* param)
{
    return new TagSwitchSoundPlayer(param);
}

AreaCameraAddDistance* createAreaCameraAddDistance(ActorParam* param)
{
    void* p = operator new(0x410);
    if (p) {
        new (p) AreaCameraAddDistance(param);
        CollisionShape* collisionShape = ((Actor*)p)->createShape(0);
        field<s32>(p, 0x40C) = (s32)collisionShape;
        field<s32>(p, 0x2E0) |= 2;
        collisionShape->update();
        ((AreaCameraAddDistance*)p)->apply();
    }
    return (AreaCameraAddDistance*)p;
}

ActorBase* createAreaEventTalkEpilogue(ActorParam* param)
{
    return new AreaEventTalkEpilogue(param);
}

ActorBase* createMojDoorWallHideCastle(ActorParam* param)
{
    return new MojDoorWallHideCastle(param);
}

MojDoorWallHideDokuro* createMojDoorWallHideDokuro(ActorParam* param)
{
    void* p = operator new(0x4F4);
    if (p) {
        new (p) MojDoorWallHideDokuro(param);
        ((DoorBase*)p)->updateModelMatrix();
        ((DoorBase*)p)->initShape(0);
        ((DoorBase*)p)->createCollisionBody(0.25f, 0.0f, 0.0f);
        field<u16>(field<s32>(field<s32>(p, 0x484), 0x18), 0x28) = 0xA3;
        ((DoorBase*)p)->updateModelMatrix();
    }
    return (MojDoorWallHideDokuro*)p;
}

ActorBase* createMojHyruleSoliderPaint(ActorParam* param)
{
    return new MojHyruleSoliderPaint(param);
}

MojWallBreakFieldDark* createMojWallBreakFieldDark(ActorParam* param)
{
    void* p = operator new(0x458);
    if (p) {
        new (p) MojWallBreakFieldDark(param, 2, true, sead::Vector3f::zero, false, false);
        field<u8>(p, 0x436) = 0;
        ((WallBreakBase*)p)->initState();
    }
    return (MojWallBreakFieldDark*)p;
}

MojWallBreakHouseDark* createMojWallBreakHouseDark(ActorParam* param)
{
    sead::Vector3f vector;
    f32 x;
    void* p = operator new(0x458);
    if (p) {
        vector.x = 0.0f;
        vector.y = 0.0f;
        vector.z = -0.5f;
        new (p) MojWallBreakHouseDark(param, 0, true, vector, false, false);
        field<u8>(p, 0x436) = 0;
        ((WallBreakBase*)p)->initState();
    }
    return (MojWallBreakHouseDark*)p;
}

NpcShopManItemLakeUra* createNpcShopManItemLakeUra(ActorParam* param)
{
    void* p = operator new(0x9D8);
    if (p) {
        new (p) NpcShopManItemLakeUra(param, cShopKind_Item);
        ((NpcBase*)p)->initAnim(3, 0, "\223\271\213\357\211\256:\214\316\201\151\210\305\201\152" /* 道具屋:湖（闇） */, &sNpcShopManItemStepAnimTable[0]);
        ((NpcShopManItemStateBase*)p)->initStates();
        ((NpcBase*)p)->setParam(&sNpcShopManItemLakeUraParam);
    }
    return (NpcShopManItemLakeUra*)p;
}

NpcShopManStallkeeper* createNpcShopManStallkeeper(ActorParam* param)
{
    void* p = operator new(0x9D8);
    if (p) {
        new (p) NpcShopManStallkeeper(param, cShopKind_Item);
        ((NpcBase*)p)->initAnim(2, 0, "\230\111\223\130\217\244" /* 露店商 */, &sNpcShopManItemTalkAnimTable[0]);
        ((NpcShopManItemStateBase*)p)->initStates();
        ((NpcBase*)p)->setParam(&sNpcShopManStallkeeperParam);
        field<s32>(p, 0x8AC) |= 16;
    }
    return (NpcShopManStallkeeper*)p;
}

ActorBase* createNpcTreasureHunterDark(ActorParam* param)
{
    return new NpcTreasureHunterDark(param);
}

ActorBase* createObjMediumGanonFireObj(ActorParam* param)
{
    return new ObjMediumGanonFireObj(param);
}

ActorBase* createObjMediumGanonTrident(ActorParam* param)
{
    return new ObjMediumGanonTrident(param);
}

TagCrossLavaGenerator* createTagCrossLavaGenerator(ActorParam* param)
{
    void* p = operator new(0x328);
    if (p) {
        new (p) TagCrossLavaGenerator(param);
        __aeabi_vec_ctor_nocookie_nodtor((u8*)p + 0x320, (void*)&constructActorHandle, 4, 2);
    }
    return (TagCrossLavaGenerator*)p;
}

ActorBase* createTagMiniGameTowerStart(ActorParam* param)
{
    return new TagMiniGameTowerStart(param);
}

ActorBase* createEnemyIronSoldierSilver(ActorParam* param)
{
    return new EnemyIronSoldierSilver(param);
}

ActorBase* createMassBlockColorWidthRed(ActorParam* param)
{
    return new MassBlockColorWidthRed(param);
}

MojWallBreakFieldLight* createMojWallBreakFieldLight(ActorParam* param)
{
    void* p = operator new(0x458);
    if (p) {
        new (p) MojWallBreakFieldLight(param, 2, true, sead::Vector3f::zero, false, false);
        field<u8>(p, 0x436) = 0;
        ((WallBreakBase*)p)->initState();
    }
    return (MojWallBreakFieldLight*)p;
}

ActorBase* createNpcTreasureHunterGrave(ActorParam* param)
{
    return new NpcTreasureHunterGrave(param);
}

ActorBase* createNpcTreasureHunterLight(ActorParam* param)
{
    return new NpcTreasureHunterLight(param);
}

ActorBase* createMassBlockColorWidthBlue(ActorParam* param)
{
    return new MassBlockColorWidthBlue(param);
}

ActorBase* createMojSwitchTileEastSquare(ActorParam* param)
{
    return new MojSwitchTileEastSquare(param);
}

ActorBase* createObjMediumGanonBallChild(ActorParam* param)
{
    return new ObjMediumGanonBallChild(param);
}

ActorBase* createObjMediumGanonMagicDark(ActorParam* param)
{
    return new ObjMediumGanonMagicDark(param);
}

ActorBase* createTagDoorOpenCloseChecker(ActorParam* param)
{
    return new TagDoorOpenCloseChecker(param);
}

MojCandleWallWindOutSide* createMojCandleWallWindOutSide(ActorParam* param)
{
    void* p = operator new(0x418);
    if (p) {
        new (p) MojCandleWallWindOutSide(param);
        ((MojCandleBase*)p)->addCollisionBody(0.2f);
        ActorModel* actorModel = ((Actor*)p)->createModel(0, 0, 0, true, 0, 0);
        field<s32>(p, 0x40C) = (s32)actorModel;
        actorModel->mFlags |= 0x40000000;
        makeMatrixY(&actorModel->mMatrix, field<s32>(p, 0x3E8), (sead::Vector3f*)((u8*)p + 0x3D0));
        ((ActorModel*)field<s32>(p, 0x40C))->updateMatrix();
    }
    return (MojCandleWallWindOutSide*)p;
}

ActorBase* createMojSwitchTileEastOctagon(ActorParam* param)
{
    return new MojSwitchTileEastOctagon(param);
}

ActorBase* createMojSwitchTileSandOctagon(ActorParam* param)
{
    return new MojSwitchTileSandOctagon(param);
}

ActorBase* createMojSwitchTileGanonOctagon(ActorParam* param)
{
    return new MojSwitchTileGanonOctagon(param);
}

ActorBase* createTagActivateOnEventChecker(ActorParam* param)
{
    return new TagActivateOnEventChecker(param);
}

ActorBase* createMojSwitchTileDokuroOctagon(ActorParam* param)
{
    return new MojSwitchTileDokuroOctagon(param);
}
