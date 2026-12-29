#include "System/StaticInitializersMojDoorBossGanon.hpp"

#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorFactories3.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/ActorFactories6.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Boss/ObjMediumThunder.hpp"
#include "Actor/Npc/NpcBardBase.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFairyBigRupee.hpp"
#include "Actor/Npc/NpcGameStadiumBase.hpp"
#include "Actor/Npc/NpcMilkBarMasterBase.hpp"
#include "Actor/Npc/NpcSahasrahla.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Npc/NpcShopManKinStaStates.hpp"
#include "Actor/Npc/NpcShopManRental.hpp"
#include "Actor/Npc/NpcShopManRentalStates.hpp"
#include "Actor/Object/MojLoruleBarrier.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Object/ObjLittleBird.hpp"
#include "Actor/Object/ObjRentalItem.hpp"
#include "Actor/Object/ObjTriForceBrave.hpp"
#include "Actor/Object/ObjTurtleBullied.hpp"
#include "Actor/Player/PlayerStateMove.hpp"
#include "Actor/TagDoorOpenCloseChecker.hpp"
#include "Actor/TagRupeeFountain.hpp"
#include "Camera/TagSageRoomCameraMgrTriForce.hpp"
#include "Event/GameOverEvent.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Event/TalkFlowPlayerParts.hpp"
#include "Layout/HomeButtonIcon.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/AssertEvent.hpp"
#include "Library/GxCommands.hpp"
#include "Library/GxLow.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Math/Angle.hpp"
#include "Menu/CollectContents.hpp"
#include "Menu/CollectMenu.hpp"
#include "Menu/CollectTutorialParts.hpp"
#include "Menu/DungeonMapFloorButton.hpp"
#include "Menu/DungeonMapFloorLight.hpp"
#include "Menu/MaskKinstaButton.hpp"
#include "Menu/SRCJudgeParts.hpp"
#include "Menu/SRCRecordListParts.hpp"
#include "Menu/SRCRecordTextSearcher.hpp"
#include "Menu/WarpButtonParts.hpp"
#include "Menu/WarpChoicesParts.hpp"
#include "Minigame/ShadowLinkBattleParts.hpp"
#include "Scene/TitleTriforceParts.hpp"
#include "Sound/BgmTracks.hpp"
#include "Sound/EventBgm.hpp"
#include "Sound/EventSoundCommandsBgm.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays15.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays17.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticArrays20.hpp"
#include "System/StaticArrays3.hpp"
#include "System/StaticArrays7.hpp"
#include "System/StaticArrays9.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern s32 cActorId_ObjEnemyFireBall;
extern s32 cActorId_ObjMedusaBall;
extern s32 cActorId_ObjWizFireBall;
extern s32 cActorId_ObjWizIceBall;
extern u8 data_006F54EC[];
extern TimeoutConstants sMojDoorBossGanonTimeouts;
extern TimeoutConstants sMojDoorHolocaustTimeouts;
extern TimeoutConstants sMojLoruleBarrierTimeouts;
extern TimeoutConstants sFlowPlayerTimeouts;
extern TimeoutConstants sArrowPaneNames40Timeouts;
extern TimeoutConstants sNpcFairyBigRupeeTimeouts;
extern u8 data_0070DCDC[];
extern u8 data_0070DCE8[];
extern u8 data_0070DCF4[];
extern TimeoutConstants sNpcMilkBarMasterTimeouts;
extern u8 data_0070E4F4[];
extern u8 data_0070E500[];
extern TimeoutConstants sNpcShopManKinStaTimeouts;
extern u8 data_0070EC44[];
extern u8 data_0070EC50[];
extern u8 data_0070EC5C[];
extern u8 data_0070EC68[];
extern u8 data_0070EC74[];
extern u8 data_0070EC80[];
extern TimeoutConstants sNpcShopManRentalTimeouts;
extern sead::SafeString sRentalAfterGameOverLabel;
extern u8 data_0070ED24[];
extern u8 data_0070ED30[];
extern u8 data_0070ED3C[];
extern u8 data_0070ED48[];
extern u8 data_0070ED54[];
extern u8 data_0070ED60[];
extern u8 data_0070ED6C[];
extern u8 data_0070ED78[];
extern u8 data_0070ED84[];
extern u8 data_0070ED90[];
extern u8 data_0070ED9C[];
extern TimeoutConstants sNpcZoraAttendantTimeouts;
extern u8 data_0070F21C[];
extern u8 data_0070F228[];
extern u8 data_0070F234[];
extern u8 data_0070F240[];
extern u8 data_0070F24C[];
extern u8 data_0070F258[];
extern TimeoutConstants sObjEnemyFireBallTimeouts;
extern TimeoutConstants sObjMediumSummonsTimeouts;
extern TimeoutConstants sObjMediumThunderTimeouts;
extern TimeoutConstants sTitleTriforceTimeouts;
extern TimeoutConstants sObjTriForceBraveTimeouts;
extern TimeoutConstants sObjTurtleBulliedTimeouts;
extern TimeoutConstants sPlayerInputTimeouts;
extern s32 data_00711D58;
extern TimeoutConstants sPlayerStateSwordTimeouts;
extern TimeoutConstants sGameAudioPlayerTimeouts;
extern TimeoutConstants sGameAudioRendererTimeouts;
extern TimeoutConstants sTimeouts_00711F30;
extern const char* sBgmFieldLightFirst;
extern const char* sBgmZoraSpring;
extern const char* sBgmEventDanger;
extern const char* sBgmEventRento;
extern const char* sBgmEventTriforce;
extern const char* sBgmEventMedium;
extern const char* sBgmEscape;
extern const char* sFanfareTriforce;
extern TimeoutConstants sEventSoundCommandsTimeouts;
extern TimeoutConstants sTimeouts_007121A0;
extern TimeoutConstants sTimeouts_007123C0;
extern s32 data_007124A0;
extern s32 data_007124A4;
extern TimeoutConstants sTagCameraVsGanonTimeouts;
extern TimeoutConstants sTagDisableWallInTimeouts;
extern TimeoutConstants sTagRupeeFountainTimeouts;
extern TimeoutConstants sCapFaderUraOmoteTimeouts;
extern TimeoutConstants sTimeouts_00712EF8;
extern TimeoutConstants sTimeouts_00713210;
extern TimeoutConstants sTimeouts_007132F0;
extern TimeoutConstants sDungeonMapTimeouts;
extern TimeoutConstants sItemMenuTimeouts;
extern TimeoutConstants sCollectMenuTimeouts;
extern TimeoutConstants sCollectTutorialTimeouts;
extern TimeoutConstants sSRCJudgeTimeouts;
extern TimeoutConstants sTimeouts_00713890;
extern TimeoutConstants sTimeouts_007138A0;
extern TimeoutConstants sTimeouts_007138B0;
extern TimeoutConstants sTimeouts_007138D0;
extern TimeoutConstants sHomeButtonIconTimeouts;
extern TimeoutConstants sTimeouts_00713BA8;
extern TimeoutConstants sMaskKinstaButtonTimeouts;
extern TimeoutConstants sWarpChoicesTimeouts;
extern TimeoutConstants sTimeouts_00714500;
extern TimeoutConstants sSRCRecordPanelTimeouts;
extern f32 data_007146B8;
extern TimeoutConstants sDirectionVectorsTimeouts;
extern TimeoutConstants sTimeouts_007147B0;
extern TimeoutConstants sTimeouts_007147C0;
extern TimeoutConstants sTimeouts_007147D0;
extern TimeoutConstants sTimeouts_00714B18;
extern TimeoutConstants sAssertConfigTimeouts;
extern s32 data_00715930;
extern TimeoutConstants sGxlowTimeouts;
extern TimeoutConstants sRegexLexerTimeouts;
extern TimeoutConstants sTimeouts_00716570;
extern u8 data_007256F4[];
extern TimeoutConstants sTimeouts_00725700;
extern TimeoutConstants sTimeouts_00725710;
extern ActionSlotNames sMojDoorBossGanonActionSlotNames;
extern u8 data_00753844[];
extern ActorProfile sMojDoorBossGanonProfile;
extern u8 data_00753AA8[];
extern u8 data_00753AB0[];
extern u8 data_00753AB8[];
extern u8 data_00753AC0[];
extern ActionSlotNames sMojDoorHolocaustActionSlotNames;
extern u8 data_0075470C[];
extern ActorProfile sMojDoorHolocaustProfile;
extern u8 data_00754970[];
extern u8 data_00754980[];
extern ActionSlotNames sMojLoruleBarrierActionSlotNames;
extern u8 data_0075A16C[];
extern ActorProfile sMojLoruleBarrierProfile;
extern u8 data_0075A3D0[];
extern u8 data_0075A3D8[];
extern u8 data_0075A3E0[];
extern u8 data_0075A3F0[];
extern u8 data_0076F078[];
extern u8 data_0076F080[];
extern u8 data_0076F088[];
extern u8 data_0076F0D8[];
extern u8 data_0076F0E0[];
extern u8 data_0076F0E8[];
extern ActionSlotNames sNpcFairyBigRupeeActionSlotNames;
extern u8 data_00771FB0[];
extern ActorProfile sNpcFairyBigRupeeProfile;
extern u8 data_00772214[];
extern u8 data_0077221C[];
extern u8 data_00772224[];
extern u8 data_00772234[];
extern ActionSlotNames sNpcMilkBarMasterActionSlotNames;
extern u8 data_007762A8[];
extern ActorProfile sNpcMilkBarMasterProfile;
extern ActionSlotNames sNpcMilkBarMasterUraActionSlotNames;
extern u8 data_00776510[];
extern ActorProfile sNpcMilkBarMasterUraProfile;
extern u8 data_00776774[];
extern u8 data_0077677C[];
extern u8 data_00776784[];
extern ActionSlotNames sNpcShopManKinStaActionSlotNames;
extern u8 data_0077E4BC[];
extern ActorProfile sNpcShopManKinStaProfile;
extern u8 data_0077E720[];
extern u8 data_0077E728[];
extern u8 data_0077E730[];
extern ActionSlotNames sNpcShopManRentalActionSlotNames;
extern u8 data_0077ECAC[];
extern ActorProfile sNpcShopManRentalProfile;
extern u8 data_0077EF10[];
extern u8 data_0077EF18[];
extern u8 data_0077EF20[];
extern u8 data_0077EF58[];
extern ActionSlotNames sNpcZoraAttendantActionSlotNames;
extern u8 data_0078155C[];
extern ActorProfile sNpcZoraAttendantProfile;
extern u8 data_007817C0[];
extern u8 data_007817C8[];
extern u8 data_007817D0[];
extern ActionSlotNames sObjEnemyFireBallActionSlotNames;
extern u8 data_00784EA8[];
extern ActorProfile sObjEnemyFireBallProfile;
extern ActionSlotNames sObjMedusaBallActionSlotNames;
extern u8 data_00785110[];
extern ActorProfile sObjMedusaBallProfile;
extern ActionSlotNames sObjWizFireBallActionSlotNames;
extern u8 data_00785378[];
extern ActorProfile sObjWizFireBallProfile;
extern ActionSlotNames sObjWizIceBallActionSlotNames;
extern u8 data_007855E0[];
extern ActorProfile sObjWizIceBallProfile;
extern ActionSlotNames sObjMediumSummonsActionSlotNames;
extern u8 data_0078C4A0[];
extern ActorProfile sObjMediumSummonsProfile;
extern u8 data_0078C704[];
extern u8 data_0078C70C[];
extern u8 data_0078C714[];
extern u8 data_0078C71C[];
extern u8 data_0078C724[];
extern u8 data_0078C72C[];
extern u8 data_0078C734[];
extern u8 data_0078C73C[];
extern u8 data_0078C744[];
extern ActionSlotNames sObjMediumThunderActionSlotNames;
extern u8 data_0078C758[];
extern ActorProfile sObjMediumThunderProfile;
extern ActionSlotNames sObjTriForceBraveActionSlotNames;
extern u8 data_00794BC4[];
extern ActorProfile sObjTriForceBraveProfile;
extern u8 data_00794E28[];
extern u8 data_00794E30[];
extern u8 data_00794E38[];
extern u8 data_00794E48[];
extern u8 data_00794E50[];
extern ActionSlotNames sObjTurtleBulliedActionSlotNames;
extern u8 data_00794E70[];
extern ActorProfile sObjTurtleBulliedProfile;
extern u8 data_007950D4[];
extern u8 data_007950DC[];
extern u8 data_007950E4[];
extern u8 data_007950F4[];
extern u8 data_007950FC[];
extern u8 data_00795104[];
extern u8 data_0079510C[];
extern u8 data_00795114[];
extern u8 data_0079511C[];
extern ActionSlotNames sTagCameraVsGanonActionSlotNames;
extern u8 data_00797B78[];
extern ActorProfile sTagCameraVsGanonProfile;
extern ActionSlotNames sTagDisableWallInActionSlotNames;
extern u8 data_00798518[];
extern ActorProfile sTagDisableWallInProfile;
extern ActionSlotNames sTagRupeeFountainActionSlotNames;
extern u8 data_0079A734[];
extern ActorProfile sTagRupeeFountainProfile;
extern u8 data_0079A998[];
extern u8 data_0079A9A0[];
extern u8 data_0079A9A8[];
extern u8 data_0079A9B0[];
extern u8 data_0079BC68[];
extern u8 data_0079BC70[];
extern u8 data_0079BC78[];
extern u8 data_0079BC94[];
extern u8 data_0079BC9C[];
extern u8 data_0079BCA4[];
extern u8 data_0079BCB4[];
extern u8 data_0079BCBC[];
extern u8 data_0079BCC4[];
extern u8 data_0079BCCC[];
extern u8 data_0079BCD4[];
extern u8 data_0079BCDC[];
extern u8 data_0079BCE4[];
extern u8 data_0079BCEC[];
extern u8 data_0079BCF4[];
extern u8 data_0079BCFC[];
extern u8 data_0079BD04[];
extern u8 data_0079BD0C[];
extern u8 data_0079BD14[];
extern u8 data_0079BD1C[];
extern u8 data_0079BD24[];
extern u8 data_0079BD2C[];
extern u8 data_0079BD34[];
extern u8 data_0079BD3C[];
extern u8 data_0079BD44[];
extern u8 data_0079BD4C[];
extern u8 data_0079BD54[];
extern u8 data_0079BD5C[];
extern u8 data_0079BD64[];
extern u8 data_0079BD6C[];
extern u8 data_0079BD74[];
extern u8 data_0079C11C[];
extern u8 data_0079C124[];
extern u8 data_0079C134[];
extern u8 data_0079C13C[];
extern u8 data_0079C864[];
extern u8 data_0079C86C[];
extern u8 data_0079C874[];
extern u8 data_0079C944[];
extern u8 data_0079C94C[];
extern u8 data_0079C954[];
extern u8 data_0079C95C[];
extern sead::AssertEvent sAssertEvent;
extern sead::ListImpl* data_0079DB98;
extern s32 data_007A0438;

