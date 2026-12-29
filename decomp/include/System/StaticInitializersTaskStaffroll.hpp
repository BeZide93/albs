#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;
class NpcParam;
class TextMenuDrawer;
namespace sead { class Color4f; }

void initTaskStaffrollStatics(); // 005C1DA8
void initTimeouts_005C2034(); // 005C2034
void initTimeouts_005C2060(); // 005C2060
void initDemoSkipButtonStatics(); // 005C208C
void initMainSystemItemTutorialStatics(); // 005C20EC
void initShopTutorialStatics(); // 005C2118
void initTimeouts_005C23D0(); // 005C23D0
void initTimeouts_005C23FC(); // 005C23FC
void initArrowPaneNames11(); // 005C2428
void initTimeouts_005C24D8(); // 005C24D8
void initCameraSessionStatics(); // 005C2504
void initHidSessionStatics(); // 005C2518
void initTimeouts_005C252C(); // 005C252C
void initTypeInfo_005C2558(); // 005C2558
void initTypeInfo_005C2570(); // 005C2570
void initNdmSessionStatics(); // 005C2590
void initDeviceMemoryStatics(); // 005C25A4
void initAudioTaskStatics(); // 005C25D0
void initTextMenuStatics(); // 005C25FC
void initTimeouts_005C2788(); // 005C2788
void initTimeouts_005C27B4(); // 005C27B4
void initTimeouts_005C27E0(); // 005C27E0
void initCrc32Statics(); // 005C280C
void initTimeouts_005C2838(); // 005C2838
void initThreadMgrStatics(); // 005C2864
void initWaveSoundTypeInfoStatics(); // 005C2890
void initActorCircleMgrStatics(); // 005C28A8
void initTimeouts_005C28D4(); // 005C28D4
void initEventPlayerHostStatics(); // 005C2900
void initTimeouts_005C2AFC(); // 005C2AFC
void initTimeouts_005C2B28(); // 005C2B28
void initAreaBellRejectStatics(); // 005C2B54
void initAreaChangeClipStatics(); // 005C2C30
void initAreaSimpleTalkStatics(); // 005C2D10
void initTimeouts_005C2E70(); // 005C2E70
void initStaffrollShadowLinksStatics(); // 005C2E9C
void initEnemyIceBubbleStatics(); // 005C2EC8
void initEnemyJewelRockStatics(); // 005C3108
void initEnemyRupeeLikeStatics(); // 005C3C14
void initGameTextBoxStatics(); // 005C3EA0
void initTimeouts_005C3EEC(); // 005C3EEC
void initTimeouts_005C3F18(); // 005C3F18
void initModelColorTransitionStatics(); // 005C3F44
void initEffectLightStatics(); // 005C3F70
void initSceneEnvMgrStatics(); // 005C4138
void initTimeouts_005C44CC(); // 005C44CC
void initArrowPaneNames3(); // 005C44F8
void initCarriedActorStatics(); // 005C45A8
void initMassBlockColorStatics(); // 005C4664
void initMassHammerStopStatics(); // 005C47E0
void initTimeouts_005C4958(); // 005C4958
void initMojGuruGuruBarStatics(); // 005C4984
void initMojRentalHouseStatics(); // 005C4A5C
void initMojSwitchColorStatics(); // 005C4B30
void initMojSwitchWaterStatics(); // 005C4C08
void initMojTileTornadoStatics(); // 005C4E14
void initMojTreasureBoxStatics(); // 005C4F38
void initNpcCrossOldManStatics(); // 005C50AC
void initNpcFortuneGirlStatics(); // 005C5408
void initNpcGameOctorokStatics(); // 005C5758

