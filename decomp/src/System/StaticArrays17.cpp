#include "System/StaticArrays17.hpp"

#include "Actor/ActorFactories4.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyPawn.hpp"
#include "Actor/Enemy/EnemyPeaceBase.hpp"
#include "Actor/Enemy/EnemyPopoParts.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFairyBig.hpp"
#include "Actor/Npc/NpcGameRace.hpp"
#include "Actor/Npc/NpcShopManMagicUra.hpp"
#include "Actor/Npc/NpcThief.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersAreaPlayerStateCheck.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "System/StaticInitializersResourceMgr.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"

void func_004C18C0();
void func_00688D9C();

void destroyNpcBardLuteAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcBardLuteAnimTable, (void*)&func_004C18C0, 0xC, 3);
}

void destroyNpcFairyBigArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcFairyBigArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcGameRaceAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcGameRaceAnimTable, (void*)&func_004C18C0, 0xC, 5);
}

void destroyNpcShopManMagicAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcShopManMagicAnimTable, (void*)&func_004C18C0, 0xC, 3);
}

void destroySRCResultTAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCResultTAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMassBlockColorWidthRedModelFileNames()
{
    __aeabi_vec_dtor((void*)sMassBlockColorWidthRedModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames27()
{
    __aeabi_vec_dtor((void*)sItemNames27, (void*)&func_00688D9C, 8, 32);
}

void destroyItemNames28()
{
    __aeabi_vec_dtor((void*)sItemNames28, (void*)&func_00688D9C, 8, 32);
}

void destroyObjHeartShopModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjHeartShopModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames41()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames41, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcFairyBigAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcFairyBigAnimTable, (void*)&func_004C18C0, 0xC, 5);
}

void destroyNpcGameRaceSubModelExtraAnimNames()
{
    __aeabi_vec_dtor((void*)sNpcGameRaceSubModelExtraAnimNames, (void*)&func_004BCBA0, 8, 1);
}

void destroySRCResultTLevelAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCResultTLevelAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyRupeeTPaneNames()
{
    __aeabi_vec_dtor((void*)sRupeeTPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjStoneBeautyModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjStoneBeautyModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcFairyBigExtraAnimNames()
{
    __aeabi_vec_dtor((void*)sNpcFairyBigExtraAnimNames, (void*)&func_004BCBA0, 8, 1);
}

void destroyNpcGameRaceSubModelAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcGameRaceSubModelAnimTable, (void*)&func_004BDFF8, 0xC, 5);
}

void destroySRCMainSystemBaseBArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sSRCMainSystemBaseBArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyArrowPaneNames42()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames42, (void*)&func_00688D9C, 8, 4);
}

void destroyObjGtEvShieldModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjGtEvShieldModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyKyameronAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyKyameronAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcThiefArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcThiefArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcZoraAttendantArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcZoraAttendantArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroySRCMainSystemBaseBAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCMainSystemBaseBAnimNames, (void*)&func_00688D9C, 8, 5);
}

void destroyObjFruitEscapeModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjFruitEscapeModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyKyameronMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyKyameronMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyPawnAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyPawnAnimNames, (void*)&func_00688D9C, 8, 5);
}

void destroyEnemyTendolAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyTendolAnimNames, (void*)&func_00688D9C, 8, 0xB);
}

void destroyMojSoliderPaintMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojSoliderPaintMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcThiefAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcThiefAnimTable, (void*)&func_004C18C0, 0xC, 0xB);
}

void destroyNpcZoraAttendantAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcZoraAttendantAnimTable, (void*)&func_004C18C0, 0xC, 7);
}

void destroySRCMainSystemBaseBLevelAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCMainSystemBaseBLevelAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroySRCStartTAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCStartTAnimNames, (void*)&func_00688D9C, 8, 6);
}

void destroyEnemyMediumGanonArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sEnemyMediumGanonArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyEnemyMediumGanonAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyMediumGanonAnimNames, (void*)&func_00688D9C, 8, 0x2B);
}

void destroyEnemyMediumGanonFlatAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyMediumGanonFlatAnimNames, (void*)&func_00688D9C, 8, 0xC);
}

void destroyEnemyMediumGanonMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyMediumGanonMaterialAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjFruitStopModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjFruitStopModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyLikeLikeAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyLikeLikeAnimNames, (void*)&func_00688D9C, 8, 0xC);
}

void destroyEnemyPawnMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyPawnMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames29()
{
    __aeabi_vec_dtor((void*)sItemNames29, (void*)&func_00688D9C, 8, 32);
}

void destroyArrowPaneNames43()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames43, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcHintGhostArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcHintGhostArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcZoraAttendantExtraAnimNames()
{
    __aeabi_vec_dtor((void*)sNpcZoraAttendantExtraAnimNames, (void*)&func_004BCBA0, 8, 1);
}

void destroyArrowPaneNames44()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames44, (void*)&func_00688D9C, 8, 4);
}

void destroySRCMainSystemBaseBPartsNames()
{
    __aeabi_vec_dtor((void*)sSRCMainSystemBaseBPartsNames, (void*)&func_00688D9C, 8, 7);
}

void destroySRCStartTPartsNames()
{
    __aeabi_vec_dtor((void*)sSRCStartTPartsNames, (void*)&func_00688D9C, 8, 5);
}

void destroyObjGtEvHintGlassesModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjGtEvHintGlassesModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojDoorHouseArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMojDoorHouseArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojDoorWallHideAnimNames()
{
    __aeabi_vec_dtor((void*)sMojDoorWallHideAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcHintGhostAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcHintGhostAnimTable, (void*)&func_004C18C0, 0xC, 6);
}

void destroySRCMainSystemBaseBPicturePaneNames()
{
    __aeabi_vec_dtor((void*)sSRCMainSystemBaseBPicturePaneNames, (void*)&func_00688D9C, 8, 5);
}

void destroySRCStartTLevelAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCStartTLevelAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjDisplayBeeModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjDisplayBeeModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyPeaceAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyPeaceAnimNames, (void*)&func_00688D9C, 8, 7);
}

void destroyEnemyPopoAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyPopoAnimNames, (void*)&func_00688D9C, 8, 8);
}

void destroyMojDoorHouseAnimNames()
{
    __aeabi_vec_dtor((void*)sMojDoorHouseAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcShopManItemArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManItemArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroySRCMainSystemBaseBItemPicturePaneNames()
{
    __aeabi_vec_dtor((void*)sSRCMainSystemBaseBItemPicturePaneNames, (void*)&func_00688D9C, 8, 3);
}

void destroySRCRecordListTArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sSRCRecordListTArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}