void initMojDoorBossGanonStatics()
{
    sMojDoorBossGanonTimeouts.mInfiniteLow = -1;
    sMojDoorBossGanonTimeouts.mInfiniteHigh = -1;
    sMojDoorBossGanonTimeouts.mZeroLow = 0;
    sMojDoorBossGanonTimeouts.mZeroHigh = 0;
    new ((void*)sMojDoorBossGanonAnimNames) sead::SafeString("open");
    new ((void*)sMojDoorBossGanonMaterialAnimNames) sead::SafeString("key_A");
    new ((void*)data_00753AA8) sead::SafeString("key_B");
    new ((void*)data_00753AB0) sead::SafeString("key_C");
    new ((void*)data_00753AB8) sead::SafeString("key_D");
    new ((void*)data_00753AC0) sead::SafeString("open");
    sMojDoorBossGanonActionSlotNames.mPtrNum = 0;
    sMojDoorBossGanonActionSlotNames.mPtrNumMax = 5;
    sMojDoorBossGanonActionSlotNames.mPtrs = (void**)data_00753844;
    new ((void*)&sMojDoorBossGanonProfile) ActorProfile((s32)&createMojDoorBossGanon, cActorId_MojDoorBossGanon, "MojDoorBossGanon", (sead::PtrArrayImpl*)&sMojDoorBossGanonActionSlotNames, "\203\215\203\105\203\211\203\213\217\351\221\345\224\340" /* ロウラル城大扉 */, NULL);
}

void initMojDoorHolocaustStatics()
{
    sMojDoorHolocaustTimeouts.mInfiniteLow = -1;
    sMojDoorHolocaustTimeouts.mInfiniteHigh = -1;
    sMojDoorHolocaustTimeouts.mZeroLow = 0;
    sMojDoorHolocaustTimeouts.mZeroHigh = 0;
    new ((void*)sMojDoorHolocaustAnimNames) sead::SafeString("open");
    new ((void*)data_00754970) sead::SafeString("close");
    new ((void*)sMojDoorHolocaustMaterialAnimNames) sead::SafeString("open");
    new ((void*)data_00754980) sead::SafeString("close");
    sMojDoorHolocaustActionSlotNames.mPtrNum = 0;
    sMojDoorHolocaustActionSlotNames.mPtrNumMax = 5;
    sMojDoorHolocaustActionSlotNames.mPtrs = (void**)data_0075470C;
    new ((void*)&sMojDoorHolocaustProfile) ActorProfile((s32)&createMojDoorHolocaust, cActorId_MojDoorHolocaust, "MojDoorHolocaust", (sead::PtrArrayImpl*)&sMojDoorHolocaustActionSlotNames, "\221\123\226\305\203\126\203\203\203\142\203\136\201\133" /* 全滅シャッター */, NULL);
}

void initMojLoruleBarrierStatics()
{
    sMojLoruleBarrierTimeouts.mInfiniteLow = -1;
    sMojLoruleBarrierTimeouts.mInfiniteHigh = -1;
    sMojLoruleBarrierTimeouts.mZeroLow = 0;
    sMojLoruleBarrierTimeouts.mZeroHigh = 0;
    new ((void*)sMojLoruleBarrierArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0075A3D0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0075A3D8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0075A3E0) sead::SafeString("N_ArrowR_00");
    new ((void*)sMojLoruleBarrierMaterialAnimNames) sead::SafeString("BarrierRowral");
    new ((void*)data_0075A3F0) sead::SafeString("Disappear");
    sMojLoruleBarrierModelOffset.x = 0.0f;
    sMojLoruleBarrierModelOffset.y = 0.0f;
    sMojLoruleBarrierModelOffset.z = 0.0f;
    sMojLoruleBarrierCameraAngleX = degToAngle(35.0f);
    sMojLoruleBarrierCameraAngleY = degToAngle(0.0f);
    sMojLoruleBarrierCameraOffset.x = 0.0f;
    sMojLoruleBarrierCameraOffset.y = 2.3f;
    sMojLoruleBarrierCameraOffset.z = 2.5f;
    sMojLoruleBarrierActionSlotNames.mPtrNum = 0;
    sMojLoruleBarrierActionSlotNames.mPtrNumMax = 5;
    sMojLoruleBarrierActionSlotNames.mPtrs = (void**)data_0075A16C;
    new ((void*)&sMojLoruleBarrierProfile) ActorProfile((s32)&createMojLoruleBarrier, cActorId_MojLoruleBarrier, "MojLoruleBarrier", (sead::PtrArrayImpl*)&sMojLoruleBarrierActionSlotNames, "\203\215\203\105\203\211\203\213\217\351\214\213\212\105" /* ロウラル城結界 */, NULL);
}

