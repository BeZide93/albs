#include "System/StaticInitializersTaskStaffroll.hpp"

#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorFactories3.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorFactories6.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/DampedSwing.hpp"
#include "Actor/Boss/EnemyJewelRockStates2.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/EnemyJewelRockStates4.hpp"
#include "Actor/Boss/ObjJewelRockBullet.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyGibdoStates.hpp"
#include "Actor/Npc/NpcCrossOldMan.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Npc/NpcGameOctorok.hpp"
#include "Actor/Npc/NpcGameTreasureBaseParts.hpp"
#include "Actor/Object/MojTileTornado.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjRentalItem.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/EffectLightStates.hpp"
#include "Gfx/ModelTextureInit.hpp"
#include "Gfx/OrthoCamera.hpp"
#include "Gfx/OrthoProjection.hpp"
#include "Gfx/TextWriter.hpp"
#include "Hud/LifeGaugeParts.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Library/Applet.hpp"
#include "Library/GxCommands.hpp"
#include "Library/PaneVisitor.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Menu/DemoSkipButtonParts.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/StringIterator.hpp"
#include "Net/BoxName.hpp"
#include "Scene/SceneEnvMgrSwitch.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStaffrollStates.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays10.hpp"
#include "System/StaticArrays14.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticArrays8.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern f32 sEnemyIceBubbleDefaultBaseScale;
extern f32 sEnemyJewelRockDefaultBaseScale;
extern f32 sEnemyRupeeLikeDefaultBaseScale;
extern u8 data_006F6CD0[];
extern TimeoutConstants sActorCircleMgrTimeouts;
extern TimeoutConstants sTimeouts_00706CF0;
extern TimeoutConstants sEventPlayerHostTimeouts;
extern TimeoutConstants sTimeouts_00706E10;
extern TimeoutConstants sTimeouts_00708718;
extern TimeoutConstants sAreaBellRejectTimeouts;
extern TimeoutConstants sAreaChangeClipTimeouts;
extern TimeoutConstants sAreaSimpleTalkTimeouts;
extern TimeoutConstants sTimeouts_007089B0;
extern TimeoutConstants sStaffrollShadowLinksTimeouts;
extern f32* sEnemyIceBubbleBaseScale;
extern TimeoutConstants sEnemyIceBubbleTimeouts;
extern f32* sEnemyJewelRockBaseScale;
extern TimeoutConstants sEnemyJewelRockTimeouts;
extern f32* sEnemyRupeeLikeBaseScale;
extern TimeoutConstants sEnemyRupeeLikeTimeouts;
extern TimeoutConstants sGameTextBoxTimeouts;
extern TimeoutConstants sTimeouts_0070B950;
extern TimeoutConstants sTimeouts_0070B9A0;
extern TimeoutConstants sModelColorTransitionTimeouts;
extern TimeoutConstants sEffectLightTimeouts;
extern u8 data_0070BA5C[];
extern u8 data_0070BA68[];
extern u8 data_0070BA74[];
extern u8 data_0070BA80[];
extern u8 data_0070BA8C[];
extern u8 data_0070BA98[];
extern u8 data_0070BAA4[];
extern u8 data_0070BAB0[];
extern u8 data_0070BABC[];
extern u8 data_0070BAC8[];
extern u8 data_0070BAD4[];
extern u8 data_0070BAE0[];
extern u8 data_0070BAEC[];
extern u8 data_0070BAF8[];
extern u8 data_0070BB04[];
extern u8 data_0070BB10[];
extern TimeoutConstants sSceneEnvMgrTimeouts;
extern TimeoutConstants sMojGuruGuruBarTimeouts;
extern TimeoutConstants sMojRentalHouseTimeouts;
extern TimeoutConstants sMojSwitchColorTimeouts;
extern TimeoutConstants sMojSwitchWaterTimeouts;
extern TimeoutConstants sMojTileTornadoTimeouts;
extern TimeoutConstants sMojTreasureBoxTimeouts;
extern TimeoutConstants sTimeouts_0070C918;
extern TimeoutConstants sArrowPanes3Timeouts;
extern TimeoutConstants sCarriedActorTimeouts;
extern TimeoutConstants sMassBlockColorTimeouts;
extern TimeoutConstants sMassHammerStopTimeouts;
extern TimeoutConstants sTimeouts_0070D848;
extern TimeoutConstants sNpcCrossOldManTimeouts;
extern u8 data_0070DBA4[];
extern u8 data_0070DBB0[];
extern u8 data_0070DBBC[];
extern u8 data_0070DBD4[];
extern u8 data_0070DBE0[];
extern TimeoutConstants sNpcFortuneGirlTimeouts;
extern u8 data_0070DDDC[];
extern TimeoutConstants sNpcGameOctorokTimeouts;
extern u8 data_0070DE84[];
extern u8 data_0070DE90[];
extern u8 data_0070DE9C[];
extern TimeoutConstants sTaskStaffrollTimeouts;
extern u8 data_00712FD4[];
extern u8 data_00712FDC[];
extern u8 data_00712FF8[];
extern u8 data_00713000[];
extern u8 data_0071301C[];
extern u8 data_00713024[];
extern u8 data_00713040[];
extern u8 data_00713048[];
extern u8 data_00713064[];
extern u8 data_0071306C[];
extern u8 data_00713088[];
extern u8 data_00713090[];
extern u8 data_007130AC[];
extern u8 data_007130B4[];
extern u8 data_007130D0[];
extern u8 data_007130D8[];
extern u8 data_007130F4[];
extern u8 data_007130FC[];
extern u8 data_00713118[];
extern u8 data_00713120[];
extern u8 data_0071313C[];
extern u8 data_00713144[];
extern u8 data_00713160[];
extern u8 data_00713168[];
extern TimeoutConstants sTimeouts_00713200;
extern TimeoutConstants sTimeouts_007132D0;
extern TimeoutConstants sDemoSkipButtonTimeouts;
extern TimeoutConstants sMainSystemItemTutorialTimeouts;
extern TimeoutConstants sShopTutorialTimeouts;
extern u8 data_0071406C[];
extern u8 data_00714078[];
extern u8 data_00714084[];
extern u8 data_00714090[];
extern u8 data_0071409C[];
extern u8 data_007140A8[];
extern u8 data_007140B4[];
extern u8 data_007140C0[];
extern u8 data_007140CC[];
extern u8 data_007140D8[];
extern u8 data_007140E4[];
extern u8 data_007140F0[];
extern u8 data_007140FC[];
extern u8 data_00714108[];
extern u8 data_00714114[];
extern u8 data_00714120[];
extern u8 data_0071412C[];
extern u8 data_00714138[];
extern u8 data_00714144[];
extern u8 data_00714150[];
extern u8 data_0071415C[];
extern u8 data_00714168[];
extern TimeoutConstants sTimeouts_007143D0;
extern TimeoutConstants sTimeouts_00714510;
extern TimeoutConstants sArrowPanes11Timeouts;
extern TimeoutConstants sTimeouts_007147A0;
extern TimeoutConstants sDeviceMemoryTimeouts;
extern s32 sRootTypeInfo_00714C5C;
extern TimeoutConstants sAudioTaskTimeouts;
extern TimeoutConstants sCrc32Timeouts;
extern TimeoutConstants sTextMenuTimeouts;
extern TimeoutConstants sTimeouts_00715018;
extern TimeoutConstants sTimeouts_00715028;
extern TimeoutConstants sTimeouts_00715200;
extern TimeoutConstants sThreadMgrTimeouts;
extern s32 sWaveSoundTypeInfo;
extern TimeoutConstants sTimeouts_00716740;
extern TimeoutConstants sTimeouts_00722A88;
extern s32 sTypeInfo_007257A4;
extern ActionSlotNames sAreaBellRejectActionSlotNames;
extern u8 data_0072ACBC[];
extern ActorProfile sAreaBellRejectProfile;
extern ActionSlotNames sAreaChangeClipActionSlotNames;
extern u8 data_0072B3F4[];
extern ActorProfile sAreaChangeClipProfile;
extern ActionSlotNames sAreaSimpleTalkActionSlotNames;
extern u8 data_0072F33C[];
extern ActorProfile sAreaSimpleTalkProfile;
extern u8 data_0072F5A0[];
extern u8 data_0072F5A8[];
extern u8 data_0072F5B0[];
extern ActionSlotNames sEnemyIceBubbleActionSlotNames;
extern u8 data_0073EA8C[];
extern ActorProfile sEnemyIceBubbleProfile;
extern u8 data_0073ECF0[];
extern u8 data_0073ECF8[];
extern u8 data_0073ED00[];
extern u8 data_0073ED08[];
extern u8 data_0073ED10[];
extern u8 data_0073ED18[];
extern u8 data_0073ED20[];
extern u8 data_0073ED28[];
extern ActionSlotNames sEnemyJewelRockActionSlotNames;
extern u8 data_0073FBAC[];
extern ActorProfile sEnemyJewelRockProfile;
extern u8 data_0073FE10[];
extern u8 data_0073FE18[];
extern u8 data_0073FE20[];
extern u8 data_0073FE28[];
extern u8 data_0073FE30[];
extern u8 data_0073FE38[];
extern u8 data_0073FE40[];
extern u8 data_0073FE48[];
extern u8 data_0073FE50[];
extern u8 data_0073FE58[];
extern u8 data_0073FE60[];
extern u8 data_0073FE68[];
extern u8 data_0073FE70[];
extern u8 data_0073FE78[];
extern u8 data_0073FE80[];
extern u8 data_0073FE88[];
extern u8 data_0073FE90[];
extern u8 data_0073FE98[];
extern u8 data_0073FEA0[];
extern u8 data_0073FEA8[];
extern u8 data_0073FEB0[];
extern u8 data_0073FEB8[];
extern u8 data_0073FEC0[];
extern u8 data_0073FEC8[];
extern u8 data_0073FED8[];
extern u8 data_0073FEE8[];
extern u8 data_0073FEF8[];
extern u8 data_0073FF00[];
extern u8 data_0073FF08[];
extern u8 data_0073FF18[];
extern u8 data_0073FF20[];
extern u8 data_0073FF28[];
extern u8 data_0073FF30[];
extern u8 data_0073FF40[];
extern u8 data_0073FF48[];
extern u8 data_0073FF50[];
extern u8 data_0073FF60[];
extern u8 data_0073FF68[];
extern u8 data_0073FF70[];
extern u8 data_0073FF80[];
extern u8 data_0073FF88[];
extern u8 data_0073FF90[];
extern u8 data_0073FFA0[];
extern sead::Vector3f sEnemyJewelRockEarOffset;
extern sead::Vector3f sEnemyJewelRockLeftArmOffset;
extern sead::Vector3f sEnemyJewelRockRightArmOffset;
extern sead::Vector3f sEnemyJewelRockLeftLegOffset;
extern sead::Vector3f sEnemyJewelRockRightLegOffset;
extern f32 data_0074008C;
extern f32 data_00740090;
extern f32 data_00740094;
extern ActionSlotNames sEnemyRupeeLikeActionSlotNames;
extern u8 data_00745E94[];
extern ActorProfile sEnemyRupeeLikeProfile;
extern u8 data_007460F8[];
extern u8 data_00746100[];
extern u8 data_00746108[];
extern u8 data_00746110[];
extern u8 data_00746118[];
extern u8 data_00746120[];
extern u8 data_00746128[];
extern u8 data_00746130[];
extern u8 data_00746138[];
extern u8 data_00746140[];
extern u8 data_0074F744[];
extern u8 data_0074F74C[];
extern u8 data_0074F75C[];
extern u8 data_0074F764[];
extern u8 data_0074F774[];
extern u8 data_0074F784[];
extern u8 data_0074F794[];
extern u8 data_0074F79C[];
extern u8 data_0074F7A4[];
extern ActionSlotNames sMojGuruGuruBarActionSlotNames;
extern u8 data_00757C6C[];
extern ActorProfile sMojGuruGuruBarProfile;
extern ActionSlotNames sMojRentalHouseActionSlotNames;
extern u8 data_0075CAC8[];
extern ActorProfile sMojRentalHouseProfile;
extern ActionSlotNames sMojSwitchColorActionSlotNames;
extern u8 data_0075E678[];
extern ActorProfile sMojSwitchColorProfile;
extern ActionSlotNames sMojSwitchWaterActionSlotNames;
extern u8 data_00760358[];
extern ActorProfile sMojSwitchWaterProfile;
extern u8 data_007605BC[];
extern u8 data_007605C4[];
extern u8 data_007605CC[];
extern u8 data_007605D4[];
extern u8 data_007605DC[];
extern ActionSlotNames sMojTileTornadoActionSlotNames;
extern u8 data_00760B18[];
extern ActorProfile sMojTileTornadoProfile;
extern ActionSlotNames sMojTreasureBoxLActionSlotNames;
extern u8 data_00761720[];
extern ActorProfile sMojTreasureBoxLProfile;
extern ActionSlotNames sMojTreasureBoxSActionSlotNames;
extern u8 data_00761988[];
extern ActorProfile sMojTreasureBoxSProfile;
extern u8 data_00768058[];
extern u8 data_00768060[];
extern u8 data_00768068[];
extern u8 data_007687B0[];
extern u8 data_007687B8[];
extern u8 data_007687C0[];
extern ActionSlotNames sMassBlockColorBlueActionSlotNames;
extern u8 data_00768F0C[];
extern ActorProfile sMassBlockColorBlueProfile;
extern ActionSlotNames sMassBlockColorRedActionSlotNames;
extern u8 data_00769174[];
extern ActorProfile sMassBlockColorRedProfile;
extern ActionSlotNames sMassHammerStopLightActionSlotNames;
extern u8 data_0076A9B4[];
extern ActorProfile sMassHammerStopLightProfile;
extern ActionSlotNames sMassHammerStopDarkActionSlotNames;
extern u8 data_0076AC1C[];
extern ActorProfile sMassHammerStopDarkProfile;
extern ActionSlotNames sNpcCrossOldManActionSlotNames;
extern u8 data_00771780[];
extern ActorProfile sNpcCrossOldManProfile;
extern u8 data_007719E4[];
extern u8 data_007719EC[];
extern u8 data_007719F4[];
extern ActionSlotNames sNpcFortuneGirlActionSlotNames;
extern u8 data_00772540[];
extern ActorProfile sNpcFortuneGirlProfile;
extern ActionSlotNames sNpcShopManFortuneUraActionSlotNames;
extern u8 data_007727A8[];
extern ActorProfile sNpcShopManFortuneUraProfile;
extern u8 data_00772A0C[];
extern u8 data_00772A14[];
extern u8 data_00772A1C[];
extern ActionSlotNames sNpcGameOctorokActionSlotNames;
extern u8 data_00773270[];
extern ActorProfile sNpcGameOctorokProfile;
extern u8 data_007734D4[];
extern u8 data_007734DC[];
extern u8 data_007734E4[];
extern u8 data_0079CA5C[];
extern u8 data_0079CA64[];
extern u8 data_0079CA6C[];
extern u8 data_0079DBA4[];
extern u8 data_0079DC50[];
extern u8 data_0079DCA8[];

