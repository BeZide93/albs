#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;
namespace nn { namespace snd { class ReverbFilterSize; } }

void initTickSpanStatics(); // 005B95F4
void initTimeouts_005B9628(); // 005B9628
void initTimeouts_005B9654(); // 005B9654
void initTimeouts_005B9680(); // 005B9680
void initTimeouts_005B96AC(); // 005B96AC
void initTimeouts_005B96D8(); // 005B96D8
void initLocatorSLinkStatics(); // 005B9704
void initBankVelocityRegionStatics(); // 005B9738
void initSoftwareReverbStatics(); // 005B9764
void initFxReverbStatics(); // 005B9780
void initTimeouts_005B979C(); // 005B979C
void initTimeouts_005B97C8(); // 005B97C8
void initTimeouts_005B97F4(); // 005B97F4
void initTimeouts_005B9820(); // 005B9820
void initTimeouts_005B984C(); // 005B984C
void initTimeouts_005B9878(); // 005B9878
void initTimeouts_005B98A4(); // 005B98A4
void initTimeouts_005B98D0(); // 005B98D0
void initArrowPaneNames30(); // 005B98FC
void initAreaEventTalkStatics(); // 005B99AC
void initAreaFirstSaveStatics(); // 005B9B04
void initTimeouts_005B9C64(); // 005B9C64
void initReactionDamageStatics(); // 005B9C90
void initWallTracerStatics(); // 005B9CBC
void initKclShapeStatics(); // 005B9CF0
void initReactionWeaponNameStatics(); // 005B9D70
void initEnemyBiriStatics(); // 005B9D9C
void initEnemyBombZakoStatics(); // 005BA2C0
void initEnemyBuzzBlobStatics(); // 005BA468
void initEnemyDeadRockStatics(); // 005BA5DC
void initEnemyDeguRockStatics(); // 005BA86C
void initEnemyDevilandStatics(); // 005BAF50
void initEnemyGueldManStatics(); // 005BB4A8
void initEnemyHockBockStatics(); // 005BB730
void initEnemyIronBallStatics(); // 005BBB3C
void initEnemyKyameronStatics(); // 005BBC6C
void initTimeouts_005BBE1C(); // 005BBE1C
void initEnemyLikeLikeStatics(); // 005BBE48
void initEnemyMoldwormStatics(); // 005BC09C
void initEnemyNuranuruStatics(); // 005BC3A4
void initEnemySandBossStatics(); // 005BC5A8
void initEnemySubModelStatics(); // 005BC990
void initEnemyTektightStatics(); // 005BC9BC
void initEnemyTogegomaStatics(); // 005BCC20
void initEnemyWirtBodyStatics(); // 005BD02C

extern s32 cActorId_EnemyKyameron;
extern s32 sEnemyDeguRockSwingAngle;
extern s32 sEnemyDevilandTurnSpeed;
extern s32 sTektightEyeAngleMax;
extern s32 sTektightEyeTurnSpeed;
extern s32 sUpperEyelidAngle;
extern s32 sLowerEyelidAngle;
extern s32 sEyeAngleMax;
extern s32 sEyeTurnSpeed;
extern s32 sEyeTurnSpeedSecond;
extern sead::SafeString sEnemyDeadRockAnimNames[9];
extern EnemyParam sEnemyDeadRockParam;
extern sead::Vector3f sEnemyDeguRockShadowScale;
extern sead::Vector3f sEnemyDeguRockJumpCameraOffset;
extern EnemyParam sEnemyDeguRockParam;
extern EnemyParam sEnemyIronBallParam;
extern EnemyParam sEnemyKyameronParam;
extern EnemyParam sEnemyLikeLikeParam;
extern EnemyParam sEnemySandBossParam;
extern EnemyParam sEnemyTektightParam;
extern sead::Vector3f sWirtToSecondCameraOffset;
extern sead::Vector3f sWirtDieCameraOffset;
extern sead::Vector3f sWirtHitOffsetSecond;
extern sead::Vector3f sWirtRootShadowOffset;
extern sead::Vector3f sWirtExtraSphereOffset;
extern EnemyParam sEnemyWirtBodyParam;
extern nn::snd::ReverbFilterSize sDefaultNwReverbFilterSize;
