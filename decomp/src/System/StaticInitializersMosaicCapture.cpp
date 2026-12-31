#include "System/StaticInitializersMosaicCapture.hpp"

#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorFactories1C.hpp"
#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorFactories3.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorFactories6.hpp"
#include "Actor/ActorFactories7.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorProfileKinds.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/ObjMediumFire.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcGhostGanon.hpp"
#include "Actor/Npc/NpcPriestGirl.hpp"
#include "Actor/Npc/NpcSahasrahla.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Npc/NpcZelda.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojBlockBound.hpp"
#include "Actor/Object/MojCrossBoard.hpp"
#include "Actor/Object/MojTileTornado.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjScarecrow.hpp"
#include "Actor/Object/ObjTainonWall.hpp"
#include "Actor/Object/WaterModelBase.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/TagDoorOpenCloseChecker.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Library/GxCommands.hpp"
#include "Math/Angle.hpp"
#include "Minigame/MiniGameRSMgr.hpp"
#include "Minigame/MiniGameRSObj.hpp"
#include "Minigame/MiniGameRSPot.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays1.hpp"
#include "System/StaticArrays13.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays17.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticArrays3.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern f32 sTainonWallBaseScale;
extern TimeoutConstants sArrowPanes43Timeouts;
extern TimeoutConstants sTimeouts_0070B718;
extern TimeoutConstants sArrowPanes38Timeouts;
extern TimeoutConstants sTimeouts_0070B788;
extern TimeoutConstants sMosaicCaptureTimeouts;
extern TimeoutConstants sTimeouts_0070B7F0;
extern TimeoutConstants sTimeouts_0070B868;
extern TimeoutConstants sCullingMgrTimeouts;
extern TimeoutConstants sTimeouts_0070B9B0;
extern TimeoutConstants sDarkLightFollowerTimeouts;
extern TimeoutConstants sMojBlockBoundTimeouts;
extern TimeoutConstants sMojCrossBoardTimeouts;
extern TimeoutConstants sMojDoorSwitchTimeouts;
extern TimeoutConstants sMojFloorBreakTimeouts;
extern TimeoutConstants sMojHeartPaintTimeouts;
extern TimeoutConstants sMojRupeePaintTimeouts;
extern TimeoutConstants sMojStatueHintTimeouts;
extern TimeoutConstants sMojSwitchPullTimeouts;
extern TimeoutConstants sMojSwitchStepTimeouts;
extern TimeoutConstants sMojSwitchTileTimeouts;
extern TimeoutConstants sMojTrialModelTimeouts;
extern TimeoutConstants sMojWaterModelTimeouts;
extern TimeoutConstants sMapPartsFixedTimeouts;
extern TimeoutConstants sMapSagesPlaceTimeouts;
extern TimeoutConstants sTimeouts_0070D7F0;
extern TimeoutConstants sMiniGameRSMgrTimeouts;
extern TimeoutConstants sMiniGameRSObjTimeouts;
extern TimeoutConstants sMiniGameRSPotTimeouts;
extern TimeoutConstants sNpcGhostGanonTimeouts;
extern u8 data_0070E064[];
extern u8 data_0070E070[];
extern u8 data_0070E07C[];
extern TimeoutConstants sNpcPriestGirlTimeouts;
extern u8 data_0070EA14[];
extern u8 data_0070EA20[];
extern u8 data_0070EA2C[];
extern TimeoutConstants sNpcSahasrahlaTimeouts;
extern u8 data_0070EB24[];
extern u8 data_0070EB30[];
extern u8 data_0070EB3C[];
extern u8 data_0070EB48[];
extern u8 data_0070EB54[];
extern TimeoutConstants sNpcShadowLinkTimeouts;
extern u8 data_0070EB8C[];
extern u8 data_0070EB98[];
extern u8 data_0070EBA4[];
extern TimeoutConstants sObjBowOfLightTimeouts;
extern TimeoutConstants sObjFirePillarTimeouts;
extern TimeoutConstants sObjGtEvSwordATimeouts;
extern TimeoutConstants sObjGtEvSwordBTimeouts;
extern TimeoutConstants sObjLittleBirdTimeouts;
extern s32 data_0070F740;
extern s32 data_0070F744;
extern s32 data_0070F748;
extern TimeoutConstants sObjMapleBroomTimeouts;
extern TimeoutConstants sObjMediumFireTimeouts;
extern TimeoutConstants sObjMeganeLavaTimeouts;
extern TimeoutConstants sObjSandNeedleTimeouts;
extern TimeoutConstants sObjSandPillarTimeouts;
extern TimeoutConstants sObjTainonWallTimeouts;
extern TimeoutConstants sObjTurtleTurnTimeouts;
extern TimeoutConstants sObjTurtleWallTimeouts;
extern TimeoutConstants sArrowPanes10Timeouts;
extern s32 data_00711CF0;
extern TimeoutConstants sPlayerRSTimeouts;
extern TimeoutConstants sGameSound3DEngineTimeouts;
extern TimeoutConstants sBgmTimeouts;
extern TimeoutConstants sTimeouts_00711F00;
extern const char* sLocationBgmCastleHyrule;
extern const char* sLocationBgmFieldKakariko;
extern const char* sLocationBgmKinSta;
extern TimeoutConstants sEnvSoundMgrTimeouts;
extern const char* data_007122F0;
extern s32 data_007122FC;
extern const char* data_00712308;
extern s32 data_00712328;
extern const char* data_0071239C;
extern const char* data_007123BC;
extern TimeoutConstants sTimeouts_007123E0;
extern TimeoutConstants sTimeouts_007123F0;
extern TimeoutConstants sTimeouts_00712518;
extern TimeoutConstants sSaveThreadTimeouts;
extern TimeoutConstants sTimeouts_007125A0;
extern TimeoutConstants sTagLightFocusTimeouts;
extern TimeoutConstants sTimeouts_007128D0;
extern TimeoutConstants sTimeouts_00712920;
extern TimeoutConstants sTimeouts_00712F98;
extern u8 data_0074F18C[];
extern u8 data_0074F194[];
extern u8 data_0074F19C[];
extern u8 data_0074F540[];
extern u8 data_0074F548[];
extern u8 data_0074F550[];
extern ActionSlotNames sMojBlockBoundActionSlotNames;
extern u8 data_0075072C[];
extern ActorProfile sMojBlockBoundProfile;
extern ActionSlotNames sMojCrossBoardActionSlotNames;
extern u8 data_00752BA4[];
extern ActorProfile sMojCrossBoardProfile;
extern u8 data_00752E08[];
extern u8 data_00752E10[];
extern u8 data_00752E18[];
extern u8 data_00752E28[];
extern u8 data_00752E30[];
extern u8 data_00752E38[];
extern ActionSlotNames sMojDoorSwitchActionSlotNames;
extern u8 data_00755834[];
extern ActorProfile sMojDoorSwitchProfile;
extern ActionSlotNames sMojDoorSwitchGanonActionSlotNames;
extern u8 data_00755A9C[];
extern ActorProfile sMojDoorSwitchGanonProfile;
extern u8 data_00755D00[];
extern u8 data_00755D10[];
extern ActionSlotNames sMojFloorBreakHeraActionSlotNames;
extern u8 data_00757064[];
extern ActorProfile sMojFloorBreakHeraProfile;
extern ActionSlotNames sMojFloorBreakDokuroActionSlotNames;
extern u8 data_007572CC[];
extern ActorProfile sMojFloorBreakDokuroProfile;
extern ActionSlotNames sMojFloorBreakDarkActionSlotNames;
extern u8 data_00757534[];
extern ActorProfile sMojFloorBreakDarkProfile;
extern ActionSlotNames sMojFloorBreakWaterActionSlotNames;
extern u8 data_0075779C[];
extern ActorProfile sMojFloorBreakWaterProfile;
extern ActionSlotNames sMojFloorBreakGanonActionSlotNames;
extern u8 data_00757A04[];
extern ActorProfile sMojFloorBreakGanonProfile;
extern ActionSlotNames sMojHeartPaintActionSlotNames;
extern u8 data_007583C4[];
extern ActorProfile sMojHeartPaintProfile;
extern ActionSlotNames sMojRupeePaintActionSlotNames;
extern u8 data_0075CD30[];
extern ActorProfile sMojRupeePaintProfile;
extern u8 data_0075CF94[];
extern u8 data_0075CF9C[];
extern ActionSlotNames sMojStatueHintActionSlotNames;
extern u8 data_0075DF40[];
extern ActorProfile sMojStatueHintProfile;
extern ActionSlotNames sMojSwitchPullActionSlotNames;
extern u8 data_0075EB48[];
extern ActorProfile sMojSwitchPullProfile;
extern ActionSlotNames sMojSwitchStepActionSlotNames;
extern u8 data_0075EDB0[];
extern ActorProfile sMojSwitchStepProfile;
extern ActionSlotNames sMojSwitchTileDokuroOctagonActionSlotNames;
extern u8 data_0075F280[];
extern ActorProfile sMojSwitchTileDokuroOctagonProfile;
extern ActionSlotNames sMojSwitchTileEastOctagonActionSlotNames;
extern u8 data_0075F4E8[];
extern ActorProfile sMojSwitchTileEastOctagonProfile;
extern ActionSlotNames sMojSwitchTileEastSquareActionSlotNames;
extern u8 data_0075F750[];
extern ActorProfile sMojSwitchTileEastSquareProfile;
extern ActionSlotNames sMojSwitchTileSandOctagonActionSlotNames;
extern u8 data_0075F9B8[];
extern ActorProfile sMojSwitchTileSandOctagonProfile;
extern ActionSlotNames sMojSwitchTileGanonOctagonActionSlotNames;
extern u8 data_0075FC20[];
extern ActorProfile sMojSwitchTileGanonOctagonProfile;
extern ActionSlotNames sMojSwitchTileHagureOctagonActionSlotNames;
extern u8 data_0075FE88[];
extern ActorProfile sMojSwitchTileHagureOctagonProfile;
extern ActionSlotNames sMojTrialModelActionSlotNames;
extern u8 data_00761BF0[];
extern ActorProfile sMojTrialModelProfile;
extern ActionSlotNames sMojWaterModel1ActionSlotNames;
extern u8 data_007647A8[];
extern ActorProfile sMojWaterModel1Profile;
extern ActionSlotNames sMojWaterModel2ActionSlotNames;
extern u8 data_00764A10[];
extern ActorProfile sMojWaterModel2Profile;
extern ActionSlotNames sMojWaterModel3ActionSlotNames;
extern u8 data_00764C78[];
extern ActorProfile sMojWaterModel3Profile;
extern ActionSlotNames sMojWaterModel4ActionSlotNames;
extern u8 data_00764EE0[];
extern ActorProfile sMojWaterModel4Profile;
extern ActionSlotNames sMojWaterModel5ActionSlotNames;
extern u8 data_00765148[];
extern ActorProfile sMojWaterModel5Profile;
extern ActionSlotNames sMojWaterModel6ActionSlotNames;
extern u8 data_007653B0[];
extern ActorProfile sMojWaterModel6Profile;
extern ActionSlotNames sMojWaterModel7ActionSlotNames;
extern u8 data_00765618[];
extern ActorProfile sMojWaterModel7Profile;
extern ActionSlotNames sMojWaterModel8ActionSlotNames;
extern u8 data_00765880[];
extern ActorProfile sMojWaterModel8Profile;
extern ActionSlotNames sMapPartsFixedActionSlotNames;
extern u8 data_00767924[];
extern ActorProfile sMapPartsFixedProfile;
extern ActionSlotNames sMapSagesPlaceActionSlotNames;
extern u8 data_00767DF4[];
extern ActorProfile sMapSagesPlaceProfile;
extern ActionSlotNames sMiniGameRSMgrActionSlotNames;
extern u8 data_0076F41C[];
extern ActorProfile sMiniGameRSMgrProfile;
extern u8 data_0076F680[];
extern u8 data_0076F688[];
extern u8 data_0076F690[];
extern u8 data_0076F6A0[];
extern u8 data_0076F6A8[];
extern ActionSlotNames sMiniGameRSObjActionSlotNames;
extern u8 data_0076F718[];
extern ActorProfile sMiniGameRSObjProfile;
extern u8 data_0076F97C[];
extern u8 data_0076F984[];
extern u8 data_0076F98C[];
extern s32 data_0076F998;
extern s32 data_0076F99C;
extern ActionSlotNames sMiniGameRSPotActionSlotNames;
extern u8 data_0076FCB4[];
extern ActorProfile sMiniGameRSPotProfile;
extern u8 data_0076FF18[];
extern u8 data_0076FF20[];
extern u8 data_0076FF28[];
extern u8 data_0076FF38[];
extern ActionSlotNames sNpcGhostGanonActionSlotNames;
extern u8 data_00774790[];
extern ActorProfile sNpcGhostGanonProfile;
extern u8 data_007749F4[];
extern u8 data_007749FC[];
extern u8 data_00774A04[];
extern ActionSlotNames sNpcPriestGirlActionSlotNames;
extern u8 data_0077D704[];
extern ActorProfile sNpcPriestGirlProfile;
extern u8 data_0077D968[];
extern u8 data_0077D970[];
extern u8 data_0077D978[];
extern ActionSlotNames sNpcSahasrahlaActionSlotNames;
extern u8 data_0077DC64[];
extern ActorProfile sNpcSahasrahlaProfile;
extern u8 data_0077DEC8[];
extern u8 data_0077DED0[];
extern u8 data_0077DED8[];
extern ActionSlotNames sNpcShadowLinkActionSlotNames;
extern u8 data_0077DF2C[];
extern ActorProfile sNpcShadowLinkProfile;
extern u8 data_0077E190[];
extern u8 data_0077E198[];
extern u8 data_0077E1A0[];
extern ActionSlotNames sObjBowOfLightActionSlotNames;
extern u8 data_007838B4[];
extern ActorProfile sObjBowOfLightProfile;
extern ActionSlotNames sObjFirePillarActionSlotNames;
extern u8 data_00786354[];
extern ActorProfile sObjFirePillarProfile;
extern f32 data_007865B0;
extern f32 data_007865B4;
extern f32 data_007865B8;
extern ActionSlotNames sObjGtEvSwordAActionSlotNames;
extern u8 data_007876B8[];
extern ActorProfile sObjGtEvSwordAProfile;
extern ActionSlotNames sObjGtEvSwordBActionSlotNames;
extern u8 data_00787920[];
extern ActorProfile sObjGtEvSwordBProfile;
extern u8 data_00787B84[];
extern u8 data_00787B8C[];
extern u8 data_00787B9C[];
extern u8 data_00787BA4[];
extern u8 data_00787BAC[];
extern ActionSlotNames sObjLittleBirdActionSlotNames;
extern u8 data_0078A8E0[];
extern ActorProfile sObjLittleBirdProfile;
extern u8 data_0078AB44[];
extern u8 data_0078AB4C[];
extern u8 data_0078AB54[];
extern u8 data_0078AB64[];
extern u8 data_0078AB6C[];
extern u8 data_0078AB74[];
extern u8 data_0078AB7C[];
extern u8 data_0078AB84[];
extern ActionSlotNames sObjMapleBroomActionSlotNames;
extern u8 data_0078B344[];
extern ActorProfile sObjMapleBroomProfile;
extern ActionSlotNames sObjMediumFireActionSlotNames;
extern u8 data_0078B5AC[];
extern ActorProfile sObjMediumFireProfile;
extern ActionSlotNames sObjMeganeLavaActionSlotNames;
extern u8 data_0078CC34[];
extern ActorProfile sObjMeganeLavaProfile;
extern u8 data_0078CE98[];
extern ActionSlotNames sObjSandNeedleActionSlotNames;
extern u8 data_00791180[];
extern ActorProfile sObjSandNeedleProfile;
extern u8 data_007913E4[];
extern u8 data_007913EC[];
extern u8 data_007913F4[];
extern u8 data_007913FC[];
extern u8 data_00791404[];
extern u8 data_0079140C[];
extern u8 data_00791414[];
extern u8 data_0079141C[];
extern u8 data_00791424[];
extern u8 data_0079142C[];
extern u8 data_00791434[];
extern u8 data_0079143C[];
extern u8 data_00791444[];
extern u8 data_0079144C[];
extern u8 data_00791454[];
extern u8 data_0079145C[];
extern u8 data_00791464[];
extern u8 data_0079146C[];
extern u8 data_00791474[];
extern u8 data_0079147C[];
extern u8 data_00791484[];
extern u8 data_0079148C[];
extern u8 data_00791494[];
extern u8 data_0079149C[];
extern u8 data_007914A4[];
extern u8 data_007914AC[];
extern u8 data_007914B4[];
extern u8 data_007914BC[];
extern u8 data_007914C4[];
extern u8 data_007914CC[];
extern u8 data_007914D4[];
extern ActionSlotNames sObjSandPillarActionSlotNames;
extern u8 data_007914E8[];
extern ActorProfile sObjSandPillarProfile;
extern ActionSlotNames sObjTainonWallActionSlotNames;
extern u8 data_007941DC[];
extern ActorProfile sObjTainonWallProfile;
extern ActionSlotNames sEnemyTainonFakeActionSlotNames;
extern u8 data_00794444[];
extern ActorProfile sEnemyTainonFakeProfile;
extern ActionSlotNames sObjTurtleTurnActionSlotNames;
extern u8 data_00795130[];
extern ActorProfile sObjTurtleTurnProfile;
extern u8 data_00795394[];
extern u8 data_0079539C[];
extern u8 data_007953A4[];
extern u8 data_007953B4[];
extern u8 data_007953BC[];
extern u8 data_007953C4[];
extern u8 data_007953CC[];
extern u8 data_007953D4[];
extern ActionSlotNames sObjTurtleWallActionSlotNames;
extern u8 data_007953E8[];
extern ActorProfile sObjTurtleWallProfile;
extern u8 data_0079564C[];
extern u8 data_00795654[];
extern u8 data_0079565C[];
extern u8 data_0079566C[];
extern u8 data_00795674[];
extern u8 data_0079567C[];
extern u8 data_00795684[];
extern u8 data_0079568C[];
extern u8 data_00795694[];
extern u8 data_0079610C[];
extern u8 data_00796114[];
extern u8 data_0079611C[];
extern u8 data_00796594[];
extern u8 data_0079659C[];
extern u8 data_007965A4[];
extern ActionSlotNames sTagLightFocusActionSlotNames;
extern u8 data_00799B00[];
extern ActorProfile sTagLightFocusProfile;