void initTaskStaffrollStatics()
{
    sTaskStaffrollTimeouts.mInfiniteLow = -1;
    sTaskStaffrollTimeouts.mInfiniteHigh = -1;
    sTaskStaffrollTimeouts.mZeroLow = 0;
    sTaskStaffrollTimeouts.mZeroHigh = 0;
    new ((void*)data_00712FD4) sead::SafeString("Gully");
    new ((void*)data_00712FDC) sead::SafeString("\203\117\203\212          " /* グリ           */);
    new ((void*)data_00712FF8) sead::SafeString("Seres");
    new ((void*)data_00713000) sead::SafeString("\203\132\203\214\203\130        " /* セレス         */);
    new ((void*)data_0071301C) sead::SafeString("Osfala");
    new ((void*)data_00713024) sead::SafeString("\203\101\203\130\203\164\203\100\203\213    " /* アスファル     */);
    new ((void*)data_00713040) sead::SafeString("Irene");
    new ((void*)data_00713048) sead::SafeString("\203\101\203\103\203\212\203\223      " /* アイリン       */);
    new ((void*)data_00713064) sead::SafeString("Oren");
    new ((void*)data_0071306C) sead::SafeString("\203\111\201\133\203\214\203\223      " /* オーレン       */);
    new ((void*)data_00713088) sead::SafeString("Rosso");
    new ((void*)data_00713090) sead::SafeString("\203\215\203\142\203\134        " /* ロッソ         */);
    new ((void*)data_007130AC) sead::SafeString("Impa");
    new ((void*)data_007130B4) sead::SafeString("\203\103\203\223\203\160        " /* インパ         */);
    new ((void*)data_007130D0) sead::SafeString("Omote02");
    new ((void*)data_007130D8) sead::SafeString("\203\176\203\213\203\116\203\157\201\133   " /* ミルクバー    */);
    new ((void*)data_007130F4) sead::SafeString("Omote03");
    new ((void*)data_007130FC) sead::SafeString("\203\122\203\142\203\122\211\256     " /* コッコ屋      */);
    new ((void*)data_00713118) sead::SafeString("Omote04");
    new ((void*)data_00713120) sead::SafeString("\203\112\203\112\203\212\203\122\221\272   " /* カカリコ村    */);
    new ((void*)data_0071313C) sead::SafeString("Omote01");
    new ((void*)data_00713144) sead::SafeString("\203\175\203\125\201\133\203\175\203\103\203\175\203\103" /* マザーマイマイ */);
    new ((void*)data_00713160) sead::SafeString("Zelda");
    new ((void*)data_00713168) sead::SafeString("\203\133\203\213\203\137        " /* ゼルダ         */);
    __aeabi_atexit();
}

void initTimeouts_005C2034()
{
    sTimeouts_00713200.mInfiniteLow = -1;
    sTimeouts_00713200.mInfiniteHigh = -1;
    sTimeouts_00713200.mZeroLow = 0;
    sTimeouts_00713200.mZeroHigh = 0;
}

void initTimeouts_005C2060()
{
    sTimeouts_007132D0.mInfiniteLow = -1;
    sTimeouts_007132D0.mInfiniteHigh = -1;
    sTimeouts_007132D0.mZeroLow = 0;
    sTimeouts_007132D0.mZeroHigh = 0;
}

void initDemoSkipButtonStatics()
{
    sDemoSkipButtonTimeouts.mInfiniteLow = -1;
    sDemoSkipButtonTimeouts.mInfiniteHigh = -1;
    sDemoSkipButtonTimeouts.mZeroLow = 0;
    sDemoSkipButtonTimeouts.mZeroHigh = 0;
    new ((void*)&sDemoSkipButtonLayoutName) sead::SafeString("Cm_SkipB");
    __aeabi_atexit();
}

void initMainSystemItemTutorialStatics()
{
    sMainSystemItemTutorialTimeouts.mInfiniteLow = -1;
    sMainSystemItemTutorialTimeouts.mInfiniteHigh = -1;
    sMainSystemItemTutorialTimeouts.mZeroLow = 0;
    sMainSystemItemTutorialTimeouts.mZeroHigh = 0;
}

