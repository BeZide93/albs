#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class NpcParam;

void initNpcGameStadiumStatics(); // 005C59A0
void initNpcMountaineerStatics(); // 005C5D5C
void initArrowPaneNames20(); // 005C61D4
void initNpcShopManBombStatics(); // 005C6284
void initObjCreepeeBombStatics(); // 005C6538
void initObjCrystalBallStatics(); // 005C66E0
void initObjDemonPurpleStatics(); // 005C6854
void initObjDemonYellowStatics(); // 005C692C
void initObjIceFloatingStatics(); // 005C6A04
void initObjMagicBottleStatics(); // 005C6AD8
void initObjOctorokRockStatics(); // 005C6BA8
void initObjOmugaiShellStatics(); // 005C6D50
void initObjRupeeSilverStatics(); // 005C6E9C
void initPlayerModelStatics(); // 005C6F74
void initPlayerAnimStatics(); // 005C723C
void initPlayerAnimInfoStatics(); // 005C7318
void initPlayerStateBowStatics(); // 005C8788
void initArrowPaneNames45(); // 005C8824
void initPlayerStateMgrStatics(); // 005C88D4
void initTimeouts_005CA16C(); // 005CA16C
void initTimeouts_005CA198(); // 005CA198
void initBgmMgrStatics(); // 005CA1C4
void initTimeouts_005CA1F0(); // 005CA1F0
void initTimeouts_005CA21C(); // 005CA21C
void initTimeouts_005CA248(); // 005CA248
void initTimeouts_005CA274(); // 005CA274
void initTimeouts_005CA2A0(); // 005CA2A0
void initTimeouts_005CA2CC(); // 005CA2CC
void initTimeouts_005CA2F8(); // 005CA2F8
void initTagCameraFocusStatics(); // 005CA324
void initTagCameraTrailStatics(); // 005CA3FC
void initTagCaveSparkleStatics(); // 005CA4DC
void initTagRupeeAppearStatics(); // 005CA5B8
void initTagSoundPlayerStatics(); // 005CA694
void initTagSwitchPauseStatics(); // 005CA770
void initTagSwitchTimerStatics(); // 005CA84C
void initTagTowerCameraStatics(); // 005CA92C

extern s32 cActorId_ObjIceFloating;
extern s32 cActorId_ObjSlarokRock;
extern s32 sOctorokRockRollSpeed;
extern s32 sHeadTurnMax;
extern NpcParam sNpcGameStadiumParam;
extern NpcParam sNpcGameStadiumGirlParam;
extern sead::SafeString sNpcShopManBombArrowPaneNames[4];
extern sead::Vector3f sCreepeeBombMoveOffset;
extern sead::Vector3f sOctorokRockMoveOffset;
extern sead::SafeString sArrowPaneNames45[4];
extern sead::SafeString sPlayerStateMgrArrowPaneNames[4];
