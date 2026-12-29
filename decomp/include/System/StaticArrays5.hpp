#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorShapeParam;

// 0x10 bytes, as far as is known
class ActorShapeParam
{
public:
    ActorShapeParam(); // 00118528

    s16 mType; // 0
    u16 unk2; // 2
    sead::Vector3f mSize; // 4
};

void destroyObjBombItemNames(); // 00117F40
void destroySellKimoTAnimNames(); // 00117F5C
void destroyMojSwitchStepModelFileNames(); // 00117F78
void destroyMojBeamosMaterialAnimNames(); // 00117F94
void destroySellKimoTPartsNames(); // 00117FB0
void destroyMojSwitchCandleModelFileNames(); // 00117FCC
void destroySellKimoTShoulderButtonNames(); // 00117FE8
void destroyMojSwitchSunlightModelFileNames(); // 00118004
void destroyNpcBirdLiftArrowPaneNames(); // 00118020
void destroyGameOverTArrowPaneNames(); // 0011803C
void destroySellKimoTTextPaneNames(); // 00118058
void destroyMojCandleFloorModelFileNames(); // 00118074
void destroyNpcBirdLiftAnimNames(); // 00118090
void destroyEnemyLikeLikeModelFileNames(); // 001180AC
void destroyMojCandleFloorHyruleModelFileNames(); // 001180C8
void destroyPauseTArrowPaneNames(); // 001180E4
void destroyMojCandleWallModelFileNames(); // 00118100
void destroyPauseTFirstButtonNames(); // 0011811C
void destroyMojCandleWallDokuroModelFileNames(); // 00118138
void destroyArrowPaneNames12(); // 00118154
void destroyPauseTSecondButtonNames(); // 00118170
void destroyMojCandleWallWindModelFileNames(); // 0011818C
void destroyEnemyBeeItemNames(); // 001181A8
void destroyMojCandleWallWindOutSideModelFileNames(); // 001181C4
void destroyEnemyBeeAnimNames(); // 001181E0
void destroyMojNeedleRollerModelFileNames(); // 001181FC
void destroyEnemyBeeMaterialAnimNames(); // 00118218
void destroyNpcStandardDefaultArrowPaneNames(); // 00118234
void destroyNpcStandardWalkAnimTable(); // 00118250
void destroyMojTreasureBoxLModelFileNames(); // 0011826C
void destroyMojTreasureBoxSModelFileNames(); // 00118288
void destroyMojCrossBoardModelFileNames(); // 001182A4
void destroyMojBoardHookModelFileNames(); // 001182C0
void destroyEnemyRupeeLikeModelFileNames(); // 001182DC
void destroyObjFirePillarModelNames(); // 001182F8
void destroyTagItemEventArrowPaneNames(); // 00118314
void destroyStadiumBArrowPaneNames(); // 00118330
void destroyScreenBArrowPaneNames(); // 0011834C
void destroyMojIcePillarModelFileNames(); // 00118368
void destroyFlatLinkModelPaths(); // 00118384
void destroyMojTombNormalModelFileNames(); // 001183A0
void destroyMojTombBoneAModelFileNames(); // 001183BC
void destroyMojTombStairsModelFileNames(); // 001183D8
void destroyMojFanSModelFileNames(); // 001183F4
void destroyMojFanLModelFileNames(); // 00118410
void destroyMojOutFanSModelFileNames(); // 0011842C
void destroyEnemySandBossAnimNames(); // 00118448
void destroyMojJumpStandAnimNames(); // 00118464
void destroyMojOutFanLModelFileNames(); // 00118480
void destroyEnemySandBossMaterialAnimNames(); // 0011849C
void destroyMojJumpStandMaterialAnimNames(); // 001184B8
void destroyMojWindSModelFileNames(); // 001184D4
void destroyMojWaterFlowModelFileNames(); // 001184F0
void destroyObjMapleModelFileNames(); // 0011850C
void destroyReactionDamageNames(); // 0011854C
void destroyReactionGroupNames(); // 00118568
void destroyReactionWeaponNames(); // 00118584
void destroyEffectFileNames(); // 001185A0
void destroyItemNames10(); // 001185BC

extern sead::SafeString sEnemyLikeLikeModelFileNames[1];
extern sead::SafeString sMojCandleFloorModelFileNames[1];
extern sead::SafeString sMojCandleFloorHyruleModelFileNames[1];
extern sead::SafeString sMojCandleWallModelFileNames[1];
extern sead::SafeString sMojCandleWallDokuroModelFileNames[1];
extern sead::SafeString sMojCandleWallWindModelFileNames[1];
extern sead::SafeString sMojCandleWallWindOutSideModelFileNames[1];
extern sead::SafeString sMojNeedleRollerModelFileNames[1];
extern sead::SafeString sMojTreasureBoxLModelFileNames[1];
extern sead::SafeString sMojTreasureBoxSModelFileNames[1];
extern sead::SafeString sMojCrossBoardModelFileNames[1];
extern sead::SafeString sMojBoardHookModelFileNames[1];
extern sead::SafeString sMojIcePillarModelFileNames[1];
extern sead::SafeString sMojTombNormalModelFileNames[1];
extern sead::SafeString sMojTombBoneAModelFileNames[1];
extern sead::SafeString sMojTombStairsModelFileNames[1];
extern sead::SafeString sMojFanSModelFileNames[1];
extern sead::SafeString sMojFanLModelFileNames[1];
extern sead::SafeString sMojOutFanSModelFileNames[1];
extern sead::SafeString sMojOutFanLModelFileNames[1];
extern sead::SafeString sMojWindSModelFileNames[1];
extern sead::SafeString sMojWaterFlowModelFileNames[1];
extern sead::SafeString sEffectFileNames[1];
extern sead::SafeString sEnemySandBossMaterialAnimNames[1];
extern sead::SafeString sEnemyRupeeLikeModelFileNames[3];
extern sead::SafeString sObjMapleModelFileNames[2];
extern sead::SafeString sReactionDamageNames[11];
extern sead::SafeString sReactionGroupNames[16];
extern sead::SafeString sReactionWeaponNames[19];
extern sead::SafeString sEnemyBeeItemNames[32];
extern sead::SafeString sEnemyBeeAnimNames[2];
extern sead::SafeString sEnemySandBossAnimNames[28];
extern sead::SafeString sItemNames10[32];
extern sead::SafeString sNpcStandardDefaultArrowPaneNames[4];
extern sead::SafeString sNpcBirdLiftAnimNames[14];
extern sead::SafeString sObjFirePillarModelNames[3];
extern sead::SafeString sArrowPaneNames12[4];
extern sead::SafeString sTagItemEventArrowPaneNames[4];
extern sead::SafeString sStadiumBArrowPaneNames[4];
extern sead::SafeString sScreenBArrowPaneNames[4];
extern sead::SafeString sPauseTArrowPaneNames[4];
extern sead::SafeString sPauseTFirstButtonNames[2];
extern sead::SafeString sPauseTSecondButtonNames[2];