void initShopTutorialStatics()
{
    sShopTutorialTimeouts.mInfiniteLow = -1;
    sShopTutorialTimeouts.mInfiniteHigh = -1;
    sShopTutorialTimeouts.mZeroLow = 0;
    sShopTutorialTimeouts.mZeroHigh = 0;
    new ((void*)sTutorialItemsB) sead::SafeString("");
    new ((void*)data_0071406C) sead::SafeString("");
    new ((void*)data_00714078) sead::SafeString("");
    new ((void*)data_00714084) sead::SafeString("");
    new ((void*)data_00714090) sead::SafeString("");
    new ((void*)data_0071409C) sead::SafeString("");
    new ((void*)data_007140A8) sead::SafeString("");
    new ((void*)data_007140B4) sead::SafeString("");
    new ((void*)data_007140C0) sead::SafeString("");
    new ((void*)data_007140CC) sead::SafeString("itt_tutorial_shield");
    new ((void*)data_007140D8) sead::SafeString("itt_tutorial_bottle");
    new ((void*)data_007140E4) sead::SafeString("itt_tutorial_potshop_red");
    new ((void*)data_007140F0) sead::SafeString("itt_tutorial_potshop_blue");
    new ((void*)data_007140FC) sead::SafeString("itt_tutorial_potshop_purple");
    new ((void*)data_00714108) sead::SafeString("itt_tutorial_potshop_yellow");
    new ((void*)data_00714114) sead::SafeString("itt_tutorial_potshop_heart");
    new ((void*)data_00714120) sead::SafeString("itt_tutorial_escape_fruit");
    new ((void*)data_0071412C) sead::SafeString("itt_tutorial_stop_fruit");
    new ((void*)data_00714138) sead::SafeString("itt_tutorial_stone_beauty");
    new ((void*)data_00714144) sead::SafeString("itt_tutorial_fairy");
    new ((void*)data_00714150) sead::SafeString("itt_tutorial_bee");
    new ((void*)data_0071415C) sead::SafeString("itt_tutorial_golden_bee");
    new ((void*)data_00714168) sead::SafeString("itt_tutorial_milk");
    __aeabi_atexit();
}

void initTimeouts_005C23D0()
{
    sTimeouts_007143D0.mInfiniteLow = -1;
    sTimeouts_007143D0.mInfiniteHigh = -1;
    sTimeouts_007143D0.mZeroLow = 0;
    sTimeouts_007143D0.mZeroHigh = 0;
}

void initTimeouts_005C23FC()
{
    sTimeouts_00714510.mInfiniteLow = -1;
    sTimeouts_00714510.mInfiniteHigh = -1;
    sTimeouts_00714510.mZeroLow = 0;
    sTimeouts_00714510.mZeroHigh = 0;
}

void initArrowPaneNames11()
{
    sArrowPanes11Timeouts.mInfiniteLow = -1;
    sArrowPanes11Timeouts.mInfiniteHigh = -1;
    sArrowPanes11Timeouts.mZeroLow = 0;
    sArrowPanes11Timeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames11) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079CA5C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079CA64) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079CA6C) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005C24D8()
{
    sTimeouts_007147A0.mInfiniteLow = -1;
    sTimeouts_007147A0.mInfiniteHigh = -1;
    sTimeouts_007147A0.mZeroLow = 0;
    sTimeouts_007147A0.mZeroHigh = 0;
}

void initCameraSessionStatics()
{
    sCameraSession = 0;
}

void initHidSessionStatics()
{
    sHidSession = 0;
}

void initTimeouts_005C252C()
{
    sTimeouts_00722A88.mInfiniteLow = -1;
    sTimeouts_00722A88.mInfiniteHigh = -1;
    sTimeouts_00722A88.mZeroLow = 0;
    sTimeouts_00722A88.mZeroHigh = 0;
}

// Links a class's runtime type information to its parent's, set to 0 (no parent of its own) in 005AEAE4. Nothing in the game asks for either.
void initTypeInfo_005C2558()
{
    sTypeInfo_007257A4 = (s32)&sRootTypeInfo_007257A8;
}

// The runtime type information of a base class and of one derived from it; 005B93DC goes on with four more classes below them. Nothing in the game asks for any of it.
void initTypeInfo_005C2570()
{
    sRootTypeInfo_00714C5C = 0;
    sTypeInfo_00714C60 = (s32)&sRootTypeInfo_00714C5C;
}

void initNdmSessionStatics()
{
    sNdmSession = 0;
}

void initDeviceMemoryStatics()
{
    sDeviceMemoryTimeouts.mInfiniteLow = -1;
    sDeviceMemoryTimeouts.mInfiniteHigh = -1;
    sDeviceMemoryTimeouts.mZeroLow = 0;
    sDeviceMemoryTimeouts.mZeroHigh = 0;
}

void initAudioTaskStatics()
{
    sAudioTaskTimeouts.mInfiniteLow = -1;
    sAudioTaskTimeouts.mInfiniteHigh = -1;
    sAudioTaskTimeouts.mZeroLow = 0;
    sAudioTaskTimeouts.mZeroHigh = 0;
}

void initTextMenuStatics()
{
    sead::Vector2f cameraPosition;
    f32 x;
    sTextMenuTimeouts.mInfiniteLow = -1;
    sTextMenuTimeouts.mInfiniteHigh = -1;
    sTextMenuTimeouts.mZeroLow = 0;
    sTextMenuTimeouts.mZeroHigh = 0;
    sTextMenuBackTopColor.r = 0.1328125f;
    sTextMenuBackTopColor.g = 0.54296875f;
    sTextMenuBackTopColor.b = 0.1328125f;
    sTextMenuBackTopColor.a = 1.0f;
    sTextMenuPageBottomColor.r = 0.0f;
    sTextMenuPageBottomColor.g = 0.5f;
    sTextMenuPageBottomColor.b = 0.0f;
    sTextMenuPageBottomColor.a = 1.0f;
    sTextMenuTitleTopColor.r = 0.0f;
    sTextMenuTitleTopColor.g = 0.39f;
    sTextMenuTitleTopColor.b = 0.0f;
    sTextMenuTitleTopColor.a = 1.0f;
    sTextMenuTitleBottomColor.r = 0.0f;
    sTextMenuTitleBottomColor.g = 0.3f;
    sTextMenuTitleBottomColor.b = 0.0f;
    sTextMenuTitleBottomColor.a = 1.0f;
    sTextMenuItemBottomColor.r = 0.0328125f;
    sTextMenuItemBottomColor.g = 0.44296876f;
    sTextMenuItemBottomColor.b = 0.0328125f;
    sTextMenuItemBottomColor.a = 1.0f;
    sTextMenuScrollBarColor.r = 1.0f;
    sTextMenuScrollBarColor.g = 1.0f;
    sTextMenuScrollBarColor.b = 1.0f;
    sTextMenuScrollBarColor.a = 0.4f;
    new ((void*)&sTextMenuCursor) sead::SafeString(">");
    (s32&)sDefaultTextMenuDrawer = (s32)data_006F6CD0;
    new ((void*)data_0079DBA4) sead::OrthoProjection();
    cameraPosition.x = 0.0f;
    cameraPosition.y = 0.0f;
    new ((void*)data_0079DC50) sead::OrthoCamera(&cameraPosition, 1.0f);
    new ((void*)data_0079DCA8) sead::TextWriter();
    __aeabi_atexit();
}

void initTimeouts_005C2788()
{
    sTimeouts_00715018.mInfiniteLow = -1;
    sTimeouts_00715018.mInfiniteHigh = -1;
    sTimeouts_00715018.mZeroLow = 0;
    sTimeouts_00715018.mZeroHigh = 0;
}

void initTimeouts_005C27B4()
{
    sTimeouts_00715200.mInfiniteLow = -1;
    sTimeouts_00715200.mInfiniteHigh = -1;
    sTimeouts_00715200.mZeroLow = 0;
    sTimeouts_00715200.mZeroHigh = 0;
}

void initTimeouts_005C27E0()
{
    sTimeouts_00715028.mInfiniteLow = -1;
    sTimeouts_00715028.mInfiniteHigh = -1;
    sTimeouts_00715028.mZeroLow = 0;
    sTimeouts_00715028.mZeroHigh = 0;
}

void initCrc32Statics()
{
    sCrc32Timeouts.mInfiniteLow = -1;
    sCrc32Timeouts.mInfiniteHigh = -1;
    sCrc32Timeouts.mZeroLow = 0;
    sCrc32Timeouts.mZeroHigh = 0;
}

void initTimeouts_005C2838()
{
    sTimeouts_00716740.mInfiniteLow = -1;
    sTimeouts_00716740.mInfiniteHigh = -1;
    sTimeouts_00716740.mZeroLow = 0;
    sTimeouts_00716740.mZeroHigh = 0;
}

void initThreadMgrStatics()
{
    sThreadMgrTimeouts.mInfiniteLow = -1;
    sThreadMgrTimeouts.mInfiniteHigh = -1;
    sThreadMgrTimeouts.mZeroLow = 0;
    sThreadMgrTimeouts.mZeroHigh = 0;
}

void initWaveSoundTypeInfoStatics()
{
    sWaveSoundTypeInfo = (s32)&sBasicSoundTypeInfo;
}

void initActorCircleMgrStatics()
{
    sActorCircleMgrTimeouts.mInfiniteLow = -1;
    sActorCircleMgrTimeouts.mInfiniteHigh = -1;
    sActorCircleMgrTimeouts.mZeroLow = 0;
    sActorCircleMgrTimeouts.mZeroHigh = 0;
}

void initTimeouts_005C28D4()
{
    sTimeouts_00706CF0.mInfiniteLow = -1;
    sTimeouts_00706CF0.mInfiniteHigh = -1;
    sTimeouts_00706CF0.mZeroLow = 0;
    sTimeouts_00706CF0.mZeroHigh = 0;
}