void initArrowPaneNames43()
{
    sArrowPanes43Timeouts.mInfiniteLow = -1;
    sArrowPanes43Timeouts.mInfiniteHigh = -1;
    sArrowPanes43Timeouts.mZeroLow = 0;
    sArrowPanes43Timeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames43) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0074F18C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0074F194) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0074F19C) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005BD6DC()
{
    sTimeouts_0070B718.mInfiniteLow = -1;
    sTimeouts_0070B718.mInfiniteHigh = -1;
    sTimeouts_0070B718.mZeroLow = 0;
    sTimeouts_0070B718.mZeroHigh = 0;
}

void initArrowPaneNames38()
{
    sArrowPanes38Timeouts.mInfiniteLow = -1;
    sArrowPanes38Timeouts.mInfiniteHigh = -1;
    sArrowPanes38Timeouts.mZeroLow = 0;
    sArrowPanes38Timeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames38) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0074F540) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0074F548) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0074F550) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005BD7B8()
{
    sTimeouts_0070B788.mInfiniteLow = -1;
    sTimeouts_0070B788.mInfiniteHigh = -1;
    sTimeouts_0070B788.mZeroLow = 0;
    sTimeouts_0070B788.mZeroHigh = 0;
}

void initMosaicCaptureStatics()
{
    sMosaicCaptureTimeouts.mInfiniteLow = -1;
    sMosaicCaptureTimeouts.mInfiniteHigh = -1;
    sMosaicCaptureTimeouts.mZeroLow = 0;
    sMosaicCaptureTimeouts.mZeroHigh = 0;
    sMosaicStripLines = 0x32;
}

void initTimeouts_005BD814()
{
    sTimeouts_0070B7F0.mInfiniteLow = -1;
    sTimeouts_0070B7F0.mInfiniteHigh = -1;
    sTimeouts_0070B7F0.mZeroLow = 0;
    sTimeouts_0070B7F0.mZeroHigh = 0;
}

void initTimeouts_005BD840()
{
    sTimeouts_0070B868.mInfiniteLow = -1;
    sTimeouts_0070B868.mInfiniteHigh = -1;
    sTimeouts_0070B868.mZeroLow = 0;
    sTimeouts_0070B868.mZeroHigh = 0;
}

void initCullingMgrStatics()
{
    sCullingMgrTimeouts.mInfiniteLow = -1;
    sCullingMgrTimeouts.mInfiniteHigh = -1;
    sCullingMgrTimeouts.mZeroLow = 0;
    sCullingMgrTimeouts.mZeroHigh = 0;
}

void initTimeouts_005BD898()
{
    sTimeouts_0070B9B0.mInfiniteLow = -1;
    sTimeouts_0070B9B0.mInfiniteHigh = -1;
    sTimeouts_0070B9B0.mZeroLow = 0;
    sTimeouts_0070B9B0.mZeroHigh = 0;
}

void initDarkLightFollowerStatics()
{
    sDarkLightFollowerTimeouts.mInfiniteLow = -1;
    sDarkLightFollowerTimeouts.mInfiniteHigh = -1;
    sDarkLightFollowerTimeouts.mZeroLow = 0;
    sDarkLightFollowerTimeouts.mZeroHigh = 0;
}

