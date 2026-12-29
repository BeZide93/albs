#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;
class HitAttr;
namespace sead { class Color4u8; }

void initTimeouts_005CAAA8(); // 005CAAA8
void initTaskFileSelectStatics(); // 005CAAD4
void initTaskPlayRecordStatics(); // 005CB01C
void initTimeouts_005CB048(); // 005CB048
void initTimeouts_005CB074(); // 005CB074
void initFieldMapStatics(); // 005CB0A0
void initMessageWindowBoardStatics(); // 005CB28C
void initBottomScreenStatics(); // 005CB2B8
void initStaffCreditMgrStatics(); // 005CB3A0
void initAppletLockStatics(); // 005CB3CC
void initAppletCallbackStatics(); // 005CB410
void initUnusedHeapStatics(); // 005CB48C
void initCecMessageBoxStatics(); // 005CB510
void initTimeouts_005CB590(); // 005CB590
void initTimeouts_005CB5BC(); // 005CB5BC
void initTimeouts_005CB5E8(); // 005CB5E8
void initTimeouts_005CB614(); // 005CB614
void initTimeouts_005CB640(); // 005CB640
void initTimeouts_005CB66C(); // 005CB66C
void initTimeouts_005CB698(); // 005CB698
void initTimeouts_005CB6C4(); // 005CB6C4
void initTimeouts_005CB6F0(); // 005CB6F0
void initMessageSetStatics(); // 005CB71C
void initTimeouts_005CB748(); // 005CB748
void initTimeouts_005CB774(); // 005CB774
void initSafeStringStatics(); // 005CB7A0
void initTimeouts_005CB834(); // 005CB834
void initTimeouts_005CB878(); // 005CB878
void initTextWriterStatics(); // 005CB8A4
void initTimeouts_005CB940(); // 005CB940
void initBasicSoundStatics(); // 005CB96C
void initTimeouts_005CB980(); // 005CB980
void initAreaChangeSceneStatics(); // 005CBA30
void initAreaFixedCameraStatics(); // 005CBBC0
void initAreaGroundColorStatics(); // 005CBC9C
void initAreaRockCheckerStatics(); // 005CBD94
void initTimeouts_005CBE70(); // 005CBE70
void initCameraLimitAreaMgrStatics(); // 005CBE9C
void initTimeouts_005CBED8(); // 005CBED8
void initTimeouts_005CBF04(); // 005CBF04
void initFileSelectShadowLinkListStatics(); // 005CBF30
void initEnemyFallMasterStatics(); // 005CBF5C
void initEnemyHagureBossStatics(); // 005CC0A0
void initEnemyHagureHeadStatics(); // 005CCA80
void initEnemyJellyGiiboStatics(); // 005CCCAC
void initEnemyReactionStatics(); // 005CCEDC
void initEnemySalamanderStatics(); // 005CCF44
void initEnemyShadowLinkStatics(); // 005CD1AC
void initEnemyWirtShieldStatics(); // 005CD624
void initTimeouts_005CD9C0(); // 005CD9C0
void initTimeouts_005CDA70(); // 005CDA70
void initMapSlitsStatics(); // 005CDA9C
void initColorSetStatics(); // 005CDAE0
void initTimeouts_005CDB0C(); // 005CDB0C
void initDefaultShaderMgrStatics(); // 005CDB38
void initOffscreenMgrStatics(); // 005CDB6C
void initShadowMgrStatics(); // 005CDBA8
void initTimeouts_005CDCE0(); // 005CDCE0
void initMapLoruleCastleStatics(); // 005CDD0C
void initMiniGameRSPeaceStatics(); // 005CDDE8

