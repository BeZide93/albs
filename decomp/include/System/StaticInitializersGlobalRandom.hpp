#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlackShueyesFormationStateInfo;
class EnemyParam;
class NpcAnimEntry;
class NpcParam;
namespace sead { class Color4f; }

void initTimeouts_005E4B18(); // 005E4B18
void initTimeouts_005E4B44(); // 005E4B44
void initGlobalRandomStatics(); // 005E4B70
void initTimeouts_005E4B9C(); // 005E4B9C
void initTimeouts_005E4BC8(); // 005E4BC8
void initVoiceManagerStatics(); // 005E4BF4
void initTimeouts_005E4C90(); // 005E4C90
void initTimeouts_005E4CBC(); // 005E4CBC
void initActorShapeTableStatics(); // 005E4CE8
void initPushPullActorStatics(); // 005E4D40
void initMojTreasureBoxBaseStatics(); // 005E4D6C
void initAreaDisableWallInStatics(); // 005E4E48
void initSceneCameraParamMgrStatics(); // 005E4FFC
void initDynamicMeshStatics(); // 005E5028
void initCheckRayBoxStatics(); // 005E5068
void initTimeouts_005E5094(); // 005E5094
void initArrowPaneNames36(); // 005E50C0
void initTimeouts_005E548C(); // 005E548C
void initEnemyBlackShueyesStatics(); // 005E54B8
void initWallRingStatics(); // 005E5B78
void initEnemyHagureShieldStatics(); // 005E5BA4
void initShadowLinkResultEventStatics(); // 005E5D34
void initPauseMenuStatics(); // 005E6138
void initMojCandleBaseStatics(); // 005E626C
void initMojCaveZoraPillarStatics(); // 005E6694
void initMojCaveZoraSpringStatics(); // 005E6770
void initMojDoorHyruleGateStatics(); // 005E6938
void initMojHeartStatics(); // 005E6A14
void initMojPushPullStatics(); // 005E6C08
void initMojSagesPlaceStepStatics(); // 005E6DA4
void initMojSignboardStoneStatics(); // 005E708C
void initMojSwitchSunlightStatics(); // 005E7250
void initMojWindowSunlightStatics(); // 005E732C
void initNpcStandardActorsStatics(); // 005E7404