void initEventPlayerHostStatics()
{
    sEventPlayerHostTimeouts.mInfiniteLow = -1;
    sEventPlayerHostTimeouts.mInfiniteHigh = -1;
    sEventPlayerHostTimeouts.mZeroLow = 0;
    sEventPlayerHostTimeouts.mZeroHigh = 0;
    new ((void*)&sBreakActionName) sead::SafeString("ac_Break");
    new ((void*)&sValleyActionName) sead::SafeString("ac_Valley");
    new ((void*)&sWaterFallActionName) sead::SafeString("ac_WaterFall");
    new ((void*)&sLavaFallActionName) sead::SafeString("ac_LavaFall");
    new ((void*)&sIceBreakActionName) sead::SafeString("ac_IceBreak");
    new ((void*)&sHammerBreakActionName) sead::SafeString("ac_HammerBreak");
    new ((void*)&sOnSw0ActionName) sead::SafeString("ac_OnSw0");
    new ((void*)&sOnSw1ActionName) sead::SafeString("ac_OnSw1");
    new ((void*)&sOffSw0ActionName) sead::SafeString("ac_OffSw0");
    new ((void*)&sOffSw1ActionName) sead::SafeString("ac_OffSw1");
    __aeabi_atexit();
}

void initTimeouts_005C2AFC()
{
    sTimeouts_00706E10.mInfiniteLow = -1;
    sTimeouts_00706E10.mInfiniteHigh = -1;
    sTimeouts_00706E10.mZeroLow = 0;
    sTimeouts_00706E10.mZeroHigh = 0;
}

void initTimeouts_005C2B28()
{
    sTimeouts_00708718.mInfiniteLow = -1;
    sTimeouts_00708718.mInfiniteHigh = -1;
    sTimeouts_00708718.mZeroLow = 0;
    sTimeouts_00708718.mZeroHigh = 0;
}

void initAreaBellRejectStatics()
{
    sAreaBellRejectTimeouts.mInfiniteLow = -1;
    sAreaBellRejectTimeouts.mInfiniteHigh = -1;
    sAreaBellRejectTimeouts.mZeroLow = 0;
    sAreaBellRejectTimeouts.mZeroHigh = 0;
    sAreaBellRejectActionSlotNames.mPtrNum = 0;
    sAreaBellRejectActionSlotNames.mPtrNumMax = 5;
    sAreaBellRejectActionSlotNames.mPtrs = (void**)data_0072ACBC;
    new ((void*)&sAreaBellRejectProfile) ActorProfile((s32)&createAreaBellReject, cActorId_AreaBellReject, "AreaBellReject", (sead::PtrArrayImpl*)&sAreaBellRejectActionSlotNames, "\203\170\203\213\225\163\213\226\211\302\203\107\203\212\203\101" /* ベル不許可エリア */, NULL);
}

void initAreaChangeClipStatics()
{
    sAreaChangeClipTimeouts.mInfiniteLow = -1;
    sAreaChangeClipTimeouts.mInfiniteHigh = -1;
    sAreaChangeClipTimeouts.mZeroLow = 0;
    sAreaChangeClipTimeouts.mZeroHigh = 0;
    sAreaChangeClipActionSlotNames.mPtrNum = 0;
    sAreaChangeClipActionSlotNames.mPtrNumMax = 5;
    sAreaChangeClipActionSlotNames.mPtrs = (void**)data_0072B3F4;
    new ((void*)&sAreaChangeClipProfile) ActorProfile((s32)&createAreaChangeClip, cActorId_AreaChangeClip, "AreaChangeClip", (sead::PtrArrayImpl*)&sAreaChangeClipActionSlotNames, "\203\116\203\212\203\142\203\166\220\330\202\350\221\326\202\246\203\107\203\212\203\101" /* クリップ切り替えエリア */, NULL);
}

void initAreaSimpleTalkStatics()
{
    sAreaSimpleTalkTimeouts.mInfiniteLow = -1;
    sAreaSimpleTalkTimeouts.mInfiniteHigh = -1;
    sAreaSimpleTalkTimeouts.mZeroLow = 0;
    sAreaSimpleTalkTimeouts.mZeroHigh = 0;
    new ((void*)sAreaSimpleTalkArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0072F5A0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0072F5A8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0072F5B0) sead::SafeString("N_ArrowR_00");
    sAreaSimpleTalkActionSlotNames.mPtrNum = 0;
    sAreaSimpleTalkActionSlotNames.mPtrNumMax = 5;
    sAreaSimpleTalkActionSlotNames.mPtrs = (void**)data_0072F33C;
    new ((void*)&sAreaSimpleTalkProfile) ActorProfile((s32)&createAreaSimpleTalk, cActorId_AreaSimpleTalk, "AreaSimpleTalk", (sead::PtrArrayImpl*)&sAreaSimpleTalkActionSlotNames, "\203\126\203\223\203\166\203\213\211\357\230\142\203\107\203\212\203\101" /* シンプル会話エリア */, NULL);
}

void initTimeouts_005C2E70()
{
    sTimeouts_007089B0.mInfiniteLow = -1;
    sTimeouts_007089B0.mInfiniteHigh = -1;
    sTimeouts_007089B0.mZeroLow = 0;
    sTimeouts_007089B0.mZeroHigh = 0;
}

void initStaffrollShadowLinksStatics()
{
    sStaffrollShadowLinksTimeouts.mInfiniteLow = -1;
    sStaffrollShadowLinksTimeouts.mInfiniteHigh = -1;
    sStaffrollShadowLinksTimeouts.mZeroLow = 0;
    sStaffrollShadowLinksTimeouts.mZeroHigh = 0;
}

void initEnemyIceBubbleStatics()
{
    EnemyShapeIndices shapes;
    sEnemyIceBubbleTimeouts.mInfiniteLow = -1;
    sEnemyIceBubbleTimeouts.mInfiniteHigh = -1;
    sEnemyIceBubbleTimeouts.mZeroLow = 0;
    sEnemyIceBubbleTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyIceBubbleAnimNames) sead::SafeString("wait");
    new ((void*)data_0073ECF0) sead::SafeString("tornado");
    new ((void*)data_0073ECF8) sead::SafeString("fall");
    new ((void*)data_0073ED00) sead::SafeString("escape");
    new ((void*)data_0073ED08) sead::SafeString("revival");
    new ((void*)data_0073ED10) sead::SafeString("jitabata");
    new ((void*)data_0073ED18) sead::SafeString("piyopiyo");
    new ((void*)data_0073ED20) sead::SafeString("damage");
    new ((void*)data_0073ED28) sead::SafeString("dead");
    new ((void*)sEnemyIceBubbleMaterialAnimNames) sead::SafeString("Bubble");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyIceBubbleParam) EnemyParam(0, 0, 0, 0, &shapes, 0xB);
    sEnemyIceBubbleActionSlotNames.mPtrNumMax = 5;
    sEnemyIceBubbleActionSlotNames.mPtrs = (void**)data_0073EA8C;
    sEnemyIceBubbleActionSlotNames.mPtrNum = 0;
    f32* sEnemyIceBubbleBaseScale2 = sEnemyIceBubbleBaseScale;
    if (!sEnemyIceBubbleBaseScale2) sEnemyIceBubbleBaseScale2 = &sEnemyIceBubbleDefaultBaseScale;
    new ((void*)&sEnemyIceBubbleProfile) ActorProfile((s32)&createEnemyIceBubble, cActorId_EnemyIceBubble, "EnemyIceBubble", (sead::PtrArrayImpl*)&sEnemyIceBubbleActionSlotNames, "\203\101\203\103\203\130\203\157\203\165\203\213" /* アイスバブル */, sEnemyIceBubbleBaseScale2);
}

