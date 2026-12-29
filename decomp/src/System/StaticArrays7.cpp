#include "System/StaticArrays7.hpp"

#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/Enemy/EnemyIronSoldierBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Minigame/ShadowLinkBattleParts.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "System/StaticInitializersResourceMgr.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"

void func_004C18C0();
void func_00688D9C();

void destroyNpcDwarfUraAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcDwarfUraAnimTable, (void*)&func_004C18C0, 0xC, 5);
}

void destroyMojSignboardModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSignboardModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyIronSoldierGreatModelNames()
{
    __aeabi_vec_dtor((void*)sEnemyIronSoldierGreatModelNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcCustomerAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcCustomerAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyMojSignboardRentalModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSignboardRentalModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcCustomerUraAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcCustomerUraAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyMojSignboardStoneModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSignboardStoneModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcItemHusbandAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcItemHusbandAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyMojTelephoneModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojTelephoneModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcMaskPriestAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcMaskPriestAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyMojTelephoneDarkModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojTelephoneDarkModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcBardFluteUraAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcBardFluteUraAnimTable, (void*)&func_004C18C0, 0xC, 5);
}

void destroyMojSagesPlaceStepModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSagesPlaceStepModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcCommanderUraAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcCommanderUraAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyMojGuruGuruBarModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojGuruGuruBarModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcStandardStepAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcStandardStepAnimTable, (void*)&func_004C18C0, 0xC, 3);
}

void destroyMojIceCubeModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojIceCubeModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcStandardTalkAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcStandardTalkAnimTable, (void*)&func_004C18C0, 0xC, 2);
}

void destroyObjHookShotItemNames()
{
    __aeabi_vec_dtor((void*)sObjHookShotItemNames, (void*)&func_00688D9C, 8, 32);
}

void destroyEnemyHagureBossModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyHagureBossModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSignboardStoneArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMojSignboardStoneArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyTagRupeeFountainAmountNames()
{
    __aeabi_vec_dtor((void*)sTagRupeeFountainAmountNames, (void*)&func_00688D9C, 8, 5);
}

void destroyAreaMapArrowOutAnimNames()
{
    __aeabi_vec_dtor((void*)sAreaMapArrowOutAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojBarrierModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojBarrierModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojLoruleBarrierModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojLoruleBarrierModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjKokkoArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjKokkoArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojSwitchPullModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchPullModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjKokkoAnimNames()
{
    __aeabi_vec_dtor((void*)sObjKokkoAnimNames, (void*)&func_00688D9C, 8, 9);
}

void destroyMojStatueHintModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojStatueHintModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojBeamosModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojBeamosModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojWindowSunlightModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWindowSunlightModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojSunlightModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSunlightModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojJewelRockCandleModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojJewelRockCandleModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojRaftModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojRaftModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojLargeRaftModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojLargeRaftModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroySoundItemNames()
{
    __aeabi_vec_dtor((void*)sSoundItemNames, (void*)&func_00688D9C, 8, 32);
}

void destroyObjSandPillarModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjSandPillarModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroySRCJudgeTPaneNames()
{
    __aeabi_vec_dtor((void*)sSRCJudgeTPaneNames, (void*)&func_00688D9C, 8, 3);
}

void destroyMojSoliderPaintModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSoliderPaintModelFileNames, (void*)&func_00688D9C, 8, 3);
}

void destroyMojHeartPaintModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojHeartPaintModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojRupeePaintModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojRupeePaintModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojTileTornadoModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojTileTornadoModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojCaveZoraSpringModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojCaveZoraSpringModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyPlayerObjectArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sPlayerObjectArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojPebbleLightModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojPebbleLightModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames18()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames18, (void*)&func_00688D9C, 8, 4);
}

void destroyMojPebbleDarkModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojPebbleDarkModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames19()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames19, (void*)&func_00688D9C, 8, 4);
}

void destroyMojSwitchTongueModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchTongueModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojCaveZoraPillarModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojCaveZoraPillarModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojHyruleSoliderPaintModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojHyruleSoliderPaintModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjIceFloorModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjIceFloorModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyPauseMenuArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sPauseMenuArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojDoorKeyAnimNames()
{
    __aeabi_vec_dtor((void*)sMojDoorKeyAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroySRCJudgeTAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCJudgeTAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyMojBarrierIbaraModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojBarrierIbaraModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojCurtainModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojCurtainModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojCloudModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojCloudModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojDiaryModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojDiaryModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMassYukaByunHeraModelFileNames()
{
    __aeabi_vec_dtor((void*)sMassYukaByunHeraModelFileNames, (void*)&func_00688D9C, 8, 1);
}
