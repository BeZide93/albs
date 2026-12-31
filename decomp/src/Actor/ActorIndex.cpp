#include "Actor/ActorIndex.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorProfileKinds.hpp"
#include "Actor/AreaRockChecker.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/EnemyMediumStates3.hpp"
#include "Actor/Boss/EnemyWirtBody.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjJewelRockBullet.hpp"
#include "Actor/Boss/ObjMediumGanonMagicDark.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/ByamlHeader.hpp"
#include "Actor/ByamlNode.hpp"
#include "Actor/Enemy/BlockedDirections.hpp"
#include "Actor/Enemy/EnemyAmosParts.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyCreepee.hpp"
#include "Actor/Enemy/EnemyCreepeeStates.hpp"
#include "Actor/Enemy/EnemyCrowlyStates.hpp"
#include "Actor/Enemy/EnemyGibdoStates.hpp"
#include "Actor/Enemy/EnemyHinoxBaseStates.hpp"
#include "Actor/Enemy/EnemyHockBockBullet.hpp"
#include "Actor/Enemy/EnemyIronSoldierBase.hpp"
#include "Actor/Enemy/EnemyJellyGiiboParts.hpp"
#include "Actor/Enemy/EnemyKeeseParts.hpp"
#include "Actor/Enemy/EnemyMoldworm.hpp"
#include "Actor/Enemy/EnemyPoe.hpp"
#include "Actor/Enemy/EnemyPoeStates.hpp"
#include "Actor/Enemy/EnemyPopoParts.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemyShadowLinkSweepContact.hpp"
#include "Actor/Enemy/EnemyShooter.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Actor/Enemy/EnemyStalfos.hpp"
#include "Actor/Enemy/EnemyWizrobe.hpp"
#include "Actor/Enemy/EnemyZoraStates2.hpp"
#include "Actor/Enemy/ObjJavelin.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcBardBase.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Npc/NpcGameStadiumBase.hpp"
#include "Actor/Npc/NpcGameTreasureBaseParts.hpp"
#include "Actor/Npc/NpcSahasrahla.hpp"
#include "Actor/Npc/NpcShopManMagicBaseParts.hpp"
#include "Actor/Npc/NpcTreasureHunter.hpp"
#include "Actor/Npc/NpcWoodGirl.hpp"
#include "Actor/Npc/NpcZelda.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassGrassUnit.hpp"
#include "Actor/Object/MassPot.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassTree.hpp"
#include "Actor/Object/MojDoorWallHideBaseParts.hpp"
#include "Actor/Object/MojFanBase.hpp"
#include "Actor/Object/MojHeart.hpp"
#include "Actor/Object/MojLavaUp.hpp"
#include "Actor/Object/MojPushPull.hpp"
#include "Actor/Object/MojRaft.hpp"
#include "Actor/Object/MojSignboard.hpp"
#include "Actor/Object/MojTileTornado.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjBombL.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjFireBall.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjFlatLightArrow.hpp"
#include "Actor/Object/ObjGoroIwa.hpp"
#include "Actor/Object/ObjGtEvSwordB.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjLittleBird.hpp"
#include "Actor/Object/ObjMeganeLava.hpp"
#include "Actor/Object/ObjOmugaiShell.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Actor/Object/ObjRentalItem.hpp"
#include "Actor/Object/ObjScarecrow.hpp"
#include "Actor/Object/ObjStopGoroNeedle.hpp"
#include "Actor/Object/WallBreakBase.hpp"
#include "Actor/Object/WaterModelBase.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Actor/TagCameraFocus.hpp"
#include "Actor/TagDoorOpenCloseChecker.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/TagSageRoomCameraMgrTriForce.hpp"
#include "Event/BellEventStates.hpp"
#include "Event/GameOverEvent.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Event/TalkFlowPlayerParts.hpp"
#include "Field/MapFieldParts.hpp"
#include "Library/FileBase.hpp"
#include "Library/ThreadSync.hpp"
#include "Minigame/MiniGameRSObj.hpp"
#include "Minigame/MiniGameRSPot.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmTracks.hpp"
#include "System/Byaml.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "Types.hpp"

extern u16 sActorMapIds[569];
extern s32 data_0070C980;
extern s32 sActorIds[569];

