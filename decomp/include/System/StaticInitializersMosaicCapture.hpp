#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void initArrowPaneNames43(); // 005BD62C
void initTimeouts_005BD6DC(); // 005BD6DC
void initArrowPaneNames38(); // 005BD708
void initTimeouts_005BD7B8(); // 005BD7B8
void initMosaicCaptureStatics(); // 005BD7E4
void initTimeouts_005BD814(); // 005BD814
void initTimeouts_005BD840(); // 005BD840
void initCullingMgrStatics(); // 005BD86C
void initTimeouts_005BD898(); // 005BD898
void initDarkLightFollowerStatics(); // 005BD8C4
void initMapPartsFixedStatics(); // 005BD8F0
void initMapSagesPlaceStatics(); // 005BD9CC
void initMiniGameRSMgrStatics(); // 005BDAA4
void initMiniGameRSObjStatics(); // 005BDCDC
void initMiniGameRSPotStatics(); // 005BDEA8
void initMojBlockBoundStatics(); // 005BE040
void initMojCrossBoardStatics(); // 005BE154
void initMojDoorSwitchStatics(); // 005BE36C
void initMojFloorBreakStatics(); // 005BE56C
void initMojHeartPaintStatics(); // 005BE8D8
void initMojRupeePaintStatics(); // 005BE9E8
void initMojStatueHintStatics(); // 005BEB3C
void initMojSwitchPullStatics(); // 005BEC1C
void initMojSwitchStepStatics(); // 005BED2C
void initMojSwitchTileStatics(); // 005BEE04
void initMojTrialModelStatics(); // 005BF2A4
void initMojWaterModelStatics(); // 005BF37C
void initTimeouts_005BF920(); // 005BF920
void initNpcGhostGanonStatics(); // 005BF94C
void initNpcPriestGirlStatics(); // 005BFBBC
void initNpcSahasrahlaStatics(); // 005BFDF8
void initNpcShadowLinkStatics(); // 005C00D8
void initObjBowOfLightStatics(); // 005C03A4
void initObjFirePillarStatics(); // 005C04B4
void initObjGtEvSwordAStatics(); // 005C05BC
void initObjGtEvSwordBStatics(); // 005C0690
void initObjLittleBirdStatics(); // 005C0844
void initObjMapleBroomStatics(); // 005C0A70
void initObjMediumFireStatics(); // 005C0B5C
void initObjMeganeLavaStatics(); // 005C0CA8
void initObjSandNeedleStatics(); // 005C0E14
void initObjSandPillarStatics(); // 005C0EE4
void initObjTainonWallStatics(); // 005C12D0
void initObjTurtleTurnStatics(); // 005C149C
void initObjTurtleWallStatics(); // 005C1698
void initArrowPaneNames10(); // 005C18A0
void initPlayerRSStatics(); // 005C1950
void initGameSound3DEngineStatics(); // 005C1A60
void initBgmStatics(); // 005C1A8C
void initTimeouts_005C1AB8(); // 005C1AB8
void initEnvSoundMgrStatics(); // 005C1AE4
void initTimeouts_005C1B48(); // 005C1B48
void initTimeouts_005C1B74(); // 005C1B74
void initTimeouts_005C1BA0(); // 005C1BA0
void initSaveThreadStatics(); // 005C1BCC
void initTimeouts_005C1BF8(); // 005C1BF8
void initTagLightFocusStatics(); // 005C1C24
void initTimeouts_005C1D24(); // 005C1D24
void initTimeouts_005C1D50(); // 005C1D50
void initTimeouts_005C1D7C(); // 005C1D7C

extern s32 cActorId_ObjSandNeedle;
extern s32 cActorId_ObjMeganeLava;
extern s32 cActorId_ObjTurtleTurn;
extern s32 cActorId_ObjTurtleWall;
extern s32 cActorId_ObjMapleBroom;
extern s32 cActorId_TagLightFocus;
extern s32 cActorId_ObjTainonWall;
extern s32 cActorId_EnemyTainonFake;
extern s32 sMosaicStripLines;
extern s32 sNpcSahasrahlaCameraStartAngleX;
extern s32 sNpcSahasrahlaCameraStartAngleY;
extern s32 sNpcSahasrahlaCameraEndAngleX;
extern s32 sNpcSahasrahlaCameraEndAngleY;
extern s32 sLittleBirdFlyTilt;
extern sead::SafeString sObjLittleBirdMaterialAnimNames[1];
extern u32 sMediumFireArcStep;
extern s32 sMeganeLavaCameraAngleX;
extern s32 sMeganeLavaCameraAngleY;
extern s32 sPlayerRSChestAngleMax;
extern const char* sLocationBgmDungeonGanon;
extern const char* sLocationBgmCave;
extern const char* sStageBgmNames[37];
extern const char* sDungeonBgmNames[13];
extern sead::SafeString sMojDoorSwitchMaterialAnimNames[2];
extern sead::Vector3f sNpcSahasrahlaCameraStartOffset;
extern sead::Vector3f sNpcSahasrahlaCameraEndOffset;
extern sead::SafeString sObjLittleBirdArrowPaneNames[4];
extern sead::SafeString sObjLittleBirdAnimNames[6];
extern sead::SafeString sObjMeganeLavaAnimNames[2];
extern sead::Vector3f sMeganeLavaCameraOffset;
extern sead::SafeString sObjSandPillarItemNames[32];
extern sead::SafeString sObjTurtleTurnArrowPaneNames[4];
extern sead::SafeString sObjTurtleTurnAnimNames[6];
extern sead::SafeString sObjTurtleWallArrowPaneNames[4];
extern sead::SafeString sObjTurtleWallAnimNames[7];
extern sead::SafeString sArrowPaneNames10[4];
extern sead::SafeString sArrowPaneNames37[4];
extern sead::Vector3f sPlayerRSStartOffset;
extern sead::Vector3f sPlayerRSLookPosition;
extern sead::Vector3f sTagLightFocusOffset;
