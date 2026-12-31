#include "System/StaticArrays2.hpp"

#include "Actor/Enemy/EnemyBigIceGimosParts.hpp"
#include "Actor/Enemy/EnemyGibdoParts.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMedium.hpp"
#include "Actor/Object/MojSagesPlaceStep.hpp"
#include "Actor/Object/MojSeesaw.hpp"
#include "Actor/Object/ObjTurtleBullied.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMojBeamos.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "System/StaticInitializersResourceMgr.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "System/StaticInitializersShadowLinkStateSandRod.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "System/StaticInitializersTickSpan.hpp"

void func_004C18C0();
void func_00688D9C();

void destroyArrowPaneNames2()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames2, (void*)&func_00688D9C, 8, 4);
}

void destroyItemNames4()
{
    __aeabi_vec_dtor((void*)sItemNames4, (void*)&func_00688D9C, 8, 32);
}

void destroyItemNames5()
{
    __aeabi_vec_dtor((void*)sItemNames5, (void*)&func_00688D9C, 8, 32);
}

void destroyMojWindLArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMojWindLArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjTurtleBulliedArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjTurtleBulliedArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjTriForceModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjTriForceModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSeesawMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojSeesawMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyObjLittleBirdArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjLittleBirdArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjTurtleBulliedAnimNames()
{
    __aeabi_vec_dtor((void*)sObjTurtleBulliedAnimNames, (void*)&func_00688D9C, 8, 7);
}

void destroyObjJewelMaskModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjJewelMaskModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyHipLoopAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyHipLoopAnimNames, (void*)&func_00688D9C, 8, 0xC);
}

void destroyMojDoorSwitchAnimNames()
{
    __aeabi_vec_dtor((void*)sMojDoorSwitchAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyObjLittleBirdAnimNames()
{
    __aeabi_vec_dtor((void*)sObjLittleBirdAnimNames, (void*)&func_00688D9C, 8, 6);
}

void destroyObjBowOfLightModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjBowOfLightModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojDoorSwitchMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojDoorSwitchMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcMediumArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcMediumArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjLittleBirdMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sObjLittleBirdMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjMapleBroomModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjMapleBroomModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames3()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames3, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcMediumSubModelAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcMediumSubModelAnimTable, (void*)&func_004BDFF8, 0xC, 0xD);
}

void destroyObjBoomerangItemNames()
{
    __aeabi_vec_dtor((void*)sObjBoomerangItemNames, (void*)&func_00688D9C, 8, 32);
}

void destroyObjTurtleTurnArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjTurtleTurnArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyTagCrossLavaGeneratorModelFileNames()
{
    __aeabi_vec_dtor((void*)sTagCrossLavaGeneratorModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjTurtleTurnAnimNames()
{
    __aeabi_vec_dtor((void*)sObjTurtleTurnAnimNames, (void*)&func_00688D9C, 8, 6);
}

void destroyMiniGameRSPeaceModelFileNames()
{
    __aeabi_vec_dtor((void*)sMiniGameRSPeaceModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMiniGameRSCrowlyModelFileNames()
{
    __aeabi_vec_dtor((void*)sMiniGameRSCrowlyModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyBigIceGimosAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyBigIceGimosAnimNames, (void*)&func_00688D9C, 8, 5);
}

void destroyEnemyGibdoAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyGibdoAnimNames, (void*)&func_00688D9C, 8, 9);
}

void destroyNpcTurtleMotherArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcTurtleMotherArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojHeartContainerModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojHeartContainerModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyDeadRockAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyDeadRockAnimNames, (void*)&func_00688D9C, 8, 9);
}

void destroyNpcTurtleMotherAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcTurtleMotherAnimTable, (void*)&func_004C18C0, 0xC, 6);
}

void destroyObjTriForceBraveArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjTriForceBraveArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojWaterMoveStatueModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWaterMoveStatueModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojHeartPieceModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojHeartPieceModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyDeadRockMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyDeadRockMaterialAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyEnemyEyegoreAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyEyegoreAnimNames, (void*)&func_00688D9C, 8, 9);
}

void destroyEnemyKuChaseAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyKuChaseAnimNames, (void*)&func_00688D9C, 8, 0xA);
}

void destroyObjTriForceBraveAnimNames()
{
    __aeabi_vec_dtor((void*)sObjTriForceBraveAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyMojDoorBossModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorBossModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyShooterAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyShooterAnimNames, (void*)&func_00688D9C, 8, 0xF);
}

void destroyArrowPaneNames4()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames4, (void*)&func_00688D9C, 8, 4);
}

void destroyMojDoorBossGanonModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorBossGanonModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyShooterBowAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyShooterBowAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcShopManKinStaArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManKinStaArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjIceRodItemNames()
{
    __aeabi_vec_dtor((void*)sObjIceRodItemNames, (void*)&func_00688D9C, 8, 32);
}

void destroyMojDoorKeyModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorKeyModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSagesPlaceStepArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMojSagesPlaceStepArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcShopManKinStaAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcShopManKinStaAnimTable, (void*)&func_004C18C0, 0xC, 7);
}

void destroyMojDoorHolocaustModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorHolocaustModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSagesPlaceStepJointNames()
{
    __aeabi_vec_dtor((void*)sMojSagesPlaceStepJointNames, (void*)&func_00688D9C, 8, 7);
}

void destroyNpcZoraQueenBigArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcZoraQueenBigArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroySRCSettingTArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sSRCSettingTArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyPinArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sPinArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojDoorSwitchModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorSwitchModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSagesPlaceStepAnimNames()
{
    __aeabi_vec_dtor((void*)sMojSagesPlaceStepAnimNames, (void*)&func_00688D9C, 8, 7);
}

void destroyNpcZoraQueenBigAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcZoraQueenBigAnimTable, (void*)&func_004C18C0, 0xC, 6);
}

void destroySRCSettingTAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCSettingTAnimNames, (void*)&func_00688D9C, 8, 8);
}

void destroyMojDoorSwitchWindModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDoorSwitchWindModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcZoraQueenSmallAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcZoraQueenSmallAnimTable, (void*)&func_004C18C0, 0xC, 4);
}