void initFlowPlayerStatics()
{
    sFlowPlayerTimeouts.mInfiniteLow = -1;
    sFlowPlayerTimeouts.mInfiniteHigh = -1;
    sFlowPlayerTimeouts.mZeroLow = 0;
    sFlowPlayerTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames47) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0076F078) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0076F080) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0076F088) sead::SafeString("N_ArrowR_00");
    sFlowActorIds[1] = cActorId_NpcMobman;
    sFlowActorIds[2] = cActorId_NpcMobwoman;
    sFlowActorIds[3] = cActorId_NpcSoldier;
    sFlowActorIds[4] = cActorId_NpcFortuneGirl;
    sFlowActorIds[5] = cActorId_NpcDanpei;
    sFlowActorIds[6] = cActorId_NpcMedium;
    sFlowActorIds[7] = cActorId_NpcPriestGirl;
    sFlowActorIds[8] = cActorId_NpcPriest;
    sFlowActorIds[9] = cActorId_NpcOldLady;
    sFlowActorIds[10] = cActorId_NpcBugBoy;
    sFlowActorIds[11] = cActorId_NpcMiddleMan;
    sFlowActorIds[12] = cActorId_NpcMiddleLady;
    sFlowActorIds[13] = cActorId_NpcSahasrahla;
    sFlowActorIds[14] = cActorId_NpcSahasGirl;
    sFlowActorIds[15] = cActorId_NpcWoodcutter;
    sFlowActorIds[16] = cActorId_NpcWoodGirl;
    sFlowActorIds[17] = cActorId_NpcShopManMagic;
    sFlowActorIds[18] = cActorId_NpcShopManStallkeeper;
    sFlowActorIds[19] = cActorId_NpcZoraQueenBig;
    sFlowActorIds[20] = cActorId_NpcThief;
    sFlowActorIds[21] = cActorId_NpcZoraAttendant;
    sFlowActorIds[22] = cActorId_NpcShopManItem;
    sFlowActorIds[23] = cActorId_NpcShopManRental;
    sFlowActorIds[24] = cActorId_NpcBirdLift;
    sFlowActorIds[25] = cActorId_NpcFairyBig;
    sFlowActorIds[26] = cActorId_MojSignboard;
    sFlowActorIds[27] = cActorId_NpcInpa;
    sFlowActorIds[28] = cActorId_NpcMaple;
    sFlowActorIds[29] = cActorId_NpcLakeMan;
    sFlowActorIds[30] = cActorId_NpcGuardMan;
    sFlowActorIds[31] = cActorId_NpcZoraQueenSmall;
    sFlowActorIds[32] = cActorId_NpcKakarikoBoy;
    sFlowActorIds[33] = cActorId_NpcKakarikoGirl;
    sFlowActorIds[34] = cActorId_NpcBlacksmith;
    sFlowActorIds[35] = cActorId_NpcBlacksmithWife;
    sFlowActorIds[36] = cActorId_NpcCommander;
    sFlowActorIds[37] = cActorId_NpcWoodGirl;
    sFlowActorIds[38] = cActorId_NpcFortuneGirl;
    sFlowActorIds[39] = cActorId_NpcHilda;
    sFlowActorIds[40] = cActorId_NpcFollower;
    sFlowActorIds[41] = cActorId_NpcMountaineer;
    sFlowActorIds[42] = cActorId_NpcBridgeMan;
    sFlowActorIds[43] = cActorId_NpcShopManBomb;
    sFlowActorIds[44] = cActorId_NpcClimber;
    sFlowActorIds[45] = cActorId_NpcGameTreasure;
    sFlowActorIds[46] = cActorId_NpcGameTreasureUra;
    sFlowActorIds[47] = cActorId_NpcGameTower;
    sFlowActorIds[48] = cActorId_NpcDressWoman;
    sFlowActorIds[49] = cActorId_NpcBard;
    sFlowActorIds[50] = cActorId_NpcBardLute;
    sFlowActorIds[51] = cActorId_NpcHinox;
    sFlowActorIds[52] = cActorId_NpcDwarf;
    sFlowActorIds[53] = cActorId_NpcBlacksmithWifeUra;
    sFlowActorIds[54] = cActorId_NpcDwarfUra;
    sFlowActorIds[55] = cActorId_NpcMilkBarMaster;
    sFlowActorIds[56] = cActorId_NpcItemHusband;
    sFlowActorIds[57] = cActorId_MojBarrier;
    sFlowActorIds[58] = cActorId_NpcGossipMan;
    sFlowActorIds[59] = cActorId_NpcDungeonStart;
    sFlowActorIds[60] = cActorId_NpcDungeonGoal;
    sFlowActorIds[61] = cActorId_NpcGameStadium;
    sFlowActorIds[62] = cActorId_MojLoruleBarrier;
    sFlowActorIds[63] = cActorId_NpcBardFluteUra;
    sFlowActorIds[64] = cActorId_NpcThiefGirlMask;
    sFlowActorIds[65] = cActorId_NpcBlacksmithUra;
    sFlowActorIds[66] = cActorId_NpcPriestUra;
    sFlowActorIds[67] = cActorId_NpcDanpeiUra;
    sFlowActorIds[68] = cActorId_ObjTurtleBullied;
    sFlowActorIds[69] = cActorId_ObjTurtleWall;
    sFlowActorIds[70] = cActorId_ObjTurtleTurn;
    sFlowActorIds[71] = cActorId_NpcGameKokko;
    sFlowActorIds[72] = cActorId_NpcKokkoBig;
    sFlowActorIds[73] = cActorId_NpcShopManFortuneUra;
    sFlowActorIds[74] = cActorId_NpcShopManKinSta;
    sFlowActorIds[75] = cActorId_NpcKinSta;
    sFlowActorIds[76] = cActorId_NpcCustomer;
    sFlowActorIds[77] = cActorId_NpcGameGiriGiri;
    sFlowActorIds[78] = cActorId_NpcGameGiriGiriUra;
    sFlowActorIds[79] = cActorId_NpcGameRaceStart;
}

void initArrowPaneNames40()
{
    sArrowPaneNames40Timeouts.mInfiniteLow = -1;
    sArrowPaneNames40Timeouts.mInfiniteHigh = -1;
    sArrowPaneNames40Timeouts.mZeroLow = 0;
    sArrowPaneNames40Timeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames40) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0076F0D8) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0076F0E0) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0076F0E8) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initNpcFairyBigRupeeStatics()
{
    sNpcFairyBigRupeeTimeouts.mInfiniteLow = -1;
    sNpcFairyBigRupeeTimeouts.mInfiniteHigh = -1;
    sNpcFairyBigRupeeTimeouts.mZeroLow = 0;
    sNpcFairyBigRupeeTimeouts.mZeroHigh = 0;
    new ((void*)sNpcFairyBigRupeeArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00772214) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077221C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00772224) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcFairyBigRupeeAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DCDC) sead::SafeString("talk");
    new ((void*)data_0070DCE8) sead::SafeString("life");
    new ((void*)data_0070DCF4) sead::SafeString("fade");
    new ((void*)sNpcFairyBigRupeeExtraAnimNames) sead::SafeString("appear");
    new ((void*)data_00772234) sead::SafeString("fade");
    sNpcFairyBigRupeeTalkAngle = degToAngle(30.0f);
    sNpcFairyBigRupeeParam.mWalkSpeed = 0.04f;
    sNpcFairyBigRupeeParam.mScale = 1.0f;
    sNpcFairyBigRupeeParam.mLookTurnMin = 1.5f;
    sNpcFairyBigRupeeParam.mLookTurnMax = 5.0f;
    sNpcFairyBigRupeeParam.mLookDistance = 5.0f;
    sNpcFairyBigRupeeParam.mInteractRadius = 1.5f;
    sNpcFairyBigRupeeParam.mBlendFrames = 0xA;
    sNpcFairyBigRupeeParam.mLookAngle = 0x5F;
    sNpcFairyBigRupeeParam.mTalkAngle = 0xB4;
    sNpcFairyBigRupeeParam.mCameraPitch = 0xEE;
    sNpcFairyBigRupeeParam.mMinHeadPitch = 0xEC;
    sNpcFairyBigRupeeParam.mMaxHeadPitch = 0xF;
    sNpcFairyBigRupeeParam.mMaxHeadYaw = 0x32;
    sNpcFairyBigRupeeParam.mMaxSpineYaw = 0x1E;
    sNpcFairyBigRupeeModelInfo.mType = 1;
    sNpcFairyBigRupeeModelInfo.mModelIndex = 0;
    sNpcFairyBigRupeeModelInfo.mIndex = 0;
    sNpcFairyBigRupeeModelInfo.mInteractShapeIndex = 0;
    sNpcFairyBigRupeeModelInfo.unkD = 1;
    sNpcFairyBigRupeeActionSlotNames.mPtrNum = 0;
    sNpcFairyBigRupeeActionSlotNames.mPtrNumMax = 5;
    sNpcFairyBigRupeeActionSlotNames.mPtrs = (void**)data_00771FB0;
    new ((void*)&sNpcFairyBigRupeeProfile) ActorProfile((s32)&createNpcFairyBigRupee, cActorId_NpcFairyBigRupee, "NpcFairyBigRupee", (sead::PtrArrayImpl*)&sNpcFairyBigRupeeActionSlotNames, "\203\213\203\163\201\133\221\345\227\144\220\270" /* ルピー大妖精 */, NULL);
}

