#include "System/StaticArrays10.hpp"

#include "Actor/Boss/DampedSwing.hpp"
#include "Actor/Enemy/EnemyHockBock.hpp"
#include "Actor/Enemy/EnemyHockBockBullet.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Menu/TimeUp.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"
#include "System/StaticInitializersResourceMgr.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"

void func_00688D9C();

void destroyEnemyJewelRockMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyJewelRockMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcBlacksmithUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcBlacksmithUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyHagureBossModelNames()
{
    __aeabi_vec_dtor((void*)sEnemyHagureBossModelNames, (void*)&func_00688D9C, 8, 3);
}

void destroyEnemyJewelRockMaskModelNames()
{
    __aeabi_vec_dtor((void*)sEnemyJewelRockMaskModelNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojSwitchWaterModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchWaterModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyTimeUpTPicturePaneNames()
{
    __aeabi_vec_dtor((void*)sTimeUpTPicturePaneNames, (void*)&func_00688D9C, 8, 6);
}

void destroyLinkCheckerArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sLinkCheckerArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroySRCShadowLinkInfoBLevelAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCShadowLinkInfoBLevelAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcHintGhostModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcHintGhostModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyHagureBossAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyHagureBossAnimNames, (void*)&func_00688D9C, 8, 0x21);
}

void destroyEnemyHockBockAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyHockBockAnimNames, (void*)&func_00688D9C, 8, 6);
}

void destroyEnemyJewelRockSecondMaskNames()
{
    __aeabi_vec_dtor((void*)sEnemyJewelRockSecondMaskNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcFairyBigModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcFairyBigModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyHagureBossHardFireNames()
{
    __aeabi_vec_dtor((void*)sEnemyHagureBossHardFireNames, (void*)&func_00688D9C, 8, 5);
}

void destroyEnemyHockBockBodyAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyHockBockBodyAnimNames, (void*)&func_00688D9C, 8, 7);
}

void destroyEnemyJewelRockMaskJointNames()
{
    __aeabi_vec_dtor((void*)sEnemyJewelRockMaskJointNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcFairyBigRupeeModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcFairyBigRupeeModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyEnemyHagureBossSoftFireNames()
{
    __aeabi_vec_dtor((void*)sEnemyHagureBossSoftFireNames, (void*)&func_00688D9C, 8, 5);
}

void destroyEnemyJewelRockLimbMeshNames()
{
    __aeabi_vec_dtor((void*)sEnemyJewelRockLimbMeshNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcBirdLiftModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcBirdLiftModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyJewelRockPartJointNames()
{
    __aeabi_vec_dtor((void*)sEnemyJewelRockPartJointNames, (void*)&func_00688D9C, 8, 5);
}

void destroyNpcBlacksmithWifeModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcBlacksmithWifeModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyJewelRockLimbBreakEffectNames()
{
    __aeabi_vec_dtor((void*)sEnemyJewelRockLimbBreakEffectNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcBlacksmithWifeUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcBlacksmithWifeUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyJewelRockLimbBreakNEffectNames()
{
    __aeabi_vec_dtor((void*)sEnemyJewelRockLimbBreakNEffectNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcLakeManModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcLakeManModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyJewelRockDarkEffectNames()
{
    __aeabi_vec_dtor((void*)sEnemyJewelRockDarkEffectNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcGuardManModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcGuardManModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyEnemyJewelRockHeadJointNames()
{
    __aeabi_vec_dtor((void*)sEnemyJewelRockHeadJointNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcShopManKinStaModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManKinStaModelFileNames, (void*)&func_00688D9C, 8, 0x16);
}

void destroyNpcGhostGanonModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcGhostGanonModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyObjEyeBallModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjEyeBallModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames25()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames25, (void*)&func_00688D9C, 8, 4);
}

void destroyTutorialItemsB()
{
    __aeabi_vec_dtor((void*)sTutorialItemsB, (void*)&func_004371D4, 0xC, 0x17);
}

void destroyNpcKakarikoGirlModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcKakarikoGirlModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcKakarikoBoyModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcKakarikoBoyModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyShadowLinkItemNames()
{
    __aeabi_vec_dtor((void*)sEnemyShadowLinkItemNames, (void*)&func_00688D9C, 8, 32);
}

void destroyNpcHildaModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcHildaModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcMiddleLadyUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcMiddleLadyUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcMiddleManUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcMiddleManUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcMobManUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcMobManUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames26()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames26, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcMobWomanUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcMobWomanUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcCommanderModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcCommanderModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcMountaineerModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcMountaineerModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcDwarfModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcDwarfModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjKeySmallModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjKeySmallModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames14()
{
    __aeabi_vec_dtor((void*)sItemNames14, (void*)&func_00688D9C, 8, 32);
}

void destroyMojDoorBossAnimNames()
{
    __aeabi_vec_dtor((void*)sMojDoorBossAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyDigitalTimerTAnimNames()
{
    __aeabi_vec_dtor((void*)sDigitalTimerTAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyNpcDwarfUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcDwarfUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcClimberModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcClimberModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcMilkBarMasterModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcMilkBarMasterModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcMilkBarMasterUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcMilkBarMasterUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcBridgeManModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcBridgeManModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyDegTailModelNames()
{
    __aeabi_vec_dtor((void*)sEnemyDegTailModelNames, (void*)&func_00688D9C, 8, 3);
}

void destroyNpcBridgeManUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcBridgeManUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyDegTailBody1AnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyDegTailBody1AnimNames, (void*)&func_00688D9C, 8, 7);
}

void destroyNpcShopManBombModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManBombModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyDegTailBody2AnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyDegTailBody2AnimNames, (void*)&func_00688D9C, 8, 7);
}