void initMapPartsFixedStatics()
{
    sMapPartsFixedTimeouts.mInfiniteLow = -1;
    sMapPartsFixedTimeouts.mInfiniteHigh = -1;
    sMapPartsFixedTimeouts.mZeroLow = 0;
    sMapPartsFixedTimeouts.mZeroHigh = 0;
    sMapPartsFixedActionSlotNames.mPtrNum = 0;
    sMapPartsFixedActionSlotNames.mPtrNumMax = 5;
    sMapPartsFixedActionSlotNames.mPtrs = (void**)data_00767924;
    new ((void*)&sMapPartsFixedProfile) ActorProfile((s32)&createMapPartsFixed, cActorId_MapPartsFixed, "MapPartsFixed", (sead::PtrArrayImpl*)&sMapPartsFixedActionSlotNames, "\214\305\222\350\203\175\203\142\203\166\203\160\201\133\203\143" /* 固定マップパーツ */, NULL);
}

void initMapSagesPlaceStatics()
{
    sMapSagesPlaceTimeouts.mInfiniteLow = -1;
    sMapSagesPlaceTimeouts.mInfiniteHigh = -1;
    sMapSagesPlaceTimeouts.mZeroLow = 0;
    sMapSagesPlaceTimeouts.mZeroHigh = 0;
    sMapSagesPlaceActionSlotNames.mPtrNum = 0;
    sMapSagesPlaceActionSlotNames.mPtrNumMax = 5;
    sMapSagesPlaceActionSlotNames.mPtrs = (void**)data_00767DF4;
    new ((void*)&sMapSagesPlaceProfile) ActorProfile((s32)&createMapSagesPlace, cActorId_MapSagesPlace, "MapSagesPlace", (sead::PtrArrayImpl*)&sMapSagesPlaceActionSlotNames, "\214\253\216\322\202\314\212\324[\222\156\214\140]" /* 賢者の間[地形] */, NULL);
}

void initMiniGameRSMgrStatics()
{
    sMiniGameRSMgrTimeouts.mInfiniteLow = -1;
    sMiniGameRSMgrTimeouts.mInfiniteHigh = -1;
    sMiniGameRSMgrTimeouts.mZeroLow = 0;
    sMiniGameRSMgrTimeouts.mZeroHigh = 0;
    new ((void*)sMiniGameRSMgrArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0076F680) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0076F688) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0076F690) sead::SafeString("N_ArrowR_00");
    new ((void*)sMiniGameRSMgrAnimNames) sead::SafeString("wait");
    new ((void*)data_0076F6A0) sead::SafeString("attack");
    new ((void*)data_0076F6A8) sead::SafeString("attack_angry");
    sMiniGameRSPeaceOffset.x = 4.0f;
    sMiniGameRSPeaceOffset.y = 0.0f;
    sMiniGameRSPeaceOffset.z = -4.0f;
    sMiniGameRSPeaceOffset2.x = -4.0f;
    sMiniGameRSPeaceOffset2.y = 0.0f;
    sMiniGameRSPeaceOffset2.z = -4.0f;
    sMiniGameRSCrowlyOffset.x = 12.0f;
    sMiniGameRSCrowlyOffset.y = 2.5f;
    sMiniGameRSCrowlyOffset.z = -3.0f;
    sMiniGameRSCameraOffset.x = 0.0f;
    sMiniGameRSCameraOffset.y = 0.0f;
    sMiniGameRSCameraOffset.z = 0.0f;
    sMiniGameRSCameraParam.mAngleX = 0;
    sMiniGameRSCameraParam.mAngleY = 0;
    sMiniGameRSMgrActionSlotNames.mPtrNum = 0;
    sMiniGameRSMgrActionSlotNames.mPtrNumMax = 5;
    sMiniGameRSMgrActionSlotNames.mPtrs = (void**)data_0076F41C;
    new ((void*)&sMiniGameRSMgrProfile) ActorProfile((s32)&createMiniGameRSMgr, cActorId_MiniGameRSMgr, "MiniGameRSMgr", (sead::PtrArrayImpl*)&sMiniGameRSMgrActionSlotNames, "\203\130\203\136\203\127\203\101\203\200\227\160\203\111\203\116\203\136" /* スタジアム用オクタ */, NULL);
}

void initMiniGameRSObjStatics()
{
    sMiniGameRSObjTimeouts.mInfiniteLow = -1;
    sMiniGameRSObjTimeouts.mInfiniteHigh = -1;
    sMiniGameRSObjTimeouts.mZeroLow = 0;
    sMiniGameRSObjTimeouts.mZeroHigh = 0;
    new ((void*)sMiniGameRSObjArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0076F97C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0076F984) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0076F98C) sead::SafeString("N_ArrowR_00");
    sMiniGameRSObjSpinSpeedX = degToAngle(-20.0f);
    sMiniGameRSObjSpinSpeedY = degToAngle(-5.0f);
    sMiniGameRSObjAnglePerFrame = degToAngle(8.0f);
    sMiniGameRSObjBaseAngle = degToAngle(4.0f);
    sMiniGameRSObjFastAnglePerFrame = degToAngle(16.0f);
    data_0076F998 = 0;
    data_0076F99C = 0;
    sMiniGameRSObjActionSlotNames.mPtrNum = 0;
    sMiniGameRSObjActionSlotNames.mPtrNumMax = 5;
    sMiniGameRSObjActionSlotNames.mPtrs = (void**)data_0076F718;
    new ((void*)&sMiniGameRSObjProfile) ActorProfile((s32)&createMiniGameRSObj, cActorId_MiniGameRSObj, "MiniGameRSObj", (sead::PtrArrayImpl*)&sMiniGameRSObjActionSlotNames, "\203\130\203\136\203\127\203\101\203\200\227\160\203\173\201\133\203\213" /* スタジアム用ボール */, NULL);
}

void initMiniGameRSPotStatics()
{
    sMiniGameRSPotTimeouts.mInfiniteLow = -1;
    sMiniGameRSPotTimeouts.mInfiniteHigh = -1;
    sMiniGameRSPotTimeouts.mZeroLow = 0;
    sMiniGameRSPotTimeouts.mZeroHigh = 0;
    new ((void*)sMiniGameRSPotArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0076FF18) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0076FF20) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0076FF28) sead::SafeString("N_ArrowR_00");
    new ((void*)sMiniGameRSPotMaterialAnimNames) sead::SafeString("on");
    new ((void*)data_0076FF38) sead::SafeString("off");
    sMiniGameRSPotActionSlotNames.mPtrNum = 0;
    sMiniGameRSPotActionSlotNames.mPtrNumMax = 5;
    sMiniGameRSPotActionSlotNames.mPtrs = (void**)data_0076FCB4;
    new ((void*)&sMiniGameRSPotProfile) ActorProfile((s32)&createMiniGameRSPot, cActorId_MiniGameRSPot, "MiniGameRSPot", (sead::PtrArrayImpl*)&sMiniGameRSPotActionSlotNames, "\203\130\203\136\203\127\203\101\203\200\227\160\232\342" /* スタジアム用壺 */, NULL);
}

void initMojBlockBoundStatics()
{
    sMojBlockBoundTimeouts.mInfiniteLow = -1;
    sMojBlockBoundTimeouts.mInfiniteHigh = -1;
    sMojBlockBoundTimeouts.mZeroLow = 0;
    sMojBlockBoundTimeouts.mZeroHigh = 0;
    new ((void*)sMojBlockBoundAnimNames) sead::SafeString("BlockBound");
    sMojBlockBoundActionSlotNames.mPtrNum = 0;
    sMojBlockBoundActionSlotNames.mPtrNumMax = 5;
    sMojBlockBoundActionSlotNames.mPtrs = (void**)data_0075072C;
    new ((void*)&sMojBlockBoundProfile) ActorProfile((s32)&createMojBlockBound, cActorId_MojBlockBound, "MojBlockBound", (sead::PtrArrayImpl*)&sMojBlockBoundActionSlotNames, "\203\173\203\210\203\210\203\223\203\165\203\215\203\142\203\116" /* ボヨヨンブロック */, NULL);
}

void initMojCrossBoardStatics()
{
    sMojCrossBoardTimeouts.mInfiniteLow = -1;
    sMojCrossBoardTimeouts.mInfiniteHigh = -1;
    sMojCrossBoardTimeouts.mZeroLow = 0;
    sMojCrossBoardTimeouts.mZeroHigh = 0;
    new ((void*)sMojCrossBoardArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00752E08) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00752E10) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00752E18) sead::SafeString("N_ArrowR_00");
    new ((void*)sMojCrossBoardModelNames) sead::SafeString("CrossBoard_Lv1");
    new ((void*)data_00752E28) sead::SafeString("CrossBoard_Lv2");
    new ((void*)data_00752E30) sead::SafeString("CrossBoard_Lv3");
    new ((void*)data_00752E38) sead::SafeString("CrossBoard_Lv4");
    new ((void*)&sMojCrossBoardModelName) sead::SafeString("CrossBoard");
    sMojCrossBoardActionSlotNames.mPtrNum = 0;
    sMojCrossBoardActionSlotNames.mPtrNumMax = 5;
    sMojCrossBoardActionSlotNames.mPtrs = (void**)data_00752BA4;
    new ((void*)&sMojCrossBoardProfile) ActorProfile((s32)&createMojCrossBoard, cActorId_MojCrossBoard, "MojCrossBoard", (sead::PtrArrayImpl*)&sMojCrossBoardActionSlotNames, "\202\267\202\352\210\341\202\242\212\305\224\302" /* すれ違い看板 */, NULL);
}

void initMojDoorSwitchStatics()
{
    sMojDoorSwitchTimeouts.mInfiniteLow = -1;
    sMojDoorSwitchTimeouts.mInfiniteHigh = -1;
    sMojDoorSwitchTimeouts.mZeroLow = 0;
    sMojDoorSwitchTimeouts.mZeroHigh = 0;
    new ((void*)sMojDoorSwitchAnimNames) sead::SafeString("open");
    new ((void*)data_00755D00) sead::SafeString("close");
    new ((void*)sMojDoorSwitchMaterialAnimNames) sead::SafeString("open");
    new ((void*)data_00755D10) sead::SafeString("close");
    sMojDoorSwitchActionSlotNames.mPtrNumMax = 5;
    sMojDoorSwitchActionSlotNames.mPtrs = (void**)data_00755834;
    sMojDoorSwitchActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorSwitchProfile) ActorProfile((s32)&createMojDoorSwitch, cActorId_MojDoorSwitch, "MojDoorSwitch", (sead::PtrArrayImpl*)&sMojDoorSwitchActionSlotNames, "\203\130\203\103\203\142\203\140\224\340" /* スイッチ扉 */, NULL);
    sMojDoorSwitchGanonActionSlotNames.mPtrNumMax = 5;
    sMojDoorSwitchGanonActionSlotNames.mPtrs = (void**)data_00755A9C;
    sMojDoorSwitchGanonActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorSwitchGanonProfile) ActorProfile((s32)&createMojDoorSwitchGanon, cActorId_MojDoorSwitchGanon, "MojDoorSwitchGanon", (sead::PtrArrayImpl*)&sMojDoorSwitchGanonActionSlotNames, "\203\130\203\103\203\142\203\140\224\340\201\151\203\215\203\105\203\211\203\213\217\351\201\152" /* スイッチ扉（ロウラル城） */, NULL);
}

