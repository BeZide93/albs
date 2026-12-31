#pragma once

#include "System/SafeString.hpp"

class NpcAnimEntry;

void destroyEnemyGigabariModelFileNames(); // 0011B3D0
void destroyEnemyPopoModelFileNames(); // 0011B3EC
void destroyEnemyRedPopoModelFileNames(); // 0011B408
void destroyEnemyBubbleModelFileNames(); // 0011B424
void destroyEnemyIceBubbleModelFileNames(); // 0011B440
void destroyEnemyGibdoModelFileNames(); // 0011B45C
void destroyEnemySandBossModelFileNames(); // 0011B478
void destroyEnemySandBossChildModelFileNames(); // 0011B494
void destroyObjRockModelFileNames(); // 0011B4B0
void destroyArrowPaneNames29(); // 0011B4CC
void destroyEnemyMediumModelFileNames(); // 0011B4E8
void destroyEnemyMediumGanonModelFileNames(); // 0011B504
void destroyObjMediumGanonTridentModelFileNames(); // 0011B520
void destroyEnemyZoraModelFileNames(); // 0011B53C
void destroyEnemyZazakkuModelFileNames(); // 0011B558
void destroyEnemyZazakkuRedModelFileNames(); // 0011B574
void destroyEnemyOctorokModelFileNames(); // 0011B590
void destroyEnemySlarokModelFileNames(); // 0011B5AC
void destroyFieldMapArrowPaneNames(); // 0011B5C8
void destroyEnemyDevilandModelFileNames(); // 0011B5E4
void destroyEnemyGraveyardPoeModelFileNames(); // 0011B600
void destroyObjRockLModelFileNames(); // 0011B61C
void destroyMiniGameRSObjArrowPaneNames(); // 0011B638
void destroyEnemyForestPoeModelFileNames(); // 0011B654
void destroyEnemyHyuModelFileNames(); // 0011B670
void destroyEnemyGhiniModelFileNames(); // 0011B68C
void destroyEnemyLightGhiniModelFileNames(); // 0011B6A8
void destroyEnemyWirtBodyModelFileNames(); // 0011B6C4
void destroyEnemyWirtShieldModelFileNames(); // 0011B6E0
void destroyEnemyUraWirtBodyModelFileNames(); // 0011B6FC
void destroyEnemyUraWirtShieldModelFileNames(); // 0011B718
void destroyEnemyPeaceModelFileNames(); // 0011B734
void destroyEnemyGooModelFileNames(); // 0011B750
void destroyObjRockSDarkModelFileNames(); // 0011B76C
void destroyNpcGhostGanonArrowPaneNames(); // 0011B788
void destroyNpcInpaArrowPaneNames(); // 0011B7A4
void destroyNpcMobwomanArrowPaneNames(); // 0011B7C0
void destroyNpcPriestGirlArrowPaneNames(); // 0011B7DC
void destroyEnemyCoppiModelFileNames(); // 0011B7F8
void destroyEnemyHipLoopModelFileNames(); // 0011B814
void destroyEnemyKodongoModelFileNames(); // 0011B830
void destroyEnemyJewelRockModelFileNames(); // 0011B84C
void destroyEnemyDeguRockModelFileNames(); // 0011B868
void destroyEnemyBeeModelFileNames(); // 0011B884
void destroyEnemyHinoxModelFileNames(); // 0011B8A0
void destroyEnemyIceHinoxModelFileNames(); // 0011B8BC
void destroyEnemyClioneModelFileNames(); // 0011B8D8
void destroyEnemyCreepeeModelFileNames(); // 0011B8F4
void destroyObjRockLDarkModelFileNames(); // 0011B910
void destroyNpcGhostGanonAnimTable(); // 0011B92C
void destroyNpcInpaAnimTable(); // 0011B948
void destroyNpcMobwomanAnimTable(); // 0011B964
void destroyNpcPriestGirlAnimTable(); // 0011B980
void destroyEnemyIceCreepeeModelFileNames(); // 0011B99C
void destroyEnemyTendolModelFileNames(); // 0011B9B8
void destroyEnemyHoverModelFileNames(); // 0011B9D4
void destroyEnemyMoldwormModelFileNames(); // 0011B9F0
void destroyEnemyFireMoldwormModelFileNames(); // 0011BA0C
void destroyEnemyHockBockModelFileNames(); // 0011BA28
void destroyEnemyIronSoldierModelFileNames(); // 0011BA44

