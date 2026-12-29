#include "System/StaticArrays4.hpp"

#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyHinoxBase.hpp"
#include "Actor/Enemy/EnemyKodongo.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemyZazakkuParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MojBeamos.hpp"
#include "Actor/Object/ObjPictureZelda.hpp"
#include "Actor/Object/ObjSquirrel.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersAreaPlayerStateCheck.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "System/StaticInitializersResourceMgr.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"

void func_004C18C0();
void func_00688D9C();

void destroyMojWallBreakHagureModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWallBreakHagureModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcTurtleMotherModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcTurtleMotherModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames6()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames6, (void*)&func_00688D9C, 8, 4);
}

void destroyMojWallBreakFieldLightModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWallBreakFieldLightModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames7()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames7, (void*)&func_00688D9C, 8, 4);
}

void destroyMojWallBreakFieldDarkModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWallBreakFieldDarkModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemySalamanderAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemySalamanderAnimNames, (void*)&func_00688D9C, 8, 0xA);
}

void destroyShadowLinkModelItemNames()
{
    __aeabi_vec_dtor((void*)sShadowLinkModelItemNames, (void*)&func_00688D9C, 8, 32);
}

void destroyMojWallBreakBigMModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWallBreakBigMModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemySalamanderMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemySalamanderMaterialAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyShadowLinkModelRootJointNames()
{
    __aeabi_vec_dtor((void*)sShadowLinkModelRootJointNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojWallBreakBigLModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWallBreakBigLModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyZazakkuAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyZazakkuAnimNames, (void*)&func_00688D9C, 8, 0xC);
}

void destroyArrowPaneNames8()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames8, (void*)&func_00688D9C, 8, 4);
}

void destroyMojWallBreakBigGanonModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWallBreakBigGanonModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyZazakkuMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyZazakkuMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcZeldaArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcZeldaArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojWallBreakCaveModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWallBreakCaveModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcZeldaAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcZeldaAnimTable, (void*)&func_004C18C0, 0xC, 0xE);
}

void destroyMojWallBreakO37ModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWallBreakO37ModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSwitchWaterAnimNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchWaterAnimNames, (void*)&func_00688D9C, 8, 6);
}

void destroyNpcZeldaDemoAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcZeldaDemoAnimTable, (void*)&func_004C18C0, 0xC, 7);
}

void destroyObjPictureZeldaArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjPictureZeldaArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojWallBreakO33AModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWallBreakO33AModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSwitchWaterMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchWaterMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjPictureZeldaAnimNames()
{
    __aeabi_vec_dtor((void*)sObjPictureZeldaAnimNames, (void*)&func_00688D9C, 8, 0xA);
}

void destroyMojWallBreakO33BModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWallBreakO33BModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjPictureZeldaMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sObjPictureZeldaMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojWallBreakHouseDarkModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWallBreakHouseDarkModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyKodongoAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyKodongoAnimNames, (void*)&func_00688D9C, 8, 0xD);
}

void destroyArrowPaneNames9()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames9, (void*)&func_00688D9C, 8, 4);
}

void destroyEnemyTogegomaModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyTogegomaModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyArrowPaneNames10()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames10, (void*)&func_00688D9C, 8, 4);
}

void destroyMojWallBreakGateDarkModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWallBreakGateDarkModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojPillarUpModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojPillarUpModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojPillarUpLModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojPillarUpLModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSeesawModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSeesawModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyHinoxAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyHinoxAnimNames, (void*)&func_00688D9C, 8, 0xF);
}

void destroyMojCubeBreakModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojCubeBreakModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcFollowerArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcFollowerArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjSquirrelAnimNames()
{
    __aeabi_vec_dtor((void*)sObjSquirrelAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojBoardFallModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojBoardFallModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcFollowerAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcFollowerAnimTable, (void*)&func_004C18C0, 0xC, 0xB);
}

void destroyMojTrapFloatModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojTrapFloatModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojLavaUpModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojLavaUpModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyBiriAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyBiriAnimNames, (void*)&func_00688D9C, 8, 9);
}

void destroyMojSwitchColorModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchColorModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames9()
{
    __aeabi_vec_dtor((void*)sItemNames9, (void*)&func_00688D9C, 8, 32);
}

void destroyMojSwitchHitModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchHitModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyGimosAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyGimosAnimNames, (void*)&func_00688D9C, 8, 6);
}

void destroyEnemyFallMasterModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyFallMasterModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames11()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames11, (void*)&func_00688D9C, 8, 4);
}

void destroyMojSwitchTileDokuroOctagonModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchTileDokuroOctagonModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyGimosMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyGimosMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojSwitchTileEastOctagonModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchTileEastOctagonModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSwitchTileEastSquareModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchTileEastSquareModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSwitchTileSandOctagonModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchTileSandOctagonModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSwitchTileGanonOctagonModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchTileGanonOctagonModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSwitchTileHagureOctagonModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchTileHagureOctagonModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojBeamosAnimNames()
{
    __aeabi_vec_dtor((void*)sMojBeamosAnimNames, (void*)&func_00688D9C, 8, 1);
}