void initNpcMilkBarMasterStatics()
{
    sNpcMilkBarMasterTimeouts.mInfiniteLow = -1;
    sNpcMilkBarMasterTimeouts.mInfiniteHigh = -1;
    sNpcMilkBarMasterTimeouts.mZeroLow = 0;
    sNpcMilkBarMasterTimeouts.mZeroHigh = 0;
    new ((void*)sNpcMilkBarMasterArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00776774) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077677C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00776784) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcMilkBarMasterAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E4F4) sead::SafeString("talk");
    new ((void*)data_0070E500) sead::SafeString("step");
    sNpcMilkBarMasterParam.mWalkSpeed = 0.04f;
    sNpcMilkBarMasterParam.mScale = 1.0f;
    sNpcMilkBarMasterParam.mLookTurnMin = 1.5f;
    sNpcMilkBarMasterParam.mLookTurnMax = 5.0f;
    sNpcMilkBarMasterParam.mLookDistance = 3.0f;
    sNpcMilkBarMasterParam.mInteractRadius = 2.4f;
    sNpcMilkBarMasterParam.mBlendFrames = 0x19;
    sNpcMilkBarMasterParam.mLookAngle = 0x5F;
    sNpcMilkBarMasterParam.mTalkAngle = 0xB4;
    sNpcMilkBarMasterParam.mCameraPitch = -0x12;
    sNpcMilkBarMasterParam.mMinHeadPitch = -0x14;
    sNpcMilkBarMasterParam.mMaxHeadPitch = 0xF;
    sNpcMilkBarMasterParam.mMaxHeadYaw = 0x1E;
    sNpcMilkBarMasterParam.mMaxSpineYaw = 0xF;
    sNpcMilkBarMasterUraParam.mWalkSpeed = 0.04f;
    sNpcMilkBarMasterUraParam.mScale = 1.0f;
    sNpcMilkBarMasterUraParam.mLookTurnMin = 1.5f;
    sNpcMilkBarMasterUraParam.mLookTurnMax = 5.0f;
    sNpcMilkBarMasterUraParam.mLookDistance = 3.0f;
    sNpcMilkBarMasterUraParam.mInteractRadius = 2.3f;
    sNpcMilkBarMasterUraParam.mBlendFrames = 0x14;
    sNpcMilkBarMasterUraParam.mLookAngle = 0x5F;
    sNpcMilkBarMasterUraParam.mTalkAngle = 0xB4;
    sNpcMilkBarMasterUraParam.mCameraPitch = -0x14;
    sNpcMilkBarMasterUraParam.mMinHeadPitch = -0x14;
    sNpcMilkBarMasterUraParam.mMaxHeadPitch = 0xF;
    sNpcMilkBarMasterUraParam.mMaxHeadYaw = 0x19;
    sNpcMilkBarMasterUraParam.mMaxSpineYaw = 0xF;
    sNpcMilkBarMasterActionSlotNames.mPtrs = (void**)data_007762A8;
    sNpcMilkBarMasterActionSlotNames.mPtrNumMax = 5;
    sNpcMilkBarMasterActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcMilkBarMasterProfile) ActorProfile((s32)&createNpcMilkBarMaster, cActorId_NpcMilkBarMaster, "NpcMilkBarMaster", (sead::PtrArrayImpl*)&sNpcMilkBarMasterActionSlotNames, "\203\176\203\213\203\116\203\157\201\133\202\314\203\175\203\130\203\136\201\133\201\151\214\365\201\152" /* ミルクバーのマスター（光） */, NULL);
    sNpcMilkBarMasterUraActionSlotNames.mPtrNumMax = 5;
    sNpcMilkBarMasterUraActionSlotNames.mPtrs = (void**)data_00776510;
    sNpcMilkBarMasterUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcMilkBarMasterUraProfile) ActorProfile((s32)&createNpcMilkBarMasterUra, cActorId_NpcMilkBarMasterUra, "NpcMilkBarMasterUra", (sead::PtrArrayImpl*)&sNpcMilkBarMasterUraActionSlotNames, "\203\176\203\213\203\116\203\157\201\133\202\314\203\175\203\130\203\136\201\133\201\151\210\305\201\152" /* ミルクバーのマスター（闇） */, NULL);
}

void initNpcShopManKinStaStatics()
{
    sNpcShopManKinStaTimeouts.mInfiniteLow = -1;
    sNpcShopManKinStaTimeouts.mInfiniteHigh = -1;
    sNpcShopManKinStaTimeouts.mZeroLow = 0;
    sNpcShopManKinStaTimeouts.mZeroHigh = 0;
    new ((void*)sNpcShopManKinStaArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0077E720) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077E728) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0077E730) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcShopManKinStaAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EC44) sead::SafeString("talk");
    new ((void*)data_0070EC50) sead::SafeString("step");
    new ((void*)data_0070EC5C) sead::SafeString("walk");
    new ((void*)data_0070EC68) sead::SafeString("absorb");
    new ((void*)data_0070EC74) sead::SafeString("absorb_player");
    new ((void*)data_0070EC80) sead::SafeString("absorb_bomb");
    sNpcShopManKinStaParam.mWalkSpeed = 0.02f;
    sNpcShopManKinStaParam.mScale = 1.0f;
    sNpcShopManKinStaParam.mLookTurnMin = 1.5f;
    sNpcShopManKinStaParam.mLookTurnMax = 5.0f;
    sNpcShopManKinStaParam.mLookDistance = 3.0f;
    sNpcShopManKinStaParam.mInteractRadius = 3.5f;
    sNpcShopManKinStaParam.mBlendFrames = 0xA;
    sNpcShopManKinStaParam.mLookAngle = 0x5F;
    sNpcShopManKinStaParam.mTalkAngle = 0xB4;
    sNpcShopManKinStaParam.mCameraPitch = 0xEE;
    sNpcShopManKinStaParam.mMinHeadPitch = 0xEC;
    sNpcShopManKinStaParam.mMaxHeadPitch = 0xF;
    sNpcShopManKinStaParam.mMaxHeadYaw = 0x32;
    sNpcShopManKinStaParam.mMaxSpineYaw = 0x1E;
    new ((void*)&sNpcShopManKinStaItemJointName) sead::SafeString("item");
    new ((void*)&sNpcShopManKinStaAbsorbMapAnimName) sead::SafeString("cave_KinstaLight");
    new ((void*)&sNpcShopManKinStaAbsorbPlayerMapAnimName) sead::SafeString("cave_KinstaLight_Link");
    sNpcShopManKinStaActionSlotNames.mPtrNum = 0;
    sNpcShopManKinStaActionSlotNames.mPtrNumMax = 5;
    sNpcShopManKinStaActionSlotNames.mPtrs = (void**)data_0077E4BC;
    new ((void*)&sNpcShopManKinStaProfile) ActorProfile((s32)&createNpcShopManKinSta, cActorId_NpcShopManKinSta, "NpcShopManKinSta", (sead::PtrArrayImpl*)&sNpcShopManKinStaActionSlotNames, "\203\114\203\223\203\130\203\136\203\175\203\125\201\133" /* キンスタマザー */, NULL);
}

void initNpcShopManRentalStatics()
{
    sNpcShopManRentalTimeouts.mInfiniteLow = -1;
    sNpcShopManRentalTimeouts.mInfiniteHigh = -1;
    sNpcShopManRentalTimeouts.mZeroLow = 0;
    sNpcShopManRentalTimeouts.mZeroHigh = 0;
    new ((void*)sNpcShopManRentalArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0077EF10) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077EF18) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0077EF20) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcShopManRentalAnimTable) sead::SafeString("wait");
    new ((void*)data_0070ED24) sead::SafeString("talk");
    new ((void*)data_0070ED30) sead::SafeString("step");
    new ((void*)data_0070ED3C) sead::SafeString("walk");
    new ((void*)data_0070ED48) sead::SafeString("get");
    new ((void*)data_0070ED54) sead::SafeString("get_loop");
    new ((void*)data_0070ED60) sead::SafeString("surprise");
    new ((void*)data_0070ED6C) sead::SafeString("surprise_loop");
    new ((void*)data_0070ED78) sead::SafeString("talk_calm");
    new ((void*)data_0070ED84) sead::SafeString("talk_panic");
    new ((void*)data_0070ED90) sead::SafeString("watch");
    new ((void*)data_0070ED9C) sead::SafeString("sleep");
    sNpcShopManRentalParam.mWalkSpeed = 0.04f;
    sNpcShopManRentalParam.mScale = 1.0f;
    sNpcShopManRentalParam.mLookTurnMin = 1.5f;
    sNpcShopManRentalParam.mLookTurnMax = 5.0f;
    sNpcShopManRentalParam.mLookDistance = 3.0f;
    sNpcShopManRentalParam.mInteractRadius = 1.2f;
    sNpcShopManRentalParam.mBlendFrames = 0xF;
    sNpcShopManRentalParam.mLookAngle = 0x5F;
    sNpcShopManRentalParam.mTalkAngle = 0xB4;
    sNpcShopManRentalParam.mCameraPitch = 0xEF;
    sNpcShopManRentalParam.mMinHeadPitch = 0xEC;
    sNpcShopManRentalParam.mMaxHeadPitch = 0xF;
    sNpcShopManRentalParam.mMaxHeadYaw = 0x23;
    sNpcShopManRentalParam.mMaxSpineYaw = 0x1E;
    new ((void*)&sRentalItemLabel) sead::SafeString("RentalItem");
    new ((void*)&sRentalAfterGameOverLabel) sead::SafeString("NpcRentalShop_AfterGameOver");
    new ((void*)sNpcShopManRentalSurpriseAnimNames) sead::SafeString("wait");
    new ((void*)data_0077EF58) sead::SafeString("surprise_st:surprise_loop");
    sNpcShopManRentalAppearOffset = -1.5f;
    sNpcShopManRentalAppearOffsetY = -2.2f;
    sNpcShopManRentalAppearOffsetZ = 0.27f;
    sNpcShopManRentalAppearCameraAt.z = -6.0f;
    sNpcShopManRentalAppearCameraAt.x = 3.0f;
    sNpcShopManRentalAppearCameraAt.y = 1.0f;
    sNpcShopManRentalSaleOffset.x = -1.0f;
    sNpcShopManRentalSaleOffset.y = 0.0f;
    sNpcShopManRentalSaleOffset.z = 0.0f;
    sNpcShopManRentalSoldOutShadowScale.x = 1.6f;
    sNpcShopManRentalSoldOutShadowScale.y = 6.0f;
    sNpcShopManRentalSoldOutShadowScale.z = 1.2f;
    sNpcShopManRentalActionSlotNames.mPtrNum = 0;
    sNpcShopManRentalActionSlotNames.mPtrNumMax = 5;
    sNpcShopManRentalActionSlotNames.mPtrs = (void**)data_0077ECAC;
    new ((void*)&sNpcShopManRentalProfile) ActorProfile((s32)&createNpcShopManRental, cActorId_NpcShopManRental, "NpcShopManRental", (sead::PtrArrayImpl*)&sNpcShopManRentalActionSlotNames, "\203\214\203\223\203\136\203\213\211\256" /* レンタル屋 */, NULL);
}

