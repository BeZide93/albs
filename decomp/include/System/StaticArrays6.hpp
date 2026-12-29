#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00118648;
struct S_00118658;

// 0x8 bytes, as far as is known
struct S_00118648
{
    S_00118648(); // 00118648

    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00118658
{
    s32 unk0; // 0
    s32 unk4; // 4
};

void destroyLayoutUserDataNames(); // 001185D8
void destroyLightNames(); // 001185F4
void destroyExtraNames(); // 00118610
void destroyActionInfos(); // 0011862C
void func_00118658(S_00118658* a0); // 00118658
void destroyMojWaterModel1ModelFileNames(); // 00118668
void destroyMojWaterModel2ModelFileNames(); // 00118684
void destroyEnemyMoldwormModelNames(); // 001186A0
void destroyMojWaterModel3ModelFileNames(); // 001186BC
void destroyEnemyMoldwormAnimNames(); // 001186D8
void destroyMojWaterModel4ModelFileNames(); // 001186F4
void destroyEnemyMoldwormDamageAnimNames(); // 00118710
void destroyMojWaterModel5ModelFileNames(); // 0011872C
void destroyArrowPaneNames13(); // 00118748
void destroyMojWaterModel6ModelFileNames(); // 00118764
void destroyEnemyPoeArrowPaneNames(); // 00118780
void destroyMojWaterModel7ModelFileNames(); // 0011879C
void destroyEnemyPoeAnimNames(); // 001187B8
void destroyMojWaterModel8ModelFileNames(); // 001187D4
void destroyMojQuicksandModelFileNames(); // 001187F0
void destroyMojQuicksandFallModelFileNames(); // 0011880C
void destroyEnemyHagureHeadModelFileNames(); // 00118828
void destroyArrowPaneNames14(); // 00118844
void destroyAreaMapArrowArrowPaneNames(); // 00118860
void destroyMojQuicksandFlowModelFileNames(); // 0011887C
void destroyEnemyStalfosAnimNames(); // 00118898
void destroyMojQuicksandF3SModelFileNames(); // 001188B4
void destroyMojQuicksandF3WModelFileNames(); // 001188D0
void destroyNpcStandardArrowPaneNames(); // 001188EC
void destroyMojQuicksandBossModelFileNames(); // 00118908
void destroyNpcPriestAnimTable(); // 00118924
void destroyMojBossSandModelFileNames(); // 00118940
void destroyNpcOldLadyAnimTable(); // 0011895C
void destroyMojBossSandThroughModelFileNames(); // 00118978
void destroyItemNames11(); // 00118994
void destroyNpcBugBoyAnimTable(); // 001189B0
void destroyObjKinStaArrowPaneNames(); // 001189CC
void destroyArrowPaneNames15(); // 001189E8
void destroyMojJumpStandSModelFileNames(); // 00118A04
void destroyNpcBlacksmithUraAnimTable(); // 00118A20
void destroyObjKinStaAnimNames(); // 00118A3C
void destroyMojJumpStandLModelFileNames(); // 00118A58
void destroyNpcBlacksmithWifeAnimTable(); // 00118A74
void destroyObjKinStaMaterialAnimNames(); // 00118A90
void destroyMojLiftJumpStandLModelFileNames(); // 00118AAC
void destroyNpcLakeManAnimTable(); // 00118AC8
void destroyObjKinStaWaterAnimNames(); // 00118AE4
void destroyMojLiftJumpStandCaveModelFileNames(); // 00118B00
void destroyNpcMobWomanUraAnimTable(); // 00118B1C
void destroyObjKinStaWaterMaterialAnimNames(); // 00118B38
void destroyArrowPaneNames16(); // 00118B54
void destroyEnemyHagureShieldModelFileNames(); // 00118B70
void destroyArrowPaneNames17(); // 00118B8C
void destroyAreaMapArrowInAnimNames(); // 00118BA8
void destroyMojLiftIceModelFileNames(); // 00118BC4
void destroyEnemyIronSoldierAnimNames(); // 00118BE0
void destroyNpcDwarfAnimTable(); // 00118BFC
void destroyMojVolcanicRockModelFileNames(); // 00118C18
void destroyEnemyIronSoldierModelNames(); // 00118C34

extern sead::SafeString sEnemyHagureHeadModelFileNames[1];
extern sead::SafeString sMojWaterModel1ModelFileNames[1];
extern sead::SafeString sMojWaterModel2ModelFileNames[1];
extern sead::SafeString sMojWaterModel3ModelFileNames[1];
extern sead::SafeString sMojWaterModel4ModelFileNames[1];
extern sead::SafeString sMojWaterModel5ModelFileNames[1];
extern sead::SafeString sMojWaterModel6ModelFileNames[1];
extern sead::SafeString sMojWaterModel7ModelFileNames[1];
extern sead::SafeString sMojWaterModel8ModelFileNames[1];
extern sead::SafeString sMojQuicksandModelFileNames[1];
extern sead::SafeString sMojQuicksandFallModelFileNames[1];
extern sead::SafeString sMojQuicksandFlowModelFileNames[1];
extern sead::SafeString sMojQuicksandF3SModelFileNames[1];
extern sead::SafeString sMojQuicksandF3WModelFileNames[1];
extern sead::SafeString sMojQuicksandBossModelFileNames[1];
extern sead::SafeString sMojBossSandModelFileNames[1];
extern sead::SafeString sMojBossSandThroughModelFileNames[1];
extern sead::SafeString sMojJumpStandSModelFileNames[1];
extern sead::SafeString sEnemyMoldwormDamageAnimNames[1];
extern sead::SafeString sEnemyMoldwormModelNames[4];
extern sead::SafeString sArrowPaneNames17[4];
extern sead::SafeString sArrowPaneNames14[4];
extern sead::SafeString sLayoutUserDataNames[3];
extern sead::SafeString sObjKinStaArrowPaneNames[4];
extern sead::SafeString sArrowPaneNames13[4];