extern sead::SafeString sObjRockLModelFileNames[1];
extern sead::SafeString sObjRockSDarkModelFileNames[1];
extern sead::SafeString sObjRockLDarkModelFileNames[1];
extern sead::SafeString sObjMediumGanonTridentModelFileNames[1];
extern sead::SafeString sEnemyZoraModelFileNames[1];
extern sead::SafeString sEnemyZazakkuModelFileNames[1];
extern sead::SafeString sEnemyZazakkuRedModelFileNames[1];
extern sead::SafeString sEnemyGraveyardPoeModelFileNames[1];
extern sead::SafeString sEnemyForestPoeModelFileNames[1];
extern sead::SafeString sEnemyHyuModelFileNames[1];
extern sead::SafeString sEnemyGhiniModelFileNames[1];
extern sead::SafeString sEnemyLightGhiniModelFileNames[1];
extern sead::SafeString sEnemyWirtShieldModelFileNames[1];
extern sead::SafeString sEnemyUraWirtShieldModelFileNames[1];
extern sead::SafeString sEnemyPeaceModelFileNames[1];
extern sead::SafeString sEnemyGooModelFileNames[1];
extern sead::SafeString sEnemyCoppiModelFileNames[1];
extern sead::SafeString sEnemyHipLoopModelFileNames[1];
extern sead::SafeString sEnemyKodongoModelFileNames[1];
extern sead::SafeString sEnemyBeeModelFileNames[1];
extern sead::SafeString sEnemyCreepeeModelFileNames[1];
extern sead::SafeString sEnemyIceCreepeeModelFileNames[1];
extern sead::SafeString sEnemyTendolModelFileNames[1];
extern sead::SafeString sEnemyHoverModelFileNames[1];
extern sead::SafeString sEnemyMoldwormModelFileNames[1];
extern sead::SafeString sEnemyFireMoldwormModelFileNames[1];
extern sead::SafeString sEnemyHockBockModelFileNames[1];
extern sead::SafeString sEnemyIronSoldierModelFileNames[1];
extern NpcAnimEntry sNpcGhostGanonAnimTable[4];
extern NpcAnimEntry sNpcInpaAnimTable[4];
extern NpcAnimEntry sNpcMobwomanAnimTable[6];
extern NpcAnimEntry sNpcPriestGirlAnimTable[4];
extern sead::SafeString sEnemyMediumGanonModelFileNames[5];
extern sead::SafeString sEnemyOctorokModelFileNames[2];
extern sead::SafeString sEnemySlarokModelFileNames[2];
extern sead::SafeString sEnemyDevilandModelFileNames[2];
extern sead::SafeString sEnemyWirtBodyModelFileNames[2];
extern sead::SafeString sEnemyUraWirtBodyModelFileNames[2];
extern sead::SafeString sEnemyJewelRockModelFileNames[3];
extern sead::SafeString sEnemyDeguRockModelFileNames[2];
extern sead::SafeString sEnemyHinoxModelFileNames[2];
extern sead::SafeString sEnemyIceHinoxModelFileNames[2];
extern sead::SafeString sEnemyClioneModelFileNames[2];
extern sead::SafeString sMiniGameRSObjArrowPaneNames[4];
extern sead::SafeString sNpcGhostGanonArrowPaneNames[4];
extern sead::SafeString sNpcInpaArrowPaneNames[4];
extern sead::SafeString sNpcMobwomanArrowPaneNames[4];
extern sead::SafeString sNpcPriestGirlArrowPaneNames[4];
extern sead::SafeString sFieldMapArrowPaneNames[4];