void initNpcZoraAttendantStatics()
{
    sNpcZoraAttendantTimeouts.mInfiniteLow = -1;
    sNpcZoraAttendantTimeouts.mInfiniteHigh = -1;
    sNpcZoraAttendantTimeouts.mZeroLow = 0;
    sNpcZoraAttendantTimeouts.mZeroHigh = 0;
    new ((void*)sNpcZoraAttendantArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007817C0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007817C8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007817D0) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcZoraAttendantAnimTable) sead::SafeString("wait");
    new ((void*)data_0070F21C) sead::SafeString("talk");
    new ((void*)data_0070F228) sead::SafeString("step");
    new ((void*)data_0070F234) sead::SafeString("run");
    new ((void*)data_0070F240) sead::SafeString("surprise");
    new ((void*)data_0070F24C) sead::SafeString("wait_panic");
    new ((void*)data_0070F258) sead::SafeString("talk_panic");
    new ((void*)sNpcZoraAttendantExtraAnimNames) sead::SafeString("color");
    sNpcZoraAttendantParam.mWalkSpeed = 0.06f;
    sNpcZoraAttendantParam.mScale = 1.0f;
    sNpcZoraAttendantParam.mLookTurnMin = 1.5f;
    sNpcZoraAttendantParam.mLookTurnMax = 5.0f;
    sNpcZoraAttendantParam.mLookDistance = 3.0f;
    sNpcZoraAttendantParam.mInteractRadius = 1.2f;
    sNpcZoraAttendantParam.mBlendFrames = 0xF;
    sNpcZoraAttendantParam.mLookAngle = 0x5F;
    sNpcZoraAttendantParam.mTalkAngle = 0xB4;
    sNpcZoraAttendantParam.mCameraPitch = 0xEE;
    sNpcZoraAttendantParam.mMinHeadPitch = 0xEC;
    sNpcZoraAttendantParam.mMaxHeadPitch = 0xF;
    sNpcZoraAttendantParam.mMaxHeadYaw = 0x1E;
    sNpcZoraAttendantParam.mMaxSpineYaw = 0x1E;
    sNpcZoraAttendantModel.mType = 1;
    sNpcZoraAttendantModel.mModelIndex = 0;
    sNpcZoraAttendantModel.mIndex = 0;
    sNpcZoraAttendantModel.mInteractShapeIndex = 0;
    sNpcZoraAttendantModel.unkD = 1;
    sNpcZoraAttendantActionSlotNames.mPtrNum = 0;
    sNpcZoraAttendantActionSlotNames.mPtrNumMax = 5;
    sNpcZoraAttendantActionSlotNames.mPtrs = (void**)data_0078155C;
    new ((void*)&sNpcZoraAttendantProfile) ActorProfile((s32)&createNpcZoraAttendant, cActorId_NpcZoraAttendant, "NpcZoraAttendant", (sead::PtrArrayImpl*)&sNpcZoraAttendantActionSlotNames, "\203\135\201\133\203\211\202\314\225\164\223\131\202\242" /* ゾーラの付添い */, NULL);
}

void initObjEnemyFireBallStatics()
{
    sObjEnemyFireBallTimeouts.mInfiniteLow = -1;
    sObjEnemyFireBallTimeouts.mInfiniteHigh = -1;
    sObjEnemyFireBallTimeouts.mZeroLow = 0;
    sObjEnemyFireBallTimeouts.mZeroHigh = 0;
    sEnemyShotActorIds[0] = cActorId_ObjEnemyFireBall;
    sEnemyShotActorIds[1] = cActorId_ObjMedusaBall;
    sEnemyShotActorIds[2] = cActorId_ObjWizFireBall;
    sEnemyShotActorIds[3] = cActorId_ObjWizIceBall;
    sEnemyShotActorIds[4] = cActorId_ObjEnemyFireBall;
    sObjEnemyFireBallActionSlotNames.mPtrs = (void**)data_00784EA8;
    sObjEnemyFireBallActionSlotNames.mPtrNumMax = 5;
    sObjEnemyFireBallActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjEnemyFireBallProfile) ActorProfile((s32)&createObjEnemyFireBall, cActorId_ObjEnemyFireBall, "ObjEnemyFireBall", (sead::PtrArrayImpl*)&sObjEnemyFireBallActionSlotNames, "\223\107\202\314\202\315\202\255\211\316\202\314\213\312" /* 敵のはく火の玉 */, NULL);
    sObjMedusaBallActionSlotNames.mPtrNumMax = 5;
    sObjMedusaBallActionSlotNames.mPtrs = (void**)data_00785110;
    sObjMedusaBallActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjMedusaBallProfile) ActorProfile((s32)&createObjMedusaBall, cActorId_ObjMedusaBall, "ObjMedusaBall", (sead::PtrArrayImpl*)&sObjMedusaBallActionSlotNames, "\203\201\203\146\203\205\201\133\203\124\220\316\221\234\227\160\222\145" /* メデューサ石像用弾 */, NULL);
    sObjWizFireBallActionSlotNames.mPtrNumMax = 5;
    sObjWizFireBallActionSlotNames.mPtrs = (void**)data_00785378;
    sObjWizFireBallActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjWizFireBallProfile) ActorProfile((s32)&createObjWizFireBall, cActorId_ObjWizFireBall, "ObjWizFireBall", (sead::PtrArrayImpl*)&sObjWizFireBallActionSlotNames, "\203\105\203\102\203\131\203\215\201\133\203\165\211\212\222\145" /* ウィズローブ炎弾 */, NULL);
    sObjWizIceBallActionSlotNames.mPtrNumMax = 5;
    sObjWizIceBallActionSlotNames.mPtrs = (void**)data_007855E0;
    sObjWizIceBallActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjWizIceBallProfile) ActorProfile((s32)&createObjWizIceBall, cActorId_ObjWizIceBall, "ObjWizIceBall", (sead::PtrArrayImpl*)&sObjWizIceBallActionSlotNames, "\203\105\203\102\203\131\203\215\201\133\203\165\225\130\222\145" /* ウィズローブ氷弾 */, NULL);
}

void initObjMediumSummonsStatics()
{
    sObjMediumSummonsTimeouts.mInfiniteLow = -1;
    sObjMediumSummonsTimeouts.mInfiniteHigh = -1;
    sObjMediumSummonsTimeouts.mZeroLow = 0;
    sObjMediumSummonsTimeouts.mZeroHigh = 0;
    new ((void*)sObjMediumSummonsAnimNames) sead::SafeString("summonG");
    new ((void*)data_0078C704) sead::SafeString("summonB");
    new ((void*)data_0078C70C) sead::SafeString("summonR");
    new ((void*)data_0078C714) sead::SafeString("summonG");
    new ((void*)data_0078C71C) sead::SafeString("summonG");
    new ((void*)data_0078C724) sead::SafeString("summonR");
    new ((void*)data_0078C72C) sead::SafeString("summonB");
    new ((void*)data_0078C734) sead::SafeString("summonR");
    new ((void*)data_0078C73C) sead::SafeString("summonR");
    new ((void*)data_0078C744) sead::SafeString("summonR");
    sObjMediumSummonsActionSlotNames.mPtrNum = 0;
    sObjMediumSummonsActionSlotNames.mPtrNumMax = 5;
    sObjMediumSummonsActionSlotNames.mPtrs = (void**)data_0078C4A0;
    new ((void*)&sObjMediumSummonsProfile) ActorProfile((s32)&createObjMediumSummons, cActorId_ObjMediumSummons, "ObjMediumSummons", (sead::PtrArrayImpl*)&sObjMediumSummonsActionSlotNames, "\203\201\203\146\203\102\203\105\203\200\202\314\217\242\212\253\226\202\226\100" /* メディウムの召喚魔法 */, NULL);
}

void initObjMediumThunderStatics()
{
    sObjMediumThunderTimeouts.mInfiniteLow = -1;
    sObjMediumThunderTimeouts.mInfiniteHigh = -1;
    sObjMediumThunderTimeouts.mZeroLow = 0;
    sObjMediumThunderTimeouts.mZeroHigh = 0;
    sObjMediumThunderActionSlotNames.mPtrNum = 0;
    sObjMediumThunderActionSlotNames.mPtrNumMax = 5;
    sObjMediumThunderActionSlotNames.mPtrs = (void**)data_0078C758;
    new ((void*)&sObjMediumThunderProfile) ActorProfile((s32)&createObjMediumThunder, cActorId_ObjMediumThunder, "ObjMediumThunder", (sead::PtrArrayImpl*)&sObjMediumThunderActionSlotNames, "\203\201\203\146\203\102\203\105\203\200\202\314\227\213\226\202\226\100" /* メディウムの雷魔法 */, NULL);
}

void initTitleTriforceStatics()
{
    sTitleTriforceTimeouts.mInfiniteLow = -1;
    sTitleTriforceTimeouts.mInfiniteHigh = -1;
    sTitleTriforceTimeouts.mZeroLow = 0;
    sTitleTriforceTimeouts.mZeroHigh = 0;
    sTitleLightPosition.x = 0.5f;
    sTitleLightPosition.y = 1.0f;
    sTitleLightPosition.z = 1.0f;
    sTitleCameraAt.x = 0.0f;
    sTitleCameraAt.y = 0.0f;
    sTitleCameraAt.z = 0.0f;
    sTitleCameraPosition.x = 0.0f;
    sTitleCameraPosition.y = 0.0f;
    sTitleCameraPosition.z = 1.6f;
    sTitleCameraFovy = 0.43633232f;
}

