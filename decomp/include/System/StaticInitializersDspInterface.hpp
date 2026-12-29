#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;
class NpcAnimEntry;
class NpcModelInfo;
class NpcParam;
namespace sead { class Color4f; }

void initDspInterfaceStatics(); // 005A909C
void initActorStatics(); // 005A90E8
void initTimeouts_005A9170(); // 005A9170
void initTimeouts_005A919C(); // 005A919C
void initAreaThunderStatics(); // 005A91C8
void initTimeouts_005A9294(); // 005A9294
void initTimeouts_005A92C0(); // 005A92C0
void initMaterialInfoStatics(); // 005A92EC
void initTimeouts_005A939C(); // 005A939C
void initCrossMgrStatics(); // 005A93C8
void initEnemyBubbleStatics(); // 005A9490
void initEnemyClioneStatics(); // 005A96C4
void initEnemyCrowlyStatics(); // 005A98D0
void initEnemyGapuraStatics(); // 005A9B3C
void initEnemyKuLandStatics(); // 005A9E38
void initEnemyLeeverStatics(); // 005AA044
void initEnemyMediumStatics(); // 005AA220
void initEnemyOmugaiStatics(); // 005AA7C8
void initEnemyTainonStatics(); // 005AAA98
void initEnemyTendolStatics(); // 005AACB4
void initTimeouts_005AAF30(); // 005AAF30
void initTimeouts_005AAF5C(); // 005AAF5C
void initTimeouts_005AAF88(); // 005AAF88
void initWindowFocusMgrStatics(); // 005AAFB4
void initAnimLayoutStatics(); // 005AAFE0
void initTimeouts_005AB00C(); // 005AB00C
void initLightMgrStatics(); // 005AB038
void initTimeouts_005AB0B4(); // 005AB0B4
void initFilterMgrStatics(); // 005AB0E0
void initTimeouts_005AB178(); // 005AB178
void initTimeouts_005AB1A4(); // 005AB1A4
void func_005AB1D0(); // 005AB1D0
void initMassFloorBgStatics(); // 005AB204
void initMassTileIceStatics(); // 005AB2DC
void initMiniGameMgrStatics(); // 005AB3A8
void initMojBossSandStatics(); // 005AB494
void initMojDoorBossStatics(); // 005AB614
void initMojEyeStandStatics(); // 005AB71C
void initMojPillarUpStatics(); // 005AB7E8
void initMojSunlightStatics(); // 005AB9A8
void initMessageWriterStatics(); // 005ABA78
void initNpcBirdLiftStatics(); // 005ABAA4
void initNpcFairyBigStatics(); // 005ABE40
void initNpcFollowerStatics(); // 005AC0D4
void initNpcGameRaceStatics(); // 005AC3D0
void initNpcGuardManStatics(); // 005AC7D8
void initNpcKokkoBigStatics(); // 005ACA40
void initNpcMobwomanStatics(); // 005ACCD4
void initNpcWoodGirlStatics(); // 005ACF34
void initObjFireBallStatics(); // 005AD1A8
void initObjHookShotStatics(); // 005AD274

extern s32 cActorId_MojPillarUp;
extern s32 cActorId_AreaThunder;
extern s32 cActorId_EnemyLeever;
extern s32 cActorId_EnemyCrowly;
extern s32 cActorId_EnemyBubble;
extern s32 cActorId_EnemyClione;
extern s32 cActorId_EnemyTendol;
extern s32 cActorId_EnemyGapura;
extern s32 cActorId_EnemyTainon;
extern s32 cActorId_EnemyKuLand;
extern u8 data_006F5C84[];
extern sead::SafeString sCrossBoxTitleLabel;
extern sead::SafeString sCrossMessageTitleLabel;
extern s32 sEnemyLeeverTurnMax;
extern s32 sEnemyTainonPitch;
extern s32 sEnemyTainonWakeAngle;
extern s32 sEnemyTainonTurnStep;
extern s32 sEnemyTendolRollAngle;
extern s32 sEnemyTendolCircleSpeed;
extern u8 sGlassFilterColor[4];
extern sead::Vector2f sGlassScrollRate;
extern sead::Vector2f sGlassBlendScrollRate;
extern sead::Vector2f sGlassLayer0Drift;
extern sead::Vector2f sGlassLayer1Drift;
extern s32 sNpcBirdLiftHoverAngleSpeed;
extern NpcAnimEntry sNpcKokkoBigAnimTable[4];
extern sead::SafeString sEnemyCrowlyAnimNames[6];
extern EnemyParam sEnemyCrowlyParam;
extern sead::SafeString sEnemyGapuraAnimNames[19];
extern EnemyParam sEnemyGapuraParam;
extern sead::SafeString sEnemyKuLandAnimNames[8];
extern EnemyParam sEnemyKuLandParam;
extern EnemyParam sEnemyLeeverParam;
extern sead::SafeString sEnemyMediumArrowPaneNames[4];
extern sead::Vector3f sAngryCameraOffset;
extern sead::SafeString sEnemyMediumAnimNames[17];
extern sead::SafeString sEnemyMediumStickAnimNames[17];
extern EnemyParam sEnemyMediumParam;
extern sead::SafeString sEnemyOmugaiAnimNames[16];
extern sead::Vector3f sEnemyOmugaiShellOffset;
extern EnemyParam sEnemyOmugaiParam;
extern EnemyParam sEnemyTainonParam;
extern sead::SafeString sEnemyTendolAnimNames[11];
extern sead::Vector3f sEnemyTendolCircleRadius;
extern EnemyParam sEnemyTendolParam;
extern sead::Color4f sDarkEffectColor8000;
extern sead::Color4f sDarkEffectColor4000;
extern sead::Color4f sDarkEffectColor2000;
extern sead::SafeString sArrowPaneNames41[4];
extern sead::SafeString sNpcBirdLiftArrowPaneNames[4];
extern sead::SafeString sNpcFollowerArrowPaneNames[4];
extern NpcParam sNpcGameRaceGoalParam;
extern NpcParam sNpcGuardManParam;
extern sead::SafeString sNpcKokkoBigArrowPaneNames[4];
extern NpcParam sNpcKokkoBigParam;
extern NpcModelInfo sNpcKokkoBigModelInfo;
extern NpcParam sNpcMobwomanParam;
extern sead::SafeString sNpcWoodGirlArrowPaneNames[4];
extern sead::SafeString sObjHookShotItemNames[32];