extern s32 cActorId_EnemyRupeeLike;
extern s32 cActorId_AreaChangeClip;
extern s32 cActorId_AreaSimpleTalk;
extern s32 cActorId_AreaBellReject;
extern s32 cActorId_EnemyIceBubble;
extern sead::SafeString sBreakActionName;
extern sead::SafeString sValleyActionName;
extern sead::SafeString sWaterFallActionName;
extern sead::SafeString sLavaFallActionName;
extern sead::SafeString sIceBreakActionName;
extern sead::SafeString sHammerBreakActionName;
extern sead::SafeString sOnSw0ActionName;
extern sead::SafeString sOnSw1ActionName;
extern sead::SafeString sOffSw0ActionName;
extern sead::SafeString sOffSw1ActionName;
extern sead::SafeString sEnemyIceBubbleMaterialAnimNames[1];
extern s32 sEnemyJewelRockSwingMinStep;
extern s32 sEnemyJewelRockSwingMaxStep;
extern s32 sEnemyJewelRockSwingAmplitude;
extern s32 sEnemyJewelRockSwingStopAmplitude;
extern s32 sEnemyJewelRockHeadMinStep;
extern s32 sEnemyJewelRockHeadMaxStep;
extern s32 sEnemyJewelRockHeadMaxYaw;
extern s32 sEnemyJewelRockHeadReturnMinStep;
extern s32 sEnemyJewelRockHeadReturnMaxStep;
extern s32 sEnemyJewelRockChestMinStep;
extern s32 sEnemyJewelRockChestMaxStep;
extern s32 sEnemyJewelRockChestMaxYaw;
extern s32 sEnemyJewelRockTailMinStep;
extern s32 sEnemyJewelRockTailMaxStep;
extern s32 sEnemyJewelRockTailMaxYaw;
extern s32 sEnemyJewelRockTailMaxAngle;
extern s32 sEnemyJewelRockBareTailMaxAngle;
extern s32 sEnemyJewelRockTurnMinStep;
extern s32 sEnemyJewelRockTurnMaxStep;
extern sead::SafeString sEnemyJewelRockMaterialAnimNames[1];
extern sead::SafeString sEnemyJewelRockSecondMaskNames[1];
extern sead::SafeString sEnemyRupeeLikeTwinkleAnimName;
extern sead::SafeString sEnemyRupeeLikeSilverAnimName;
extern sead::SafeString sSceneEnvFollowKey;
extern sead::SafeString sSceneEnvColorSetKey;
extern sead::SafeString sSceneEnvAmbientKey;
extern sead::SafeString sSceneEnvSwitchKey;
extern sead::SafeString sSceneEnvFilterKey;
extern sead::SafeString sSceneEnvNoFilterKey;
extern sead::SafeString sSceneEnvFilterColorKey;
extern sead::SafeString sSceneEnvEffectLightKey;
extern sead::SafeString sMojSwitchWaterLeftJointName;
extern sead::SafeString sMojSwitchWaterRightJointName;
extern sead::SafeString sMojSwitchWaterMaterialAnimNames[1];
extern s32 sTypeInfo_00714C60;
extern void* sBasicSoundTypeInfo;
extern sead::SafeString sTextMenuCursor;
extern s32 sRootTypeInfo_007257A8;
extern sead::SafeString sAreaSimpleTalkArrowPaneNames[4];
extern sead::SafeString sEnemyIceBubbleAnimNames[9];
extern EnemyParam sEnemyIceBubbleParam;
extern sead::SafeString sEnemyJewelRockAnimNames[25];
extern sead::SafeString sEnemyJewelRockMaskModelNames[2];
extern sead::Vector3f sEnemyJewelRockDieCameraOffset;
extern sead::Vector3f sEnemyJewelRockPartOffsets[5];
extern EnemyParam sEnemyJewelRockParam;
extern sead::SafeString sEnemyRupeeLikeAnimNames[11];
extern EnemyParam sEnemyRupeeLikeParam;
extern sead::SafeString sMojSwitchWaterAnimNames[6];
extern sead::SafeString sArrowPaneNames3[4];
extern sead::SafeString sArrowPaneNames19[4];
extern NpcParam sNpcFortuneGirlParam;
extern NpcParam sNpcShopManFortuneUraParam;
extern sead::SafeString sArrowPaneNames11[4];
extern TextMenuDrawer sDefaultTextMenuDrawer;
extern sead::Color4f sTextMenuPageBottomColor;
extern sead::Color4f sTextMenuTitleTopColor;
extern sead::Color4f sTextMenuTitleBottomColor;
extern sead::Color4f sTextMenuItemBottomColor;
extern sead::Color4f sTextMenuScrollBarColor;
