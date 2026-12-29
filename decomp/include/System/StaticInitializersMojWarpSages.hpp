#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class NpcAnimEntry;
class NpcModelInfo;
class NpcParam;

void initMojWarpSagesStatics(); // 005B634C
void initMojWaterExitStatics(); // 005B6438
void initMojWaterFlowStatics(); // 005B6544
void initActorExtraNameStatics(); // 005B665C
void initNpcAttentionStatics(); // 005B6688
void initNpcCommanderStatics(); // 005B6904
void initNpcGameKokkoStatics(); // 005B6BCC
void initNpcGameTowerStatics(); // 005B6E2C
void initNpcHintGhostStatics(); // 005B7054
void initNpcSahasGirlStatics(); // 005B72F4
void initNpcZoraQueenStatics(); // 005B7648
void initObjBoomerangStatics(); // 005B7A1C
void initObjDemonBaseStatics(); // 005B7FAC
void initObjDemonBlueStatics(); // 005B8028
void initObjGrassLiftStatics(); // 005B8100
void initObjJewelMaskStatics(); // 005B828C
void initObjLynelFireStatics(); // 005B83E4
void initRupeeActorIdsStatics(); // 005B84B8
void initObjRupeeGoldStatics(); // 005B8534
void initObjScarecrowStatics(); // 005B860C
void initObjShockWaveStatics(); // 005B8774
void initObjSwordBeamStatics(); // 005B8844
void initPlayerObjectStatics(); // 005B8944
void initTimeouts_005B8ACC(); // 005B8ACC
void initTimeouts_005B8AF8(); // 005B8AF8
void initGameResourceMgrStatics(); // 005B8B24
void initBackgroundThreadMgrStatics(); // 005B8B50
void initTagEnvEffectStatics(); // 005B8B7C
void initTagEventTalkStatics(); // 005B8C58
void initTagItemEventStatics(); // 005B8DB0
void initTimeouts_005B8F14(); // 005B8F14
void initTimeouts_005B8F40(); // 005B8F40
void initTimeouts_005B8F6C(); // 005B8F6C
void initTimeouts_005B8F98(); // 005B8F98
void initTimeouts_005B8FC4(); // 005B8FC4
void initCounterDisplayStatics(); // 005B8FF0
void initHeartIconStatics(); // 005B90D8
void initItemNameStatics(); // 005B921C
void initTimeouts_005B9248(); // 005B9248
void initTimeouts_005B9274(); // 005B9274
void initTimeouts_005B92A0(); // 005B92A0
void initTimeouts_005B92CC(); // 005B92CC
void initDateTimeLimits(); // 005B92F8
void func_005B9330(); // 005B9330
void func_005B9348(); // 005B9348
void func_005B9378(); // 005B9378
void initInitAllocatorStatics(); // 005B93B0
void func_005B93DC(); // 005B93DC
void initBoundingTypeInfo(); // 005B9410
void func_005B9428(); // 005B9428
void initTimeouts_005B943C(); // 005B943C
void initTimeouts_005B9468(); // 005B9468
void initTimeouts_005B9494(); // 005B9494
void initTimeouts_005B94C0(); // 005B94C0
void initTimeouts_005B94EC(); // 005B94EC
void initTimeouts_005B9518(); // 005B9518
void initTimeouts_005B9544(); // 005B9544
void initTimeouts_005B9570(); // 005B9570
void initTimeouts_005B959C(); // 005B959C
void initTimeouts_005B95C8(); // 005B95C8

extern s32 cActorId_MojWaterExit;
extern s32 cActorId_ObjGrassLift;
extern s32 cActorId_ObjGrassLiftDark;
extern s32 cActorId_ObjRupeeGold;
extern s32 cActorId_ObjRupeeSilver;
extern s32 cActorId_ObjScarecrow;
extern s32 cActorId_ObjDemonPurple;
extern s32 cActorId_ObjDemonYellow;
extern s32 cActorId_ObjDemonBlue;
extern s32 cActorId_ObjJewelMask;
extern s32 cActorId_TagEventTalk;
extern s32 cActorId_TagItemEvent;
extern s32 cActorId_TagEnvEffect;
extern s32 cActorId_MojWaterFlow;
extern s32 cActorId_MojWarpSages;
extern s32 cActorId_NpcSahasGirl;
extern s32 cActorId_NpcZoraQueenSmall;
extern s32 cActorId_NpcHintGhost;
extern s32 cActorId_NpcCommander;
extern s32 cActorId_NpcGameKokko;
extern s32 cActorId_NpcGameTower;
extern sead::SafeString sNpcCommanderExtraAnimNames[1];
extern NpcAnimEntry sNpcCommanderAnimTable[6];
extern sead::SafeString sNpcGameKokkoResultLabel;
extern NpcAnimEntry sNpcGameKokkoAnimTable[3];
extern NpcAnimEntry sNpcGameTowerAnimTable[3];
extern sead::SafeString sNpcHintGhostTalkLabel;
extern NpcAnimEntry sNpcHintGhostAnimTable[6];
extern sead::SafeString sNpcSahasGirlSubModelName;
extern NpcAnimEntry sNpcSahasGirlSubModelAnimTable[9];
extern NpcAnimEntry sNpcSahasGirlAnimTable[5];
extern s32 sBoomerangMaxHitAngle;
extern s32 sBoomerangSpinSpeed;
extern s32 sBoomerangSpinSpeedLv2;
extern s32 sBoomerangMaxTurn;
extern s32 sBoomerangLavaEffectAngle;
extern s32 sObjDemonMiniGameAngleX;
extern sead::SafeString sObjJewelMaskMaterialAnimNames[1];
extern u8 sScarecrowHitColor[4];
extern sead::SafeString sRupeeLayoutName;
extern sead::SafeString sMojWaterFlowMaterialAnimNames[2];
extern sead::SafeString sNpcAttentionArrowPaneNames[4];
extern sead::SafeString sNpcCommanderArrowPaneNames[4];
extern NpcParam sNpcCommanderParam;
extern NpcModelInfo sNpcCommanderModelInfo;
extern sead::SafeString sNpcGameKokkoArrowPaneNames[4];
extern NpcParam sNpcGameKokkoParam;
extern sead::SafeString sNpcGameTowerArrowPaneNames[4];
extern NpcParam sNpcGameTowerParam;
extern sead::SafeString sNpcHintGhostArrowPaneNames[4];
extern NpcParam sNpcHintGhostParam;
extern sead::SafeString sNpcSahasGirlArrowPaneNames[4];
extern NpcParam sNpcSahasGirlParam;
extern NpcParam sNpcZoraQueenBigParam;
extern NpcParam sNpcZoraQueenSmallParam;
extern sead::SafeString sObjBoomerangItemNames[32];
extern s32 sDemonActorIds[3];
extern sead::SafeString sObjJewelMaskAnimNames[2];
extern s32 sRupeeActorIds[6];
extern sead::SafeString sObjScarecrowAnimNames[3];
extern sead::Vector3f sScarecrowBirdOffset;
extern sead::SafeString sPlayerObjectArrowPaneNames[4];
extern sead::SafeString sTagEventTalkArrowPaneNames[4];
extern sead::SafeString sRupeeTPaneNames[4];
