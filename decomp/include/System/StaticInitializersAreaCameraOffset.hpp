#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

void initTimeouts_005DCF88(); // 005DCF88
void initAreaCameraOffsetStatics(); // 005DCFB4
void initAreaDropStatics(); // 005DD098
void initTimeouts_005DD7C4(); // 005DD7C4
void initTimeouts_005DD7F0(); // 005DD7F0
void initTimeouts_005DD81C(); // 005DD81C
void initCameraParamStatics(); // 005DD848
void initKclStatics(); // 005DE4A8
void initTimeouts_005DE4E8(); // 005DE4E8
void initTimeouts_005DE8B4(); // 005DE8B4
void initEffectSystemStatics(); // 005DE8E0
void initEnemyBigIceGimosStatics(); // 005DE940
void initEnemyHinoxChargeStatics(); // 005DEB50
void initEnemyIronSoldierStatics(); // 005DEDA0
void initEnemyMediumGanonStatics(); // 005DF444
void initEnemySoldierShapeStatics(); // 005E02B8
void initEnemySoldierBombStatics(); // 005E05DC
void initTimeouts_005E08A0(); // 005E08A0
void initTimeouts_005E08CC(); // 005E08CC
void initTimeouts_005E08F8(); // 005E08F8
void initTimeouts_005E09A8(); // 005E09A8
void initTimeouts_005E0A58(); // 005E0A58
void initModelTextureStatics(); // 005E0A84
void initMiniGameRSCrowlyStatics(); // 005E0B00

extern f32 sKclMinSphereRadius;
extern s32 sIronSoldierSwingAccelMin;
extern s32 sIronSoldierSwingAccelMax;
extern s32 sIronSoldierSwingSpeed;
extern s32 sIronSoldierBallRollSpeed;
extern s32 sMediumGanonWarpTurnSpeed;
extern s32 sMediumGanonFirstWallAttackRange;
extern s32 sMediumGanonLastWallAttackRange;
extern sead::SafeString sAreaDropArrowPaneNames[4];
extern sead::SafeString sEnemyIronSoldierAnimNames[16];
extern sead::SafeString sMiniGameRSCrowlyArrowPaneNames[4];
