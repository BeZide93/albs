#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;

void initObjIceBlockStatics(); // 005AD654
void initObjIceFloorStatics(); // 005AD734
void initObjKeySmallStatics(); // 005AD800
void initObjKinSta10Statics(); // 005AD8CC
void initObjPotMagicStatics(); // 005ADA54
void initObjRentalItemStatics(); // 005ADBCC
void initObjSquirrelStatics(); // 005AE39C
void initObjTriForceStatics(); // 005AE57C
void initObjWirtBeamStatics(); // 005AE684
void initObjZoraFireStatics(); // 005AE758
void initTimeouts_005AE828(); // 005AE828
void initPadMgrStatics(); // 005AE854
void initTimeouts_005AE880(); // 005AE880
void initTimeouts_005AE8AC(); // 005AE8AC
void initTimeouts_005AE8D8(); // 005AE8D8
void initTimeouts_005AE904(); // 005AE904
void initTimeouts_005AE930(); // 005AE930
void initTimeouts_005AE95C(); // 005AE95C
void initCecDaemonLock(); // 005AE988
void func_005AE9C0(); // 005AE9C0
void initCfgInitSession(); // 005AEA1C
void initCfgSession(); // 005AEA30
void initTimeouts_005AEA44(); // 005AEA44
void initTimeouts_005AEA70(); // 005AEA70
void func_005AEA9C(); // 005AEA9C
void initTimeouts_005AEAB8(); // 005AEAB8
void func_005AEAE4(); // 005AEAE4
void initCrc8Table_005AEAF8(); // 005AEAF8
void initPictureTypeInfo(); // 005AEB54
void initTextBoxTypeInfo(); // 005AEB6C
void initTimeouts_005AEB84(); // 005AEB84
void initTimeouts_005AEBB0(); // 005AEBB0
void initHeapMgrStatics(); // 005AEBDC
void initTimeouts_005AECAC(); // 005AECAC
void initTimeouts_005AECD8(); // 005AECD8
void func_005AED04(); // 005AED04
void initSrvSession(); // 005AED18
void initHeapList(); // 005AED2C
void initTimeouts_005AED4C(); // 005AED4C
void initAreaWarpHoleStatics(); // 005AED78
void initAreaWarpTileStatics(); // 005AEE50
void initTimeouts_005AEF24(); // 005AEF24
void initReactionGroupStatics(); // 005AEF50
void initTimeouts_005AEF7C(); // 005AEF7C
void initCollisionShapePolygonStatics(); // 005AEFA8
void initTimeouts_005AF154(); // 005AF154
void initCrossIconsStatics(); // 005AF180
void initTimeouts_005AF24C(); // 005AF24C
void initEnemyCreepeeStatics(); // 005AF278
void initEnemyDegTailStatics(); // 005AF540
void initEnemyEyegoreStatics(); // 005AFA9C
void initEnemyFunguinStatics(); // 005AFE98
void initEnemyHipLoopStatics(); // 005B0154
void initEnemyKodongoStatics(); // 005B0428
void initEnemyKuChaseStatics(); // 005B06D0
void initEnemyOctorokStatics(); // 005B0924
void initEnemyShooterStatics(); // 005B0BF4
void initEnemySoldierStatics(); // 005B1124

extern s32 cActorId_ObjWirtBeam;
extern s32 sEnemyHipLoopMoveTurnMin;
extern s32 sEnemyHipLoopMoveTurnMax;
extern s32 sPaneTypeInfo;
extern EnemyParam sEnemyHipLoopParam;
extern sead::SafeString sObjKinSta10ArrowPaneNames[4];