void initEnemyJewelRockStatics()
{
    EnemyShapeIndices shapes;
    sEnemyJewelRockTimeouts.mInfiniteLow = -1;
    sEnemyJewelRockTimeouts.mInfiniteHigh = -1;
    sEnemyJewelRockTimeouts.mZeroLow = 0;
    sEnemyJewelRockTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyJewelRockAnimNames) sead::SafeString("wait");
    new ((void*)data_0073FE10) sead::SafeString("turn_l");
    new ((void*)data_0073FE18) sead::SafeString("turn_r");
    new ((void*)data_0073FE20) sead::SafeString("walk");
    new ((void*)data_0073FE28) sead::SafeString("run");
    new ((void*)data_0073FE30) sead::SafeString("bark_st");
    new ((void*)data_0073FE38) sead::SafeString("bark");
    new ((void*)data_0073FE40) sead::SafeString("down_st");
    new ((void*)data_0073FE48) sead::SafeString("down");
    new ((void*)data_0073FE50) sead::SafeString("appearance_st");
    new ((void*)data_0073FE58) sead::SafeString("appearance_ed");
    new ((void*)data_0073FE60) sead::SafeString("sight");
    new ((void*)data_0073FE68) sead::SafeString("attack_st");
    new ((void*)data_0073FE70) sead::SafeString("attack_ed");
    new ((void*)data_0073FE78) sead::SafeString("walk_st");
    new ((void*)data_0073FE80) sead::SafeString("bite");
    new ((void*)data_0073FE88) sead::SafeString("weaken");
    new ((void*)data_0073FE90) sead::SafeString("struggle");
    new ((void*)data_0073FE98) sead::SafeString("recurve_st");
    new ((void*)data_0073FEA0) sead::SafeString("recurve_loop");
    new ((void*)data_0073FEA8) sead::SafeString("recurve_ed");
    new ((void*)data_0073FEB0) sead::SafeString("sore");
    new ((void*)data_0073FEB8) sead::SafeString("sore_ed");
    new ((void*)data_0073FEC0) sead::SafeString("break");
    new ((void*)data_0073FEC8) sead::SafeString("down");
    new ((void*)sEnemyJewelRockMaterialAnimNames) sead::SafeString("end_st");
    new ((void*)sEnemyJewelRockMaskModelNames) sead::SafeString("JewelRock_Mask1");
    new ((void*)data_0073FED8) sead::SafeString("JewelRock_Mask2");
    new ((void*)sEnemyJewelRockSecondMaskNames) sead::SafeString("JewelRock_Mask2");
    new ((void*)sEnemyJewelRockMaskJointNames) sead::SafeString("Joint_Mask_L");
    new ((void*)data_0073FEE8) sead::SafeString("Joint_Mask_R");
    new ((void*)sEnemyJewelRockLimbMeshNames) sead::SafeString("Jewel_arm_l");
    new ((void*)data_0073FEF8) sead::SafeString("Jewel_arm_r");
    new ((void*)data_0073FF00) sead::SafeString("Jewel_leg_l");
    new ((void*)data_0073FF08) sead::SafeString("Jewel_leg_r2");
    new ((void*)sEnemyJewelRockPartJointNames) sead::SafeString("ear_r");
    new ((void*)data_0073FF18) sead::SafeString("arm_l1");
    new ((void*)data_0073FF20) sead::SafeString("arm_r1");
    new ((void*)data_0073FF28) sead::SafeString("leg_l1");
    new ((void*)data_0073FF30) sead::SafeString("leg_r1");
    new ((void*)sEnemyJewelRockLimbBreakEffectNames) sead::SafeString("BreakArmL");
    new ((void*)data_0073FF40) sead::SafeString("BreakArmR");
    new ((void*)data_0073FF48) sead::SafeString("BreakLegL");
    new ((void*)data_0073FF50) sead::SafeString("BreakLegR");
    new ((void*)sEnemyJewelRockLimbBreakNEffectNames) sead::SafeString("BreakNArmL");
    new ((void*)data_0073FF60) sead::SafeString("BreakNArmR");
    new ((void*)data_0073FF68) sead::SafeString("BreakNLegL");
    new ((void*)data_0073FF70) sead::SafeString("BreakNLegR");
    new ((void*)sEnemyJewelRockDarkEffectNames) sead::SafeString("DarkHead");
    new ((void*)data_0073FF80) sead::SafeString("DarkChest");
    new ((void*)data_0073FF88) sead::SafeString("DarkHip");
    new ((void*)data_0073FF90) sead::SafeString("Eye");
    new ((void*)sEnemyJewelRockHeadJointNames) sead::SafeString("ear_r");
    new ((void*)data_0073FFA0) sead::SafeString("mouse_1");
    sEnemyJewelRockFrontSize.x = 3.2f;
    sEnemyJewelRockFrontSize.y = 4.0f;
    sEnemyJewelRockFrontSize.z = 3.2f;
    sEnemyJewelRockHipSize.x = 3.5f;
    sEnemyJewelRockHipSize.y = 4.0f;
    sEnemyJewelRockHipSize.z = 3.5f;
    sEnemyJewelRockBareFrontSize.x = 3.0f;
    sEnemyJewelRockBareFrontSize.y = 2.5f;
    sEnemyJewelRockBareFrontSize.z = 3.0f;
    sEnemyJewelRockBareHipSize.x = 3.2f;
    sEnemyJewelRockBareHipSize.y = 2.5f;
    sEnemyJewelRockBareHipSize.z = 3.2f;
    sEnemyJewelRockFrontSphereOffset.x = 0.0f;
    sEnemyJewelRockFrontSphereOffset.y = 0.0f;
    sEnemyJewelRockFrontSphereOffset.z = 1.5f;
    sEnemyJewelRockHipSphereOffset.x = 0.0f;
    sEnemyJewelRockHipSphereOffset.y = 0.0f;
    sEnemyJewelRockHipSphereOffset.z = -2.0f;
    sEnemyJewelRockBareFrontSphereOffset.x = 0.0f;
    sEnemyJewelRockBareFrontSphereOffset.y = 0.0f;
    sEnemyJewelRockBareFrontSphereOffset.z = 1.2f;
    sEnemyJewelRockBareHipSphereOffset.x = 0.0f;
    sEnemyJewelRockBareHipSphereOffset.y = 0.0f;
    sEnemyJewelRockBareHipSphereOffset.z = -3.0f;
    sEnemyJewelRockEarOffset.x = 0.0f;
    sEnemyJewelRockEarOffset.y = 0.0f;
    sEnemyJewelRockEarOffset.z = 0.0f;
    sEnemyJewelRockLeftArmOffset.x = 0.0f;
    sEnemyJewelRockLeftArmOffset.y = 0.0f;
    sEnemyJewelRockLeftArmOffset.z = -0.2f;
    sEnemyJewelRockRightArmOffset.x = 0.0f;
    sEnemyJewelRockRightArmOffset.y = 0.0f;
    sEnemyJewelRockRightArmOffset.z = -0.2f;
    sEnemyJewelRockLeftLegOffset.x = 0.0f;
    sEnemyJewelRockLeftLegOffset.y = 0.0f;
    sEnemyJewelRockLeftLegOffset.z = 0.2f;
    sEnemyJewelRockRightLegOffset.x = 0.0f;
    sEnemyJewelRockRightLegOffset.y = 0.0f;
    sEnemyJewelRockRightLegOffset.z = 0.2f;
    s32 v = degToAngle(4.0f);
    sEnemyJewelRockSwingMinStep = v;
    sEnemyJewelRockSwingMaxStep = degToAngle(8.0f);
    s32 v2 = degToAngle(15.0f);
    sEnemyJewelRockSwingAmplitude = v2;
    sEnemyJewelRockSwingStopAmplitude = degToAngle(6.0f);
    s32 v3 = degToAngle(1.0f);
    sEnemyJewelRockHeadMinStep = v3;
    sEnemyJewelRockHeadMaxStep = degToAngle(5.0f);
    s32 v4 = degToAngle(30.0f);
    sEnemyJewelRockHeadMaxYaw = v4;
    sEnemyJewelRockHeadReturnMinStep = degToAngle(0.1f);
    sEnemyJewelRockHeadReturnMaxStep = degToAngle(2.0f);
    s32 v5 = degToAngle(0.2f);
    sEnemyJewelRockChestMinStep = v5;
    s32 v6 = degToAngle(0.8f);
    sEnemyJewelRockChestMaxStep = v6;
    sEnemyJewelRockChestMaxYaw = degToAngle(28.0f);
    sEnemyJewelRockTailMinStep = v5;
    sEnemyJewelRockTailMaxStep = v6;
    sEnemyJewelRockTailMaxYaw = v4;
    sEnemyJewelRockAppearCameraOffset.x = 0.0f;
    sEnemyJewelRockAppearCameraOffset.y = 6.0f;
    sEnemyJewelRockAppearCameraOffset.z = 0.8f;
    sEnemyJewelRockFallOffset.x = 0.0f;
    sEnemyJewelRockFallOffset.y = 5.0f;
    sEnemyJewelRockFallOffset.z = 0.0f;
    sEnemyJewelRockSufferCameraOffset.x = 0.0f;
    sEnemyJewelRockSufferCameraOffset.y = 3.0f;
    sEnemyJewelRockSufferCameraOffset.z = 0.0f;
    sEnemyJewelRockShiftCameraOffset.x = 0.0f;
    sEnemyJewelRockShiftCameraOffset.y = 4.0f;
    sEnemyJewelRockShiftCameraOffset.z = -1.8f;
    sEnemyJewelRockDieCameraOffset.x = 0.0f;
    sEnemyJewelRockDieCameraOffset.y = 3.0f;
    sEnemyJewelRockDieCameraOffset.z = -1.8f;
    sEnemyJewelRockMoveMaxAngle = v2;
    s32 v7 = degToAngle(50.0f);
    sEnemyJewelRockTailMaxAngle = v7;
    sEnemyJewelRockBareTailMaxAngle = degToAngle(70.0f);
    sEnemyJewelRockTurnMinStep = v3;
    s32 v8 = degToAngle(2.5f);
    sEnemyJewelRockTurnMaxStep = v8;
    sEnemyJewelRockBulletSpread = degToAngle(60.0f);
    sEnemyJewelRockRunMaxStep = v8;
    sEnemyJewelRockFastRunMaxStep = v;
    sEnemyJewelRockRunOffset.x = 0.0f;
    sEnemyJewelRockRunOffset.y = 0.0f;
    sEnemyJewelRockRunOffset.z = 1.0f;
    sEnemyJewelRockRunMinStep = v3;
    sEnemyJewelRockBiteMaxAngle = v7;
    data_0074008C = 0.0f;
    data_00740090 = 0.0f;
    data_00740094 = 3.3f;
    *sEnemyJewelRockPartOffsets = *&sEnemyJewelRockEarOffset;
    sEnemyJewelRockPartOffsets[1] = *&sEnemyJewelRockLeftArmOffset;
    sEnemyJewelRockPartOffsets[2] = *&sEnemyJewelRockRightArmOffset;
    sEnemyJewelRockPartOffsets[3] = *&sEnemyJewelRockLeftLegOffset;
    sEnemyJewelRockPartOffsets[4] = *&sEnemyJewelRockRightLegOffset;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 1;
    shapes.mBody2 = 0;
    shapes.mAttack2 = 0;
    new ((void*)&sEnemyJewelRockParam) EnemyParam("JewelRock", 0, 1, 0, &shapes, 0xB);
    sEnemyJewelRockActionSlotNames.mPtrs = (void**)data_0073FBAC;
    sEnemyJewelRockActionSlotNames.mPtrNumMax = 5;
    sEnemyJewelRockActionSlotNames.mPtrNum = 0;
    f32* sEnemyJewelRockBaseScale2 = sEnemyJewelRockBaseScale;
    if (!sEnemyJewelRockBaseScale2) sEnemyJewelRockBaseScale2 = &sEnemyJewelRockDefaultBaseScale;
    new ((void*)&sEnemyJewelRockProfile) ActorProfile((s32)&createEnemyJewelRock, cActorId_EnemyJewelRock, "EnemyJewelRock", (sead::PtrArrayImpl*)&sEnemyJewelRockActionSlotNames, "\203\127\203\205\203\107\203\213\203\215\203\142\203\116" /* ジュエルロック */, sEnemyJewelRockBaseScale2);
}