void initObjTriForceBraveStatics()
{
    sObjTriForceBraveTimeouts.mInfiniteLow = -1;
    sObjTriForceBraveTimeouts.mInfiniteHigh = -1;
    sObjTriForceBraveTimeouts.mZeroLow = 0;
    sObjTriForceBraveTimeouts.mZeroHigh = 0;
    new ((void*)sObjTriForceBraveArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00794E28) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00794E30) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00794E38) sead::SafeString("N_ArrowR_00");
    new ((void*)sObjTriForceBraveAnimNames) sead::SafeString("up");
    new ((void*)data_00794E48) sead::SafeString("wait");
    new ((void*)data_00794E50) sead::SafeString("get");
    new ((void*)&sTriForceGetEventLabel) sead::SafeString("TriForce_get_event");
    sObjTriForceBravePosition.x = 0.0f;
    sObjTriForceBravePosition.y = 0.0f;
    sObjTriForceBravePosition.z = 0.0f;
    sObjTriForceBraveActionSlotNames.mPtrNum = 0;
    sObjTriForceBraveActionSlotNames.mPtrNumMax = 5;
    sObjTriForceBraveActionSlotNames.mPtrs = (void**)data_00794BC4;
    new ((void*)&sObjTriForceBraveProfile) ActorProfile((s32)&createObjTriForceBrave, cActorId_ObjTriForceBrave, "ObjTriForceBrave", (sead::PtrArrayImpl*)&sObjTriForceBraveActionSlotNames, "\227\105\213\103\202\314\202\251\202\275\202\334\202\350" /* 勇気のかたまり */, NULL);
}

void initObjTurtleBulliedStatics()
{
    sObjTurtleBulliedTimeouts.mInfiniteLow = -1;
    sObjTurtleBulliedTimeouts.mInfiniteHigh = -1;
    sObjTurtleBulliedTimeouts.mZeroLow = 0;
    sObjTurtleBulliedTimeouts.mZeroHigh = 0;
    new ((void*)sObjTurtleBulliedArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007950D4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007950DC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007950E4) sead::SafeString("N_ArrowR_00");
    new ((void*)sObjTurtleBulliedAnimNames) sead::SafeString("wait_bullied");
    new ((void*)data_007950F4) sead::SafeString("wait");
    new ((void*)data_007950FC) sead::SafeString("jump");
    new ((void*)data_00795104) sead::SafeString("ride");
    new ((void*)data_0079510C) sead::SafeString("rise");
    new ((void*)data_00795114) sead::SafeString("talk");
    new ((void*)data_0079511C) sead::SafeString("dive");
    sObjTurtleBulliedActionSlotNames.mPtrNum = 0;
    sObjTurtleBulliedActionSlotNames.mPtrNumMax = 5;
    sObjTurtleBulliedActionSlotNames.mPtrs = (void**)data_00794E70;
    new ((void*)&sObjTurtleBulliedProfile) ActorProfile((s32)&createObjTurtleBullied, cActorId_ObjTurtleBullied, "ObjTurtleBullied", (sead::PtrArrayImpl*)&sObjTurtleBulliedActionSlotNames, "\216\161\213\124(\217\254)\202\242\202\266\202\337\202\347\202\352\202\304\202\351\201\102" /* 子亀(小)いじめられてる。 */, NULL);
}

void initPlayerInputStatics()
{
    sPlayerInputTimeouts.mInfiniteLow = -1;
    sPlayerInputTimeouts.mInfiniteHigh = -1;
    sPlayerInputTimeouts.mZeroLow = 0;
    sPlayerInputTimeouts.mZeroHigh = 0;
    sStickSlantMax = degToAngle(75.0f);
    sStickSlantMin = degToAngle(45.0f);
    sStickAngleOffset = degToAngle(5.0f);
}

void initPlayerStateSwordStatics()
{
    sPlayerStateSwordTimeouts.mInfiniteLow = -1;
    sPlayerStateSwordTimeouts.mInfiniteHigh = -1;
    sPlayerStateSwordTimeouts.mZeroLow = 0;
    sPlayerStateSwordTimeouts.mZeroHigh = 0;
    sSwordAirFriction = 0.8660254f;
    sSwordTurnSpeed = (s32)(s32)0x80000000;
    data_00711D58 = degToAngle(15.0f);
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initGameAudioPlayerStatics()
{
    sGameAudioPlayerTimeouts.mInfiniteLow = -1;
    sGameAudioPlayerTimeouts.mInfiniteHigh = -1;
    sGameAudioPlayerTimeouts.mZeroLow = 0;
    sGameAudioPlayerTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initGameAudioRendererStatics()
{
    sGameAudioRendererTimeouts.mInfiniteLow = -1;
    sGameAudioRendererTimeouts.mInfiniteHigh = -1;
    sGameAudioRendererTimeouts.mZeroLow = 0;
    sGameAudioRendererTimeouts.mZeroHigh = 0;
}

void initTimeouts_005E33FC()
{
    sTimeouts_00711F30.mInfiniteLow = -1;
    sTimeouts_00711F30.mInfiniteHigh = -1;
    sTimeouts_00711F30.mZeroLow = 0;
    sTimeouts_00711F30.mZeroHigh = 0;
}

void initEventSoundCommandsStatics()
{
    sEventSoundCommandsTimeouts.mInfiniteLow = -1;
    sEventSoundCommandsTimeouts.mInfiniteHigh = -1;
    sEventSoundCommandsTimeouts.mZeroLow = 0;
    sEventSoundCommandsTimeouts.mZeroHigh = 0;
    sEventBgms[1].mName = sBgmEscape;
    sEventBgms[2].mName = sBgmEventDanger;
    sEventBgms[3].mName = sBgmZoraSpring;
    sEventBgms[4].mName = sBgmFieldLightFirst;
    sEventBgms[5].mName = sBgmEventRento;
    sEventBgms[6].mName = sBgmEventTriforce;
    sEventBgms[7].mName = sBgmEventMedium;
    sInterruptingBgm = sFanfareTriforce;
}

void initTimeouts_005E349C()
{
    sTimeouts_007121A0.mInfiniteLow = -1;
    sTimeouts_007121A0.mInfiniteHigh = -1;
    sTimeouts_007121A0.mZeroLow = 0;
    sTimeouts_007121A0.mZeroHigh = 0;
}

void initTimeouts_005E34C8()
{
    sTimeouts_007123C0.mInfiniteLow = -1;
    sTimeouts_007123C0.mInfiniteHigh = -1;
    sTimeouts_007123C0.mZeroLow = 0;
    sTimeouts_007123C0.mZeroHigh = 0;
}

void initAppFrameworkStatics()
{
    sWakeUpTimeoutLow = -1;
    sWakeUpTimeoutHigh = -1;
    data_007124A0 = 0;
    data_007124A4 = 0;
}

void initTagCameraVsGanonStatics()
{
    sTagCameraVsGanonTimeouts.mInfiniteLow = -1;
    sTagCameraVsGanonTimeouts.mInfiniteHigh = -1;
    sTagCameraVsGanonTimeouts.mZeroLow = 0;
    sTagCameraVsGanonTimeouts.mZeroHigh = 0;
    sTagCameraVsGanonActionSlotNames.mPtrNum = 0;
    sTagCameraVsGanonActionSlotNames.mPtrNumMax = 5;
    sTagCameraVsGanonActionSlotNames.mPtrs = (void**)data_00797B78;
    new ((void*)&sTagCameraVsGanonProfile) ActorProfile((s32)&createTagCameraVsGanon, cActorId_TagCameraVsGanon, "TagCameraVsGanon", (sead::PtrArrayImpl*)&sTagCameraVsGanonActionSlotNames, "\203\113\203\155\203\223\220\355\220\352\227\160\203\112\203\201\203\211\203\136\203\117" /* ガノン戦専用カメラタグ */, NULL);
}

void initTagDisableWallInStatics()
{
    sTagDisableWallInTimeouts.mInfiniteLow = -1;
    sTagDisableWallInTimeouts.mInfiniteHigh = -1;
    sTagDisableWallInTimeouts.mZeroLow = 0;
    sTagDisableWallInTimeouts.mZeroHigh = 0;
    sTagDisableWallInActionSlotNames.mPtrNum = 0;
    sTagDisableWallInActionSlotNames.mPtrNumMax = 5;
    sTagDisableWallInActionSlotNames.mPtrs = (void**)data_00798518;
    new ((void*)&sTagDisableWallInProfile) ActorProfile((s32)&createTagDisableWallIn, cActorId_TagDisableWallIn, "TagDisableWallIn", (sead::PtrArrayImpl*)&sTagDisableWallInActionSlotNames, "\225\307\202\311\223\374\202\352\202\310\202\242\203\136\203\117" /* 壁に入れないタグ */, NULL);
}

void initTagRupeeFountainStatics()
{
    sTagRupeeFountainTimeouts.mInfiniteLow = -1;
    sTagRupeeFountainTimeouts.mInfiniteHigh = -1;
    sTagRupeeFountainTimeouts.mZeroLow = 0;
    sTagRupeeFountainTimeouts.mZeroHigh = 0;
    s32 lowAngle = degToAngle(60.0f);
    sTagRupeeFountainUpwardAngles[0] = lowAngle;
    s32 highAngle = degToAngle(80.0f);
    sTagRupeeFountainUpwardAngles[1] = highAngle;
    sTagRupeeFountainUpwardAngles[2] = lowAngle;
    sTagRupeeFountainUpwardAngles[3] = highAngle;
    new ((void*)sTagRupeeFountainAmountNames) sead::SafeString("  1 \203\213\203\163\201\133" /*   1 ルピー */);
    new ((void*)data_0079A998) sead::SafeString("  5 \203\213\203\163\201\133" /*   5 ルピー */);
    new ((void*)data_0079A9A0) sead::SafeString(" 20 \203\213\203\163\201\133" /*  20 ルピー */);
    new ((void*)data_0079A9A8) sead::SafeString(" 50 \203\213\203\163\201\133" /*  50 ルピー */);
    new ((void*)data_0079A9B0) sead::SafeString("100 \203\213\203\163\201\133" /* 100 ルピー */);
    sTagRupeeFountainActionSlotNames.mPtrNum = 0;
    sTagRupeeFountainActionSlotNames.mPtrNumMax = 5;
    sTagRupeeFountainActionSlotNames.mPtrs = (void**)data_0079A734;
    new ((void*)&sTagRupeeFountainProfile) ActorProfile((s32)&createTagRupeeFountain, cActorId_TagRupeeFountain, "TagRupeeFountain", (sead::PtrArrayImpl*)&sTagRupeeFountainActionSlotNames, "\203\213\203\163\201\133\227\116\202\253\217\157\202\265\220\362" /* ルピー湧き出し泉 */, NULL);
}

void initCapFaderUraOmoteStatics()
{
    sCapFaderUraOmoteTimeouts.mInfiniteLow = -1;
    sCapFaderUraOmoteTimeouts.mInfiniteHigh = -1;
    sCapFaderUraOmoteTimeouts.mZeroLow = 0;
    sCapFaderUraOmoteTimeouts.mZeroHigh = 0;
}

void initTimeouts_005E38C8()
{
    sTimeouts_00712EF8.mInfiniteLow = -1;
    sTimeouts_00712EF8.mInfiniteHigh = -1;
    sTimeouts_00712EF8.mZeroLow = 0;
    sTimeouts_00712EF8.mZeroHigh = 0;
}

void initTimeouts_005E38F4()
{
    sTimeouts_00713210.mInfiniteLow = -1;
    sTimeouts_00713210.mInfiniteHigh = -1;
    sTimeouts_00713210.mZeroLow = 0;
    sTimeouts_00713210.mZeroHigh = 0;
}

void initTimeouts_005E3920()
{
    sTimeouts_007132F0.mInfiniteLow = -1;
    sTimeouts_007132F0.mInfiniteHigh = -1;
    sTimeouts_007132F0.mZeroLow = 0;
    sTimeouts_007132F0.mZeroHigh = 0;
}

void initDungeonMapStatics()
{
    sDungeonMapTimeouts.mInfiniteLow = -1;
    sDungeonMapTimeouts.mInfiniteHigh = -1;
    sDungeonMapTimeouts.mZeroLow = 0;
    sDungeonMapTimeouts.mZeroHigh = 0;
    new ((void*)&sDungeonMapLayoutName) sead::SafeString("Gm_MainSystemDungeonMapB");
    new ((void*)&sFloorButtonBrightLayoutName) sead::SafeString("Gm_FloorButtonBright");
    new ((void*)&sDungeonMapNamePaneName) sead::SafeString("T_DungeonName_00");
    new ((void*)&sDungeonMapSamplePaneName) sead::SafeString("P_SampleMap_00");
    new ((void*)&sDungeonMapMaskPaneName) sead::SafeString("P_DungeonMapMask_00");
    new ((void*)&sFloorButtonTextPaneName) sead::SafeString("T_FloorNumber_00");
    __aeabi_atexit();
}

void initItemMenuStatics()
{
    sItemMenuTimeouts.mInfiniteLow = -1;
    sItemMenuTimeouts.mInfiniteHigh = -1;
    sItemMenuTimeouts.mZeroLow = 0;
    sItemMenuTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames42) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079BC68) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079BC70) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079BC78) sead::SafeString("N_ArrowR_00");
    sItemMenuEffectStartPosition.x = 0.0f;
    sItemMenuEffectStartPosition.y = 240.0f;
    sItemMenuEffectStartPosition.z = 0.0f;
}

