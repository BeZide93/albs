#include "System/StaticArrays9.hpp"

#include "Actor/ActorFilters1.hpp"
#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Enemy/EnemySoldierBase2.hpp"
#include "Actor/Player/PlayerItemsLeaveCourse.hpp"
#include "Actor/Player/PlayerModelParts.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Hud/MiniGameTextParts.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Math/Vector.hpp"
#include "Menu/TimeUp.hpp"
#include "Raw.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"
#include "System/StaticInitializersNpcGameStadium.hpp"
#include "System/StaticInitializersResourceMgr.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"

void func_00688D9C();

void destroyNpcShopManItemLakeModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManItemLakeModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcShopManItemLakeUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManItemLakeUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcShopManRentalModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManRentalModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcZeldaModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcZeldaModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMiniGameRSObjModelFileNames()
{
    __aeabi_vec_dtor((void*)sMiniGameRSObjModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames23()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames23, (void*)&func_00688D9C, 8, 4);
}

ActorShadowParam::ActorShadowParam()
{
    mKind = 0;
    mIsValid = false;
    unk3 = 0;
    mScale = *&sead::Vector3f::ones;
    mOffset = *&sead::Vector3f::zero;
}

void destroyReactionReleaseNames()
{
    __aeabi_vec_dtor((void*)sReactionReleaseNames, (void*)&func_00688D9C, 8, 0x1A);
}

void destroyFontInfos()
{
    __aeabi_vec_dtor((void*)data_0076F090, (void*)&func_0058F43C, 16, 2);
}

void destroyPlayerAnimInfos()
{
    __aeabi_vec_dtor((void*)sPlayerAnimInfos, (void*)&destroyPlayerAnimInfo, 0x18, 0xB0);
}

void destroyNpcZeldaDemoModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcZeldaDemoModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames13()
{
    __aeabi_vec_dtor((void*)sItemNames13, (void*)&func_00688D9C, 8, 32);
}

void destroyNpcSoldierModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcSoldierModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcFortuneGirlModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcFortuneGirlModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcShopManFortuneUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManFortuneUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcDanpeiModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcDanpeiModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcDanpeiUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcDanpeiUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcMediumModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcMediumModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcPriestGirlModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcPriestGirlModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcPriestModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcPriestModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcPriestUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcPriestUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjAppleRedModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjAppleRedModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames24()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames24, (void*)&func_00688D9C, 8, 4);
}

void destroyTimeUpTAnimNames()
{
    __aeabi_vec_dtor((void*)sTimeUpTAnimNames, (void*)&func_00688D9C, 8, 6);
}

void destroyMGCommonTextArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMGCommonTextArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroySRCShadowLinkInfoBArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sSRCShadowLinkInfoBArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcOldLadyModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcOldLadyModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcOldLadyUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcOldLadyUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyWarpChoicesArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sWarpChoicesArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcBugBoyModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcBugBoyModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcMiddleManModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcMiddleManModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcMiddleLadyModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcMiddleLadyModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemySoldierAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemySoldierAnimNames, (void*)&func_00688D9C, 8, 0xD);
}

void destroyNpcSahasrahlaModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcSahasrahlaModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyTogegomaAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyTogegomaAnimNames, (void*)&func_00688D9C, 8, 0x14);
}

void destroyNpcSahasGirlModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcSahasGirlModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyEnemyTogegomaEyeAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyTogegomaEyeAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcWoodcutterModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcWoodcutterModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyTogegomaMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyTogegomaMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyPlayerStateMgrArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sPlayerStateMgrArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcWoodGirlModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcWoodGirlModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyPlayerStateInfos()
{
    __aeabi_vec_dtor((void*)sPlayerStateInfos, (void*)&func_004377E0, 16, 0xB2);
}

void destroyNpcShopManMagicModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManMagicModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyObjAppleGreenModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjAppleGreenModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojHeartContainerArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMojHeartContainerArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyTimeUpTPaneNames()
{
    __aeabi_vec_dtor((void*)sTimeUpTPaneNames, (void*)&func_00688D9C, 8, 6);
}

void destroyMGCommonTextPaneNames()
{
    __aeabi_vec_dtor((void*)sMGCommonTextPaneNames, (void*)&func_00688D9C, 8, 5);
}

void destroySRCShadowLinkInfoBAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCShadowLinkInfoBAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyNpcShopManMagicUraModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManMagicUraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcShopManStallkeeperModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManStallkeeperModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcZoraQueenBigModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcZoraQueenBigModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcZoraQueenSmallModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcZoraQueenSmallModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyWirtBodyAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyWirtBodyAnimNames, (void*)&func_00688D9C, 8, 0xD);
}

void destroyNpcZoraAttendantModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcZoraAttendantModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyWirtBodyMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyWirtBodyMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcThiefModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcThiefModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcInpaModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcInpaModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcMapleModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcMapleModelFileNames, (void*)&func_00688D9C, 8, 3);
}

void destroyEnemyJewelRockAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyJewelRockAnimNames, (void*)&func_00688D9C, 8, 0x19);
}

void destroyNpcBlacksmithModelFileNames()
{
    __aeabi_vec_dtor((void*)sNpcBlacksmithModelFileNames, (void*)&func_00688D9C, 8, 1);
}
