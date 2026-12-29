#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;
class IcicleOffset;

void initMojBeamosStatics(); // 005A1AF4
void initMojLavaUpStatics(); // 005A1C44
void initMojPebbleStatics(); // 005A1E30
void initMojSeesawStatics(); // 005A1FD0
void initTimeouts_005A21D8(); // 005A21D8
void initNpcDanpeiStatics(); // 005A2204
void initNpcKinStaStatics(); // 005A2494
void initNpcMediumStatics(); // 005A26D0
void initNpcMobmanStatics(); // 005A2A2C
void initObjIceRodStatics(); // 005A2CA4
void initObjIcicleStatics(); // 005A30FC
void initObjKinStaStatics(); // 005A31C8
void initObjMedusaStatics(); // 005A34C8
void initObjWinderStatics(); // 005A35D4
void initPlayerObjectMgrStatics(); // 005A36A4
void initTimeouts_005A36D0(); // 005A36D0
void initTimeouts_005A36FC(); // 005A36FC
void initTimeouts_005A3728(); // 005A3728
void initArrowPaneNames34(); // 005A3754
void initArrowPaneNames26(); // 005A3804
void initTimeouts_005A38B4(); // 005A38B4
void initTimeouts_005A38E0(); // 005A38E0
void initTimeouts_005A390C(); // 005A390C
void func_005A3938(); // 005A3938
void func_005A394C(); // 005A394C
void initVramBaseStatics(); // 005A3960
void initPartsTypeInfoStatics(); // 005A3984
void initTimeouts_005A399C(); // 005A399C
void initMainThreadStatics(); // 005A39C8
void initColorStatics(); // 005A3A28
void initTimeouts_005A3B94(); // 005A3B94
void initKeyboardStatics(); // 005A3BC0
void initAreaSwitchStatics(); // 005A3C20
void initTimeouts_005A3EE8(); // 005A3EE8
void initMainCameraStatics(); // 005A3F14
void initTimeouts_005A3F80(); // 005A3F80
void initTimeouts_005A3FAC(); // 005A3FAC
void initEnemyCoppiStatics(); // 005A3FD8
void initEnemyGibdoStatics(); // 005A41D0
void initEnemyGiiboStatics(); // 005A4430
void initEnemyGoozeStatics(); // 005A46AC
void initEnemyHinoxStatics(); // 005A497C
void initEnemyHoverStatics(); // 005A4CF4
void initEnemyKeeseStatics(); // 005A4EB0
void initEnemyLynelStatics(); // 005A517C
void initEnemyPametStatics(); // 005A5504
void initEnemyPeaceStatics(); // 005A5740
void initTimeouts_005A59B4(); // 005A59B4
void initTimeouts_005A59E0(); // 005A59E0
void initTimeouts_005A5A0C(); // 005A5A0C
void initLayoutMgrStatics(); // 005A5A38
void initWorldRendererStatics(); // 005A5A6C
void initTimeouts_005A5B1C(); // 005A5B1C
void initTimeouts_005A5B48(); // 005A5B48
void initMapDungeonStatics(); // 005A5B7C
void initMapSurfaceStatics(); // 005A5C50

extern s32 cActorId_ObjIcicle;
extern s32 cActorId_ObjIceRod;
extern s32 sEnemyKeeseStartAngle;
extern s32 sEnemyKeeseFlyTurnMin;
extern s32 sEnemyKeeseFlyTurnMax;
extern f32* sEnemyLynelBaseScale;
extern s32 sEnemyLynelBlazeTurnMin;
extern s32 sEnemyLynelBlazeTurnMax;
extern s32 sEnemyLynelHeadLimitMargin;
extern u32 sIsDrawPassDisabled;
extern f32 sTexProjectionFovy;
extern f32 sTexProjectionScaleS;
extern f32 sTexProjectionScaleT;
extern f32 sTexProjectionTransS;
extern f32 sTexProjectionTransT;
extern IcicleOffset sIcicleOffsetsStraight[4];
extern IcicleOffset sIcicleOffsetsDiagonal[4];
extern sead::Vector3f sEnemyKeeseExtraOffset;
extern EnemyParam sEnemyKeeseParam;
extern sead::SafeString sNpcDanpeiArrowPaneNames[4];
extern sead::SafeString sNpcMediumArrowPaneNames[4];
extern sead::SafeString sArrowPaneNames34[4];
