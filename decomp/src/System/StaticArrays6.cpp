#include "System/StaticArrays6.hpp"

#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/ActorFactories7.hpp"
#include "Actor/Enemy/EnemyIronSoldierBase.hpp"
#include "Actor/Enemy/EnemyMoldworm.hpp"
#include "Actor/Enemy/EnemyStalfos.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerAction.hpp"
#include "Gfx/DarkLightFollowerParts.hpp"
#include "Raw.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersAreaCameraOffset.hpp"
#include "System/StaticInitializersAreaPlayerStateCheck.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "System/StaticInitializersResourceMgr.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"

void func_004C18C0();
void func_00688D9C();

void destroyLayoutUserDataNames()
{
    __aeabi_vec_dtor((void*)sLayoutUserDataNames, (void*)&func_00688D9C, 8, 3);
}

void destroyLightNames()
{
    __aeabi_vec_dtor((void*)sLightNames, (void*)&func_00688D9C, 8, 5);
}

void destroyExtraNames()
{
    __aeabi_vec_dtor((void*)sExtraNames, (void*)&func_00688D9C, 8, 0x55);
}

void destroyActionInfos()
{
    __aeabi_vec_dtor((void*)sActionInfos, (void*)&destroyActionInfo, 0xC, 0x1C);
}

S_00118648::S_00118648()
{
    unk0 = 0;
    unk4 = 0;
}

void func_00118658(S_00118658* a0)
{
    a0->unk0 = 0;
    a0->unk4 = 0;
}

void destroyMojWaterModel1ModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWaterModel1ModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojWaterModel2ModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWaterModel2ModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyMoldwormModelNames()
{
    __aeabi_vec_dtor((void*)sEnemyMoldwormModelNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojWaterModel3ModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWaterModel3ModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyMoldwormAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyMoldwormAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojWaterModel4ModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWaterModel4ModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyMoldwormDamageAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyMoldwormDamageAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojWaterModel5ModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWaterModel5ModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames13()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames13, (void*)&func_00688D9C, 8, 4);
}

void destroyMojWaterModel6ModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWaterModel6ModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyPoeArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sEnemyPoeArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojWaterModel7ModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWaterModel7ModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyPoeAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyPoeAnimNames, (void*)&func_00688D9C, 8, 5);
}

void destroyMojWaterModel8ModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWaterModel8ModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojQuicksandModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojQuicksandModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojQuicksandFallModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojQuicksandFallModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyHagureHeadModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyHagureHeadModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames14()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames14, (void*)&func_00688D9C, 8, 4);
}

void destroyAreaMapArrowArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sAreaMapArrowArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojQuicksandFlowModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojQuicksandFlowModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyStalfosAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyStalfosAnimNames, (void*)&func_00688D9C, 8, 0xB);
}

void destroyMojQuicksandF3SModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojQuicksandF3SModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojQuicksandF3WModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojQuicksandF3WModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcStandardArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcStandardArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojQuicksandBossModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojQuicksandBossModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcPriestAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcPriestAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyMojBossSandModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojBossSandModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcOldLadyAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcOldLadyAnimTable, (void*)&func_004C18C0, 0xC, 5);
}

void destroyMojBossSandThroughModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojBossSandThroughModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames11()
{
    __aeabi_vec_dtor((void*)sItemNames11, (void*)&func_00688D9C, 8, 32);
}

void destroyNpcBugBoyAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcBugBoyAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyObjKinStaArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjKinStaArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyArrowPaneNames15()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames15, (void*)&func_00688D9C, 8, 4);
}

void destroyMojJumpStandSModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojJumpStandSModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcBlacksmithUraAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcBlacksmithUraAnimTable, (void*)&func_004C18C0, 0xC, 5);
}

void destroyObjKinStaAnimNames()
{
    __aeabi_vec_dtor((void*)sObjKinStaAnimNames, (void*)&func_00688D9C, 8, 0xB);
}

void destroyMojJumpStandLModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojJumpStandLModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcBlacksmithWifeAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcBlacksmithWifeAnimTable, (void*)&func_004C18C0, 0xC, 6);
}

void destroyObjKinStaMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sObjKinStaMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojLiftJumpStandLModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojLiftJumpStandLModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcLakeManAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcLakeManAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyObjKinStaWaterAnimNames()
{
    __aeabi_vec_dtor((void*)sObjKinStaWaterAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojLiftJumpStandCaveModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojLiftJumpStandCaveModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcMobWomanUraAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcMobWomanUraAnimTable, (void*)&func_004C18C0, 0xC, 3);
}

void destroyObjKinStaWaterMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sObjKinStaWaterMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames16()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames16, (void*)&func_00688D9C, 8, 4);
}

void destroyEnemyHagureShieldModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyHagureShieldModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames17()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames17, (void*)&func_00688D9C, 8, 4);
}

void destroyAreaMapArrowInAnimNames()
{
    __aeabi_vec_dtor((void*)sAreaMapArrowInAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojLiftIceModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojLiftIceModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyIronSoldierAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyIronSoldierAnimNames, (void*)&func_00688D9C, 8, 16);
}

void destroyNpcDwarfAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcDwarfAnimTable, (void*)&func_004C18C0, 0xC, 5);
}

void destroyMojVolcanicRockModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojVolcanicRockModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyEnemyIronSoldierModelNames()
{
    __aeabi_vec_dtor((void*)sEnemyIronSoldierModelNames, (void*)&func_00688D9C, 8, 4);
}