void initEnemyRupeeLikeStatics()
{
    EnemyShapeIndices shapes;
    sEnemyRupeeLikeTimeouts.mInfiniteLow = -1;
    sEnemyRupeeLikeTimeouts.mInfiniteHigh = -1;
    sEnemyRupeeLikeTimeouts.mZeroLow = 0;
    sEnemyRupeeLikeTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyRupeeLikeAnimNames) sead::SafeString("walk");
    new ((void*)data_007460F8) sead::SafeString("eat_st");
    new ((void*)data_00746100) sead::SafeString("eat_ed");
    new ((void*)data_00746108) sead::SafeString("spit");
    new ((void*)data_00746110) sead::SafeString("run");
    new ((void*)data_00746118) sead::SafeString("damage");
    new ((void*)data_00746120) sead::SafeString("piyopiyo");
    new ((void*)data_00746128) sead::SafeString("jitabata");
    new ((void*)data_00746130) sead::SafeString("appearance");
    new ((void*)data_00746138) sead::SafeString("dead_st");
    new ((void*)data_00746140) sead::SafeString("dead_ed");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyRupeeLikeParam) EnemyParam(0, 0, 0, 0, &shapes, 0xB);
    new ((void*)&sEnemyRupeeLikeTwinkleAnimName) sead::SafeString("twinkle");
    new ((void*)&sEnemyRupeeLikeSilverAnimName) sead::SafeString("RupeeSilver");
    sEnemyRupeeLikeActionSlotNames.mPtrNumMax = 5;
    sEnemyRupeeLikeActionSlotNames.mPtrs = (void**)data_00745E94;
    sEnemyRupeeLikeActionSlotNames.mPtrNum = 0;
    f32* sEnemyRupeeLikeBaseScale2 = sEnemyRupeeLikeBaseScale;
    if (!sEnemyRupeeLikeBaseScale2) sEnemyRupeeLikeBaseScale2 = &sEnemyRupeeLikeDefaultBaseScale;
    new ((void*)&sEnemyRupeeLikeProfile) ActorProfile((s32)&createEnemyRupeeLike, cActorId_EnemyRupeeLike, "EnemyRupeeLike", (sead::PtrArrayImpl*)&sEnemyRupeeLikeActionSlotNames, "\203\213\203\163\201\133\203\211\203\103\203\116" /* ルピーライク */, sEnemyRupeeLikeBaseScale2);
}

void initGameTextBoxStatics()
{
    sGameTextBoxTimeouts.mInfiniteLow = -1;
    sGameTextBoxTimeouts.mInfiniteHigh = -1;
    sGameTextBoxTimeouts.mZeroLow = 0;
    sGameTextBoxTimeouts.mZeroHigh = 0;
    sGameTextBoxTypeInfo = (s32)&sTextBoxTypeInfo;
    sPartsPaneTypeInfo = (s32)&sPartsTypeInfo;
}

void initTimeouts_005C3EEC()
{
    sTimeouts_0070B950.mInfiniteLow = -1;
    sTimeouts_0070B950.mInfiniteHigh = -1;
    sTimeouts_0070B950.mZeroLow = 0;
    sTimeouts_0070B950.mZeroHigh = 0;
}

void initTimeouts_005C3F18()
{
    sTimeouts_0070B9A0.mInfiniteLow = -1;
    sTimeouts_0070B9A0.mInfiniteHigh = -1;
    sTimeouts_0070B9A0.mZeroLow = 0;
    sTimeouts_0070B9A0.mZeroHigh = 0;
}

void initModelColorTransitionStatics()
{
    sModelColorTransitionTimeouts.mInfiniteLow = -1;
    sModelColorTransitionTimeouts.mInfiniteHigh = -1;
    sModelColorTransitionTimeouts.mZeroLow = 0;
    sModelColorTransitionTimeouts.mZeroHigh = 0;
}

void initEffectLightStatics()
{
    sEffectLightTimeouts.mInfiniteLow = -1;
    sEffectLightTimeouts.mInfiniteHigh = -1;
    sEffectLightTimeouts.mZeroLow = 0;
    sEffectLightTimeouts.mZeroHigh = 0;
    new ((void*)data_0070BA5C) sead::SafeString("hit_swordA");
    new ((void*)data_0070BA68) sead::SafeString("hit_swordB");
    new ((void*)data_0070BA74) sead::SafeString("rebound_swordA");
    new ((void*)data_0070BA80) sead::SafeString("rebound_swordB");
    new ((void*)data_0070BA8C) sead::SafeString("rebound_shield");
    new ((void*)data_0070BA98) sead::SafeString("hit_stamp");
    new ((void*)data_0070BAA4) sead::SafeString("getevent_normal");
    new ((void*)data_0070BAB0) sead::SafeString("rodfire");
    new ((void*)data_0070BABC) sead::SafeString("rodfire_snow");
    new ((void*)data_0070BAC8) sead::SafeString("kandelaar");
    new ((void*)data_0070BAD4) sead::SafeString("rodfire");
    new ((void*)data_0070BAE0) sead::SafeString("treasurebox");
    new ((void*)data_0070BAEC) sead::SafeString("treasurebox");
    new ((void*)data_0070BAF8) sead::SafeString("rodfireball");
    new ((void*)data_0070BB04) sead::SafeString("rodfireball_snow");
    new ((void*)data_0070BB10) sead::SafeString("flash");
    __aeabi_atexit();
}

void initSceneEnvMgrStatics()
{
    sSceneEnvMgrTimeouts.mInfiniteLow = -1;
    sSceneEnvMgrTimeouts.mInfiniteHigh = -1;
    sSceneEnvMgrTimeouts.mZeroLow = 0;
    sSceneEnvMgrTimeouts.mZeroHigh = 0;
    new ((void*)sSceneEnvCharacterLightKeys) sead::SafeString("ch0");
    new ((void*)data_0074F744) sead::SafeString("ch1");
    new ((void*)data_0074F74C) sead::SafeString("ch2");
    new ((void*)sSceneEnvBackgroundLightKeys) sead::SafeString("bg0");
    new ((void*)data_0074F75C) sead::SafeString("bg1");
    new ((void*)data_0074F764) sead::SafeString("bg2");
    new ((void*)sSceneEnvFixedLightKeys) sead::SafeString("isfixed_ch");
    new ((void*)data_0074F774) sead::SafeString("isfixed");
    new ((void*)&sSceneEnvFollowKey) sead::SafeString("follow");
    new ((void*)&sSceneEnvDarkKey) sead::SafeString("isdark");
    new ((void*)&sSceneEnvDarkBackgroundKey) sead::SafeString("darkbgsp");
    new ((void*)&sSceneEnvDarkLightKey) sead::SafeString("dlgt");
    new ((void*)sSceneEnvFogKeys) sead::SafeString("fog0");
    new ((void*)data_0074F784) sead::SafeString("fog1");
    new ((void*)&sSceneEnvColorSetKey) sead::SafeString("clr");
    new ((void*)&sSceneEnvAmbientKey) sead::SafeString("amb");
    new ((void*)sSceneEnvScopeKeys) sead::SafeString("cmn");
    new ((void*)data_0074F794) sead::SafeString("crs");
    new ((void*)data_0074F79C) sead::SafeString("stg");
    new ((void*)data_0074F7A4) sead::SafeString("obj");
    new ((void*)&sSceneEnvSwitchKey) sead::SafeString("sw");
    new ((void*)&sSceneEnvFilterKey) sead::SafeString("pe");
    new ((void*)&sSceneEnvNoFilterKey) sead::SafeString("no_pe");
    new ((void*)&sSceneEnvFilterColorKey) sead::SafeString("peclr");
    new ((void*)&sSceneEnvEffectLightKey) sead::SafeString("eft");
    sDefaultEffectLightParams.x = 2.0f;
    sDefaultEffectLightParams.y = 0.9f;
    sDefaultEffectLightParams.z = 1.0f;
}

void initTimeouts_005C44CC()
{
    sTimeouts_0070C918.mInfiniteLow = -1;
    sTimeouts_0070C918.mInfiniteHigh = -1;
    sTimeouts_0070C918.mZeroLow = 0;
    sTimeouts_0070C918.mZeroHigh = 0;
}

void initArrowPaneNames3()
{
    sArrowPanes3Timeouts.mInfiniteLow = -1;
    sArrowPanes3Timeouts.mInfiniteHigh = -1;
    sArrowPanes3Timeouts.mZeroLow = 0;
    sArrowPanes3Timeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames3) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00768058) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00768060) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00768068) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initCarriedActorStatics()
{
    sCarriedActorTimeouts.mInfiniteLow = -1;
    sCarriedActorTimeouts.mInfiniteHigh = -1;
    sCarriedActorTimeouts.mZeroLow = 0;
    sCarriedActorTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames19) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007687B0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007687B8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007687C0) sead::SafeString("N_ArrowR_00");
    sCarriedId = 0;
}

