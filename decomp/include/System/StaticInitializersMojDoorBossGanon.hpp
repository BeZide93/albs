#pragma once

#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class NpcModelInfo;
class NpcParam;
struct S_0079DB9C;
namespace nn { namespace os { class CriticalSection; } }

void initMojDoorBossGanonStatics(); // 005E0D50
void initMojDoorHolocaustStatics(); // 005E0ED8
void initMojLoruleBarrierStatics(); // 005E1034
void initFlowPlayerStatics(); // 005E1248
void initArrowPaneNames40(); // 005E17EC
void initNpcFairyBigRupeeStatics(); // 005E189C
void initNpcMilkBarMasterStatics(); // 005E1B48
void initNpcShopManKinStaStatics(); // 005E1EA8
void initNpcShopManRentalStatics(); // 005E21D0
void initNpcZoraAttendantStatics(); // 005E2614
void initObjEnemyFireBallStatics(); // 005E28E4
void initObjMediumSummonsStatics(); // 005E2BD4
void initObjMediumThunderStatics(); // 005E2D6C
void initTitleTriforceStatics(); // 005E2E4C
void initObjTriForceBraveStatics(); // 005E2ED4
void initObjTurtleBulliedStatics(); // 005E30DC
void initPlayerInputStatics(); // 005E32F8
void initPlayerStateSwordStatics(); // 005E3350
void initGameAudioPlayerStatics(); // 005E33A4
void initGameAudioRendererStatics(); // 005E33D0
void initTimeouts_005E33FC(); // 005E33FC
void initEventSoundCommandsStatics(); // 005E3428
void initTimeouts_005E349C(); // 005E349C
void initTimeouts_005E34C8(); // 005E34C8
void initAppFrameworkStatics(); // 005E34F4
void initTagCameraVsGanonStatics(); // 005E3520
void initTagDisableWallInStatics(); // 005E3604
void initTagRupeeFountainStatics(); // 005E36E4
void initCapFaderUraOmoteStatics(); // 005E389C
void initTimeouts_005E38C8(); // 005E38C8
void initTimeouts_005E38F4(); // 005E38F4
void initTimeouts_005E3920(); // 005E3920
void initDungeonMapStatics(); // 005E394C
void initItemMenuStatics(); // 005E3AC8
void initCollectMenuStatics(); // 005E3BA0
void initCollectTutorialStatics(); // 005E4094
void initSRCJudgeStatics(); // 005E4170
void initTimeouts_005E42A4(); // 005E42A4
void initTimeouts_005E42D0(); // 005E42D0
void initTimeouts_005E42FC(); // 005E42FC
void initTimeouts_005E4328(); // 005E4328
void initHomeButtonIconStatics(); // 005E4354
void initTimeouts_005E43B4(); // 005E43B4
void initMaskKinstaButtonStatics(); // 005E43E0
void initWarpChoicesStatics(); // 005E4448
void initTimeouts_005E45EC(); // 005E45EC
void initSRCRecordPanelStatics(); // 005E4618
void initDirectionVectorsStatics(); // 005E475C
void initTimeouts_005E4854(); // 005E4854
void initTimeouts_005E4880(); // 005E4880
void initTimeouts_005E48AC(); // 005E48AC
void initTimeouts_005E48D8(); // 005E48D8
void initTimeouts_005E4904(); // 005E4904
void initTimeouts_005E4930(); // 005E4930
void initTypeInfo_005E495C(); // 005E495C
void initGxlowStatics(); // 005E4974
void initRegexLexerStatics(); // 005E4A24
s32 func_005E4A50(); // 005E4A50
void initAssertConfigStatics(); // 005E4A88
void initTimeouts_005E4AEC(); // 005E4AEC

extern s32 cActorId_ObjTurtleBullied;
extern s32 cActorId_MojLoruleBarrier;
extern s32 cActorId_NpcShopManRental;
extern s32 cActorId_NpcZoraAttendant;
extern s32 cActorId_NpcShopManKinSta;
extern s32 cActorId_NpcMilkBarMaster;
extern s32 data_006B47A0;
extern s32 sMojLoruleBarrierCameraAngleX;
extern s32 sMojLoruleBarrierCameraAngleY;
extern s32 sStickSlantMax;
extern s32 sStickSlantMin;
extern f32 sSwordAirFriction;
extern s32 sSwordTurnSpeed;
extern sead::SafeString sDungeonMapLayoutName;
extern sead::SafeString sDungeonMapNamePaneName;
extern sead::SafeString sDungeonMapSamplePaneName;
extern sead::SafeString sDungeonMapMaskPaneName;
extern s32 sGspSession;
extern s32 sTypeInfo_00716480;
extern s32 sTypeInfo_00716484;
extern sead::Vector3f sMojLoruleBarrierCameraOffset;
extern sead::SafeString sArrowPaneNames47[4];
extern NpcParam sNpcShopManRentalParam;
extern sead::Vector3f sNpcShopManRentalSaleOffset;
extern NpcParam sNpcZoraAttendantParam;
extern NpcModelInfo sNpcZoraAttendantModel;
extern s32 sEnemyShotActorIds[5];
extern sead::SafeString sObjTurtleBulliedArrowPaneNames[4];
extern sead::Vector3f sDirectionVectors4[4];
extern sead::Vector3f sDirectionVectors[8];
extern sead::ListImpl* data_0079DB94;
extern S_0079DB9C* data_0079DB9C;
extern nn::os::CriticalSection sGspLock;