extern s32 cActorId_EnemyHagureShield;
extern s32 cActorId_AreaDisableWallIn;
extern s32 cActorId_MojHeartPiece;
extern s32 cActorId_MojDoorHyruleGate;
extern s32 cActorId_MojSwitchSunlight;
extern s32 cActorId_MojCandleFloor;
extern s32 cActorId_MojCandleFloorHyrule;
extern s32 cActorId_MojCandleWall;
extern s32 cActorId_MojCandleWallDokuro;
extern s32 cActorId_MojCandleWallWind;
extern s32 cActorId_MojCandleWallWindOutSide;
extern s32 cActorId_MojSignboardStone;
extern s32 cActorId_MojWindowSunlight;
extern s32 cActorId_MojCaveZoraSpring;
extern s32 cActorId_MojCaveZoraPillar;
extern s32 cActorId_NpcDanpeiUra;
extern s32 cActorId_NpcPriest;
extern s32 cActorId_NpcPriestUra;
extern s32 cActorId_NpcOldLady;
extern s32 cActorId_NpcOldLadyUra;
extern s32 cActorId_NpcBugBoy;
extern s32 cActorId_NpcMiddleMan;
extern s32 cActorId_NpcMiddleLady;
extern s32 cActorId_NpcWoodcutter;
extern s32 cActorId_NpcBlacksmith;
extern s32 cActorId_NpcBlacksmithUra;
extern s32 cActorId_NpcBlacksmithWife;
extern s32 cActorId_NpcLakeMan;
extern s32 cActorId_NpcKakarikoGirl;
extern s32 cActorId_NpcKakarikoBoy;
extern s32 cActorId_NpcMiddleLadyUra;
extern s32 cActorId_NpcMiddleManUra;
extern s32 cActorId_NpcMobManUra;
extern s32 cActorId_NpcMobWomanUra;
extern s32 cActorId_NpcDwarf;
extern s32 cActorId_NpcDwarfUra;
extern s32 cActorId_NpcBridgeManUra;
extern s32 cActorId_NpcCustomer;
extern s32 cActorId_NpcCustomerUra;
extern s32 cActorId_NpcDressWoman;
extern s32 cActorId_NpcItemHusband;
extern s32 cActorId_NpcMaskPriest;
extern s32 cActorId_NpcMaskWoman;
extern s32 cActorId_NpcMaskMan;
extern s32 cActorId_NpcShopManGoldenBee;
extern s32 cActorId_NpcScholar;
extern s32 cActorId_NpcGossipMan;
extern s32 cActorId_NpcDungeonStart;
extern s32 cActorId_NpcDungeonGoal;
extern s32 cActorId_NpcBardUra;
extern s32 cActorId_NpcBardFluteUra;
extern s32 cActorId_NpcCommanderUra;
extern s32 cActorId_NpcThiefGirlMask;
extern s32 cActorId_NpcMediumGanon;
extern s32 cActorId_EnemyBlackShueyes;
extern s32 sBlackShueyesRingSpeed;
extern s32 sBlackShueyesRingAcceleration;
extern s32 sBlackShueyesSubAttackAngle;
extern s32 sBlackShueyesBounceStep;
extern s32 sBlackShueyesBounceStepBig;
extern s32 sBlackShueyesEscapeTurnMax;
extern s32 sEnemyHagureShieldAngleSpeedX;
extern s32 sEnemyHagureShieldAngleSpeedY;
extern s32 sEnemyHagureShieldAngleSpeedZ;
extern sead::SafeString sCrossBattleResultFlowName;
extern f32 sPauseMenuWidth;
extern f32 sPauseMenuHeight;
extern f32 sPauseMenuX;
extern f32 sPauseMenuY;
extern sead::SafeString sSignboardBackMessageLabel;
extern sead::SafeString sSignboardDarkMessageLabel;
extern NpcAnimEntry sNpcPriestAnimTable[4];
extern NpcAnimEntry sNpcBugBoyAnimTable[4];
extern NpcAnimEntry sNpcBlacksmithWifeAnimTable[6];
extern NpcAnimEntry sNpcMobWomanUraAnimTable[3];
extern NpcAnimEntry sNpcDwarfUraAnimTable[5];
extern NpcAnimEntry sNpcCustomerAnimTable[4];
extern NpcAnimEntry sNpcCustomerUraAnimTable[4];
extern NpcAnimEntry sNpcItemHusbandAnimTable[4];
extern NpcAnimEntry sNpcBardFluteUraAnimTable[5];
extern NpcAnimEntry sNpcCommanderUraAnimTable[4];
extern sead::SafeString sArrowPaneNames49[4];
extern sead::SafeString sItemNames27[32];
extern sead::SafeString sArrowPaneNames36[4];
extern BlackShueyesFormationStateInfo sBlackShueyesFormationStates[12];
extern sead::SafeString sEnemyBlackShueyesAnimNames[20];
extern sead::SafeString sEnemyBlackShueyesMaterialAnimNames[4];
extern sead::Vector3f sBlackShueyesDieCameraOffset;
extern EnemyParam sEnemyBlackShueyesParam;
extern EnemyParam sEnemyHagureShieldParam;
extern sead::Color4f sMojCaveZoraSpringSecondColor0;
extern sead::Color4f sMojCaveZoraSpringSecondColor1;
extern sead::SafeString sMojHeartContainerArrowPaneNames[4];
extern sead::SafeString sMojSignboardStoneArrowPaneNames[4];
extern sead::SafeString sNpcStandardArrowPaneNames[4];
extern NpcParam sNpcDanpeiUraParam;
extern NpcParam sNpcPriestParam;
extern NpcParam sNpcPriestUraParam;
extern NpcParam sNpcBugBoyParam;
extern NpcParam sNpcMiddleManParam;
extern NpcParam sNpcBlacksmithWifeParam;
extern NpcParam sNpcKakarikoGirlParam;
extern NpcParam sNpcKakarikoBoyParam;
extern NpcParam sNpcMiddleManUraParam;
extern NpcParam sNpcMobManUraParam;
extern NpcParam sNpcMobWomanUraParam;
extern NpcParam sNpcDwarfUraParam;
extern NpcParam sNpcMediumGanonParam;
extern NpcParam sNpcBridgeManParam;
extern NpcParam sNpcBridgeManUraParam;
extern NpcParam sNpcCustomerParam;
extern NpcParam sNpcCustomerUraParam;
extern NpcParam sNpcItemHusbandParam;
extern NpcParam sNpcMaskWomanParam;
extern NpcParam sNpcShopManGoldenBeeParam;
extern NpcParam sNpcGossipManParam;
extern NpcParam sNpcDungeonStartParam;
extern NpcParam sNpcDungeonGoalParam;
extern NpcParam sNpcBardFluteUraParam;
extern NpcParam sNpcCommanderUraParam;
