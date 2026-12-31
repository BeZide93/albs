#include "System/StaticArrays3.hpp"

#include "Actor/Enemy/EnemyDevilandParts.hpp"
#include "Actor/Enemy/EnemyLynelParts.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Object/MojLavaUp.hpp"
#include "Actor/Object/ObjDisplay.hpp"
#include "Actor/Object/ObjRentalItem.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"

void func_004C18C0();
void func_00688D9C();

void destroySRCSettingTPartsNames()
{
    __aeabi_vec_dtor((void*)sSRCSettingTPartsNames, (void*)&func_00688D9C, 8, 3);
}

void destroyMojDoorSwitchEastModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorSwitchEastModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjTurtleWallArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjTurtleWallArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroySRCSettingTItemButtonNames()
{
    __aeabi_vec_dtor((void*)sSRCSettingTItemButtonNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojDoorSwitchGanonModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorSwitchGanonModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjTurtleWallAnimNames()
{
    __aeabi_vec_dtor((void*)sObjTurtleWallAnimNames, (void*)&func_00688D9C, 8, 7);
}

void destroySRCSettingTShoulderButtonNames()
{
    __aeabi_vec_dtor((void*)sSRCSettingTShoulderButtonNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojDoorHouseModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorHouseModelFileNames, (void*)&func_00688D9C, 8, 4);
}

void destroyEnemyWirtShieldAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyWirtShieldAnimNames, (void*)&func_00688D9C, 8, 0xF);
}

void destroySRCSettingTLevelAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCSettingTLevelAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojMokuzouModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojMokuzouModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojDoorOreModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorOreModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyHeartIconAnimNames()
{
    __aeabi_vec_dtor((void*)sHeartIconAnimNames, (void*)&func_00688D9C, 8, 0xC);
}

void destroyMojDoorChurchModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorChurchModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames6()
{
    __aeabi_vec_dtor((void*)sItemNames6, (void*)&func_00688D9C, 8, 32);
}

void destroyMojSignboardArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMojSignboardArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcGuardManArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcGuardManArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojDoorChurchSModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorChurchSModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojDoorBossGanonAnimNames()
{
    __aeabi_vec_dtor((void*)sMojDoorBossGanonAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSignboardModelNames()
{
    __aeabi_vec_dtor((void*)sMojSignboardModelNames, (void*)&func_00688D9C, 8, 2);
}

void destroyWallBreakBaseCollisionPaths()
{
    __aeabi_vec_dtor((void*)sWallBreakBaseCollisionPaths, (void*)&func_00688D9C, 8, 5);
}

void destroyNpcGuardManAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcGuardManAnimTable, (void*)&func_004C18C0, 0xC, 6);
}

void destroySelectWarpPointTArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sSelectWarpPointTArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojDoorGanonModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorGanonModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojDoorBossGanonMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojDoorBossGanonMaterialAnimNames, (void*)&func_00688D9C, 8, 5);
}

void destroyMojDoorHyruleModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorHyruleModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojDoorHyruleSmallModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorHyruleSmallModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojDoorHyruleGateModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorHyruleGateModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyLynelAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyLynelAnimNames, (void*)&func_00688D9C, 8, 0xE);
}

void destroyObjSandPillarItemNames()
{
    __aeabi_vec_dtor((void*)sObjSandPillarItemNames, (void*)&func_00688D9C, 8, 32);
}

void destroyMojDoorWallHideWaterModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorWallHideWaterModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyDevilandItemNames()
{
    __aeabi_vec_dtor((void*)sEnemyDevilandItemNames, (void*)&func_00688D9C, 8, 32);
}

void destroyItemNames7()
{
    __aeabi_vec_dtor((void*)sItemNames7, (void*)&func_00688D9C, 8, 32);
}

void destroyMojDoorWallHideDokuroModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorWallHideDokuroModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyDevilandAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyDevilandAnimNames, (void*)&func_00688D9C, 8, 0xA);
}

void destroyMojCrossBoardArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMojCrossBoardArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojDoorWallHideCastleModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorWallHideCastleModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojCrossBoardModelNames()
{
    __aeabi_vec_dtor((void*)sMojCrossBoardModelNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojLavaUpAnimNames()
{
    __aeabi_vec_dtor((void*)sMojLavaUpAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyObjFairyItemNames()
{
    __aeabi_vec_dtor((void*)sObjFairyItemNames, (void*)&func_00688D9C, 8, 32);
}

void destroyMojWaterExitModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWaterExitModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcAttentionArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcAttentionArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojArrowWallModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojArrowWallModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojLavaUpMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojLavaUpMaterialAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyObjFairyAnimNames()
{
    __aeabi_vec_dtor((void*)sObjFairyAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyObjRentalItemArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjRentalItemArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojEyeStandModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojEyeStandModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyObjRentalItemMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sObjRentalItemMaterialAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyMojBlockBoundModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojBlockBoundModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames8()
{
    __aeabi_vec_dtor((void*)sItemNames8, (void*)&func_00688D9C, 8, 32);
}

void destroyObjRentalItemAnimNames()
{
    __aeabi_vec_dtor((void*)sObjRentalItemAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyArrowPaneNames5()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames5, (void*)&func_00688D9C, 8, 4);
}

void destroyMojFloorBreakHeraModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojFloorBreakHeraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojFloorBreakDokuroModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojFloorBreakDokuroModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjBombLMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sObjBombLMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojFloorBreakDarkModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojFloorBreakDarkModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjBombLAnimNames()
{
    __aeabi_vec_dtor((void*)sObjBombLAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojFloorBreakWaterModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojFloorBreakWaterModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojFloorBreakGanonModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojFloorBreakGanonModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojWallBreakDarkModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWallBreakDarkModelFileNames, (void*)&func_00688D9C, 8, 1);
}