void initMojFloorBreakStatics()
{
    sMojFloorBreakTimeouts.mInfiniteLow = -1;
    sMojFloorBreakTimeouts.mInfiniteHigh = -1;
    sMojFloorBreakTimeouts.mZeroLow = 0;
    sMojFloorBreakTimeouts.mZeroHigh = 0;
    sMojFloorBreakHeraActionSlotNames.mPtrNumMax = 5;
    sMojFloorBreakHeraActionSlotNames.mPtrs = (void**)data_00757064;
    sMojFloorBreakHeraActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojFloorBreakHeraProfile) ActorProfile((s32)&createMojFloorBreakHera, cActorId_MojFloorBreakHera, "MojFloorBreakHera", (sead::PtrArrayImpl*)&sMojFloorBreakHeraActionSlotNames, "\224\152\211\363\217\260(\203\167\203\211\202\314\223\203)" /* 破壊床(ヘラの塔) */, NULL);
    sMojFloorBreakDokuroActionSlotNames.mPtrNumMax = 5;
    sMojFloorBreakDokuroActionSlotNames.mPtrs = (void**)data_007572CC;
    sMojFloorBreakDokuroActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojFloorBreakDokuroProfile) ActorProfile((s32)&createMojFloorBreakDokuro, cActorId_MojFloorBreakDokuro, "MojFloorBreakDokuro", (sead::PtrArrayImpl*)&sMojFloorBreakDokuroActionSlotNames, "\224\152\211\363\217\260(\203\150\203\116\203\215\202\314\220\130)" /* 破壊床(ドクロの森) */, NULL);
    sMojFloorBreakDarkActionSlotNames.mPtrNumMax = 5;
    sMojFloorBreakDarkActionSlotNames.mPtrs = (void**)data_00757534;
    sMojFloorBreakDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojFloorBreakDarkProfile) ActorProfile((s32)&createMojFloorBreakDark, cActorId_MojFloorBreakDark, "MojFloorBreakDark", (sead::PtrArrayImpl*)&sMojFloorBreakDarkActionSlotNames, "\224\152\211\363\217\260(\210\305\202\314\220\137\223\141)" /* 破壊床(闇の神殿) */, NULL);
    sMojFloorBreakWaterActionSlotNames.mPtrNumMax = 5;
    sMojFloorBreakWaterActionSlotNames.mPtrs = (void**)data_0075779C;
    sMojFloorBreakWaterActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojFloorBreakWaterProfile) ActorProfile((s32)&createMojFloorBreakWater, cActorId_MojFloorBreakWater, "MojFloorBreakWater", (sead::PtrArrayImpl*)&sMojFloorBreakWaterActionSlotNames, "\224\152\211\363\217\260(\220\205\202\314\202\331\202\261\202\347)" /* 破壊床(水のほこら) */, NULL);
    sMojFloorBreakGanonActionSlotNames.mPtrNumMax = 5;
    sMojFloorBreakGanonActionSlotNames.mPtrs = (void**)data_00757A04;
    sMojFloorBreakGanonActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojFloorBreakGanonProfile) ActorProfile((s32)&createMojFloorBreakGanon, cActorId_MojFloorBreakGanon, "MojFloorBreakGanon", (sead::PtrArrayImpl*)&sMojFloorBreakGanonActionSlotNames, "\224\152\211\363\217\260(\203\215\203\105\203\211\203\213\217\351)" /* 破壊床(ロウラル城) */, NULL);
}

void initMojHeartPaintStatics()
{
    sMojHeartPaintTimeouts.mInfiniteLow = -1;
    sMojHeartPaintTimeouts.mInfiniteHigh = -1;
    sMojHeartPaintTimeouts.mZeroLow = 0;
    sMojHeartPaintTimeouts.mZeroHigh = 0;
    sMojHeartPaintActionSlotNames.mPtrNum = 0;
    sMojHeartPaintActionSlotNames.mPtrNumMax = 5;
    sMojHeartPaintActionSlotNames.mPtrs = (void**)data_007583C4;
    new ((void*)&sMojHeartPaintProfile) ActorProfile((s32)&createMojHeartPaint, cActorId_MojHeartPaint, "MojHeartPaint", (sead::PtrArrayImpl*)&sMojHeartPaintActionSlotNames, "\227\216\217\221\202\253\203\156\201\133\203\147" /* 落書きハート */, NULL);
    new ((void*)sMojHeartPaintMaterialAnimNames) sead::SafeString("HeartPaint");
}

void initMojRupeePaintStatics()
{
    sMojRupeePaintTimeouts.mInfiniteLow = -1;
    sMojRupeePaintTimeouts.mInfiniteHigh = -1;
    sMojRupeePaintTimeouts.mZeroLow = 0;
    sMojRupeePaintTimeouts.mZeroHigh = 0;
    sMojRupeePaintActionSlotNames.mPtrNum = 0;
    sMojRupeePaintActionSlotNames.mPtrNumMax = 5;
    sMojRupeePaintActionSlotNames.mPtrs = (void**)data_0075CD30;
    new ((void*)&sMojRupeePaintProfile) ActorProfile((s32)&createMojRupeePaint, cActorId_MojRupeePaint, "MojRupeePaint", (sead::PtrArrayImpl*)&sMojRupeePaintActionSlotNames, "\227\216\217\221\202\253\203\213\203\163\201\133" /* 落書きルピー */, NULL);
    new ((void*)sMojRupeePaintMaterialAnimNames) sead::SafeString("RupeePaint_green");
    new ((void*)data_0075CF94) sead::SafeString("RupeePaint_blue");
    new ((void*)data_0075CF9C) sead::SafeString("RupeePaint_red");
}

void initMojStatueHintStatics()
{
    sMojStatueHintTimeouts.mInfiniteLow = -1;
    sMojStatueHintTimeouts.mInfiniteHigh = -1;
    sMojStatueHintTimeouts.mZeroLow = 0;
    sMojStatueHintTimeouts.mZeroHigh = 0;
    sMojStatueHintActionSlotNames.mPtrNum = 0;
    sMojStatueHintActionSlotNames.mPtrNumMax = 5;
    sMojStatueHintActionSlotNames.mPtrs = (void**)data_0075DF40;
    new ((void*)&sMojStatueHintProfile) ActorProfile((s32)&createMojStatueHint, cActorId_MojStatueHint, "MojStatueHint", (sead::PtrArrayImpl*)&sMojStatueHintActionSlotNames, "\203\137\203\223\203\127\203\207\203\223\203\161\203\223\203\147\220\316\221\234" /* ダンジョンヒント石像 */, NULL);
}

void initMojSwitchPullStatics()
{
    sMojSwitchPullTimeouts.mInfiniteLow = -1;
    sMojSwitchPullTimeouts.mInfiniteHigh = -1;
    sMojSwitchPullTimeouts.mZeroLow = 0;
    sMojSwitchPullTimeouts.mZeroHigh = 0;
    new ((void*)sMojSwitchPullAnimNames) sead::SafeString("SwitchPull");
    sMojSwitchPullActionSlotNames.mPtrNum = 0;
    sMojSwitchPullActionSlotNames.mPtrNumMax = 5;
    sMojSwitchPullActionSlotNames.mPtrs = (void**)data_0075EB48;
    new ((void*)&sMojSwitchPullProfile) ActorProfile((s32)&createMojSwitchPull, cActorId_MojSwitchPull, "MojSwitchPull", (sead::PtrArrayImpl*)&sMojSwitchPullActionSlotNames, "\210\370\202\253\203\130\203\103\203\142\203\140" /* 引きスイッチ */, NULL);
}

void initMojSwitchStepStatics()
{
    sMojSwitchStepTimeouts.mInfiniteLow = -1;
    sMojSwitchStepTimeouts.mInfiniteHigh = -1;
    sMojSwitchStepTimeouts.mZeroLow = 0;
    sMojSwitchStepTimeouts.mZeroHigh = 0;
    sMojSwitchStepActionSlotNames.mPtrNum = 0;
    sMojSwitchStepActionSlotNames.mPtrNumMax = 5;
    sMojSwitchStepActionSlotNames.mPtrs = (void**)data_0075EDB0;
    new ((void*)&sMojSwitchStepProfile) ActorProfile((s32)&createMojSwitchStep, cActorId_MojSwitchStep, "MojSwitchStep", (sead::PtrArrayImpl*)&sMojSwitchStepActionSlotNames, "\202\323\202\335\203\130\203\103\203\142\203\140" /* ふみスイッチ */, NULL);
}

