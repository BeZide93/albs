#include "System/StaticArrays18.hpp"

#include "Actor/ActorFactories5.hpp"
#include "Actor/Enemy/EnemyGoozeBase.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcSahasrahla.hpp"
#include "Actor/Npc/NpcShopManItemBaseParts.hpp"
#include "Actor/Object/MojBarrier.hpp"
#include "Actor/Object/MojBeltConveyor.hpp"
#include "Minigame/MiniGameRSCrowly.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersAreaCameraOffset.hpp"
#include "System/StaticInitializersAreaPlayerStateCheck.hpp"
#include "System/StaticInitializersCameraShake.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/StaticInitializersNpcGameStadium.hpp"
#include "System/StaticInitializersResourceMgr.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "System/StaticInitializersShadowLinkStateSandRod.hpp"

void func_004C18C0();
void func_00688D9C();

void destroySRCStartTPicturePaneNames()
{
    __aeabi_vec_dtor((void*)sSRCStartTPicturePaneNames, (void*)&func_00688D9C, 8, 3);
}

void destroyObjDisplayFairyModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjDisplayFairyModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames30()
{
    __aeabi_vec_dtor((void*)sItemNames30, (void*)&func_00688D9C, 8, 32);
}

void destroyMojWaterFlowMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojWaterFlowMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMiniGameRSCrowlyArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMiniGameRSCrowlyArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcGameTreasureArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcGameTreasureArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcHinoxArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcHinoxArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcShopManItemWalkAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcShopManItemWalkAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyArrowPaneNames45()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames45, (void*)&func_00688D9C, 8, 4);
}

void destroyArrowPaneNames46()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames46, (void*)&func_00688D9C, 8, 4);
}

void destroySRCMainSystemBaseBPaneNames()
{
    __aeabi_vec_dtor((void*)sSRCMainSystemBaseBPaneNames, (void*)&func_00688D9C, 8, 3);
}

void destroySRCRecordListTAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCRecordListTAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroySRCStartTPaneNames()
{
    __aeabi_vec_dtor((void*)sSRCStartTPaneNames, (void*)&func_00688D9C, 8, 3);
}

void destroyObjPotMagicModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPotMagicModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames47()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames47, (void*)&func_00688D9C, 8, 4);
}

void destroyMiniGameRSCrowlyAnimNames()
{
    __aeabi_vec_dtor((void*)sMiniGameRSCrowlyAnimNames, (void*)&func_00688D9C, 8, 6);
}

void destroyNpcGameTreasureAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcGameTreasureAnimTable, (void*)&func_004C18C0, 0xC, 3);
}

void destroyNpcHinoxAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcHinoxAnimTable, (void*)&func_004C18C0, 0xC, 0xB);
}

void destroyNpcShopManItemTalkAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcShopManItemTalkAnimTable, (void*)&func_004C18C0, 0xC, 2);
}

void destroySRCResultTimeUpTArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sSRCResultTimeUpTArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjPotMagicSModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPotMagicSModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcHinoxMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sNpcHinoxMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcShopManItemStepAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcShopManItemStepAnimTable, (void*)&func_004C18C0, 0xC, 3);
}

void destroySRCResultTimeUpTAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCResultTimeUpTAnimNames, (void*)&func_00688D9C, 8, 7);
}

void destroyStadiumTArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sStadiumTArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMassBlockColorWidthBlueModelFileNames()
{
    __aeabi_vec_dtor((void*)sMassBlockColorWidthBlueModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames48()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames48, (void*)&func_00688D9C, 8, 4);
}

void destroyObjOctorokRockModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjOctorokRockModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyGoozeAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyGoozeAnimNames, (void*)&func_00688D9C, 8, 9);
}

void destroyMojBarrierMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojBarrierMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcShopManStallkeeperMessageLabels()
{
    __aeabi_vec_dtor((void*)sNpcShopManStallkeeperMessageLabels, (void*)&func_00688D9C, 8, 0xA);
}

void destroyObjPictureSahasPupilArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjPictureSahasPupilArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroySRCResultTimeUpTPaneNames()
{
    __aeabi_vec_dtor((void*)sSRCResultTimeUpTPaneNames, (void*)&func_00688D9C, 8, 7);
}

void destroyStadiumTAnimNames()
{
    __aeabi_vec_dtor((void*)sStadiumTAnimNames, (void*)&func_00688D9C, 8, 5);
}

void destroyObjSlarokRockModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjSlarokRockModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyCoppiAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyCoppiAnimNames, (void*)&func_00688D9C, 8, 8);
}

void destroyNpcCrossOldManArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcCrossOldManArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcShopManItemMessageLabels()
{
    __aeabi_vec_dtor((void*)sNpcShopManItemMessageLabels, (void*)&func_00688D9C, 8, 2);
}

void destroyObjPictureArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjPictureArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjPictureSahasPupilAnimNames()
{
    __aeabi_vec_dtor((void*)sObjPictureSahasPupilAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroySRCResultTimeUpTLevelAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCResultTimeUpTLevelAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjRupeeGoldModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjRupeeGoldModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojBeltConveyorMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojBeltConveyorMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojSwitchTongueAnimNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchTongueAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcCrossOldManAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcCrossOldManAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyNpcSahasrahlaArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcSahasrahlaArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcShopManItemLakeMessageLabels()
{
    __aeabi_vec_dtor((void*)sNpcShopManItemLakeMessageLabels, (void*)&func_00688D9C, 8, 2);
}

void destroyObjCrystalBallMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sObjCrystalBallMaterialAnimNames, (void*)&func_00688D9C, 8, 5);
}

void destroyObjPictureMessageLabels()
{
    __aeabi_vec_dtor((void*)sObjPictureMessageLabels, (void*)&func_00688D9C, 8, 7);
}

void destroyObjPictureSahasPupilMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sObjPictureSahasPupilMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroySRCResultTimeUpTTextPaneNames()
{
    __aeabi_vec_dtor((void*)sSRCResultTimeUpTTextPaneNames, (void*)&func_00688D9C, 8, 2);
}

void destroyObjRupeeSilverModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjRupeeSilverModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSwitchPullAnimNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchPullAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcCrossOldManSubModelAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcCrossOldManSubModelAnimTable, (void*)&func_004BDFF8, 0xC, 3);
}

void destroyNpcSahasrahlaAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcSahasrahlaAnimTable, (void*)&func_004C18C0, 0xC, 6);
}

void destroyNpcShopManItemUraMessageLabels()
{
    __aeabi_vec_dtor((void*)sNpcShopManItemUraMessageLabels, (void*)&func_00688D9C, 8, 2);
}

void destroyObjPendantModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPendantModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames49()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames49, (void*)&func_00688D9C, 8, 4);
}

void destroyEnemyRopaAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyRopaAnimNames, (void*)&func_00688D9C, 8, 9);
}

void destroyEnemyTainonAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyTainonAnimNames, (void*)&func_00688D9C, 8, 7);
}
