#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void initEnemyStalfosStatics(); // 005B190C
void initEnemyWizrobeStatics(); // 005B1D40
void initEnemyZazakkuStatics(); // 005B202C
void initTimeouts_005B238C(); // 005B238C
void initGetItemModelStatics(); // 005B23B8
void initTimeouts_005B2E40(); // 005B2E40
void initTimeouts_005B2E6C(); // 005B2E6C
void initGfxMemoryMgrStatics(); // 005B2E98
void initFieldAreaInfoStatics(); // 005B2EC4
void initTimeouts_005B3694(); // 005B3694
void initMapPartsMoveStatics(); // 005B36C0
void initTimeouts_005B379C(); // 005B379C
void initMassIceBlockStatics(); // 005B37C8
void initMassPillarUpStatics(); // 005B38A0
void initMassYukaByunStatics(); // 005B3A2C
void initMassYukaPeraStatics(); // 005B3C74
void initMojArrowWallStatics(); // 005B3E00
void initMojBoardFallStatics(); // 005B3ED4
void initMojBoardHookStatics(); // 005B4004
void initMojCubeBreakStatics(); // 005B40DC
void initMojDoorChurchStatics(); // 005B41B4
void initMojDoorHouseStatics(); // 005B448C
void initMojIcePillarStatics(); // 005B47F4
void initMojJumpStandStatics(); // 005B4980
void initMojLightHoleStatics(); // 005B4D48
void initMojQuicksandStatics(); // 005B4E1C
void initMojSignboardStatics(); // 005B51D8
void initMojSwitchHitStatics(); // 005B5488
void initMojTelephoneStatics(); // 005B559C
void initMojTrapFloatStatics(); // 005B5850
void initMojWallBreakStatics(); // 005B5954

extern s32 cActorId_MojDoorHouse;
extern s32 cActorId_MojDoorOre;
extern s32 cActorId_MojDoorChurch;
extern s32 cActorId_MojDoorChurchS;
extern s32 cActorId_MojDoorGanon;
extern s32 cActorId_MojDoorHyrule;
extern s32 cActorId_MojDoorHyruleSmall;
extern s32 cActorId_MojArrowWall;
extern s32 cActorId_MojWallBreakDark;
extern s32 cActorId_MojWallBreakHagure;
extern s32 cActorId_MojWallBreakFieldLight;
extern s32 cActorId_MojWallBreakFieldDark;
extern s32 cActorId_MojWallBreakCave;
extern s32 cActorId_MojWallBreakO37;
extern s32 cActorId_MojWallBreakO33A;
extern s32 cActorId_MojWallBreakO33B;
extern s32 cActorId_MojWallBreakHouseDark;
extern s32 cActorId_MojWallBreakGateDark;
extern s32 cActorId_MojBoardFall;
extern s32 cActorId_MojTrapFloat;
extern s32 cActorId_MojBoardHook;
extern s32 cActorId_MojQuicksand;
extern s32 cActorId_MojQuicksandFall;
extern s32 cActorId_MojQuicksandFlow;
extern s32 cActorId_MojQuicksandF3S;
extern s32 cActorId_MojQuicksandF3W;
extern s32 cActorId_MojQuicksandBoss;
extern s32 cActorId_MojJumpStandS;
extern s32 cActorId_MojJumpStandL;
extern s32 cActorId_MojLiftJumpStandL;
extern s32 cActorId_MojLiftJumpStandCave;
extern s32 cActorId_MojTelephoneDark;
extern s32 cActorId_MojLightHole;
extern s32 cActorId_MassYukaByunHera;
extern s32 cActorId_MassYukaByunGanon;
extern s32 cActorId_MassYukaByunSand;
extern s32 cActorId_MassIceBlock;
extern s32 cActorId_MassPillarUp;
extern s32 cActorId_MassPillarUpL;
extern s32 cActorId_MassYukaPeraWind;
extern s32 cActorId_MassYukaPeraDark;
extern s32 cActorId_EnemyStalfosBone;
extern sead::SafeString sMojBoardFallAnimNames[1];
extern sead::SafeString sMojSignboardBackLabel;
extern sead::SafeString sMojSignboardDarkLabel;
extern sead::SafeString sMojSwitchHitMaterialAnimNames[1];
extern s32 sMojTrapFloatSpin;
extern s32 sMojTrapFloatShakeStep;
extern sead::Vector3f sEnemyStalfosThrowOffset;
extern sead::Vector3f sEnemyStalfosBoneOffset;
extern sead::SafeString sMojDoorChurchArrowPaneNames[4];
extern sead::SafeString sMojDoorChurchAnimNames[2];
extern sead::SafeString sMojDoorHouseArrowPaneNames[4];
extern sead::SafeString sMojDoorHouseAnimNames[2];
extern sead::SafeString sMojJumpStandAnimNames[3];
extern sead::SafeString sMojJumpStandMaterialAnimNames[2];
extern sead::SafeString sMojSignboardArrowPaneNames[4];
extern sead::SafeString sMojSignboardModelNames[2];
extern sead::SafeString sMojTelephoneArrowPaneNames[4];
extern sead::SafeString sMojTelephoneAnimNames[5];
extern sead::SafeString sMojTelephoneMaterialAnimNames[2];
extern sead::SafeString sWallBreakBaseCollisionPaths[5];
extern sead::Vector3f sWallBreakReactOffset0;
extern sead::Vector3f sWallBreakReactOffset1;
extern sead::Vector3f sWallBreakReactOffset2;
extern sead::Vector3f sWallBreakReactOffset3;