void initMojSwitchTileStatics()
{
    sMojSwitchTileTimeouts.mInfiniteLow = -1;
    sMojSwitchTileTimeouts.mInfiniteHigh = -1;
    sMojSwitchTileTimeouts.mZeroLow = 0;
    sMojSwitchTileTimeouts.mZeroHigh = 0;
    sMojSwitchTileDokuroOctagonActionSlotNames.mPtrNumMax = 5;
    sMojSwitchTileDokuroOctagonActionSlotNames.mPtrs = (void**)data_0075F280;
    sMojSwitchTileDokuroOctagonActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojSwitchTileDokuroOctagonProfile) ActorProfile((s32)&createMojSwitchTileDokuroOctagon, cActorId_MojSwitchTileDokuroOctagon, "MojSwitchTileDokuroOctagon", (sead::PtrArrayImpl*)&sMojSwitchTileDokuroOctagonActionSlotNames, "\203\136\203\103\203\213\203\130\203\103\203\142\203\140\201\151\203\150\203\116\203\215\202\314\220\130\224\252\212\160\214\140\201\152" /* タイルスイッチ（ドクロの森八角形） */, NULL);
    sMojSwitchTileEastOctagonActionSlotNames.mPtrNumMax = 5;
    sMojSwitchTileEastOctagonActionSlotNames.mPtrs = (void**)data_0075F4E8;
    sMojSwitchTileEastOctagonActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojSwitchTileEastOctagonProfile) ActorProfile((s32)&createMojSwitchTileEastOctagon, cActorId_MojSwitchTileEastOctagon, "MojSwitchTileEastOctagon", (sead::PtrArrayImpl*)&sMojSwitchTileEastOctagonActionSlotNames, "\203\136\203\103\203\213\203\130\203\103\203\142\203\140\201\151\223\214\202\314\220\137\223\141\224\252\212\160\214\140\201\152" /* タイルスイッチ（東の神殿八角形） */, NULL);
    sMojSwitchTileEastSquareActionSlotNames.mPtrNumMax = 5;
    sMojSwitchTileEastSquareActionSlotNames.mPtrs = (void**)data_0075F750;
    sMojSwitchTileEastSquareActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojSwitchTileEastSquareProfile) ActorProfile((s32)&createMojSwitchTileEastSquare, cActorId_MojSwitchTileEastSquare, "MojSwitchTileEastSquare", (sead::PtrArrayImpl*)&sMojSwitchTileEastSquareActionSlotNames, "\203\136\203\103\203\213\203\130\203\103\203\142\203\140\201\151\223\214\202\314\220\137\223\141\216\154\212\160\214\140\201\152" /* タイルスイッチ（東の神殿四角形） */, NULL);
    sMojSwitchTileSandOctagonActionSlotNames.mPtrNumMax = 5;
    sMojSwitchTileSandOctagonActionSlotNames.mPtrs = (void**)data_0075F9B8;
    sMojSwitchTileSandOctagonActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojSwitchTileSandOctagonProfile) ActorProfile((s32)&createMojSwitchTileSandOctagon, cActorId_MojSwitchTileSandOctagon, "MojSwitchTileSandOctagon", (sead::PtrArrayImpl*)&sMojSwitchTileSandOctagonActionSlotNames, "\203\136\203\103\203\213\203\130\203\103\203\142\203\140\201\151\215\273\224\231\202\314\220\137\223\141\224\252\212\160\214\140\201\152" /* タイルスイッチ（砂漠の神殿八角形） */, NULL);
    sMojSwitchTileGanonOctagonActionSlotNames.mPtrNumMax = 5;
    sMojSwitchTileGanonOctagonActionSlotNames.mPtrs = (void**)data_0075FC20;
    sMojSwitchTileGanonOctagonActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojSwitchTileGanonOctagonProfile) ActorProfile((s32)&createMojSwitchTileGanonOctagon, cActorId_MojSwitchTileGanonOctagon, "MojSwitchTileGanonOctagon", (sead::PtrArrayImpl*)&sMojSwitchTileGanonOctagonActionSlotNames, "\203\136\203\103\203\213\203\130\203\103\203\142\203\140\201\151\203\215\203\105\203\211\203\213\217\351\224\252\212\160\214\140\201\152" /* タイルスイッチ（ロウラル城八角形） */, NULL);
    sMojSwitchTileHagureOctagonActionSlotNames.mPtrNumMax = 5;
    sMojSwitchTileHagureOctagonActionSlotNames.mPtrs = (void**)data_0075FE88;
    sMojSwitchTileHagureOctagonActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojSwitchTileHagureOctagonProfile) ActorProfile((s32)&createMojSwitchTileHagureOctagon, cActorId_MojSwitchTileHagureOctagon, "MojSwitchTileHagureOctagon", (sead::PtrArrayImpl*)&sMojSwitchTileHagureOctagonActionSlotNames, "\203\136\203\103\203\213\203\130\203\103\203\142\203\140\201\151\202\315\202\256\202\352\216\322\202\314\203\101\203\127\203\147\224\252\212\160\214\140\201\152" /* タイルスイッチ（はぐれ者のアジト八角形） */, NULL);
}

void initMojTrialModelStatics()
{
    sMojTrialModelTimeouts.mInfiniteLow = -1;
    sMojTrialModelTimeouts.mInfiniteHigh = -1;
    sMojTrialModelTimeouts.mZeroLow = 0;
    sMojTrialModelTimeouts.mZeroHigh = 0;
    sMojTrialModelActionSlotNames.mPtrNum = 0;
    sMojTrialModelActionSlotNames.mPtrNumMax = 5;
    sMojTrialModelActionSlotNames.mPtrs = (void**)data_00761BF0;
    new ((void*)&sMojTrialModelProfile) ActorProfile((s32)&createMojTrialModel, cActorId_MojTrialModel, "MojTrialModel", (sead::PtrArrayImpl*)&sMojTrialModelActionSlotNames, "\202\250\216\216\202\265\203\202\203\146\203\213" /* お試しモデル */, NULL);
}

void initMojWaterModelStatics()
{
    sMojWaterModelTimeouts.mInfiniteLow = -1;
    sMojWaterModelTimeouts.mInfiniteHigh = -1;
    sMojWaterModelTimeouts.mZeroLow = 0;
    sMojWaterModelTimeouts.mZeroHigh = 0;
    sMojWaterModel1SplashOffset.x = 5.3f;
    sMojWaterModel1SplashOffset.y = 0.0f;
    sMojWaterModel1SplashOffset.z = 6.5f;
    sMojWaterModel2SplashOffset.x = -35.7f;
    sMojWaterModel2SplashOffset.y = 0.0f;
    sMojWaterModel2SplashOffset.z = 0.075f;
    sMojWaterModel3SplashOffset.x = 18.8f;
    sMojWaterModel3SplashOffset.y = 0.0f;
    sMojWaterModel3SplashOffset.z = 0.5f;
    sMojWaterModel4SplashOffset.x = 0.0f;
    sMojWaterModel4SplashOffset.y = 0.0f;
    sMojWaterModel4SplashOffset.z = 1.0f;
    sMojWaterModel8SplashOffset.x = 0.0f;
    sMojWaterModel8SplashOffset.y = 0.0f;
    sMojWaterModel8SplashOffset.z = 1.0f;
    sMojWaterModel1ActionSlotNames.mPtrNumMax = 5;
    sMojWaterModel1ActionSlotNames.mPtrs = (void**)data_007647A8;
    sMojWaterModel1ActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWaterModel1Profile) ActorProfile((s32)&createMojWaterModel1, cActorId_MojWaterModel1, "MojWaterModel1", (sead::PtrArrayImpl*)&sMojWaterModel1ActionSlotNames, "\220\205\227\254\203\202\203\146\203\213\202\120" /* 水流モデル１ */, NULL);
    sMojWaterModel2ActionSlotNames.mPtrs = (void**)data_00764A10;
    sMojWaterModel2ActionSlotNames.mPtrNumMax = 5;
    sMojWaterModel2ActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWaterModel2Profile) ActorProfile((s32)&createMojWaterModel2, cActorId_MojWaterModel2, "MojWaterModel2", (sead::PtrArrayImpl*)&sMojWaterModel2ActionSlotNames, "\220\205\227\254\203\202\203\146\203\213\202\121" /* 水流モデル２ */, NULL);
    sMojWaterModel3ActionSlotNames.mPtrNumMax = 5;
    sMojWaterModel3ActionSlotNames.mPtrs = (void**)data_00764C78;
    sMojWaterModel3ActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWaterModel3Profile) ActorProfile((s32)&createMojWaterModel3, cActorId_MojWaterModel3, "MojWaterModel3", (sead::PtrArrayImpl*)&sMojWaterModel3ActionSlotNames, "\220\205\227\254\203\202\203\146\203\213\202\122" /* 水流モデル３ */, NULL);
    sMojWaterModel4ActionSlotNames.mPtrNumMax = 5;
    sMojWaterModel4ActionSlotNames.mPtrs = (void**)data_00764EE0;
    sMojWaterModel4ActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWaterModel4Profile) ActorProfile((s32)&createMojWaterModel4, cActorId_MojWaterModel4, "MojWaterModel4", (sead::PtrArrayImpl*)&sMojWaterModel4ActionSlotNames, "\220\205\227\254\203\202\203\146\203\213\202\123" /* 水流モデル４ */, NULL);
    sMojWaterModel5ActionSlotNames.mPtrNumMax = 5;
    sMojWaterModel5ActionSlotNames.mPtrs = (void**)data_00765148;
    sMojWaterModel5ActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWaterModel5Profile) ActorProfile((s32)&createMojWaterModel5, cActorId_MojWaterModel5, "MojWaterModel5", (sead::PtrArrayImpl*)&sMojWaterModel5ActionSlotNames, "\220\205\227\254\203\202\203\146\203\213\202\124" /* 水流モデル５ */, NULL);
    sMojWaterModel6ActionSlotNames.mPtrNumMax = 5;
    sMojWaterModel6ActionSlotNames.mPtrs = (void**)data_007653B0;
    sMojWaterModel6ActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWaterModel6Profile) ActorProfile((s32)&createMojWaterModel6, cActorId_MojWaterModel6, "MojWaterModel6", (sead::PtrArrayImpl*)&sMojWaterModel6ActionSlotNames, "\220\205\227\254\203\202\203\146\203\213\202\125" /* 水流モデル６ */, NULL);
    sMojWaterModel7ActionSlotNames.mPtrNumMax = 5;
    sMojWaterModel7ActionSlotNames.mPtrs = (void**)data_00765618;
    sMojWaterModel7ActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWaterModel7Profile) ActorProfile((s32)&createMojWaterModel7, cActorId_MojWaterModel7, "MojWaterModel7", (sead::PtrArrayImpl*)&sMojWaterModel7ActionSlotNames, "\220\205\227\254\203\202\203\146\203\213\202\126" /* 水流モデル７ */, NULL);
    sMojWaterModel8ActionSlotNames.mPtrNumMax = 5;
    sMojWaterModel8ActionSlotNames.mPtrs = (void**)data_00765880;
    sMojWaterModel8ActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWaterModel8Profile) ActorProfile((s32)&createMojWaterModel8, cActorId_MojWaterModel8, "MojWaterModel8", (sead::PtrArrayImpl*)&sMojWaterModel8ActionSlotNames, "\220\205\227\254\203\202\203\146\203\213\202\127" /* 水流モデル８ */, NULL);
}

void initTimeouts_005BF920()
{
    sTimeouts_0070D7F0.mInfiniteLow = -1;
    sTimeouts_0070D7F0.mInfiniteHigh = -1;
    sTimeouts_0070D7F0.mZeroLow = 0;
    sTimeouts_0070D7F0.mZeroHigh = 0;
}

void initNpcGhostGanonStatics()
{
    sNpcGhostGanonTimeouts.mInfiniteLow = -1;
    sNpcGhostGanonTimeouts.mInfiniteHigh = -1;
    sNpcGhostGanonTimeouts.mZeroLow = 0;
    sNpcGhostGanonTimeouts.mZeroHigh = 0;
    new ((void*)sNpcGhostGanonArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007749F4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007749FC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00774A04) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcGhostGanonAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E064) sead::SafeString("talk");
    new ((void*)data_0070E070) sead::SafeString("step");
    new ((void*)data_0070E07C) sead::SafeString("walk");
    sNpcGhostGanonParam.mWalkSpeed = 0.04f;
    sNpcGhostGanonParam.mScale = 1.0f;
    sNpcGhostGanonParam.mLookTurnMin = 1.5f;
    sNpcGhostGanonParam.mLookTurnMax = 5.0f;
    sNpcGhostGanonParam.mLookDistance = 3.0f;
    sNpcGhostGanonParam.mInteractRadius = 1.25f;
    sNpcGhostGanonParam.mBlendFrames = 0xA;
    sNpcGhostGanonParam.mLookAngle = 0x5F;
    sNpcGhostGanonParam.mTalkAngle = 0xB4;
    sNpcGhostGanonParam.mCameraPitch = 0xEE;
    sNpcGhostGanonParam.mMinHeadPitch = 0xEC;
    sNpcGhostGanonParam.mMaxHeadPitch = 0xF;
    sNpcGhostGanonParam.mMaxHeadYaw = 0x32;
    sNpcGhostGanonParam.mMaxSpineYaw = 0x1E;
    new ((void*)&sNpcGhostGanonSubModelJointName) sead::SafeString("HandR");
    sNpcGhostGanonActionSlotNames.mPtrNum = 0;
    sNpcGhostGanonActionSlotNames.mPtrNumMax = 5;
    sNpcGhostGanonActionSlotNames.mPtrs = (void**)data_00774790;
    new ((void*)&sNpcGhostGanonProfile) ActorProfile((s32)&createNpcGhostGanon, cActorId_NpcGhostGanon, "NpcGhostGanon", (sead::PtrArrayImpl*)&sNpcGhostGanonActionSlotNames, "\203\123\201\133\203\130\203\147\203\113\203\155\203\223" /* ゴーストガノン */, NULL);
}

