#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class NpcAnimEntry;
class NpcParam;

void initMojHyruleSoliderPaintStatics(); // 005F4BEC
void initNpcShopManStallkeeperStatics(); // 005F4D10
void initObjMediumGanonFireObjStatics(); // 005F5680
void initObjMediumGanonTridentStatics(); // 005F5784
void initTimeouts_005F5944(); // 005F5944
void initTagCrossLavaGeneratorStatics(); // 005F5970
void initTagMiniGameTowerStartStatics(); // 005F5A5C
void initTimeouts_005F5BCC(); // 005F5BCC
void initTimeouts_005F5BF8(); // 005F5BF8
void initTimeouts_005F5C24(); // 005F5C24
void initGameCoinCounterStatics(); // 005F5C50
void initSRCSettingBottomStatics(); // 005F5DA8
void initSRCSettingTopStatics(); // 005F6160
void initDemoAButtonStatics(); // 005F65DC
void initPinMenuWindowStatics(); // 005F6674
void initItemSlideTutorialStatics(); // 005F6764
void initPlayRecordStatics(); // 005F6790
void initTimeouts_005F6870(); // 005F6870
void func_005F689C(); // 005F689C
void initCrc8Table_005F68BC(); // 005F68BC
void initTimeouts_005F68C8(); // 005F68C8
void initTimeouts_005F68F4(); // 005F68F4
void func_005F6920(); // 005F6920
void initTimeouts_005F6934(); // 005F6934
void initTimeouts_005F6960(); // 005F6960
void initSoundHeapName(); // 005F698C
void initTimeouts_005F69EC(); // 005F69EC
void initTimeouts_005F6A18(); // 005F6A18
void initPrimitiveRendererStatics(); // 005F6A44
void initTimeouts_005F6A70(); // 005F6A70
void initDspMasterSettings(); // 005F6A9C
void initTimeouts_005F6AD4(); // 005F6AD4
void initShadowLinkFireRodStatics(); // 005F6B00
void initItemNames38(); // 005F6E84
void initShadowLinkSandRodStatics(); // 005F71C8
void initMojDoorSwitchWindStatics(); // 005F754C
void initArrowPaneNames6(); // 005F7740
void initPlayerStateStageChangeStatics(); // 005F77F0
void initArrowPaneNames44(); // 005F78DC
void initTimeouts_005F798C(); // 005F798C
void initFloorNumberStatics(); // 005F79B8
void initKeyBoardGuideStatics(); // 005F7A58
void initTimeouts_005F7AF8(); // 005F7AF8
void initWaveTable(); // 005F7B24
void initTimeouts_005F7B50(); // 005F7B50
void initTimeouts_005F7B7C(); // 005F7B7C
void initTimeouts_005F7BA8(); // 005F7BA8
void initTimeouts_005F7BD4(); // 005F7BD4
void initShadowLinkHookShotStatics(); // 005F7C00
void initShadowLinkWeaponStatics(); // 005F7F84
void initShadowLinkStateMgrStatics(); // 005F82F4
void initObjMediumGanonBallChildStatics(); // 005F8638
void initObjMediumGanonMagicDarkStatics(); // 005F8720
void initTimeouts_005F8800(); // 005F8800
void initTagDoorOpenCloseCheckerStatics(); // 005F882C
void initTimeouts_005F8910(); // 005F8910
void initSRCRecordCompleteWindowStatics(); // 005F893C
void initSRCStartStatics(); // 005F8A08
void initSRCShadowLinkInfoStatics(); // 005F8CD0
void initTimeouts_005F8E70(); // 005F8E70

extern s32 cActorId_TagDoorOpenCloseChecker;
extern u8 sShadowLinkWeaponColor[4];
extern NpcAnimEntry sNpcShopManItemWalkAnimTable[4];
extern sead::SafeString sGameCoinCounterSoundName;
extern sead::SafeString sSRCStartTLayoutName;
extern sead::SafeString sFloorNumberTextPaneName;
extern sead::SafeString sSRCShadowLinkInfoBLayoutName;
extern sead::SafeString sItemNames20[32];
extern sead::Vector3f sShadowLinkHookShotOffset;
extern sead::SafeString sItemNames28[32];
extern sead::SafeString sItemNames12[32];
extern sead::SafeString sNpcShopManItemArrowPaneNames[4];
extern NpcParam sNpcShopManStallkeeperParam;
extern NpcParam sNpcShopManItemLakeUraParam;
extern sead::SafeString sCongratulationWindowTAnimNames[3];
extern sead::SafeString sSRCStartTAnimNames[6];
extern sead::SafeString sSRCStartTPartsNames[5];
extern sead::SafeString sSRCStartTLevelAnimNames[4];
extern sead::SafeString sSRCStartTPicturePaneNames[3];
extern sead::SafeString sSRCStartTPaneNames[3];
extern sead::SafeString sSRCSettingBArrowPaneNames[4];
extern sead::SafeString sSRCShadowLinkInfoBArrowPaneNames[4];
extern sead::SafeString sSRCShadowLinkInfoBAnimNames[3];
extern sead::SafeString sSRCShadowLinkInfoBLevelAnimNames[4];
