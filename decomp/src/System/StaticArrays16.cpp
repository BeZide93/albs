#include "System/StaticArrays16.hpp"

#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Npc/NpcGameStadiumBase.hpp"
#include "Actor/Object/MojBlockBound.hpp"
#include "Layout/PlayRecord.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"

void func_004C18C0();
void func_00688D9C();

void destroyNpcTreasureHunterLightAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcTreasureHunterLightAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyObjMediumSummonsAnimNames()
{
    __aeabi_vec_dtor((void*)sObjMediumSummonsAnimNames, (void*)&func_00688D9C, 8, 0xA);
}

void destroyArrowPaneNames37()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames37, (void*)&func_00688D9C, 8, 4);
}

void destroySRCSettingBPartsNames()
{
    __aeabi_vec_dtor((void*)sSRCSettingBPartsNames, (void*)&func_00688D9C, 8, 5);
}

void destroyObjPicturePriestGirlModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPicturePriestGirlModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames38()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames38, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcTreasureHunterDarkAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcTreasureHunterDarkAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroySRCSettingBLevelAnimNames()
{
    __aeabi_vec_dtor((void*)sSRCSettingBLevelAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjPictureInpaModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPictureInpaModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyAreaEventTalkArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sAreaEventTalkArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyItemNames25()
{
    __aeabi_vec_dtor((void*)sItemNames25, (void*)&func_00688D9C, 8, 32);
}

void destroyEnemyStalAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyStalAnimNames, (void*)&func_00688D9C, 8, 7);
}

void destroyMojHeartPaintMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojHeartPaintMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMiniGameRSPotArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMiniGameRSPotArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcTreasureHunterGraveAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcTreasureHunterGraveAnimTable, (void*)&func_004C18C0, 0xC, 3);
}

void destroyFileSelectBPaneNames()
{
    __aeabi_vec_dtor((void*)sFileSelectBPaneNames, (void*)&func_00688D9C, 8, 3);
}

void destroyFileSelectBBoundPaneNames()
{
    __aeabi_vec_dtor((void*)sFileSelectBBoundPaneNames, (void*)&func_00688D9C, 8, 3);
}

void destroyObjPictureMountaineerModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPictureMountaineerModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames39()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames39, (void*)&func_00688D9C, 8, 4);
}

void destroyEffectOptionNames()
{
    __aeabi_vec_dtor((void*)sEffectOptionNames, (void*)&func_00688D9C, 8, 0xA);
}

void destroyItemNames26()
{
    __aeabi_vec_dtor((void*)sItemNames26, (void*)&func_00688D9C, 8, 32);
}

void destroyMojCloudMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojCloudMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojHyruleSoliderPaintMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojHyruleSoliderPaintMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames40()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames40, (void*)&func_00688D9C, 8, 4);
}

void destroyMiniGameRSPeaceArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMiniGameRSPeaceArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMiniGameRSPotMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMiniGameRSPotMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcGameStadiumArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcGameStadiumArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyAnalogTimerTArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sAnalogTimerTArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyFileSelectBPartsNames()
{
    __aeabi_vec_dtor((void*)sFileSelectBPartsNames, (void*)&func_00688D9C, 8, 6);
}

void destroyObjPictureZoraQueenModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPictureZoraQueenModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojCloudAnimNames()
{
    __aeabi_vec_dtor((void*)sMojCloudAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojDoorSwitchWindAnimNames()
{
    __aeabi_vec_dtor((void*)sMojDoorSwitchWindAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMiniGameRSPeaceAnimNames()
{
    __aeabi_vec_dtor((void*)sMiniGameRSPeaceAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyNpcGameStadiumAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcGameStadiumAnimTable, (void*)&func_004C18C0, 0xC, 6);
}

void destroyAnalogTimerTAnimNames()
{
    __aeabi_vec_dtor((void*)sAnalogTimerTAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjTriForceBraveModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjTriForceBraveModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojBlockBoundAnimNames()
{
    __aeabi_vec_dtor((void*)sMojBlockBoundAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojDoorSwitchWindMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojDoorSwitchWindMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojRupeePaintMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojRupeePaintMaterialAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyNpcGameStadiumGirlAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcGameStadiumGirlAnimTable, (void*)&func_004C18C0, 0xC, 3);
}

void destroyObjJewelMaskAnimNames()
{
    __aeabi_vec_dtor((void*)sObjJewelMaskAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyPinMenuWindowArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sPinMenuWindowArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyPlayRecordTAnimNames()
{
    __aeabi_vec_dtor((void*)sPlayRecordTAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyArrowButtonAnimNames()
{
    __aeabi_vec_dtor((void*)sArrowButtonAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjCrystalBallModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjCrystalBallModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyHagureHeadAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyHagureHeadAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcBardArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcBardArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcFortuneGirlArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcFortuneGirlArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcGameGiriGiriArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcGameGiriGiriArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcShopManMagicArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcShopManMagicArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjJewelMaskMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sObjJewelMaskMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjGtEvBottleEmptyModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjGtEvBottleEmptyModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyNpcBardAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcBardAnimTable, (void*)&func_004C18C0, 0xC, 5);
}

void destroyNpcFortuneGirlAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcFortuneGirlAnimTable, (void*)&func_004C18C0, 0xC, 2);
}

void destroyNpcGameGiriGiriAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcGameGiriGiriAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyNpcGameRaceArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcGameRaceArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcShopManMagicSubModelAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcShopManMagicSubModelAnimTable, (void*)&func_004BDFF8, 0xC, 2);
}

void destroySRCResultTArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sSRCResultTArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjPotShopModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPotShopModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyHoverAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyHoverAnimNames, (void*)&func_00688D9C, 8, 5);
}