void initNpcPriestGirlStatics()
{
    sNpcPriestGirlTimeouts.mInfiniteLow = -1;
    sNpcPriestGirlTimeouts.mInfiniteHigh = -1;
    sNpcPriestGirlTimeouts.mZeroLow = 0;
    sNpcPriestGirlTimeouts.mZeroHigh = 0;
    new ((void*)sNpcPriestGirlArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0077D968) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077D970) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0077D978) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcPriestGirlAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EA14) sead::SafeString("talk");
    new ((void*)data_0070EA20) sead::SafeString("step");
    new ((void*)data_0070EA2C) sead::SafeString("walk");
    sNpcPriestGirlParam.mWalkSpeed = 0.04f;
    sNpcPriestGirlParam.mScale = 1.0f;
    sNpcPriestGirlParam.mLookTurnMin = 1.5f;
    sNpcPriestGirlParam.mLookTurnMax = 5.0f;
    sNpcPriestGirlParam.mLookDistance = 3.0f;
    sNpcPriestGirlParam.mInteractRadius = 1.2f;
    sNpcPriestGirlParam.mBlendFrames = 0xF;
    sNpcPriestGirlParam.mLookAngle = 0x5F;
    sNpcPriestGirlParam.mTalkAngle = 0xB4;
    sNpcPriestGirlParam.mCameraPitch = -0x14;
    sNpcPriestGirlParam.mMinHeadPitch = -0x14;
    sNpcPriestGirlParam.mMaxHeadPitch = 0xF;
    sNpcPriestGirlParam.mMaxHeadYaw = 0x1E;
    sNpcPriestGirlParam.mMaxSpineYaw = 0x19;
    sNpcPriestGirlActionSlotNames.mPtrNum = 0;
    sNpcPriestGirlActionSlotNames.mPtrNumMax = 5;
    sNpcPriestGirlActionSlotNames.mPtrs = (void**)data_0077D704;
    new ((void*)&sNpcPriestGirlProfile) ActorProfile((s32)&createNpcPriestGirl, cActorId_NpcPriestGirl, "NpcPriestGirl", (sead::PtrArrayImpl*)&sNpcPriestGirlActionSlotNames, "\203\126\203\130\203\136\201\133" /* シスター */, NULL);
}

void initNpcSahasrahlaStatics()
{
    sNpcSahasrahlaTimeouts.mInfiniteLow = -1;
    sNpcSahasrahlaTimeouts.mInfiniteHigh = -1;
    sNpcSahasrahlaTimeouts.mZeroLow = 0;
    sNpcSahasrahlaTimeouts.mZeroHigh = 0;
    new ((void*)sNpcSahasrahlaArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0077DEC8) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077DED0) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0077DED8) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcSahasrahlaAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EB24) sead::SafeString("talk");
    new ((void*)data_0070EB30) sead::SafeString("step");
    new ((void*)data_0070EB3C) sead::SafeString("walk");
    new ((void*)data_0070EB48) sead::SafeString("sleep");
    new ((void*)data_0070EB54) sead::SafeString("run");
    sNpcSahasrahlaParam.mWalkSpeed = 0.04f;
    sNpcSahasrahlaParam.mScale = 1.0f;
    sNpcSahasrahlaParam.mLookTurnMin = 1.5f;
    sNpcSahasrahlaParam.mLookTurnMax = 5.0f;
    sNpcSahasrahlaParam.mLookDistance = 2.5f;
    sNpcSahasrahlaParam.mInteractRadius = 1.2f;
    sNpcSahasrahlaParam.mBlendFrames = 0x12;
    sNpcSahasrahlaParam.mLookAngle = 0x5F;
    sNpcSahasrahlaParam.mTalkAngle = 0xB4;
    sNpcSahasrahlaParam.mCameraPitch = 0xEE;
    sNpcSahasrahlaParam.mMinHeadPitch = 0xEC;
    sNpcSahasrahlaParam.mMaxHeadPitch = 0xF;
    sNpcSahasrahlaParam.mMaxHeadYaw = 0x32;
    sNpcSahasrahlaParam.mMaxSpineYaw = 0xA;
    s32 angleX = degToAngle(40.0f);
    sNpcSahasrahlaCameraStartAngleX = angleX;
    s32 angleY = degToAngle(0.0f);
    sNpcSahasrahlaCameraStartAngleY = angleY;
    sNpcSahasrahlaCameraStartOffset.x = 0.0f;
    sNpcSahasrahlaCameraStartOffset.y = 0.0f;
    sNpcSahasrahlaCameraStartOffset.z = 0.0f;
    sNpcSahasrahlaCameraEndAngleX = angleX;
    sNpcSahasrahlaCameraEndAngleY = angleY;
    sNpcSahasrahlaCameraEndOffset.x = 0.0f;
    sNpcSahasrahlaCameraEndOffset.y = 0.0f;
    sNpcSahasrahlaCameraEndOffset.z = 3.0f;
    sNpcSahasrahlaActionSlotNames.mPtrNum = 0;
    sNpcSahasrahlaActionSlotNames.mPtrNumMax = 5;
    sNpcSahasrahlaActionSlotNames.mPtrs = (void**)data_0077DC64;
    new ((void*)&sNpcSahasrahlaProfile) ActorProfile((s32)&createNpcSahasrahla, cActorId_NpcSahasrahla, "NpcSahasrahla", (sead::PtrArrayImpl*)&sNpcSahasrahlaActionSlotNames, "\203\124\203\156\203\130\203\211\201\133\203\211" /* サハスラーラ */, NULL);
}

void initNpcShadowLinkStatics()
{
    sNpcShadowLinkTimeouts.mInfiniteLow = -1;
    sNpcShadowLinkTimeouts.mInfiniteHigh = -1;
    sNpcShadowLinkTimeouts.mZeroLow = 0;
    sNpcShadowLinkTimeouts.mZeroHigh = 0;
    new ((void*)sNpcShadowLinkArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0077E190) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077E198) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0077E1A0) sead::SafeString("N_ArrowR_00");
    new ((void*)&sNpcShadowLinkHeadJointName) sead::SafeString("head_jnt");
    new ((void*)&sNpcShadowLinkSpineJointName) sead::SafeString("chest_jnt");
    new ((void*)sNpcShadowLinkAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EB8C) sead::SafeString("talk");
    new ((void*)data_0070EB98) sead::SafeString("step");
    new ((void*)data_0070EBA4) sead::SafeString("walk");
    sNpcShadowLinkParam.mWalkSpeed = 0.02f;
    sNpcShadowLinkParam.mScale = 1.0f;
    sNpcShadowLinkParam.mLookTurnMin = 1.5f;
    sNpcShadowLinkParam.mLookTurnMax = 5.0f;
    sNpcShadowLinkParam.mLookDistance = 3.0f;
    sNpcShadowLinkParam.mInteractRadius = 1.0f;
    sNpcShadowLinkParam.mBlendFrames = 0xA;
    sNpcShadowLinkParam.mLookAngle = 0x5F;
    sNpcShadowLinkParam.mTalkAngle = 0xB4;
    sNpcShadowLinkParam.mCameraPitch = -0x12;
    sNpcShadowLinkParam.mMinHeadPitch = -0x14;
    sNpcShadowLinkParam.mMaxHeadPitch = 0xF;
    sNpcShadowLinkParam.mMaxHeadYaw = 0x32;
    sNpcShadowLinkParam.mMaxSpineYaw = 0x1E;
    sNpcShadowLinkModelInfo.mType = 0;
    sNpcShadowLinkModelInfo.mModelIndex = -1;
    sNpcShadowLinkModelInfo.mIndex = 0;
    sNpcShadowLinkModelInfo.mInteractShapeIndex = 1;
    sNpcShadowLinkModelInfo.unkD = 1;
    sNpcShadowLinkActionSlotNames.mPtrNum = 0;
    sNpcShadowLinkActionSlotNames.mPtrNumMax = 5;
    sNpcShadowLinkActionSlotNames.mPtrs = (void**)data_0077DF2C;
    new ((void*)&sNpcShadowLinkProfile) ActorProfile((s32)&createNpcShadowLink, cActorId_NpcShadowLink, "NpcShadowLink", (sead::PtrArrayImpl*)&sNpcShadowLinkActionSlotNames, "NPC\203\126\203\203\203\150\203\105\203\212\203\223\203\116" /* NPCシャドウリンク */, NULL);
}

void initObjBowOfLightStatics()
{
    sObjBowOfLightTimeouts.mInfiniteLow = -1;
    sObjBowOfLightTimeouts.mInfiniteHigh = -1;
    sObjBowOfLightTimeouts.mZeroLow = 0;
    sObjBowOfLightTimeouts.mZeroHigh = 0;
    sObjBowOfLightAngleOffset[0] = degToAngle(90.0f);
    sObjBowOfLightAngleOffset[1] = degToAngle(0.0f);
    sObjBowOfLightAngleOffset[2] = degToAngle(30.0f);
    sObjBowOfLightActionSlotNames.mPtrNum = 0;
    sObjBowOfLightActionSlotNames.mPtrNumMax = 5;
    sObjBowOfLightActionSlotNames.mPtrs = (void**)data_007838B4;
    new ((void*)&sObjBowOfLightProfile) ActorProfile((s32)&createObjBowOfLight, cActorId_ObjBowOfLight, "ObjBowOfLight", (sead::PtrArrayImpl*)&sObjBowOfLightActionSlotNames, "\214\365\202\314\213\174\226\356" /* 光の弓矢 */, NULL);
}

void initObjFirePillarStatics()
{
    sObjFirePillarTimeouts.mInfiniteLow = -1;
    sObjFirePillarTimeouts.mInfiniteHigh = -1;
    sObjFirePillarTimeouts.mZeroLow = 0;
    sObjFirePillarTimeouts.mZeroHigh = 0;
    data_007865B0 = 0.0f;
    data_007865B4 = 0.0f;
    data_007865B8 = 0.0f;
    sObjFirePillarWaveSpeed = degToAngle(15.0f);
    sObjFirePillarActionSlotNames.mPtrNum = 0;
    sObjFirePillarActionSlotNames.mPtrNumMax = 5;
    sObjFirePillarActionSlotNames.mPtrs = (void**)data_00786354;
    new ((void*)&sObjFirePillarProfile) ActorProfile((s32)&createObjFirePillar, cActorId_ObjFirePillar, "ObjFirePillar", (sead::PtrArrayImpl*)&sObjFirePillarActionSlotNames, "\211\316\222\214" /* 火柱 */, NULL);
}