void initMassBlockColorStatics()
{
    sMassBlockColorTimeouts.mInfiniteLow = -1;
    sMassBlockColorTimeouts.mInfiniteHigh = -1;
    sMassBlockColorTimeouts.mZeroLow = 0;
    sMassBlockColorTimeouts.mZeroHigh = 0;
    sMassBlockColorBlueActionSlotNames.mPtrNumMax = 5;
    sMassBlockColorBlueActionSlotNames.mPtrs = (void**)data_00768F0C;
    sMassBlockColorBlueActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassBlockColorBlueProfile) ActorProfile((s32)&createMassBlockColorBlue, cActorId_MassBlockColorBlue, "MassBlockColorBlue", (sead::PtrArrayImpl*)&sMassBlockColorBlueActionSlotNames, "\220\302\203\165\203\215\203\142\203\116" /* 青ブロック */, NULL);
    sMassBlockColorRedActionSlotNames.mPtrNumMax = 5;
    sMassBlockColorRedActionSlotNames.mPtrs = (void**)data_00769174;
    sMassBlockColorRedActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassBlockColorRedProfile) ActorProfile((s32)&createMassBlockColorRed, cActorId_MassBlockColorRed, "MassBlockColorRed", (sead::PtrArrayImpl*)&sMassBlockColorRedActionSlotNames, "\220\324\203\165\203\215\203\142\203\116" /* 赤ブロック */, NULL);
}

void initMassHammerStopStatics()
{
    sMassHammerStopTimeouts.mInfiniteLow = -1;
    sMassHammerStopTimeouts.mInfiniteHigh = -1;
    sMassHammerStopTimeouts.mZeroLow = 0;
    sMassHammerStopTimeouts.mZeroHigh = 0;
    sMassHammerStopLightActionSlotNames.mPtrNumMax = 5;
    sMassHammerStopLightActionSlotNames.mPtrs = (void**)data_0076A9B4;
    sMassHammerStopLightActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassHammerStopLightProfile) ActorProfile((s32)&createMassHammerStop, cActorId_MassHammerStopLight, "MassHammerStopLight", (sead::PtrArrayImpl*)&sMassHammerStopLightActionSlotNames, "\215\131\201\151\214\365\201\152" /* 杭（光） */, NULL);
    sMassHammerStopDarkActionSlotNames.mPtrNumMax = 5;
    sMassHammerStopDarkActionSlotNames.mPtrs = (void**)data_0076AC1C;
    sMassHammerStopDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassHammerStopDarkProfile) ActorProfile((s32)&createMassHammerStop, cActorId_MassHammerStopDark, "MassHammerStopDark", (sead::PtrArrayImpl*)&sMassHammerStopDarkActionSlotNames, "\215\131\201\151\210\305\201\152" /* 杭（闇） */, NULL);
}

void initTimeouts_005C4958()
{
    sTimeouts_0070D848.mInfiniteLow = -1;
    sTimeouts_0070D848.mInfiniteHigh = -1;
    sTimeouts_0070D848.mZeroLow = 0;
    sTimeouts_0070D848.mZeroHigh = 0;
}

void initMojGuruGuruBarStatics()
{
    sMojGuruGuruBarTimeouts.mInfiniteLow = -1;
    sMojGuruGuruBarTimeouts.mInfiniteHigh = -1;
    sMojGuruGuruBarTimeouts.mZeroLow = 0;
    sMojGuruGuruBarTimeouts.mZeroHigh = 0;
    sMojGuruGuruBarActionSlotNames.mPtrNum = 0;
    sMojGuruGuruBarActionSlotNames.mPtrNumMax = 5;
    sMojGuruGuruBarActionSlotNames.mPtrs = (void**)data_00757C6C;
    new ((void*)&sMojGuruGuruBarProfile) ActorProfile((s32)&createMojGuruGuruBar, cActorId_MojGuruGuruBar, "MojGuruGuruBar", (sead::PtrArrayImpl*)&sMojGuruGuruBarActionSlotNames, "\203\117\203\213\203\117\203\213\203\157\201\133" /* グルグルバー */, NULL);
}

void initMojRentalHouseStatics()
{
    sMojRentalHouseTimeouts.mInfiniteLow = -1;
    sMojRentalHouseTimeouts.mInfiniteHigh = -1;
    sMojRentalHouseTimeouts.mZeroLow = 0;
    sMojRentalHouseTimeouts.mZeroHigh = 0;
    sMojRentalHouseActionSlotNames.mPtrNum = 0;
    sMojRentalHouseActionSlotNames.mPtrNumMax = 5;
    sMojRentalHouseActionSlotNames.mPtrs = (void**)data_0075CAC8;
    new ((void*)&sMojRentalHouseProfile) ActorProfile((s32)&createMojRentalHouse, cActorId_MojRentalHouse, "MojRentalHouse", (sead::PtrArrayImpl*)&sMojRentalHouseActionSlotNames, "\203\212\203\223\203\116\202\314\211\306" /* リンクの家 */, NULL);
}

void initMojSwitchColorStatics()
{
    sMojSwitchColorTimeouts.mInfiniteLow = -1;
    sMojSwitchColorTimeouts.mInfiniteHigh = -1;
    sMojSwitchColorTimeouts.mZeroLow = 0;
    sMojSwitchColorTimeouts.mZeroHigh = 0;
    sMojSwitchColorActionSlotNames.mPtrNum = 0;
    sMojSwitchColorActionSlotNames.mPtrNumMax = 5;
    sMojSwitchColorActionSlotNames.mPtrs = (void**)data_0075E678;
    new ((void*)&sMojSwitchColorProfile) ActorProfile((s32)&createMojSwitchColor, cActorId_MojSwitchColor, "MojSwitchColor", (sead::PtrArrayImpl*)&sMojSwitchColorActionSlotNames, "\220\324\220\302\203\130\203\103\203\142\203\140" /* 赤青スイッチ */, NULL);
}

void initMojSwitchWaterStatics()
{
    sMojSwitchWaterTimeouts.mInfiniteLow = -1;
    sMojSwitchWaterTimeouts.mInfiniteHigh = -1;
    sMojSwitchWaterTimeouts.mZeroLow = 0;
    sMojSwitchWaterTimeouts.mZeroHigh = 0;
    new ((void*)sMojSwitchWaterAnimNames) sead::SafeString("TurnLeft");
    new ((void*)data_007605BC) sead::SafeString("TurnRight");
    new ((void*)data_007605C4) sead::SafeString("AttemptedLeft");
    new ((void*)data_007605CC) sead::SafeString("AttemptedRight");
    new ((void*)data_007605D4) sead::SafeString("SetLeft");
    new ((void*)data_007605DC) sead::SafeString("SetRight");
    new ((void*)&sMojSwitchWaterLeftJointName) sead::SafeString("Left");
    new ((void*)&sMojSwitchWaterRightJointName) sead::SafeString("Right");
    new ((void*)sMojSwitchWaterMaterialAnimNames) sead::SafeString("SwitchWater");
    sMojSwitchWaterActionSlotNames.mPtrNum = 0;
    sMojSwitchWaterActionSlotNames.mPtrNumMax = 5;
    sMojSwitchWaterActionSlotNames.mPtrs = (void**)data_00760358;
    new ((void*)&sMojSwitchWaterProfile) ActorProfile((s32)&createMojSwitchWater, cActorId_MojSwitchWater, "MojSwitchWater", (sead::PtrArrayImpl*)&sMojSwitchWaterActionSlotNames, "\220\205\226\312\217\343\211\272\203\130\203\103\203\142\203\140" /* 水面上下スイッチ */, NULL);
}

void initMojTileTornadoStatics()
{
    sMojTileTornadoTimeouts.mInfiniteLow = -1;
    sMojTileTornadoTimeouts.mInfiniteHigh = -1;
    sMojTileTornadoTimeouts.mZeroLow = 0;
    sMojTileTornadoTimeouts.mZeroHigh = 0;
    sTileTornadoOrbitAccel = degToAngle(0.9f);
    sTileTornadoOrbitSpeedMax = degToAngle(6.0f);
    sTileTornadoSpinAccel = degToAngle(10.0f);
    sTileTornadoSpinSpeedMax = degToAngle(20.0f);
    sTileTornadoSpinBrake = degToAngle(0.1f);
    sMojTileTornadoActionSlotNames.mPtrNum = 0;
    sMojTileTornadoActionSlotNames.mPtrNumMax = 5;
    sMojTileTornadoActionSlotNames.mPtrs = (void**)data_00760B18;
    new ((void*)&sMojTileTornadoProfile) ActorProfile((s32)&createMojTileTornado, cActorId_MojTileTornado, "MojTileTornado", (sead::PtrArrayImpl*)&sMojTileTornadoActionSlotNames, "\225\227\216\324\203\136\203\103\203\213" /* 風車タイル */, NULL);
}

void initMojTreasureBoxStatics()
{
    sMojTreasureBoxTimeouts.mInfiniteLow = -1;
    sMojTreasureBoxTimeouts.mInfiniteHigh = -1;
    sMojTreasureBoxTimeouts.mZeroLow = 0;
    sMojTreasureBoxTimeouts.mZeroHigh = 0;
    sMojTreasureBoxLActionSlotNames.mPtrNumMax = 5;
    sMojTreasureBoxLActionSlotNames.mPtrs = (void**)data_00761720;
    sMojTreasureBoxLActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojTreasureBoxLProfile) ActorProfile((s32)&createMojTreasureBoxL, cActorId_MojTreasureBoxL, "MojTreasureBoxL", (sead::PtrArrayImpl*)&sMojTreasureBoxLActionSlotNames, "\225\363\224\240(\221\345)" /* 宝箱(大) */, NULL);
    sMojTreasureBoxSActionSlotNames.mPtrNumMax = 5;
    sMojTreasureBoxSActionSlotNames.mPtrs = (void**)data_00761988;
    sMojTreasureBoxSActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojTreasureBoxSProfile) ActorProfile((s32)&createMojTreasureBoxS, cActorId_MojTreasureBoxS, "MojTreasureBoxS", (sead::PtrArrayImpl*)&sMojTreasureBoxSActionSlotNames, "\225\363\224\240(\217\254)" /* 宝箱(小) */, NULL);
}