void initCollectMenuStatics()
{
    sCollectMenuTimeouts.mInfiniteLow = -1;
    sCollectMenuTimeouts.mInfiniteHigh = -1;
    sCollectMenuTimeouts.mZeroLow = 0;
    sCollectMenuTimeouts.mZeroHigh = 0;
    new ((void*)sMainSystemCollectBArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079BC94) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079BC9C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079BCA4) sead::SafeString("N_ArrowR_00");
    new ((void*)&sCollectMenuLayoutName) sead::SafeString("Gm_MainSystemCollectB");
    new ((void*)&sCollectContentsLayoutName) sead::SafeString("Gm_MainSystemCollectContentsB");
    new ((void*)&sCollectRupeePaneName) sead::SafeString("T_Rupee_00");
    new ((void*)&sCollectKinstaPaneName) sead::SafeString("T_Kinsuta_00");
    new ((void*)&sCollectKimoBluePaneName) sead::SafeString("T_KimoB_00");
    new ((void*)&sCollectKimoYellowPaneName) sead::SafeString("T_KimoY_00");
    new ((void*)&sCollectKimoPurplePaneName) sead::SafeString("T_KimoP_00");
    new ((void*)&sCollectKousekiPaneName) sead::SafeString("T_Kouseki_00");
    new ((void*)sMainSystemCollectBPartsNames) sead::SafeString("L_Sword_00");
    new ((void*)data_0079BCB4) sead::SafeString("L_Clothes_00");
    new ((void*)data_0079BCBC) sead::SafeString("L_Shield_00");
    new ((void*)data_0079BCC4) sead::SafeString("L_Bracelet_00");
    new ((void*)data_0079BCCC) sead::SafeString("L_Glove_00");
    new ((void*)data_0079BCD4) sead::SafeString("L_Boots_00");
    new ((void*)data_0079BCDC) sead::SafeString("L_Mizukaki_00");
    new ((void*)data_0079BCE4) sead::SafeString("L_Bee_00");
    new ((void*)data_0079BCEC) sead::SafeString("L_Torisetsu_00");
    new ((void*)data_0079BCF4) sead::SafeString("L_PendantR_00");
    new ((void*)data_0079BCFC) sead::SafeString("L_PendantB_00");
    new ((void*)data_0079BD04) sead::SafeString("L_PendantG_00");
    new ((void*)data_0079BD0C) sead::SafeString("L_Heart_00");
    new ((void*)data_0079BD14) sead::SafeString("L_Rupee_00");
    new ((void*)data_0079BD1C) sead::SafeString("L_Kinsuta_00");
    new ((void*)data_0079BD24) sead::SafeString("L_KimoB_00");
    new ((void*)data_0079BD2C) sead::SafeString("L_KimoY_00");
    new ((void*)data_0079BD34) sead::SafeString("L_KimoP_00");
    new ((void*)data_0079BD3C) sead::SafeString("L_Kouseki_00");
    new ((void*)data_0079BD44) sead::SafeString("L_Kjy_00");
    new ((void*)data_0079BD4C) sead::SafeString("L_Zor_00");
    new ((void*)data_0079BD54) sead::SafeString("L_Grn_00");
    new ((void*)data_0079BD5C) sead::SafeString("L_Inp_00");
    new ((void*)data_0079BD64) sead::SafeString("L_Mpl_00");
    new ((void*)data_0079BD6C) sead::SafeString("L_Rcy_00");
    new ((void*)data_0079BD74) sead::SafeString("L_Sis_00");
    __aeabi_atexit();
}

void initCollectTutorialStatics()
{
    sCollectTutorialTimeouts.mInfiniteLow = -1;
    sCollectTutorialTimeouts.mInfiniteHigh = -1;
    sCollectTutorialTimeouts.mZeroLow = 0;
    sCollectTutorialTimeouts.mZeroHigh = 0;
    new ((void*)&sCollectTutorialLayoutName) sead::SafeString("Gm_MainSystemCollectTutorialT");
    new ((void*)&sCollectTutorialNamePaneName) sead::SafeString("T_ItemName_00");
    new ((void*)&sCollectTutorialInstructionPaneName) sead::SafeString("T_ItemText_00");
    __aeabi_atexit();
}

void initSRCJudgeStatics()
{
    sSRCJudgeTimeouts.mInfiniteLow = -1;
    sSRCJudgeTimeouts.mInfiniteHigh = -1;
    sSRCJudgeTimeouts.mZeroLow = 0;
    sSRCJudgeTimeouts.mZeroHigh = 0;
    new ((void*)&sSRCJudgeLayoutName) sead::SafeString("Gm_SRCJudgeT");
    new ((void*)sSRCJudgeTPaneNames) sead::SafeString("N_Win_00");
    new ((void*)data_0079C11C) sead::SafeString("N_Lose_00");
    new ((void*)data_0079C124) sead::SafeString("N_Draw_00");
    new ((void*)sSRCJudgeTAnimNames) sead::SafeString("InOutWin");
    new ((void*)data_0079C134) sead::SafeString("InLose");
    new ((void*)data_0079C13C) sead::SafeString("InDraw");
    __aeabi_atexit();
}

void initTimeouts_005E42A4()
{
    sTimeouts_00713890.mInfiniteLow = -1;
    sTimeouts_00713890.mInfiniteHigh = -1;
    sTimeouts_00713890.mZeroLow = 0;
    sTimeouts_00713890.mZeroHigh = 0;
}

void initTimeouts_005E42D0()
{
    sTimeouts_007138A0.mInfiniteLow = -1;
    sTimeouts_007138A0.mInfiniteHigh = -1;
    sTimeouts_007138A0.mZeroLow = 0;
    sTimeouts_007138A0.mZeroHigh = 0;
}

void initTimeouts_005E42FC()
{
    sTimeouts_007138B0.mInfiniteLow = -1;
    sTimeouts_007138B0.mInfiniteHigh = -1;
    sTimeouts_007138B0.mZeroLow = 0;
    sTimeouts_007138B0.mZeroHigh = 0;
}

void initTimeouts_005E4328()
{
    sTimeouts_007138D0.mInfiniteLow = -1;
    sTimeouts_007138D0.mInfiniteHigh = -1;
    sTimeouts_007138D0.mZeroLow = 0;
    sTimeouts_007138D0.mZeroHigh = 0;
}