void initObjGtEvSwordAStatics()
{
    sObjGtEvSwordATimeouts.mInfiniteLow = -1;
    sObjGtEvSwordATimeouts.mInfiniteHigh = -1;
    sObjGtEvSwordATimeouts.mZeroLow = 0;
    sObjGtEvSwordATimeouts.mZeroHigh = 0;
    sObjGtEvSwordAActionSlotNames.mPtrNum = 0;
    sObjGtEvSwordAActionSlotNames.mPtrNumMax = 5;
    sObjGtEvSwordAActionSlotNames.mPtrs = (void**)data_007876B8;
    new ((void*)&sObjGtEvSwordAProfile) ActorProfile((s32)&createObjGtEvSwordA, cActorId_ObjGtEvSwordA, "ObjGtEvSwordA", (sead::PtrArrayImpl*)&sObjGtEvSwordAActionSlotNames, "\226\131\202\352\225\250\202\314\214\225" /* 忘れ物の剣 */, NULL);
}

void initObjGtEvSwordBStatics()
{
    sObjGtEvSwordBTimeouts.mInfiniteLow = -1;
    sObjGtEvSwordBTimeouts.mInfiniteHigh = -1;
    sObjGtEvSwordBTimeouts.mZeroLow = 0;
    sObjGtEvSwordBTimeouts.mZeroHigh = 0;
    new ((void*)sObjGtEvSwordBArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00787B9C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00787BA4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00787BAC) sead::SafeString("N_ArrowR_00");
    new ((void*)sObjGtEvSwordBAnimNames) sead::SafeString("up");
    new ((void*)data_00787B84) sead::SafeString("scale");
    new ((void*)data_00787B8C) sead::SafeString("down");
    sObjGtEvSwordBActionSlotNames.mPtrNum = 0;
    sObjGtEvSwordBActionSlotNames.mPtrNumMax = 5;
    sObjGtEvSwordBActionSlotNames.mPtrs = (void**)data_00787920;
    new ((void*)&sObjGtEvSwordBProfile) ActorProfile((s32)&createObjGtEvSwordB, cActorId_ObjGtEvSwordB, "ObjGtEvSwordB", (sead::PtrArrayImpl*)&sObjGtEvSwordBActionSlotNames, "\203\175\203\130\203\136\201\133\203\134\201\133\203\150" /* マスターソード */, NULL);
}

void initObjLittleBirdStatics()
{
    sObjLittleBirdTimeouts.mInfiniteLow = -1;
    sObjLittleBirdTimeouts.mInfiniteHigh = -1;
    sObjLittleBirdTimeouts.mZeroLow = 0;
    sObjLittleBirdTimeouts.mZeroHigh = 0;
    new ((void*)sObjLittleBirdArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0078AB44) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0078AB4C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0078AB54) sead::SafeString("N_ArrowR_00");
    sLittleBirdFlyTilt = degToAngle(10.0f);
    new ((void*)sObjLittleBirdAnimNames) sead::SafeString("fly");
    new ((void*)data_0078AB64) sead::SafeString("glide");
    new ((void*)data_0078AB6C) sead::SafeString("landing");
    new ((void*)data_0078AB74) sead::SafeString("wait");
    new ((void*)data_0078AB7C) sead::SafeString("grooming");
    new ((void*)data_0078AB84) sead::SafeString("hopping");
    new ((void*)sObjLittleBirdMaterialAnimNames) sead::SafeString("LittleBird");
    sObjLittleBirdActionSlotNames.mPtrNum = 0;
    sObjLittleBirdActionSlotNames.mPtrNumMax = 5;
    sObjLittleBirdActionSlotNames.mPtrs = (void**)data_0078A8E0;
    new ((void*)&sObjLittleBirdProfile) ActorProfile((s32)&createObjLittleBird, cActorId_ObjLittleBird, "ObjLittleBird", (sead::PtrArrayImpl*)&sObjLittleBirdActionSlotNames, "\217\254\222\271" /* 小鳥 */, NULL);
}

void initObjMapleBroomStatics()
{
    sObjMapleBroomTimeouts.mInfiniteLow = -1;
    sObjMapleBroomTimeouts.mInfiniteHigh = -1;
    sObjMapleBroomTimeouts.mZeroLow = 0;
    sObjMapleBroomTimeouts.mZeroHigh = 0;
    s32 zeroAngle = degToAngle(0.0f);
    data_0070F740 = zeroAngle;
    data_0070F744 = zeroAngle;
    data_0070F748 = zeroAngle;
    sObjMapleBroomActionSlotNames.mPtrNum = 0;
    sObjMapleBroomActionSlotNames.mPtrNumMax = 5;
    sObjMapleBroomActionSlotNames.mPtrs = (void**)data_0078B344;
    new ((void*)&sObjMapleBroomProfile) ActorProfile((s32)&createObjMapleBroom, cActorId_ObjMapleBroom, "ObjMapleBroom", (sead::PtrArrayImpl*)&sObjMapleBroomActionSlotNames, "\203\101\203\103\203\212\203\223\202\314\342\264" /* アイリンの箒 */, NULL);
}

void initObjMediumFireStatics()
{
    sObjMediumFireTimeouts.mInfiniteLow = -1;
    sObjMediumFireTimeouts.mInfiniteHigh = -1;
    sObjMediumFireTimeouts.mZeroLow = 0;
    sObjMediumFireTimeouts.mZeroHigh = 0;
    sMediumFireArcSize.x = 1.2f;
    sMediumFireArcSize.y = 1.5f;
    sMediumFireArcSize.z = 3.0f;
    sMediumFireArcStep = degToAngle(22.5f);
    sMediumFireWallSize.x = 1.2f;
    sMediumFireWallSize.y = 1.5f;
    sMediumFireWallSize.z = 3.0f;
    sMediumFireSingleSize.x = 1.2f;
    sMediumFireSingleSize.y = 1.5f;
    sMediumFireSingleSize.z = 3.0f;
    sMediumFireSingleStep = degToAngle(20.0f);
    sMediumFireSingleRange = degToAngle(10.0f);
    sObjMediumFireActionSlotNames.mPtrNum = 0;
    sObjMediumFireActionSlotNames.mPtrNumMax = 5;
    sObjMediumFireActionSlotNames.mPtrs = (void**)data_0078B5AC;
    new ((void*)&sObjMediumFireProfile) ActorProfile((s32)&createObjMediumFire, cActorId_ObjMediumFire, "ObjMediumFire", (sead::PtrArrayImpl*)&sObjMediumFireActionSlotNames, "\203\201\203\146\203\102\203\105\203\200\202\314\211\212\226\202\226\100" /* メディウムの炎魔法 */, NULL);
}

void initObjMeganeLavaStatics()
{
    sObjMeganeLavaTimeouts.mInfiniteLow = -1;
    sObjMeganeLavaTimeouts.mInfiniteHigh = -1;
    sObjMeganeLavaTimeouts.mZeroLow = 0;
    sObjMeganeLavaTimeouts.mZeroHigh = 0;
    new ((void*)sObjMeganeLavaAnimNames) sead::SafeString("Wait");
    new ((void*)data_0078CE98) sead::SafeString("Erupton");
    sMeganeLavaCameraAngleX = degToAngle(40.0f);
    sMeganeLavaCameraAngleY = degToAngle(0.0f);
    sMeganeLavaCameraOffset.x = 0.0f;
    sMeganeLavaCameraOffset.y = 1.0f;
    sMeganeLavaCameraOffset.z = 0.0f;
    sObjMeganeLavaActionSlotNames.mPtrNum = 0;
    sObjMeganeLavaActionSlotNames.mPtrNumMax = 5;
    sObjMeganeLavaActionSlotNames.mPtrs = (void**)data_0078CC34;
    new ((void*)&sObjMeganeLavaProfile) ActorProfile((s32)&createObjMeganeLava, cActorId_ObjMeganeLava, "ObjMeganeLava", (sead::PtrArrayImpl*)&sObjMeganeLavaActionSlotNames, "\211\316\216\122\222\145\203\175\203\154\201\133\203\127\203\203" /* 火山弾マネージャ */, NULL);
}

void initObjSandNeedleStatics()
{
    sObjSandNeedleTimeouts.mInfiniteLow = -1;
    sObjSandNeedleTimeouts.mInfiniteHigh = -1;
    sObjSandNeedleTimeouts.mZeroLow = 0;
    sObjSandNeedleTimeouts.mZeroHigh = 0;
    sObjSandNeedleActionSlotNames.mPtrNum = 0;
    sObjSandNeedleActionSlotNames.mPtrNumMax = 5;
    sObjSandNeedleActionSlotNames.mPtrs = (void**)data_00791180;
    new ((void*)&sObjSandNeedleProfile) ActorProfile((s32)&createObjSandNeedle, cActorId_ObjSandNeedle, "ObjSandNeedle", (sead::PtrArrayImpl*)&sObjSandNeedleActionSlotNames, "\215\273\215\125\214\202" /* 砂攻撃 */, NULL);
}

void initObjSandPillarStatics()
{
    sObjSandPillarTimeouts.mInfiniteLow = -1;
    sObjSandPillarTimeouts.mInfiniteHigh = -1;
    sObjSandPillarTimeouts.mZeroLow = 0;
    sObjSandPillarTimeouts.mZeroHigh = 0;
    new ((void*)sObjSandPillarItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_007913E4) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007913EC) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007913F4) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007913FC) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00791404) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_0079140C) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00791414) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_0079141C) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00791424) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_0079142C) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00791434) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_0079143C) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00791444) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_0079144C) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00791454) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_0079145C) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00791464) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_0079146C) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00791474) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_0079147C) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00791484) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_0079148C) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00791494) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_0079149C) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_007914A4) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_007914AC) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_007914B4) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_007914BC) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_007914C4) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_007914CC) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_007914D4) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sObjSandPillarActionSlotNames.mPtrNum = 0;
    sObjSandPillarActionSlotNames.mPtrNumMax = 5;
    sObjSandPillarActionSlotNames.mPtrs = (void**)data_007914E8;
    new ((void*)&sObjSandPillarProfile) ActorProfile((s32)&createObjSandPillar, cActorId_ObjSandPillar, "ObjSandPillar", (sead::PtrArrayImpl*)&sObjSandPillarActionSlotNames, "\215\273\222\214" /* 砂柱 */, NULL);
}