s32 getActorIdFromIndex(s32 index)
{
    if ((data_0070C980 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070C980) != 0) {
        sActorIds[0] = cActorId_MapLoruleCastle;
        sActorIds[1] = cActorId_NpcGameStadium;
        sActorIds[2] = cActorId_EnemyBee;
        sActorIds[3] = cActorId_EnemyMedium;
        sActorIds[4] = cActorId_EnemyIronSoldier;
        sActorIds[5] = cActorId_ObjScarecrow;
        sActorIds[6] = cActorId_NpcMountaineer;
        sActorIds[7] = cActorId_EnemySalamander;
        sActorIds[8] = cActorId_NpcSahasGirl;
        sActorIds[9] = cActorId_ObjRupeeSilver;
        sActorIds[10] = cActorId_AreaLoad;
        sActorIds[11] = cActorId_EnemyLynel;
        sActorIds[12] = cActorId_TagSwitchTimer;
        sActorIds[13] = cActorId_MojCloud;
        sActorIds[14] = cActorId_AreaFirstSave;
        sActorIds[15] = cActorId_MojLiftJumpStandCave;
        sActorIds[16] = cActorId_EnemyKuChase;
        sActorIds[17] = cActorId_MassTreeApple;
        sActorIds[18] = cActorId_MojDoorKey;
        sActorIds[19] = cActorId_MojTileTornado;
        sActorIds[20] = cActorId_MojWallBreakBigL;
        sActorIds[21] = cActorId_AreaDropAppleTree;
        sActorIds[22] = cActorId_NpcClimber;
        sActorIds[23] = cActorId_MojDoorHyruleGate;
        sActorIds[24] = cActorId_MojWallBreakBigM;
        sActorIds[25] = cActorId_NpcShopManStallkeeper;
        sActorIds[26] = cActorId_NpcShopManMagic;
        sActorIds[27] = cActorId_NpcCustomer;
        sActorIds[28] = cActorId_ObjGtEvHintGlasses;
        sActorIds[29] = cActorId_MojSwitchTileEastSquare;
        sActorIds[30] = cActorId_MojSwitchColor;
        sActorIds[31] = cActorId_ObjGtEvSwordA;
        sActorIds[32] = cActorId_AreaSwitchSphere;
        sActorIds[33] = cActorId_NpcItemHusband;
        sActorIds[34] = cActorId_ObjBombIce;
        sActorIds[35] = cActorId_MojSwitchTongue;
        sActorIds[36] = cActorId_MojFanL;
        sActorIds[37] = cActorId_ObjGtEvSwordB;
        sActorIds[38] = cActorId_MojSunlight;
        sActorIds[39] = cActorId_EnemyMediumGanon;
        sActorIds[40] = cActorId_NpcBardFluteUra;
        sActorIds[41] = cActorId_NpcDungeonGoal;
        sActorIds[42] = cActorId_NpcShopManMagicUra;
        sActorIds[43] = cActorId_EnemyDegTail;
        sActorIds[44] = cActorId_MojBarrier;
        sActorIds[45] = cActorId_NpcZeldaDemo;
        sActorIds[46] = cActorId_EnemyIceHinox;
        sActorIds[47] = cActorId_ObjKinSta10;
        sActorIds[48] = cActorId_ObjMagicBottle;
        sActorIds[49] = cActorId_AreaWarpTile;
        sActorIds[50] = cActorId_MojQuicksand;
        sActorIds[51] = cActorId_MassYukaPeraDark;
        sActorIds[52] = cActorId_MojRaft;
        sActorIds[53] = cActorId_ObjMediumGanonMagicDark;
        sActorIds[54] = cActorId_TagSageRoomCameraMgr;
        sActorIds[55] = cActorId_AreaGroundColor;
        sActorIds[56] = cActorId_ObjBombL;
        sActorIds[57] = cActorId_EnemyTarosBlue;
        sActorIds[58] = cActorId_EnemySoldierGreenSpear;
        sActorIds[59] = cActorId_MojSwitchWater;
        sActorIds[60] = cActorId_MojDoorChurch;
        sActorIds[61] = cActorId_MojDoorChurchS;
        sActorIds[62] = cActorId_EnemyZazakkuRed;
        sActorIds[63] = cActorId_MojCandleWallWind;
        sActorIds[64] = cActorId_TagCameraVsGanon;
        sActorIds[65] = cActorId_EnemyWirtBody;
        sActorIds[66] = cActorId_MojSwitchTileHagureOctagon;
        sActorIds[67] = cActorId_TagDisableWallIn;
        sActorIds[68] = cActorId_EnemyGooze;
        sActorIds[69] = cActorId_MojWaterModel1;
        sActorIds[70] = cActorId_EnemyEyegore;
        sActorIds[71] = cActorId_EnemyKatabari;
        sActorIds[72] = cActorId_EnemyBubble;
        sActorIds[73] = cActorId_MojDoorBossGanon;
        sActorIds[74] = cActorId_ObjRentalItem;
        sActorIds[75] = cActorId_MojFanS;
        sActorIds[76] = cActorId_TagTowerCamera;
        sActorIds[77] = cActorId_AreaEventTalkTutorial;
        sActorIds[78] = cActorId_EnemyFireMoldworm;
        sActorIds[79] = cActorId_NpcBirdLift;
        sActorIds[80] = cActorId_NpcKakarikoBoy;
        sActorIds[81] = cActorId_MojWaterModel2;
        sActorIds[82] = cActorId_NpcAttention1;
        sActorIds[83] = cActorId_EnemyBombZako;
        sActorIds[84] = cActorId_AreaDisableWallIn;
        sActorIds[85] = cActorId_ObjPictureSahasPupil;
        sActorIds[86] = cActorId_MojJewelRockCandle;
        sActorIds[87] = cActorId_MojWaterModel3;
        sActorIds[88] = cActorId_NpcAttention2;
        sActorIds[89] = cActorId_EnemyBubbleRope;
        sActorIds[90] = cActorId_ObjBombS;
        sActorIds[91] = cActorId_EnemyOmugai;
        sActorIds[92] = cActorId_MojWaterModel4;
        sActorIds[93] = cActorId_NpcAttention3;
        sActorIds[94] = cActorId_MojFloorBreakWater;
        sActorIds[95] = cActorId_MojWaterModel5;
        sActorIds[96] = cActorId_AreaWarpHole;
        sActorIds[97] = cActorId_NpcKakarikoGirl;
        sActorIds[98] = cActorId_MojHeartPiece;
        sActorIds[99] = cActorId_MojWaterModel6;
        sActorIds[100] = cActorId_MojSwitchSunlight;
        sActorIds[101] = cActorId_EnemyRedPopo;
        sActorIds[102] = cActorId_MassFire;
        sActorIds[103] = cActorId_AreaFixedCamera;
        sActorIds[104] = cActorId_MojWaterModel7;
        sActorIds[105] = cActorId_EnemySoldierGreat;
        sActorIds[106] = cActorId_NpcSahasrahla;
        sActorIds[107] = cActorId_MojWaterModel8;
        sActorIds[108] = cActorId_NpcMaple;
        sActorIds[109] = cActorId_AreaNoCalcWallNrm;
        sActorIds[110] = cActorId_MojFloorBreakGanon;
        sActorIds[111] = cActorId_MapVRSky;
        sActorIds[112] = cActorId_MojDoorGanon;
        sActorIds[113] = cActorId_NpcWoodcutter;
        sActorIds[114] = cActorId_ObjGtEvBottleEmpty;
        sActorIds[115] = cActorId_MojDoorWallHideDokuro;
        sActorIds[116] = cActorId_NpcFairyBigRupee;
        sActorIds[117] = cActorId_MassShrubLight;
        sActorIds[118] = cActorId_EnemyTainon;
        sActorIds[119] = cActorId_MojFloorBreakDark;
        sActorIds[120] = cActorId_MassYukaPeraWind;
        sActorIds[121] = cActorId_NpcMobManUra;
        sActorIds[122] = cActorId_TagSwitchPause;
        sActorIds[123] = cActorId_ObjGoroIron;
        sActorIds[124] = cActorId_ObjDisplayFairy;
        sActorIds[125] = cActorId_ObjWinder;
        sActorIds[126] = cActorId_NpcWoodGirl;
        sActorIds[127] = cActorId_NpcDungeonStart;
        sActorIds[128] = cActorId_NpcTreasureHunterLight;
        sActorIds[129] = cActorId_EnemyBigIceGimos;
        sActorIds[130] = cActorId_MapFloatFloor;
        sActorIds[131] = cActorId_MojBossSand;
        sActorIds[132] = cActorId_EnemyHipLoop;
        sActorIds[133] = cActorId_MojCubeBreak;
        sActorIds[134] = cActorId_NpcKinSta;
        sActorIds[135] = cActorId_MojWallBreakFieldDark;
        sActorIds[136] = cActorId_ObjKokko;
        sActorIds[137] = cActorId_MojCandleWall;
        sActorIds[138] = cActorId_MassLawnDark;
        sActorIds[139] = cActorId_MojColiseumAudience;
        sActorIds[140] = cActorId_MapField;
        sActorIds[141] = cActorId_MojLoruleBarrier;
        sActorIds[142] = cActorId_MassTreeD;
        sActorIds[143] = cActorId_MojCandleWallWindOutSide;
        sActorIds[144] = cActorId_TagActivateOnEventChecker;
        sActorIds[145] = cActorId_EnemyDegTail2;
        sActorIds[146] = cActorId_ObjPictureInpa;
        sActorIds[147] = cActorId_MojSoliderPaint;
        sActorIds[148] = cActorId_EnemyCreepee;
        sActorIds[149] = cActorId_EnemyKu;
        sActorIds[150] = cActorId_MojWaterFlow;
        sActorIds[151] = cActorId_MassTileIce;
        sActorIds[152] = cActorId_MojLiftJumpStandL;
        sActorIds[153] = cActorId_AreaDropFairyTree;
        sActorIds[154] = cActorId_ObjCrystalBall;
        sActorIds[155] = cActorId_ObjMaple;
        sActorIds[156] = cActorId_EnemyShooterGreat;
        sActorIds[157] = cActorId_MojCandleWallDokuro;
        sActorIds[158] = cActorId_MassTreeDarkYellow;
        sActorIds[159] = cActorId_MassTreeStump;
        sActorIds[160] = cActorId_MojPushPullStatue;
        sActorIds[161] = cActorId_MojDoorBoss;
        sActorIds[162] = cActorId_NpcInpa;
        sActorIds[163] = cActorId_NpcHilda;
        sActorIds[164] = cActorId_MassPotLight;
        sActorIds[165] = cActorId_ObjPotShop;
        sActorIds[166] = cActorId_MojSwitchTileSandOctagon;
        sActorIds[167] = cActorId_TagCameraTrail;
        sActorIds[168] = cActorId_TagSoundPlayer;
        sActorIds[169] = cActorId_MojSeesaw;
        sActorIds[170] = cActorId_MojGuruGuruBar;
        sActorIds[171] = cActorId_MojWallBreakFieldLight;
        sActorIds[172] = cActorId_EnemyPeace;
        sActorIds[173] = cActorId_ObjHonekko;
        sActorIds[174] = cActorId_MojQuicksandBoss;
        sActorIds[175] = cActorId_AreaCameraOffset;
        sActorIds[176] = cActorId_ObjStopGoroNeedle;
        sActorIds[177] = cActorId_NpcDanpei;
        sActorIds[178] = cActorId_MassBlockColorWidthRed;
        sActorIds[179] = cActorId_NpcBlacksmithWifeUra;
        sActorIds[180] = cActorId_MassGrassHole;
        sActorIds[181] = cActorId_NpcDanpeiUra;
        sActorIds[182] = cActorId_NpcFollower;
        sActorIds[183] = cActorId_MojWallBreakCave;
        sActorIds[184] = cActorId_EnemyZazakku;
        sActorIds[185] = cActorId_EnemyHinox;
        sActorIds[186] = cActorId_ObjPictureZoraQueen;
        sActorIds[187] = cActorId_TagCameraAdjuster;
        sActorIds[188] = cActorId_NpcGameKokko;
        sActorIds[189] = cActorId_MojMokuzou;
        sActorIds[190] = cActorId_ObjFruitEscape;
        sActorIds[191] = cActorId_EnemyMoriblinSword;
        sActorIds[192] = cActorId_NpcTreasureHunterDark;
        sActorIds[193] = cActorId_MojDoorSwitchWind;
        sActorIds[194] = cActorId_ObjPictureSahasPupilWarp;
        sActorIds[195] = cActorId_NpcCommanderUra;
        sActorIds[196] = cActorId_AreaThunder;
        sActorIds[197] = cActorId_NpcGameRaceGoal;
        sActorIds[198] = cActorId_EnemyBuzzBlob;
        sActorIds[199] = cActorId_MapSurfaceFixed;
        sActorIds[200] = cActorId_ObjKinSta;
        sActorIds[201] = cActorId_NpcScholar;
        sActorIds[202] = cActorId_MojWaterExit;
        sActorIds[203] = cActorId_ObjPendant;
        sActorIds[204] = cActorId_MojRupeePaint;
        sActorIds[205] = cActorId_EnemyLeever;
        sActorIds[206] = cActorId_EnemySlarok;
        sActorIds[207] = cActorId_EnemyCrowly;
        sActorIds[208] = cActorId_MojSwitchTileDokuroOctagon;
        sActorIds[209] = cActorId_MojCandleFloor;
        sActorIds[210] = cActorId_TagRupeeAppear;
        sActorIds[211] = cActorId_TagCameraOffset;
        sActorIds[212] = cActorId_MojStatueHint;
        sActorIds[213] = cActorId_ObjMeganeLava;
        sActorIds[214] = cActorId_NpcShopManItemLakeUra;
        sActorIds[215] = cActorId_TagOverwriteRestart;
        sActorIds[216] = cActorId_NpcGameTreasure;
        sActorIds[217] = cActorId_MojLiftIce;
        sActorIds[218] = cActorId_MojHyruleSoliderPaint;
        sActorIds[219] = cActorId_MojPushPullLowralStatue;
        sActorIds[220] = cActorId_MassHammerStopDark;
        sActorIds[221] = cActorId_ObjKeySmall;
        sActorIds[222] = cActorId_MiniGameRSPot;
        sActorIds[223] = cActorId_EnemyFallMaster;
        sActorIds[224] = cActorId_AreaDropRandom3Tree;
        sActorIds[225] = cActorId_EnemyGraveyardPoe;
        sActorIds[226] = cActorId_ObjPotMagicS;
        sActorIds[227] = cActorId_AreaDropBombTree;
        sActorIds[228] = cActorId_AreaEventTalk;
        sActorIds[229] = cActorId_MojWallBreakBigGanon;
        sActorIds[230] = cActorId_MojBeamos;
        sActorIds[231] = cActorId_MojSignboardStone;
        sActorIds[232] = cActorId_MojWallBreakDark;
        sActorIds[233] = cActorId_ObjTurtleWall;
        sActorIds[234] = cActorId_MojTombStairs;
        sActorIds[235] = cActorId_NpcMediumGanon;
        sActorIds[236] = cActorId_NpcFairyBig;
        sActorIds[237] = cActorId_NpcGameTreasureUra;
        sActorIds[238] = cActorId_MojPebbleDark;
        sActorIds[239] = cActorId_EnemyHyu;
        sActorIds[240] = cActorId_ObjLittleBird;
        sActorIds[241] = cActorId_MojDoorWallHideCastle;
        sActorIds[242] = cActorId_NpcZoraQueenSmall;
        sActorIds[243] = cActorId_MojWaterMoveStatue;
        sActorIds[244] = cActorId_NpcMilkBarMasterUra;
        sActorIds[245] = cActorId_AreaDropRandom2Tree;
        sActorIds[246] = cActorId_MojDiary;
        sActorIds[247] = cActorId_MojWallBreakO33A;
        sActorIds[248] = cActorId_TagCrossLavaGenerator;
        sActorIds[249] = cActorId_AreaSimpleTalk;
        sActorIds[250] = cActorId_EnemyIronSoldierFire;
        sActorIds[251] = cActorId_EnemyHover;
        sActorIds[252] = cActorId_MojTreasureBoxL;
        sActorIds[253] = cActorId_AreaChangeScene;
        sActorIds[254] = cActorId_EnemyTektight;
        sActorIds[255] = cActorId_MojWallBreakO33B;
        sActorIds[256] = cActorId_NpcTreasureHunterGrave;
        sActorIds[257] = cActorId_EnemyOctorok;
        sActorIds[258] = cActorId_ObjGtEvBottleMessage;
        sActorIds[259] = cActorId_MojBoardFall;
        sActorIds[260] = cActorId_MojTelephone;
        sActorIds[261] = cActorId_ObjPotMagic;
        sActorIds[262] = cActorId_MapSurfaceFloor;
        sActorIds[263] = cActorId_ObjPictureBlacksmithBoy;
        sActorIds[264] = cActorId_MojDoorHyrule;
        sActorIds[265] = cActorId_NpcMiddleMan;
        sActorIds[266] = cActorId_EnemyMoriblinSpear;
        sActorIds[267] = cActorId_NpcZoraQueenBig;
        sActorIds[268] = cActorId_MojBeltConveyor;
        sActorIds[269] = cActorId_ObjDemonYellow;
        sActorIds[270] = cActorId_MojWallBreakHouseDark;
        sActorIds[271] = cActorId_AreaDropOnSwitch;
        sActorIds[272] = cActorId_MojDoorSwitchEast;
        sActorIds[273] = cActorId_MapFloatAlways;
        sActorIds[274] = cActorId_EnemyPawn;
        sActorIds[275] = cActorId_MojHeartPaint;
        sActorIds[276] = cActorId_EnemyPopo;
        sActorIds[277] = cActorId_ObjDemonBlue;
        sActorIds[278] = cActorId_MassFloorBg;
        sActorIds[279] = cActorId_NpcShopManItemLake;
        sActorIds[280] = cActorId_EnemyNuranuru;
        sActorIds[281] = cActorId_MojTreasureBoxS;
        sActorIds[282] = cActorId_EnemyLightGhini;
        sActorIds[283] = cActorId_MojIceCube;
        sActorIds[284] = cActorId_MojFloorBreakDokuro;
        sActorIds[285] = cActorId_EnemyHinoxCharge;
        sActorIds[286] = cActorId_ObjTriForceBrave;
        sActorIds[287] = cActorId_NpcSoldier;
        sActorIds[288] = cActorId_EnemyMoldworm;
        sActorIds[289] = cActorId_EnemyGueldMan;
        sActorIds[290] = cActorId_NpcMiddleManUra;
        sActorIds[291] = cActorId_NpcShopManGoldenBee;
        sActorIds[292] = cActorId_NpcGameStadiumGirl;
        sActorIds[293] = cActorId_ObjEyeBall;
        sActorIds[294] = cActorId_MojCrossBoard;
        sActorIds[295] = cActorId_MojCurtain;
        sActorIds[296] = cActorId_TagCaveBombEntrance;
        sActorIds[297] = cActorId_EnemyWizrobeFire;
        sActorIds[298] = cActorId_ObjMedusa;
        sActorIds[299] = cActorId_MiniGameRSMgr;
        sActorIds[300] = cActorId_MassBlockColorRed;
        sActorIds[301] = cActorId_EnemyHockBock;
        sActorIds[302] = cActorId_EnemyStalfos;
        sActorIds[303] = cActorId_EnemyGapura;
        sActorIds[304] = cActorId_ObjStoneBeauty;
        sActorIds[305] = cActorId_TagHolocaustChecker;
        sActorIds[306] = cActorId_EnemyJewelRock;
        sActorIds[307] = cActorId_ObjJewelMask;
        sActorIds[308] = cActorId_EnemyTail;
        sActorIds[309] = cActorId_NpcKokkoBig;
        sActorIds[310] = cActorId_AreaSwitchCheck;
        sActorIds[311] = cActorId_MojTombBoneA;
        sActorIds[312] = cActorId_ObjEventStoneBeauty;
        sActorIds[313] = cActorId_MapVRHera;
        sActorIds[314] = cActorId_NpcLakeMan;
        sActorIds[315] = cActorId_EnemyKodongo;
        sActorIds[316] = cActorId_NpcGameGiriGiri;
        sActorIds[317] = cActorId_MojWindowSunlight;
        sActorIds[318] = cActorId_ObjPicturePriestGirl;
        sActorIds[319] = cActorId_MojBossSandThrough;
        sActorIds[320] = cActorId_MojQuicksandFall;
        sActorIds[321] = cActorId_MojVolcanicRock;
        sActorIds[322] = cActorId_EnemyForestPoe;
        sActorIds[323] = cActorId_EnemyAmos;
        sActorIds[324] = cActorId_EnemyGeeze;
        sActorIds[325] = cActorId_EnemyLikeLike;
        sActorIds[326] = cActorId_NpcBridgeManUra;
        sActorIds[327] = cActorId_NpcTurtleMother;
        sActorIds[328] = cActorId_EnemyHagureBoss;
        sActorIds[329] = cActorId_MassPotSkull;
        sActorIds[330] = cActorId_MojSagesPlaceStep;
        sActorIds[331] = cActorId_NpcMobwoman;
        sActorIds[332] = cActorId_NpcBlacksmithWife;
        sActorIds[333] = cActorId_NpcShopManItem;
        sActorIds[334] = cActorId_MojQuicksandFlow;
        sActorIds[335] = cActorId_ObjBowOfLight;
        sActorIds[336] = cActorId_ObjFairy;
        sActorIds[338] = cActorId_MassIceBlock;
        sActorIds[339] = cActorId_AreaRockChecker;
        sActorIds[340] = cActorId_MassTreeDarkRed;
        sActorIds[341] = cActorId_EnemyKuLand;
        sActorIds[342] = cActorId_NpcMaskMan;
        sActorIds[343] = cActorId_NpcDressWoman;
        sActorIds[344] = cActorId_MojOutFanL;
        sActorIds[345] = cActorId_ObjPictureMountaineer;
        sActorIds[346] = cActorId_MojTrialModel;
        sActorIds[347] = cActorId_MapSurfaceRoom;
        sActorIds[348] = cActorId_ObjHeart;
        sActorIds[349] = cActorId_NpcGameGiriGiriUra;
        sActorIds[350] = cActorId_MojSwitchStep;
        sActorIds[351] = cActorId_MapFloatRoom;
        sActorIds[352] = cActorId_NpcGameOctorok;
        sActorIds[353] = cActorId_MapVRSimple;
        sActorIds[354] = cActorId_ObjSquirrel;
        sActorIds[355] = cActorId_MassRockL;
        sActorIds[356] = cActorId_NpcOldLadyUra;
        sActorIds[357] = cActorId_MassRock;
        sActorIds[358] = cActorId_MojBlockBound;
        sActorIds[359] = cActorId_TagLightFocus;
        sActorIds[360] = cActorId_EnemyGoo;
        sActorIds[361] = cActorId_EnemyWizrobeIce;
        sActorIds[362] = cActorId_EnemyDeviland;
        sActorIds[363] = cActorId_MojSwitchTileGanonOctagon;
        sActorIds[364] = cActorId_EnemyRedEyegore;
        sActorIds[365] = cActorId_ObjFirePillar;
        sActorIds[366] = cActorId_AreaSwitchCylinder;
        sActorIds[367] = cActorId_AreaEventTalkMSGetAfter;
        sActorIds[368] = cActorId_NpcDwarfUra;
        sActorIds[369] = cActorId_AreaDropKinStaTree;
        sActorIds[370] = cActorId_NpcCommander;
        sActorIds[371] = cActorId_MojLightHole;
        sActorIds[372] = cActorId_MassYukaByunSand;
        sActorIds[373] = cActorId_EnemyZora;
        sActorIds[374] = cActorId_ObjVolcanicBomb;
        sActorIds[375] = cActorId_MojOutFanS;
        sActorIds[376] = cActorId_MojIcePillar;
        sActorIds[377] = cActorId_MassBlockColorWidthBlue;
        sActorIds[378] = cActorId_NpcBridgeMan;
        sActorIds[379] = cActorId_MojDoorSwitch;
        sActorIds[380] = cActorId_MojFloorBreakHera;
        sActorIds[381] = cActorId_AreaPlayerStateCheck;
        sActorIds[382] = cActorId_MojWallBreakHagure;
        sActorIds[383] = cActorId_ObjKokkoMiniGame;
        sActorIds[384] = cActorId_MassRockLDark;
        sActorIds[385] = cActorId_MojWindL;
        sActorIds[386] = cActorId_NpcBlacksmith;
        sActorIds[387] = cActorId_EnemyRupeeLike;
        sActorIds[388] = cActorId_NpcZelda;
        sActorIds[389] = cActorId_ObjPictureZelda;
        sActorIds[390] = cActorId_EnemyDeadRock;
        sActorIds[391] = cActorId_MojSwitchTileEastOctagon;
        sActorIds[392] = cActorId_TagSwitchSoundPlayer;
        sActorIds[393] = cActorId_NpcCustomerUra;
        sActorIds[394] = cActorId_584;
        sActorIds[395] = cActorId_AreaFixedAngleCamera;
        sActorIds[396] = cActorId_EnemyBlackShueyes;
        sActorIds[397] = cActorId_EnemyClione;
        sActorIds[398] = cActorId_EnemySoldierDagger;
        sActorIds[399] = cActorId_EnemyBlueEyegore;
        sActorIds[400] = cActorId_EnemyKnuckleMaster;
        sActorIds[401] = cActorId_MassYukaByunGanon;
        sActorIds[402] = cActorId_MojNeedleRoller;
        sActorIds[403] = cActorId_EnemyKeese;
        sActorIds[404] = cActorId_MojArrowWall;
        sActorIds[405] = cActorId_EnemyPamet;
        sActorIds[406] = cActorId_NpcMobman;
        sActorIds[407] = cActorId_TagHolocaustOnEventChecker;
        sActorIds[408] = cActorId_NpcShopManRental;
        sActorIds[409] = cActorId_EnemySandBossChild;
        sActorIds[410] = cActorId_NpcMobWomanUra;
        sActorIds[411] = cActorId_EnemyIceGimos;
        sActorIds[412] = cActorId_EnemyFireGimos;
        sActorIds[413] = cActorId_MojWindS;
        sActorIds[414] = cActorId_MassPillarUpL;
        sActorIds[415] = cActorId_TagCameraAddDistance;
        sActorIds[416] = cActorId_MojLavaUp;
        sActorIds[417] = cActorId_NpcBardUra;
        sActorIds[418] = cActorId_ObjDisplayBee;
        sActorIds[419] = cActorId_EnemyShooterArrow;
        sActorIds[420] = cActorId_EnemySoldierBomb;
        sActorIds[422] = cActorId_MassTreeSmall;
        sActorIds[423] = cActorId_ObjGoroNeedle;
        sActorIds[424] = cActorId_ObjTurtleBullied;
        sActorIds[425] = cActorId_MojDoorHyruleSmall;
        sActorIds[426] = cActorId_AreaChangeClip;
        sActorIds[427] = cActorId_EnemySoldierGreen;
        sActorIds[428] = cActorId_ObjRupeeGold;
        sActorIds[429] = cActorId_NpcGameRaceStart;
        sActorIds[430] = cActorId_MojSignboardRental;
        sActorIds[431] = cActorId_AreaDropRupeeTree;
        sActorIds[432] = cActorId_TagMiniGameTowerGoal;
        sActorIds[433] = cActorId_NpcZoraAttendant;
        sActorIds[434] = cActorId_NpcGuardMan;
        sActorIds[435] = cActorId_MapFixed;
        sActorIds[436] = cActorId_EnemyGibdo;
        sActorIds[437] = cActorId_NpcDwarf;
        sActorIds[438] = cActorId_AreaCameraAddDistance;
        sActorIds[439] = cActorId_MojCaveZoraSpring;
        sActorIds[440] = cActorId_MojLargeRaft;
        sActorIds[441] = cActorId_MapDungeon;
        sActorIds[442] = cActorId_EnemyMoriblinShooterSpear;
        sActorIds[443] = cActorId_NpcShopManKinSta;
        sActorIds[444] = cActorId_TagActivateChecker;
        sActorIds[445] = cActorId_ObjFruitStop;
        sActorIds[446] = cActorId_AreaBellReject;
        sActorIds[447] = cActorId_MojCandleFloorHyrule;
        sActorIds[448] = cActorId_MojWallBreakO37;
        sActorIds[449] = cActorId_MojDoorSwitchGanon;
        sActorIds[450] = cActorId_ObjHeartShop;
        sActorIds[451] = cActorId_MassTreeLightYellow;
        sActorIds[452] = cActorId_MojJumpStandL;
        sActorIds[453] = cActorId_EnemyIronBall;
        sActorIds[454] = cActorId_EnemySoldierRedSpear;
        sActorIds[455] = cActorId_ObjDemonPurple;
        sActorIds[456] = cActorId_TagMiniGameTowerStart;
        sActorIds[457] = cActorId_EnemyShooterSpear;
        sActorIds[458] = cActorId_NpcThief;
        sActorIds[459] = cActorId_NpcBugBoy;
        sActorIds[460] = cActorId_ObjTurtleTurn;
        sActorIds[461] = cActorId_ObjMapleBroom;
        sActorIds[462] = cActorId_MojWarpSages;
        sActorIds[463] = cActorId_TagEventTalk;
        sActorIds[464] = cActorId_MassHammerStopLight;
        sActorIds[465] = cActorId_NpcHinox;
        sActorIds[466] = cActorId_NpcPriestGirl;
        sActorIds[467] = cActorId_AreaSwitchCube;
        sActorIds[468] = cActorId_NpcShopManItemUra;
        sActorIds[469] = cActorId_MojTelephoneDark;
        sActorIds[470] = cActorId_MojSwitchPull;
        sActorIds[471] = cActorId_MojTrapFloat;
        sActorIds[472] = cActorId_NpcMiddleLadyUra;
        sActorIds[473] = cActorId_EnemyRopa;
        sActorIds[474] = cActorId_MojTombNormal;
        sActorIds[475] = cActorId_TagItemEvent;
        sActorIds[476] = cActorId_TagCaveSparkle;
        sActorIds[477] = cActorId_MojBoardHook;
        sActorIds[478] = cActorId_EnemySandBoss;
        sActorIds[479] = cActorId_MojDoorHouse;
        sActorIds[480] = cActorId_MassRockSDark;
        sActorIds[481] = cActorId_AreaDropRandom1Tree;
        sActorIds[482] = cActorId_ObjCrystal;
        sActorIds[483] = cActorId_MassPillarUp;
        sActorIds[484] = cActorId_NpcShopManBomb;
        sActorIds[485] = cActorId_MojDoorHolocaust;
        sActorIds[486] = cActorId_MojJumpStandS;
        sActorIds[487] = cActorId_MapBlock;
        sActorIds[488] = cActorId_MassGrassDark;
        sActorIds[489] = cActorId_NpcMaskWoman;
        sActorIds[490] = cActorId_ObjGoroIwa;
        sActorIds[491] = cActorId_EnemyTendol;
        sActorIds[492] = cActorId_EnemyRope;
        sActorIds[493] = cActorId_MojEyeStand;
        sActorIds[494] = cActorId_MassRupee;
        sActorIds[495] = cActorId_EnemyCoppi;
        sActorIds[496] = cActorId_EnemyIceBubble;
        sActorIds[497] = cActorId_MojSignboard;
        sActorIds[498] = cActorId_ObjGtEvShield;
        sActorIds[499] = cActorId_MojPebbleLight;
        sActorIds[500] = cActorId_MojQuicksandF3S;
        sActorIds[501] = cActorId_EnemyGiibo;
        sActorIds[502] = cActorId_TagCameraFocusEnemy;
        sActorIds[503] = cActorId_NpcMaskPriest;
        sActorIds[504] = cActorId_AreaEventTalkEpilogue;
        sActorIds[505] = cActorId_NpcPriest;
        sActorIds[506] = cActorId_MassTreeStumpD;
        sActorIds[507] = cActorId_MassGrass;
        sActorIds[508] = cActorId_NpcGameTower;
        sActorIds[509] = cActorId_TagDoorOpenCloseChecker;
        sActorIds[510] = cActorId_ObjPouch;
        sActorIds[511] = cActorId_EnemyGhini;
        sActorIds[512] = cActorId_NpcOldLady;
        sActorIds[513] = cActorId_EnemyTainonFake;
        sActorIds[514] = cActorId_MojQuicksandF3W;
        sActorIds[515] = cActorId_EnemyIceCreepee;
        sActorIds[516] = cActorId_EnemySoldierBlue;
        sActorIds[517] = cActorId_MassLawnLight;
        sActorIds[518] = cActorId_TagEnvEffect;
        sActorIds[519] = cActorId_NpcThiefGirlMask;
        sActorIds[520] = cActorId_TagKyameronGenerator;
        sActorIds[521] = cActorId_NpcMedium;
        sActorIds[522] = cActorId_MojDoorWallHideWater;
        sActorIds[523] = cActorId_EnemyTogegoma;
        sActorIds[524] = cActorId_MojWallBreakGateDark;
        sActorIds[525] = cActorId_ObjTainonWall;
        sActorIds[526] = cActorId_NpcHintGhost;
        sActorIds[527] = cActorId_NpcFortuneGirl;
        sActorIds[528] = cActorId_EnemyKyune;
        sActorIds[529] = cActorId_EnemyFunguin;
        sActorIds[530] = cActorId_NpcCrossOldMan;
        sActorIds[531] = cActorId_EnemyShadowLink;
        sActorIds[532] = cActorId_NpcPriestUra;
        sActorIds[533] = cActorId_NpcMilkBarMaster;
        sActorIds[534] = cActorId_MassYukaByunHera;
        sActorIds[535] = cActorId_MapSagesPlace;
        sActorIds[536] = cActorId_MojCaveZoraPillar;
        sActorIds[537] = cActorId_MojRentalHouse;
        sActorIds[538] = cActorId_MojDoorOre;
        sActorIds[539] = cActorId_ObjTriForce;
        sActorIds[540] = cActorId_NpcBard;
        sActorIds[541] = cActorId_MassTree;
        sActorIds[542] = cActorId_TagCameraFocus;
        sActorIds[543] = cActorId_MojHeartContainer;
        sActorIds[544] = cActorId_NpcBlacksmithUra;
        sActorIds[545] = cActorId_AreaDropBeeTree;
        sActorIds[546] = cActorId_NpcShopManFortuneUra;
        sActorIds[547] = cActorId_EnemyUraTail;
        sActorIds[548] = cActorId_EnemyGigabari;
        sActorIds[549] = cActorId_MojSwitchCandle;
        sActorIds[550] = cActorId_EnemyUraWirtBody;
        sActorIds[551] = cActorId_EnemyTarosRed;
        sActorIds[552] = cActorId_AreaEventTalkCollectSandRod;
        sActorIds[553] = cActorId_NpcBardLute;
        sActorIds[554] = cActorId_NpcShadowLink;
        sActorIds[555] = cActorId_EnemyGimos;
        sActorIds[556] = cActorId_EnemyIronSoldierSilver;
        sActorIds[557] = cActorId_MassBlockColorBlue;
        sActorIds[558] = cActorId_NpcGossipMan;
        sActorIds[559] = cActorId_EnemyBari;
        sActorIds[560] = cActorId_TagRupeeFountain;
        sActorIds[561] = cActorId_ObjPictureMaple;
        sActorIds[562] = cActorId_MojSwitchHit;
        sActorIds[563] = cActorId_MojBarrierIbara;
        sActorIds[564] = cActorId_EnemyStal;
        sActorIds[565] = cActorId_NpcMiddleLady;
        sActorIds[566] = cActorId_TagDummy;
        sActorIds[567] = cActorId_EnemyChasupa;
        sActorIds[568] = cActorId_NpcGhostGanon;
    }
    return sActorIds[index];
}