void initHomeButtonIconStatics()
{
    sHomeButtonIconTimeouts.mInfiniteLow = -1;
    sHomeButtonIconTimeouts.mInfiniteHigh = -1;
    sHomeButtonIconTimeouts.mZeroLow = 0;
    sHomeButtonIconTimeouts.mZeroHigh = 0;
    new ((void*)&sHomeButtonIconLayoutName) sead::SafeString("Cm_HomeBtnB");
    __aeabi_atexit();
}

void initTimeouts_005E43B4()
{
    sTimeouts_00713BA8.mInfiniteLow = -1;
    sTimeouts_00713BA8.mInfiniteHigh = -1;
    sTimeouts_00713BA8.mZeroLow = 0;
    sTimeouts_00713BA8.mZeroHigh = 0;
}

void initMaskKinstaButtonStatics()
{
    sMaskKinstaButtonTimeouts.mInfiniteLow = -1;
    sMaskKinstaButtonTimeouts.mInfiniteHigh = -1;
    sMaskKinstaButtonTimeouts.mZeroLow = 0;
    sMaskKinstaButtonTimeouts.mZeroHigh = 0;
    new ((void*)&sMaskKinstaButtonLayoutName) sead::SafeString("Gm_MaskKinstaBtn");
    __aeabi_atexit();
}

void initWarpChoicesStatics()
{
    sWarpChoicesTimeouts.mInfiniteLow = -1;
    sWarpChoicesTimeouts.mInfiniteHigh = -1;
    sWarpChoicesTimeouts.mZeroLow = 0;
    sWarpChoicesTimeouts.mZeroHigh = 0;
    new ((void*)sWarpChoicesArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C864) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C86C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C874) sead::SafeString("N_ArrowR_00");
    new ((void*)&sWarpChoicesLayoutName) sead::SafeString("Gm_WarpChoices");
    new ((void*)&sWarpButtonLightLayoutName) sead::SafeString("Gm_WarpBtnL");
    new ((void*)&sWarpButtonDarkLayoutName) sead::SafeString("Gm_WarpBtnD");
    new ((void*)&sWarpIconLightLayoutName) sead::SafeString("Gm_WarpIconL");
    new ((void*)&sWarpIconDarkLayoutName) sead::SafeString("Gm_WarpIconD");
    __aeabi_atexit();
}

void initTimeouts_005E45EC()
{
    sTimeouts_00714500.mInfiniteLow = -1;
    sTimeouts_00714500.mInfiniteHigh = -1;
    sTimeouts_00714500.mZeroLow = 0;
    sTimeouts_00714500.mZeroHigh = 0;
}

void initSRCRecordPanelStatics()
{
    sSRCRecordPanelTimeouts.mInfiniteLow = -1;
    sSRCRecordPanelTimeouts.mInfiniteHigh = -1;
    sSRCRecordPanelTimeouts.mZeroLow = 0;
    sSRCRecordPanelTimeouts.mZeroHigh = 0;
    new ((void*)sGetMedalAnimNames) sead::SafeString("GetMedal");
    new ((void*)data_0079C944) sead::SafeString("Loop");
    new ((void*)data_0079C94C) sead::SafeString("Num");
    new ((void*)data_0079C954) sead::SafeString("Num");
    new ((void*)data_0079C95C) sead::SafeString("Pos");
    new ((void*)&sSRCRecordMessageFile) sead::SafeString("CrossRecordList");
    new ((void*)&sSRCRecordMessageLabelFormat) sead::SafeString("cross_record_%02d");
    new ((void*)&sSRCRecordTextPaneName) sead::SafeString("T_Panel_00");
    __aeabi_atexit();
}

// The four and the eight directions on the ground.
void initDirectionVectorsStatics()
{
    sDirectionVectorsTimeouts.mInfiniteLow = -1;
    sDirectionVectorsTimeouts.mInfiniteHigh = -1;
    sDirectionVectorsTimeouts.mZeroLow = 0;
    sDirectionVectorsTimeouts.mZeroHigh = 0;
    data_007146B8 = 0.70710677f;
    sDirectionVectors4[0].x = 0.0f;
    sDirectionVectors4[0].y = 0.0f;
    sDirectionVectors4[0].z = 1.0f;
    sDirectionVectors4[1].x = 1.0f;
    sDirectionVectors4[1].y = 0.0f;
    sDirectionVectors4[1].z = 0.0f;
    sDirectionVectors4[2].x = 0.0f;
    sDirectionVectors4[2].y = 0.0f;
    sDirectionVectors4[2].z = -1.0f;
    sDirectionVectors4[3].x = -1.0f;
    sDirectionVectors4[3].y = 0.0f;
    sDirectionVectors4[3].z = 0.0f;
    sDirectionVectors[0].x = 0.0f;
    sDirectionVectors[0].y = 0.0f;
    sDirectionVectors[0].z = 1.0f;
    sDirectionVectors[1].x = 0.70710677f;
    sDirectionVectors[1].y = 0.0f;
    sDirectionVectors[1].z = 0.70710677f;
    sDirectionVectors[2].x = 1.0f;
    sDirectionVectors[2].y = 0.0f;
    sDirectionVectors[2].z = 0.0f;
    sDirectionVectors[3].x = 0.70710677f;
    sDirectionVectors[3].y = 0.0f;
    sDirectionVectors[3].z = -0.70710677f;
    sDirectionVectors[4].x = 0.0f;
    sDirectionVectors[4].y = 0.0f;
    sDirectionVectors[4].z = -1.0f;
    sDirectionVectors[5].x = -0.70710677f;
    sDirectionVectors[5].y = 0.0f;
    sDirectionVectors[5].z = -0.70710677f;
    sDirectionVectors[6].x = -1.0f;
    sDirectionVectors[6].y = 0.0f;
    sDirectionVectors[6].z = 0.0f;
    sDirectionVectors[7].x = -0.70710677f;
    sDirectionVectors[7].y = 0.0f;
    sDirectionVectors[7].z = 0.70710677f;
}

void initTimeouts_005E4854()
{
    sTimeouts_007147B0.mInfiniteLow = -1;
    sTimeouts_007147B0.mInfiniteHigh = -1;
    sTimeouts_007147B0.mZeroLow = 0;
    sTimeouts_007147B0.mZeroHigh = 0;
}

void initTimeouts_005E4880()
{
    sTimeouts_007147C0.mInfiniteLow = -1;
    sTimeouts_007147C0.mInfiniteHigh = -1;
    sTimeouts_007147C0.mZeroLow = 0;
    sTimeouts_007147C0.mZeroHigh = 0;
}

void initTimeouts_005E48AC()
{
    sTimeouts_007147D0.mInfiniteLow = -1;
    sTimeouts_007147D0.mInfiniteHigh = -1;
    sTimeouts_007147D0.mZeroLow = 0;
    sTimeouts_007147D0.mZeroHigh = 0;
}

void initTimeouts_005E48D8()
{
    sTimeouts_00725700.mInfiniteLow = -1;
    sTimeouts_00725700.mInfiniteHigh = -1;
    sTimeouts_00725700.mZeroLow = 0;
    sTimeouts_00725700.mZeroHigh = 0;
}

void initTimeouts_005E4904()
{
    sTimeouts_00725710.mInfiniteLow = -1;
    sTimeouts_00725710.mInfiniteHigh = -1;
    sTimeouts_00725710.mZeroLow = 0;
    sTimeouts_00725710.mZeroHigh = 0;
}

void initTimeouts_005E4930()
{
    sTimeouts_00714B18.mInfiniteLow = -1;
    sTimeouts_00714B18.mInfiniteHigh = -1;
    sTimeouts_00714B18.mZeroLow = 0;
    sTimeouts_00714B18.mZeroHigh = 0;
}

// The runtime type information of a class: points at its parent's. Nothing in the game asks for it.
void initTypeInfo_005E495C()
{
    sTypeInfo_00716484 = (s32)&sTypeInfo_00716480;
}

void initGxlowStatics()
{
    sGxlowTimeouts.mInfiniteLow = -1;
    sGxlowTimeouts.mInfiniteHigh = -1;
    sGxlowTimeouts.mZeroLow = 0;
    sGxlowTimeouts.mZeroHigh = 0;
    sGspLock.mLock = 0;
    sGspLock.initialize();
    data_007A0438 = 0;
    ((nn::os::CriticalSection*)&data_007A0438)->initialize();
    sGspSession = data_006B47A0;
    sGxSession = data_006B47A0;
    data_00715930 = data_006B47A0;
}

void initRegexLexerStatics()
{
    sRegexLexerTimeouts.mInfiniteLow = -1;
    sRegexLexerTimeouts.mInfiniteHigh = -1;
    sRegexLexerTimeouts.mZeroLow = 0;
    sRegexLexerTimeouts.mZeroHigh = 0;
}

// Sets up nothing: only registers the end of an object that has no constructor.
s32 func_005E4A50()
{
    __aeabi_atexit();
    return (s32)data_007256F4;
}

void initAssertConfigStatics()
{
    sAssertConfigTimeouts.mInfiniteLow = -1;
    sAssertConfigTimeouts.mInfiniteHigh = -1;
    sAssertConfigTimeouts.mZeroLow = 0;
    sAssertConfigTimeouts.mZeroHigh = 0;
    (s32&)sAssertEvent = (s32)data_006F54EC;
    data_0079DB98 = (sead::ListImpl*)&data_0079DB94;
    data_0079DB9C = NULL;
    data_0079DB94 = (sead::ListImpl*)&data_0079DB94;
    __aeabi_atexit();
}

void initTimeouts_005E4AEC()
{
    sTimeouts_00716570.mInfiniteLow = -1;
    sTimeouts_00716570.mInfiniteHigh = -1;
    sTimeouts_00716570.mZeroLow = 0;
    sTimeouts_00716570.mZeroHigh = 0;
}
