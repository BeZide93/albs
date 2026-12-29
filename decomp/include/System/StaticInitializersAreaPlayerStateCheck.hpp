#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void initAreaPlayerStateCheckStatics(); // 005F06A4
void initTimeouts_005F078C(); // 005F078C
void initTimeouts_005F07B8(); // 005F07B8
void initShadowLinkBowStatics(); // 005F07E4
void initShadowLinkFruitStatics(); // 005F0B7C
void initShadowLinkModelStatics(); // 005F0EC0
void initShadowLinkSwordStatics(); // 005F1438
void initNpcBlacksmithWifeUraStatics(); // 005F177C
void initObjGtEvBottleMessageStatics(); // 005F1A18
void initObjPictureSahasPupilStatics(); // 005F1AFC
void initTimeouts_005F1CF0(); // 005F1CF0
void initPlayerStateBoomerangStatics(); // 005F1D1C
void initArrowPaneNames13(); // 005F1D48
void initTimeouts_005F1DF8(); // 005F1DF8
void initArrowPaneNames31(); // 005F1E2C
void initTagCameraAddDistanceStatics(); // 005F1EDC
void initTagKyameronGeneratorStatics(); // 005F1FC8
void initTagMiniGameTowerGoalStatics(); // 005F20AC
void initTagSageRoomCameraMgrStatics(); // 005F2198
void initTagSwitchSoundPlayerStatics(); // 005F23AC
void initTimeouts_005F2498(); // 005F2498
void initSRCResultGaugeStatics(); // 005F24C4
void initSRCMainSystemBaseStatics(); // 005F24F0
void initTimeouts_005F2900(); // 005F2900
void initGameOverStatics(); // 005F292C
void initStadiumBottomStatics(); // 005F2A48
void initStadiumStatics(); // 005F2B30
void initSelectPowerUpStatics(); // 005F2CA0
void initTimeouts_005F2ED8(); // 005F2ED8
void initTimeouts_005F2F04(); // 005F2F04
void initTimeouts_005F2F30(); // 005F2F30
void initTypeInfo_005F2F5C(); // 005F2F5C
void initTimeouts_005F2F70(); // 005F2F70
void func_005F2F9C(); // 005F2F9C
void initTimeouts_005F2FB0(); // 005F2FB0
void initTimeouts_005F2FDC(); // 005F2FDC
void initTimeouts_005F3008(); // 005F3008
void initTimeouts_005F3034(); // 005F3034
void initTimeouts_005F3060(); // 005F3060
void initFlowchartHeapStatics(); // 005F308C
void initTextBuffer_005F30B8(); // 005F30B8
void initTimeouts_005F3164(); // 005F3164
void initTimeouts_005F3190(); // 005F3190
void initAreaCameraAddDistanceStatics(); // 005F31BC
void initAreaEventTalkEpilogueStatics(); // 005F32A8
void initCameraShakeWaveStatics(); // 005F3414
void initItemNames13(); // 005F3450
void initShadowLinkBottleStatics(); // 005F3794
void initShadowLinkHammerStatics(); // 005F3AD8
void initShadowLinkIceRodStatics(); // 005F3E5C
void initShadowLinkInsectNetStatics(); // 005F41E0
void initItemNames10(); // 005F4564
void initShadowLinkShieldStatics(); // 005F48A8

extern s32 sShadowLinkBowSpreadAngle;
extern u8 sShadowLinkFlashColor[4];
extern u8 sShadowLinkAmbientColor[4];
extern u8 sShadowLinkInvincibleColor[4];
extern s32 sShadowLinkInvincibleFlashSpeed;
extern s32 sShadowLinkFlashSpeed;
extern sead::SafeString sSRCMainSystemBaseBLayoutName;
extern sead::SafeString sAreaEventTalkEpilogueArrowPaneNames[4];
extern sead::SafeString sItemNames21[32];
extern sead::Vector3f sShadowLinkBowArrowOffset;
extern sead::Vector3f sShadowLinkBowArrowShift;
extern sead::SafeString sItemNames18[32];
extern sead::SafeString sItemNames22[32];
extern sead::SafeString sShadowLinkModelItemNames[32];
extern sead::SafeString sItemNames11[32];
extern sead::SafeString sNpcBlacksmithWifeUraArrowPaneNames[4];
extern sead::SafeString sSRCMainSystemBaseBAnimNames[5];
extern sead::SafeString sSRCMainSystemBaseBLevelAnimNames[4];
extern sead::SafeString sSRCMainSystemBaseBPartsNames[7];
extern sead::SafeString sSRCMainSystemBaseBPicturePaneNames[5];
extern sead::SafeString sSRCMainSystemBaseBItemPicturePaneNames[3];
extern sead::SafeString sSRCMainSystemBaseBPaneNames[3];
extern sead::SafeString sGameOverTArrowPaneNames[4];
extern sead::SafeString sStadiumTArrowPaneNames[4];