void initObjTainonWallStatics()
{
    sObjTainonWallTimeouts.mInfiniteLow = -1;
    sObjTainonWallTimeouts.mInfiniteHigh = -1;
    sObjTainonWallTimeouts.mZeroLow = 0;
    sObjTainonWallTimeouts.mZeroHigh = 0;
    sTainonWallModelOffset.x = 0.0f;
    sTainonWallModelOffset.y = 0.0f;
    sTainonWallModelOffset.z = 0.0f;
    sTainonWallShapeOffset.x = 0.0f;
    sTainonWallShapeOffset.y = 0.5f;
    sTainonWallShapeOffset.z = -1.0f;
    sTainonWallAngleX = degToAngle(-30.0f);
    sObjTainonWallActionSlotNames.mPtrNumMax = 5;
    sObjTainonWallActionSlotNames.mPtrs = (void**)data_007941DC;
    sObjTainonWallActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjTainonWallProfile) ActorProfile((s32)&createObjTainonWall, cActorId_ObjTainonWall, "ObjTainonWall", (sead::PtrArrayImpl*)&sObjTainonWallActionSlotNames, "\203\136\203\103\203\155\203\223\224\262\202\257\217\157\202\265\214\212" /* タイノン抜け出し穴 */, &sTainonWallBaseScale);
    sEnemyTainonFakeActionSlotNames.mPtrNumMax = 5;
    sEnemyTainonFakeActionSlotNames.mPtrs = (void**)data_00794444;
    sEnemyTainonFakeActionSlotNames.mPtrNum = 0;
    new ((void*)&sEnemyTainonFakeProfile) ActorProfile((s32)&createObjTainonWall, cActorId_EnemyTainonFake, "EnemyTainonFake", (sead::PtrArrayImpl*)&sEnemyTainonFakeActionSlotNames, "\203\136\203\103\203\155\203\223(\213\125)" /* タイノン(偽) */, &sTainonWallBaseScale);
}

void initObjTurtleTurnStatics()
{
    sObjTurtleTurnTimeouts.mInfiniteLow = -1;
    sObjTurtleTurnTimeouts.mInfiniteHigh = -1;
    sObjTurtleTurnTimeouts.mZeroLow = 0;
    sObjTurtleTurnTimeouts.mZeroHigh = 0;
    new ((void*)sObjTurtleTurnArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00795394) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079539C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007953A4) sead::SafeString("N_ArrowR_00");
    new ((void*)sObjTurtleTurnAnimNames) sead::SafeString("struggle");
    new ((void*)data_007953B4) sead::SafeString("wait");
    new ((void*)data_007953BC) sead::SafeString("ride");
    new ((void*)data_007953C4) sead::SafeString("rise");
    new ((void*)data_007953CC) sead::SafeString("talk");
    new ((void*)data_007953D4) sead::SafeString("dive");
    sObjTurtleTurnActionSlotNames.mPtrNum = 0;
    sObjTurtleTurnActionSlotNames.mPtrNumMax = 5;
    sObjTurtleTurnActionSlotNames.mPtrs = (void**)data_00795130;
    new ((void*)&sObjTurtleTurnProfile) ActorProfile((s32)&createObjTurtleTurn, cActorId_ObjTurtleTurn, "ObjTurtleTurn", (sead::PtrArrayImpl*)&sObjTurtleTurnActionSlotNames, "\216\161\213\124(\221\345)\202\320\202\301\202\255\202\350\202\251\202\246\202\350" /* 子亀(大)ひっくりかえり */, NULL);
}

void initObjTurtleWallStatics()
{
    sObjTurtleWallTimeouts.mInfiniteLow = -1;
    sObjTurtleWallTimeouts.mInfiniteHigh = -1;
    sObjTurtleWallTimeouts.mZeroLow = 0;
    sObjTurtleWallTimeouts.mZeroHigh = 0;
    new ((void*)sObjTurtleWallArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079564C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00795654) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079565C) sead::SafeString("N_ArrowR_00");
    new ((void*)sObjTurtleWallAnimNames) sead::SafeString("wait_wall");
    new ((void*)data_0079566C) sead::SafeString("jump");
    new ((void*)data_00795674) sead::SafeString("wait");
    new ((void*)data_0079567C) sead::SafeString("ride");
    new ((void*)data_00795684) sead::SafeString("rise");
    new ((void*)data_0079568C) sead::SafeString("talk");
    new ((void*)data_00795694) sead::SafeString("dive");
    sObjTurtleWallActionSlotNames.mPtrNum = 0;
    sObjTurtleWallActionSlotNames.mPtrNumMax = 5;
    sObjTurtleWallActionSlotNames.mPtrs = (void**)data_007953E8;
    new ((void*)&sObjTurtleWallProfile) ActorProfile((s32)&createObjTurtleWall, cActorId_ObjTurtleWall, "ObjTurtleWall", (sead::PtrArrayImpl*)&sObjTurtleWallActionSlotNames, "\216\161\213\124(\222\206)Wall" /* 子亀(中)Wall */, NULL);
}

void initArrowPaneNames10()
{
    sArrowPanes10Timeouts.mInfiniteLow = -1;
    sArrowPanes10Timeouts.mInfiniteHigh = -1;
    sArrowPanes10Timeouts.mZeroLow = 0;
    sArrowPanes10Timeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames10) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079610C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00796114) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079611C) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initPlayerRSStatics()
{
    sPlayerRSTimeouts.mInfiniteLow = -1;
    sPlayerRSTimeouts.mInfiniteHigh = -1;
    sPlayerRSTimeouts.mZeroLow = 0;
    sPlayerRSTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames37) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00796594) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079659C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007965A4) sead::SafeString("N_ArrowR_00");
    sPlayerRSStartOffset.x = 1.0f;
    sPlayerRSStartOffset.y = 0.0f;
    sPlayerRSStartOffset.z = 0.0f;
    sPlayerRSLookPosition.x = -1.0f;
    sPlayerRSLookPosition.y = 0.0f;
    sPlayerRSLookPosition.z = 0.0f;
    s32 angleMax = degToAngle(40.0f);
    data_00711CF0 = angleMax;
    sPlayerRSChestAngleMax = angleMax;
}

void initGameSound3DEngineStatics()
{
    sGameSound3DEngineTimeouts.mInfiniteLow = -1;
    sGameSound3DEngineTimeouts.mInfiniteHigh = -1;
    sGameSound3DEngineTimeouts.mZeroLow = 0;
    sGameSound3DEngineTimeouts.mZeroHigh = 0;
}

void initBgmStatics()
{
    sBgmTimeouts.mInfiniteLow = -1;
    sBgmTimeouts.mInfiniteHigh = -1;
    sBgmTimeouts.mZeroLow = 0;
    sBgmTimeouts.mZeroHigh = 0;
}

void initTimeouts_005C1AB8()
{
    sTimeouts_00711F00.mInfiniteLow = -1;
    sTimeouts_00711F00.mInfiniteHigh = -1;
    sTimeouts_00711F00.mZeroLow = 0;
    sTimeouts_00711F00.mZeroHigh = 0;
}

void initEnvSoundMgrStatics()
{
    sEnvSoundMgrTimeouts.mInfiniteLow = -1;
    sEnvSoundMgrTimeouts.mInfiniteHigh = -1;
    sEnvSoundMgrTimeouts.mZeroLow = 0;
    sEnvSoundMgrTimeouts.mZeroHigh = 0;
    sStageBgmNames[3] = sLocationBgmFieldKakariko;
    const char* sLocationBgmCave2 = sLocationBgmCave;
    data_007122F0 = sLocationBgmCave2;
    const char* sLocationBgmCastleHyrule2 = sLocationBgmCastleHyrule;
    data_00712308 = sLocationBgmCave2;
    data_007122FC = (s32)sLocationBgmCastleHyrule2;
    data_00712328 = (s32)sLocationBgmKinSta;
    data_0071239C = sLocationBgmDungeonCastle;
    data_007123BC = sLocationBgmDungeonGanon;
}

void initTimeouts_005C1B48()
{
    sTimeouts_007123E0.mInfiniteLow = -1;
    sTimeouts_007123E0.mInfiniteHigh = -1;
    sTimeouts_007123E0.mZeroLow = 0;
    sTimeouts_007123E0.mZeroHigh = 0;
}

void initTimeouts_005C1B74()
{
    sTimeouts_007123F0.mInfiniteLow = -1;
    sTimeouts_007123F0.mInfiniteHigh = -1;
    sTimeouts_007123F0.mZeroLow = 0;
    sTimeouts_007123F0.mZeroHigh = 0;
}

void initTimeouts_005C1BA0()
{
    sTimeouts_00712518.mInfiniteLow = -1;
    sTimeouts_00712518.mInfiniteHigh = -1;
    sTimeouts_00712518.mZeroLow = 0;
    sTimeouts_00712518.mZeroHigh = 0;
}

void initSaveThreadStatics()
{
    sSaveThreadTimeouts.mInfiniteLow = -1;
    sSaveThreadTimeouts.mInfiniteHigh = -1;
    sSaveThreadTimeouts.mZeroLow = 0;
    sSaveThreadTimeouts.mZeroHigh = 0;
}

void initTimeouts_005C1BF8()
{
    sTimeouts_007125A0.mInfiniteLow = -1;
    sTimeouts_007125A0.mInfiniteHigh = -1;
    sTimeouts_007125A0.mZeroLow = 0;
    sTimeouts_007125A0.mZeroHigh = 0;
}

void initTagLightFocusStatics()
{
    sTagLightFocusTimeouts.mInfiniteLow = -1;
    sTagLightFocusTimeouts.mInfiniteHigh = -1;
    sTagLightFocusTimeouts.mZeroLow = 0;
    sTagLightFocusTimeouts.mZeroHigh = 0;
    sTagLightFocusOffset.x = 0.0f;
    sTagLightFocusOffset.y = 3.0f;
    sTagLightFocusOffset.z = 0.5f;
    sTagLightFocusActionSlotNames.mPtrNum = 0;
    sTagLightFocusActionSlotNames.mPtrNumMax = 5;
    sTagLightFocusActionSlotNames.mPtrs = (void**)data_00799B00;
    new ((void*)&sTagLightFocusProfile) ActorProfile((s32)&createTagLightFocus, cActorId_TagLightFocus, "TagLightFocus", (sead::PtrArrayImpl*)&sTagLightFocusActionSlotNames, "\222\215\226\332\223\137\223\224\203\211\203\103\203\147\203\136\203\117" /* 注目点灯ライトタグ */, NULL);
}

void initTimeouts_005C1D24()
{
    sTimeouts_007128D0.mInfiniteLow = -1;
    sTimeouts_007128D0.mInfiniteHigh = -1;
    sTimeouts_007128D0.mZeroLow = 0;
    sTimeouts_007128D0.mZeroHigh = 0;
}

void initTimeouts_005C1D50()
{
    sTimeouts_00712920.mInfiniteLow = -1;
    sTimeouts_00712920.mInfiniteHigh = -1;
    sTimeouts_00712920.mZeroLow = 0;
    sTimeouts_00712920.mZeroHigh = 0;
}

void initTimeouts_005C1D7C()
{
    sTimeouts_00712F98.mInfiniteLow = -1;
    sTimeouts_00712F98.mInfiniteHigh = -1;
    sTimeouts_00712F98.mZeroLow = 0;
    sTimeouts_00712F98.mZeroHigh = 0;
}
