#include "System/StaticArrays15.hpp"

#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcClimber.hpp"
#include "Actor/Npc/NpcDanpei.hpp"
#include "Actor/Npc/NpcMilkBarMasterBase.hpp"
#include "Actor/Npc/NpcShopManBomb.hpp"
#include "Actor/Npc/NpcSoldier.hpp"
#include "Actor/Npc/NpcWoodGirl.hpp"
#include "Actor/Object/MojPebble.hpp"
#include "Actor/Object/MojRaft.hpp"
#include "Actor/Object/ObjTriForce.hpp"
#include "Menu/SRCRecordListParts.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrPushHeaps.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersAreaPlayerStateCheck.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMojBeamos.hpp"
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/StaticInitializersNpcGameStadium.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "System/StaticInitializersObjIceBlock.hpp"
#include "System/StaticInitializersResourceMgr.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"

void func_004C18C0();
void func_00688D9C();

void destroyNpcClimberSubModelAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcClimberSubModelAnimTable, (void*)&func_004BDFF8, 0xC, 0xF);
}

void destroyNpcCommanderExtraAnimNames()
{
    __aeabi_vec_dtor((void*)sNpcCommanderExtraAnimNames, (void*)&func_004BCBA0, 8, 1);
}

void destroyNpcDanpeiArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcDanpeiArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcMilkBarMasterArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcMilkBarMasterArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjGoroIwaModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjGoroIwaModelFileNames, (void*)&func_00688D9C, 8, 3);
}

void destroyNpcDanpeiAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcDanpeiAnimTable, (void*)&func_004C18C0, 0xC, 8);
}

void destroyNpcGameKokkoArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcGameKokkoArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcMilkBarMasterAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcMilkBarMasterAnimTable, (void*)&func_004C18C0, 0xC, 3);
}

void destroyArrowPaneNames32()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames32, (void*)&func_00688D9C, 8, 4);
}

void destroyObjGoroIronModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjGoroIronModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames20()
{
    __aeabi_vec_dtor((void*)sItemNames20, (void*)&func_00688D9C, 8, 32);
}

void destroyNpcGameKokkoAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcGameKokkoAnimTable, (void*)&func_004C18C0, 0xC, 3);
}

void destroyNpcSoldierArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcSoldierArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyGetMedalAnimNames()
{
    __aeabi_vec_dtor((void*)sGetMedalAnimNames, (void*)&func_00688D9C, 8, 5);
}

void destroyObjGoroNeedleModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjGoroNeedleModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames21()
{
    __aeabi_vec_dtor((void*)sItemNames21, (void*)&func_00688D9C, 8, 32);
}

void destroyItemNames22()
{
    __aeabi_vec_dtor((void*)sItemNames22, (void*)&func_00688D9C, 8, 32);
}

void destroyItemNames23()
{
    __aeabi_vec_dtor((void*)sItemNames23, (void*)&func_00688D9C, 8, 32);
}

void destroyMojRaftAnimNames()
{
    __aeabi_vec_dtor((void*)sMojRaftAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojSwitchHitMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchHitMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcSoldierAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcSoldierAnimTable, (void*)&func_004C18C0, 0xC, 7);
}

void destroyNpcWoodGirlArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcWoodGirlArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjStopGoroNeedleModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjStopGoroNeedleModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyLayoutArchiveNames()
{
    __aeabi_vec_dtor((void*)sLayoutArchiveNames, (void*)&func_00688D9C, 8, 0x11);
}

void destroyMojDiaryArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMojDiaryArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojPebbleLightMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojPebbleLightMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcSoldierExtraAnimNames()
{
    __aeabi_vec_dtor((void*)sNpcSoldierExtraAnimNames, (void*)&func_004BCBA0, 8, 1);
}

void destroyNpcWoodGirlAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcWoodGirlAnimTable, (void*)&func_004C18C0, 0xC, 7);
}

void destroyObjRentalItemModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjRentalItemModelFileNames, (void*)&func_00688D9C, 8, 0xC);
}

void destroyMojDiaryAnimNames()
{
    __aeabi_vec_dtor((void*)sMojDiaryAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcShopManBombArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManBombArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjTriForceAnimNames()
{
    __aeabi_vec_dtor((void*)sObjTriForceAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjCrystalModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjCrystalModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcShopManBombAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcShopManBombAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyArrowPaneNames33()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames33, (void*)&func_00688D9C, 8, 4);
}

void destroyArrowPaneNames34()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames34, (void*)&func_00688D9C, 8, 4);
}

void destroyAuxBusNames()
{
    __aeabi_vec_dtor((void*)sAuxBusNames, (void*)&func_00688D9C, 8, 2);
}

void destroyObjPictureMapleModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPictureMapleModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames24()
{
    __aeabi_vec_dtor((void*)sItemNames24, (void*)&func_00688D9C, 8, 32);
}

void destroyNpcGameTowerArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcGameTowerArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcKokkoBigArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcKokkoBigArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjHeartItemNames()
{
    __aeabi_vec_dtor((void*)sObjHeartItemNames, (void*)&func_00688D9C, 8, 32);
}

void destroyObjKinSta10ArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjKinSta10ArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyArrowPaneNames35()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames35, (void*)&func_00688D9C, 8, 4);
}

void destroySRCSettingBArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sSRCSettingBArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMassBlockColorBlueModelFileNames()
{
    __aeabi_vec_dtor((void*)sMassBlockColorBlueModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames36()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames36, (void*)&func_00688D9C, 8, 4);
}

void destroyDebugHeapNames()
{
    __aeabi_vec_dtor((void*)sDebugHeapNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjPictureBlacksmithBoyModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPictureBlacksmithBoyModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcGameTowerAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcGameTowerAnimTable, (void*)&func_004C18C0, 0xC, 3);
}

void destroyNpcKokkoBigAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcKokkoBigAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyNpcTreasureHunterArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcTreasureHunterArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjKinSta10AnimNames()
{
    __aeabi_vec_dtor((void*)sObjKinSta10AnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroySRCSettingBAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCSettingBAnimNames, (void*)&func_00688D9C, 8, 5);
}

void destroyEnemyDeguRockArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sEnemyDeguRockArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyEnemyDeguRockAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyDeguRockAnimNames, (void*)&func_00688D9C, 8, 0x21);
}

void destroyEnemyDeguRockMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyDeguRockMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyDeguRockLavaMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyDeguRockLavaMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyObjPictureSahasPupilWarpModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPictureSahasPupilWarpModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcKokkoBigExtraAnimNames()
{
    __aeabi_vec_dtor((void*)sNpcKokkoBigExtraAnimNames, (void*)&func_004BCBA0, 8, 1);
}
