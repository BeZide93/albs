#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;

void initObjArrowStatics(); // 0059D904
void initObjBombLStatics(); // 0059DA00
void initObjBombStatics(); // 0059DB94
void initObjFairyStatics(); // 0059E00C
void initObjHeartStatics(); // 0059E4FC
void initObjKokkoStatics(); // 0059E8DC
void initObjMapleStatics(); // 0059ED90
void initObjPouchStatics(); // 0059F088
void initObjRupeeStatics(); // 0059F154
void initTimeouts_0059F220(); // 0059F220
void initSoundMgrStatics(); // 0059F24C
void initTagDummyStatics(); // 0059F5D4
void initTimeouts_0059F6A4(); // 0059F6A4
void initMatrix33Constants(); // 0059F6D0
void initTimeouts_0059F738(); // 0059F738
void func_0059F764(); // 0059F764
void initPaneTypeInfoStatics(); // 0059F778
void initTimeouts_0059F78C(); // 0059F78C
void initTimeouts_0059F7B8(); // 0059F7B8
void initQuatConstants(); // 0059F7E8
void initTimeouts_0059F878(); // 0059F878
void func_0059F8A4(); // 0059F8A4
void initTimeouts_0059F8DC(); // 0059F8DC
void initCameraMgrStatics(); // 0059F908
void initCollisionConstants(); // 0059F934
void initTimeouts_0059F9B4(); // 0059F9B4
void initStageMgrStatics(); // 0059F9E0
void initTimeouts_0059FA90(); // 0059FA90
void initTimeouts_0059FABC(); // 0059FABC
void initTimeouts_0059FAE8(); // 0059FAE8
void initEnemyAmosStatics(); // 0059FB14
void initEnemyBaseStatics(); // 0059FF94
void initEnemyPawnStatics(); // 005A0014
void initEnemyPopoStatics(); // 005A01F0
void initEnemyRopaStatics(); // 005A04A0
void initEnemyRopeStatics(); // 005A06F4
void initEnemyStalStatics(); // 005A0998
void initEnemyTailStatics(); // 005A0B8C
void initEnemyZoraStatics(); // 005A0D54
void initTimeouts_005A1084(); // 005A1084
void initArrowPaneNames21(); // 005A10B0
void initTimeouts_005A1160(); // 005A1160
void initArrowPaneNames14(); // 005A118C
void initLayoutArchiveMgrStatics(); // 005A123C
void initFogMgrStatics(); // 005A1414
void initModelResourceMgrStatics(); // 005A1448
void initTimeouts_005A14A0(); // 005A14A0
void initMassGrassStatics(); // 005A14CC
void initMassRupeeStatics(); // 005A1924
void initMassShrubStatics(); // 005A19FC

extern s32 cActorId_ObjPouch;
extern s32 cActorId_TagDummy;
extern sead::SafeString sLoadingResourceName;
extern s32 sMassShrubRollSpeed;
extern s32 sMassShrubTurnSpeed;
extern s32 sObjBombLTurnSpeed;
extern s32 sObjFairyCircleSpeedStep;
extern s32 sObjFairyCircleSpeedGoal;
extern sead::SafeString sEnemyGimosAnimNames[6];
extern sead::SafeString sEnemyGimosMaterialAnimNames[2];
extern sead::Vector3f sEnemyAmosSphereOffset;
extern EnemyParam sEnemyAmosParam;
extern EnemyParam sEnemyIceGimosParam;
extern sead::SafeString sLayoutArchiveNames[17];
extern sead::Vector3f sObjArrowShapeSize;
extern sead::Vector3f sObjArrowEnemyShapeSize;
extern sead::SafeString sObjBombLMaterialAnimNames[2];
extern sead::SafeString sObjBombLAnimNames[4];
extern sead::SafeString sObjBombItemNames[32];
extern sead::SafeString sObjFairyItemNames[32];
extern sead::Vector3f sObjFairyAppearOffset;
extern sead::Vector3f sObjFairyFlyAwayVelocity;
extern sead::Vector3f sObjFairyFlyAwayAccel;
extern sead::SafeString sObjHeartItemNames[32];
extern sead::SafeString sObjKokkoArrowPaneNames[4];
extern sead::SafeString sObjMapleArrowPaneNames[4];
extern sead::SafeString sObjMapleAnimNames[4];
extern sead::SafeString sSoundItemNames[32];