// The place in the table of all actors that belongs to an object's ID in a map file; -1 if there is none.
s32 getActorIndexFromMapId(s32 mapId)
{
    s32 index;
    if (sActorMapIds[0] != mapId) {
        s32 i = 1;
        for (;;) {
            u16* entry = &sActorMapIds[i];
            if (*entry == mapId) {
                index = (s16)i;
                return index;
            }
            if (entry[1] == mapId) break;
            i += 2;
            if (i > 0x238) return -1;
        }
        return (s16)(i + 1);
    }
    index = 0;
    return index;
}

ByamlIter::ByamlIter(void* data)
{
    mRoot = (ByamlHeader*)data;
    mNode = NULL;
    if (data) {
        if (!isValidByaml((ByamlHeader*)data)) {
            mRoot = NULL;
            mNode = NULL;
            return;
        }
        ByamlHeader* root = mRoot;
        u32 rootOffset = root->mRootOffset;
        if ((s32)rootOffset != 0) mNode = (ByamlNode*)((u8*)root + rootOffset);
    }
}

ByamlIter::ByamlIter()
{
    mRoot = NULL;
    mNode = NULL;
}

s32 nn::fs::FileStream::trySetPosition(s32 a1, s32 positionLow, s32 positionHigh, s32 origin)
{
    return mFileBase.trySetPosition(origin, positionLow, positionHigh, origin);
}

s32 nn::fs::FileStream::tryWrite(s32* outSize, void* buffer, s32 size, bool isFlushed)
{
    return mFileBase.tryWrite(outSize, buffer, size, isFlushed);
}

nn::fs::FileStream::~FileStream()
{
    s32 file = mFileBase.mFile;
    if ((file & ~1) != 0) {
        if ((file & 1) != 0) nndbgPanic();
        nn::fs::closeFile((void*)(mFileBase.mFile & ~1));
        mFileBase.mFile = 0;
    }
}
