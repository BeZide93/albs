#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class MaterialCommands;
class NpcAnimEntry;
class NpcParam;
namespace nn { namespace os { class CriticalSection; } }
namespace sead { class Color4f; }
namespace sead { class Color4u8; }

void initMojBarrierIbaraStatics(); // 005CE004
void initMojBeltConveyorStatics(); // 005CE0E0
void initMojDoorWallHideStatics(); // 005CE208
void initMojNeedleRollerStatics(); // 005CE474
void initMojSoliderPaintStatics(); // 005CE548
void initMojSwitchCandleStatics(); // 005CE658
void initMojSwitchTongueStatics(); // 005CE730
void initMojVolcanicRockStatics(); // 005CE848
void initTimeouts_005CE918(); // 005CE918
void initTimeouts_005CE944(); // 005CE944
void initNpcGameGiriGiriStatics(); // 005CE980
void initNpcGameTreasureStatics(); // 005CECB8
void initNpcShopManMagicStatics(); // 005CF050
void initNpcTurtleMotherStatics(); // 005CF410
void initObjPictureZeldaStatics(); // 005CF6CC
void initObjVolcanicBombStatics(); // 005CFA14
void initTimeouts_005CFAF4(); // 005CFAF4
void initTimeouts_005CFB20(); // 005CFB20
void initTimeouts_005CFB4C(); // 005CFB4C
void initPlayerFrescoStatics(); // 005CFB78
void initTimeouts_005CFC9C(); // 005CFC9C
void initTimeouts_005CFD54(); // 005CFD54
void initTimeouts_005CFDB0(); // 005CFDB0
void initTimeouts_005CFDDC(); // 005CFDDC
void initTimeouts_005CFE08(); // 005CFE08
void initTimeouts_005CFE40(); // 005CFE40
void initPlayerStateDemoStatics(); // 005CFE6C
void initTimeouts_005CFF94(); // 005CFF94
void initPlayerStateDieStatics(); // 005CFFC0
void initTimeouts_005D0070(); // 005D0070
void initTimeouts_005D009C(); // 005D009C
void initTimeouts_005D00C8(); // 005D00C8
void initTimeouts_005D0178(); // 005D0178
void initSleepMgrStatics(); // 005D01A4
void initTagCameraOffsetStatics(); // 005D01D0
void initTimeouts_005D02B0(); // 005D02B0
void initTimeouts_005D02DC(); // 005D02DC
void initTimeouts_005D0308(); // 005D0308
void initKMapStatics(); // 005D0334
void initTalkWindowStatics(); // 005D03CC
void initRentalShopTutorialStatics(); // 005D047C
void initTimeouts_005D06DC(); // 005D06DC
void initFileFormatLayoutMgrStatics(); // 005D0708
void initFileSelectLayoutMgrStatics(); // 005D0988
void initKimoSelectorStatics(); // 005D09B4
void initArrowButtonStatics(); // 005D0AD4
void initShadowLinkSettingModelStatics(); // 005D0B68
void initTimeouts_005D0BFC(); // 005D0BFC
void initGameDrawerStatics(); // 005D0C28
void initTimeouts_005D0C5C(); // 005D0C5C
void initTimeouts_005D0C88(); // 005D0C88
void initNdmLockStatics(); // 005D0CB4
void initTimeouts_005D0CEC(); // 005D0CEC
void initTimeouts_005D0D18(); // 005D0D18
void initTimeouts_005D0D44(); // 005D0D44
void initFrameBufferStatics(); // 005D0D70
void initTimeouts_005D0D9C(); // 005D0D9C
void initTimeouts_005D0DC8(); // 005D0DC8
void initTimeouts_005D0E74(); // 005D0E74
void initTimeouts_005D0EB0(); // 005D0EB0

extern s32 cActorId_NpcTurtleMother;
extern s32 cActorId_ObjVolcanicBomb;
extern s32 cActorId_TagCameraOffset;
extern s32 cActorId_MojNeedleRoller;
extern s32 cActorId_MojVolcanicRock;
extern s32 cActorId_MojSoliderPaint;
extern s32 cActorId_MojSwitchTongue;
extern s32 cActorId_MojBarrierIbara;
extern s32 cActorId_NpcShopManMagic;
extern s32 cActorId_NpcShopManMagicUra;
extern s32 cActorId_NpcGameGiriGiri;
extern s32 cActorId_NpcGameGiriGiriUra;
extern s32 cActorId_NpcGameTreasure;
extern s32 cActorId_NpcGameTreasureUra;
extern sead::SafeString sMojDoorWallHideAnimNames[1];
extern sead::SafeString sMojSoliderPaintMaterialAnimNames[1];
extern NpcAnimEntry sNpcGameGiriGiriAnimTable[4];
extern sead::SafeString sNpcGameTreasureEndTalkLabel;
extern NpcAnimEntry sNpcGameTreasureAnimTable[3];
extern sead::SafeString sPotShopLabel;
extern NpcAnimEntry sNpcShopManMagicSubModelAnimTable[2];
extern sead::SafeString sNpcTurtleMotherFamilyTalkLabel;
extern s32 sObjPictureZeldaFloatPhaseSpeed;
extern sead::Color4u8 sWarpHoleColor;
extern sead::Color4u8 sWarpHoleEndColor;
extern sead::Color4u8 sSageWarpColor;
extern sead::Color4u8 sWarpFloorColor;
extern sead::SafeString sKMapLightLayoutName;
extern sead::SafeString sKMapDarkLayoutName;
extern sead::SafeString sRentalShopTutorialTextPaneName;
extern sead::SafeString sKimoSelectorNumberName;
extern MaterialCommands sStringMaterialCommands[8];
extern MaterialCommands sStringColorMaterialCommands[4];
extern s32 data_00725970;
extern sead::SafeString sNpcGameGiriGiriArrowPaneNames[4];
extern NpcParam sNpcGameGiriGiriParam;
extern NpcParam sNpcGameGiriGiriUraParam;
extern sead::SafeString sNpcGameTreasureArrowPaneNames[4];
extern NpcParam sNpcGameTreasureParam;
extern NpcParam sNpcGameTreasureUraParam;
extern sead::SafeString sNpcShopManMagicArrowPaneNames[4];
extern NpcParam sNpcShopManMagicParam;
extern sead::SafeString sNpcTurtleMotherArrowPaneNames[4];
extern NpcParam sNpcTurtleMotherParam;
extern sead::SafeString sObjPictureZeldaArrowPaneNames[4];
extern sead::Color4f sPlayerFrescoClearColor;
extern sead::SafeString sArrowPaneNames18[4];
extern sead::SafeString sArrowPaneNames33[4];
extern sead::SafeString sArrowPaneNames1[4];
extern sead::SafeString sArrowPaneNames7[4];
extern sead::SafeString sKimoSelectorAnimNames[8];
extern nn::os::CriticalSection sNdmLock;
