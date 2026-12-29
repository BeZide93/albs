#include "System/StaticArrays19.hpp"

#include "Actor/Enemy/EnemyPametParts.hpp"
#include "Actor/Enemy/EnemyRopeBase.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMaple.hpp"
#include "Actor/Npc/NpcShopManRental.hpp"
#include "Actor/Object/MojPillarUp.hpp"
#include "Field/FieldAreaInfo.hpp"
#include "Gfx/EffectLightStates.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "System/StaticInitializersShadowLinkStateSandRod.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"

void func_00437410();
void func_004C18C0();
void func_00688D9C();

void destroyNpcShadowLinkArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcShadowLinkArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcShopManItemLakeUraMessageLabels()
{
    __aeabi_vec_dtor((void*)sNpcShopManItemLakeUraMessageLabels, (void*)&func_00688D9C, 8, 2);
}

void destroyObjGtEvSwordBModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjGtEvSwordBModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcShadowLinkAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcShadowLinkAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyObjBombSModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjBombSModelFileNames, (void*)&func_00688D9C, 8, 4);
}

void destroyEnemyBombZakoAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyBombZakoAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcMapleArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcMapleArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyPinStickedArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sPinStickedArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjBombIceModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjBombIceModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyLeeverAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyLeeverAnimNames, (void*)&func_00688D9C, 8, 6);
}

void destroyEnemyPametAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyPametAnimNames, (void*)&func_00688D9C, 8, 9);
}

void destroyMojLoruleBarrierArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMojLoruleBarrierArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcMapleSubModelAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcMapleSubModelAnimTable, (void*)&func_004BDFF8, 0xC, 9);
}

void destroyObjGtEvSwordBArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjGtEvSwordBArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjMeganeLavaAnimNames()
{
    __aeabi_vec_dtor((void*)sObjMeganeLavaAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyArrowPaneNames50()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames50, (void*)&func_00688D9C, 8, 4);
}

void destroyObjBombLModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjBombLModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyKeeseAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyKeeseAnimNames, (void*)&func_00688D9C, 8, 5);
}

void destroyMojLoruleBarrierMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojLoruleBarrierMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcMaplePotSubModelAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcMaplePotSubModelAnimTable, (void*)&func_004BDFF8, 0xC, 5);
}

void destroyNpcShopManRentalArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManRentalArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjGtEvSwordBAnimNames()
{
    __aeabi_vec_dtor((void*)sObjGtEvSwordBAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyObjKokkoModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjKokkoModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames31()
{
    __aeabi_vec_dtor((void*)sItemNames31, (void*)&func_00688D9C, 8, 32);
}

void destroyItemNames32()
{
    __aeabi_vec_dtor((void*)sItemNames32, (void*)&func_00688D9C, 8, 32);
}

void destroyEffectLightInfos()
{
    __aeabi_vec_dtor((void*)sEffectLightInfos, (void*)&func_00437410, 0xC, 16);
}

void destroyNpcShopManRentalAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcShopManRentalAnimTable, (void*)&func_004C18C0, 0xC, 0xC);
}

void destroyObjAppleItemNames()
{
    __aeabi_vec_dtor((void*)sObjAppleItemNames, (void*)&func_00688D9C, 8, 32);
}

void destroySRCRecordListScrollTArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sSRCRecordListScrollTArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojBeltConveyorModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojBeltConveyorModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyFieldAreaInfoTable()
{
    __aeabi_vec_dtor((void*)sFieldAreaInfoTable, (void*)&destroyFieldAreaInfo, 0x18, 0x28);
}

void destroyArrowPaneNames51()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames51, (void*)&func_00688D9C, 8, 4);
}

void destroyArrowPaneNames52()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames52, (void*)&func_00688D9C, 8, 4);
}

void destroyObjHonekkoModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjHonekkoModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyJellyGiiboAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyJellyGiiboAnimNames, (void*)&func_00688D9C, 8, 8);
}

void destroyNpcShopManRentalSurpriseAnimNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManRentalSurpriseAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyItemSlotAnimNames()
{
    __aeabi_vec_dtor((void*)sItemSlotAnimNames, (void*)&func_00688D9C, 8, 7);
}

void destroySRCRecordListScrollTAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCRecordListScrollTAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyKimoSelectorAnimNames()
{
    __aeabi_vec_dtor((void*)sKimoSelectorAnimNames, (void*)&func_00688D9C, 8, 8);
}

void destroyObjKokkoBigModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjKokkoBigModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyFunguinAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyFunguinAnimNames, (void*)&func_00688D9C, 8, 0xE);
}

void destroyEnemySandBossChildAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemySandBossChildAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyEnemyTektightAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyTektightAnimNames, (void*)&func_00688D9C, 8, 9);
}

void destroyTagSageRoomCameraMgrArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sTagSageRoomCameraMgrArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjKokkoMiniGameModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjKokkoMiniGameModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyEnemyCrowlyAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyCrowlyAnimNames, (void*)&func_00688D9C, 8, 6);
}

void destroyEnemyTektightMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyTektightMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjLittleBirdModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjLittleBirdModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyRopeAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyRopeAnimNames, (void*)&func_00688D9C, 8, 8);
}

void destroyItemNames33()
{
    __aeabi_vec_dtor((void*)sItemNames33, (void*)&func_00688D9C, 8, 32);
}

void destroyItemNames34()
{
    __aeabi_vec_dtor((void*)sItemNames34, (void*)&func_00688D9C, 8, 32);
}

void destroySRCSignBoardTAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCSignBoardTAnimNames, (void*)&func_00688D9C, 8, 8);
}

void destroySelectPowerUpTArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sSelectPowerUpTArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjSquirrelModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjSquirrelModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyWizrobeFireAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyWizrobeFireAnimNames, (void*)&func_00688D9C, 8, 8);
}

void destroyMojPillarUpAnimNames()
{
    __aeabi_vec_dtor((void*)sMojPillarUpAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroySRCSignBoardTLevelAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCSignBoardTLevelAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroySelectPowerUpTAnimNames()
{
    __aeabi_vec_dtor((void*)sSelectPowerUpTAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjEventStoneBeautyModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjEventStoneBeautyModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjPendantArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjPendantArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}