extern s32 cActorId_EnemyFallMaster;
extern s32 cActorId_EnemyHagureBoss;
extern s32 cActorId_MapLoruleCastle;
extern s32 cActorId_EnemySalamander;
extern s32 sEnemyHagureBossShakeRate;
extern s32 sEnemyHagureBossShakeStep;
extern s32 sEnemyHagureBossArmShakeRate;
extern s32 sEnemyHagureBossArmShakeStep;
extern s32 sEnemyHagureBossShieldShadowAngle;
extern s32 sEnemyHagureBossFindTurnSpeed;
extern s32 sEnemyHagureBossEntryTurnSpeed;
extern s32 sEnemyHagureBossEntryTurnEndSpeed;
extern s32 sEnemyHagureBossEntryTurnMinStep;
extern s32 sEnemyHagureBossSpinTurnMinStep;
extern s32 sEnemyHagureBossSpinTurnMaxStep;
extern s32 sEnemyHagureBossSpinSpeed;
extern s32 sEnemyHagureBossAttack6TurnMaxStep;
extern s32 sEnemyHagureBossSwayRate;
extern s32 sEnemyHagureBossSwayStep;
extern s32 sEnemyHagureBossSlowTurnSpeed;
extern s32 sEnemyHagureBossTurnSpeed;
extern s32 sEnemyHagureBossTurnAcceleration;
extern s32 sEnemyHagureBossTurnStartMargin;
extern s32 sEnemyHagureBossBackHitAngle;
extern s32 sEnemyHagureBossFacingAngle;
extern s32 sEnemyHagureBossFirePitch;
extern s32 sEnemyHagureHeadDriftStepX;
extern s32 sEnemyHagureHeadDriftStepZ;
extern s32 sEnemyHagureHeadFirePitch;
extern s32 sEnemyJellyGiiboTurnStep;
extern sead::Color4u8 sIceColor0;
extern sead::Color4u8 sIceColor;
extern f32 sMapSlitsCenterX;
extern f32 sMapSlitsCenterY;
extern s32 sHiddenDefaultShaderDrawables;
extern s32 sOffscreenWidth;
extern s32 sOffscreenHeight;
extern s32 sAppletLock;
extern EnemyParam sEnemyFallMasterParam;
extern sead::SafeString sEnemyHagureBossModelNames[3];
extern sead::SafeString sEnemyHagureBossAnimNames[33];
extern sead::SafeString sEnemyHagureBossHardFireNames[5];
extern sead::SafeString sEnemyHagureBossSoftFireNames[5];
extern sead::Vector3f sEnemyHagureBossAreaMin;
extern sead::Vector3f sEnemyHagureBossAreaMax;
extern sead::Vector3f sEnemyHagureBossShieldShadowScale;
extern sead::Vector3f sEnemyHagureBossSwordShadowScale;
extern HitAttr* data_0073CFE8;
extern s32 data_0073CFEC;
extern sead::Vector3f sEnemyHagureBossShieldFront;
extern sead::Vector3f sEnemyHagureBossShieldBack;
extern sead::Vector3f sEnemyHagureBossShieldShapeOffset;
extern sead::Vector3f sEnemyHagureBossShieldShapeSize;
extern sead::Vector3f sEnemyHagureBossSwordTipOffset;
extern sead::Vector3f sEnemyHagureBossSwordBaseOffset;
extern sead::Vector3f sEnemyHagureBossFocusOffset;
extern sead::Vector3f sEnemyHagureBossEntryCameraOffset;
extern sead::Vector3f sEnemyHagureBossEntryEndCameraOffset;
extern sead::Vector3f sEnemyHagureBossDieCameraOffset;
extern sead::Vector3f sEnemyHagureBossShieldOffset;
extern EnemyParam sEnemyHagureBossParam;
extern sead::SafeString sEnemyHagureHeadAnimNames[2];
extern EnemyParam sEnemyHagureHeadParam;
extern sead::SafeString sEnemyJellyGiiboAnimNames[8];
extern EnemyParam sEnemyJellyGiiboParam;
extern sead::SafeString sEnemySalamanderAnimNames[10];
extern sead::SafeString sEnemySalamanderMaterialAnimNames[3];
extern EnemyParam sEnemySalamanderParam;
extern EnemyParam sEnemyShadowLinkParam;
extern sead::SafeString sEnemyWirtShieldAnimNames[15];
extern sead::Vector3f sEnemyWirtShieldAttackSize;
extern sead::Vector3f sEnemyWirtShieldBodySize;
extern EnemyParam sEnemyWirtShieldParam;
extern sead::SafeString sArrowPaneNames55[4];
extern sead::SafeString sShadowModelNames[8];
extern sead::SafeString sMiniGameRSPeaceArrowPaneNames[4];
extern sead::SafeString sMiniGameRSPeaceAnimNames[3];
extern EnemyParam sMiniGameRSPeaceParam;