void initNpcCrossOldManStatics()
{
    sNpcCrossOldManTimeouts.mInfiniteLow = -1;
    sNpcCrossOldManTimeouts.mInfiniteHigh = -1;
    sNpcCrossOldManTimeouts.mZeroLow = 0;
    sNpcCrossOldManTimeouts.mZeroHigh = 0;
    new ((void*)sNpcCrossOldManArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007719E4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007719EC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007719F4) sead::SafeString("N_ArrowR_00");
    new ((void*)&sNpcCrossOldManForceTalkLabel) sead::SafeString("CrossForceTalk");
    new ((void*)&sNpcCrossOldManHeadJointName) sead::SafeString("head_jnt");
    new ((void*)&sNpcCrossOldManSpineJointName) sead::SafeString("chest_jnt");
    new ((void*)&sNpcCrossOldManSubModelJointName) sead::SafeString("cl_RhandA");
    new ((void*)sNpcCrossOldManAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DBA4) sead::SafeString("talk");
    new ((void*)data_0070DBB0) sead::SafeString("step");
    new ((void*)data_0070DBBC) sead::SafeString("walk");
    new ((void*)sNpcCrossOldManSubModelAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DBD4) sead::SafeString("talk");
    new ((void*)data_0070DBE0) sead::SafeString("step");
    sNpcCrossOldManParam.mWalkSpeed = 0.04f;
    sNpcCrossOldManParam.mScale = 1.1f;
    sNpcCrossOldManParam.mLookTurnMin = 1.5f;
    sNpcCrossOldManParam.mLookTurnMax = 5.0f;
    sNpcCrossOldManParam.mLookDistance = 3.0f;
    sNpcCrossOldManParam.mInteractRadius = 1.0f;
    sNpcCrossOldManParam.mBlendFrames = 0xE;
    sNpcCrossOldManParam.mLookAngle = 0x5F;
    sNpcCrossOldManParam.mTalkAngle = 0xB4;
    sNpcCrossOldManParam.mCameraPitch = 0xEE;
    sNpcCrossOldManParam.mMinHeadPitch = 0xEC;
    sNpcCrossOldManParam.mMaxHeadPitch = 0xF;
    sNpcCrossOldManParam.mMaxHeadYaw = 0x28;
    sNpcCrossOldManParam.mMaxSpineYaw = 1;
    sNpcCrossOldManModelInfo.mType = 0;
    sNpcCrossOldManModelInfo.mModelIndex = -1;
    sNpcCrossOldManModelInfo.mIndex = 0;
    sNpcCrossOldManModelInfo.mInteractShapeIndex = 1;
    sNpcCrossOldManModelInfo.unkD = 1;
    sNpcCrossOldManActionSlotNames.mPtrNum = 0;
    sNpcCrossOldManActionSlotNames.mPtrNumMax = 5;
    sNpcCrossOldManActionSlotNames.mPtrs = (void**)data_00771780;
    new ((void*)&sNpcCrossOldManProfile) ActorProfile((s32)&createNpcCrossOldMan, cActorId_NpcCrossOldMan, "NpcCrossOldMan", (sead::PtrArrayImpl*)&sNpcCrossOldManActionSlotNames, "\202\267\202\352\210\341\202\242\226\352\202\263\202\361" /* すれ違い爺さん */, NULL);
}

void initNpcFortuneGirlStatics()
{
    sNpcFortuneGirlTimeouts.mInfiniteLow = -1;
    sNpcFortuneGirlTimeouts.mInfiniteHigh = -1;
    sNpcFortuneGirlTimeouts.mZeroLow = 0;
    sNpcFortuneGirlTimeouts.mZeroHigh = 0;
    new ((void*)sNpcFortuneGirlArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00772A0C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00772A14) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00772A1C) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcFortuneGirlAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DDDC) sead::SafeString("talk");
    sNpcFortuneGirlParam.mWalkSpeed = 0.04f;
    sNpcFortuneGirlParam.mScale = 1.0f;
    sNpcFortuneGirlParam.mLookTurnMin = 1.5f;
    sNpcFortuneGirlParam.mLookTurnMax = 5.0f;
    sNpcFortuneGirlParam.mLookDistance = 3.0f;
    sNpcFortuneGirlParam.mInteractRadius = 2.5f;
    sNpcFortuneGirlParam.mBlendFrames = 0xE;
    sNpcFortuneGirlParam.mLookAngle = 0x5F;
    sNpcFortuneGirlParam.mTalkAngle = 0xB4;
    sNpcFortuneGirlParam.mCameraPitch = 0xEE;
    sNpcFortuneGirlParam.mMinHeadPitch = 0xEC;
    sNpcFortuneGirlParam.mMaxHeadPitch = 0xF;
    sNpcFortuneGirlParam.mMaxHeadYaw = 0x19;
    sNpcFortuneGirlParam.mMaxSpineYaw = 0xF;
    sNpcShopManFortuneUraParam.mWalkSpeed = 0.04f;
    sNpcShopManFortuneUraParam.mScale = 1.0f;
    sNpcShopManFortuneUraParam.mLookTurnMin = 1.5f;
    sNpcShopManFortuneUraParam.mLookTurnMax = 3.0f;
    sNpcShopManFortuneUraParam.mLookDistance = 3.0f;
    sNpcShopManFortuneUraParam.mInteractRadius = 2.5f;
    sNpcShopManFortuneUraParam.mBlendFrames = 0xF;
    sNpcShopManFortuneUraParam.mLookAngle = 0x5F;
    sNpcShopManFortuneUraParam.mTalkAngle = 0xB4;
    sNpcShopManFortuneUraParam.mCameraPitch = -0x14;
    sNpcShopManFortuneUraParam.mMinHeadPitch = -0x14;
    sNpcShopManFortuneUraParam.mMaxHeadPitch = 0xF;
    sNpcShopManFortuneUraParam.mMaxHeadYaw = 0x1E;
    sNpcShopManFortuneUraParam.mMaxSpineYaw = 0xF;
    new ((void*)&sHintGlassesItemName) sead::SafeString("HintGlasses_00");
    sNpcFortuneGirlActionSlotNames.mPtrs = (void**)data_00772540;
    sNpcFortuneGirlActionSlotNames.mPtrNumMax = 5;
    sNpcFortuneGirlActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcFortuneGirlProfile) ActorProfile((s32)&createNpcFortuneGirl, cActorId_NpcFortuneGirl, "NpcFortuneGirl", (sead::PtrArrayImpl*)&sNpcFortuneGirlActionSlotNames, "\220\350\202\242\211\256\201\151\214\365\201\152" /* 占い屋（光） */, NULL);
    sNpcShopManFortuneUraActionSlotNames.mPtrNumMax = 5;
    sNpcShopManFortuneUraActionSlotNames.mPtrs = (void**)data_007727A8;
    sNpcShopManFortuneUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcShopManFortuneUraProfile) ActorProfile((s32)&createNpcShopManFortuneUra, cActorId_NpcShopManFortuneUra, "NpcShopManFortuneUra", (sead::PtrArrayImpl*)&sNpcShopManFortuneUraActionSlotNames, "\220\350\202\242\211\256\201\151\210\305\201\152" /* 占い屋（闇） */, NULL);
}

void initNpcGameOctorokStatics()
{
    sNpcGameOctorokTimeouts.mInfiniteLow = -1;
    sNpcGameOctorokTimeouts.mInfiniteHigh = -1;
    sNpcGameOctorokTimeouts.mZeroLow = 0;
    sNpcGameOctorokTimeouts.mZeroHigh = 0;
    new ((void*)sNpcGameOctorokArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007734D4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007734DC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007734E4) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcGameOctorokAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DE84) sead::SafeString("talk");
    new ((void*)data_0070DE90) sead::SafeString("step");
    new ((void*)data_0070DE9C) sead::SafeString("walk");
    sNpcGameOctorokParam.mWalkSpeed = 0.04f;
    sNpcGameOctorokParam.mScale = 1.0f;
    sNpcGameOctorokParam.mLookTurnMin = 1.5f;
    sNpcGameOctorokParam.mLookTurnMax = 5.0f;
    sNpcGameOctorokParam.mLookDistance = 3.0f;
    sNpcGameOctorokParam.mInteractRadius = 1.25f;
    sNpcGameOctorokParam.mBlendFrames = 0xD;
    sNpcGameOctorokParam.mLookAngle = 0x5F;
    sNpcGameOctorokParam.mTalkAngle = 0xB4;
    sNpcGameOctorokParam.mCameraPitch = 0xEE;
    sNpcGameOctorokParam.mMinHeadPitch = 0xEC;
    sNpcGameOctorokParam.mMaxHeadPitch = 0xF;
    sNpcGameOctorokParam.mMaxHeadYaw = 0x28;
    sNpcGameOctorokParam.mMaxSpineYaw = 0x14;
    sNpcGameOctorokActionSlotNames.mPtrNum = 0;
    sNpcGameOctorokActionSlotNames.mPtrNumMax = 5;
    sNpcGameOctorokActionSlotNames.mPtrs = (void**)data_00773270;
    new ((void*)&sNpcGameOctorokProfile) ActorProfile((s32)&createNpcGameOctorok, cActorId_NpcGameOctorok, "NpcGameOctorok", (sead::PtrArrayImpl*)&sNpcGameOctorokActionSlotNames, "NPC\203\111\203\116\203\136\203\215\203\142\203\116" /* NPCオクタロック */, NULL);
}
