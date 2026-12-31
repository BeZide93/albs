#include "System/StaticInitializersTaskFileSelect.hpp"

#include "Actor/ActorFactories3.hpp"
#include "Actor/ActorFactories7.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/AreaRockChecker.hpp"
#include "Actor/Boss/EnemyHagureBossMove.hpp"
#include "Actor/Boss/EnemyHagureBossStates4.hpp"
#include "Actor/Boss/EnemyHagureHead.hpp"
#include "Actor/Boss/EnemyWirtBody.hpp"
#include "Actor/Boss/EnemyWirtShieldStates.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyGiiboParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Field/Course.hpp"
#include "Gfx/GraphicsContext.hpp"
#include "Library/GxCommands.hpp"
#include "Math/Angle.hpp"
#include "Menu/BottomScreen.hpp"
#include "Menu/FieldMapOut.hpp"
#include "Menu/MapSlitPosition.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/StringIterator.hpp"
#include "Minigame/MiniGameRSMgr.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Scene/FileSelectBackgroundFlags.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays10.hpp"
#include "System/StaticArrays13.hpp"
#include "System/StaticArrays4.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern f32 sEnemyFallMasterDefaultBaseScale;
extern f32 sEnemyHagureBossDefaultBaseScale;
extern f32 sEnemyHagureHeadDefaultBaseScale;
extern f32 sEnemyJellyGiiboDefaultBaseScale;
extern f32 sEnemySalamanderDefaultBaseScale;
extern f32 sEnemyShadowLinkDefaultBaseScale;
extern f32 sEnemyWirtShieldDefaultBaseScale;
extern f32 sEnemyUraWirtShieldDefaultBaseScale;
extern f32 sMiniGameRSPeaceDefaultBaseScale;
extern u8 data_006A8B52[];
extern u8 data_006BDFA8[];
extern u8 data_006BDFD4[];
extern u8 data_006EFC8C[];
extern TimeoutConstants sTimeouts_00706DC0;
extern s32 data_007087C8;
extern TimeoutConstants sAreaChangeSceneTimeouts;
extern TimeoutConstants sAreaFixedCameraTimeouts;
extern TimeoutConstants sAreaGroundColorTimeouts;
extern TimeoutConstants sAreaRockCheckerTimeouts;
extern TimeoutConstants sTimeouts_00708910;
extern u8 data_00708970;
extern u8 data_00708971;
extern TimeoutConstants sCameraLimitAreaMgrTimeouts;
extern TimeoutConstants sTimeouts_00709C68;
extern TimeoutConstants sTimeouts_00709E30;
extern TimeoutConstants sFileSelectShadowLinkListTimeouts;
extern f32* sEnemyFallMasterBaseScale;
extern TimeoutConstants sEnemyFallMasterTimeouts;
extern f32* sEnemyHagureBossBaseScale;
extern s32 data_0070A91C;
extern s32 data_0070A958;
extern TimeoutConstants sEnemyHagureBossTimeouts;
extern f32* sEnemyHagureHeadBaseScale;
extern s32 data_0070A9B8;
extern s32 data_0070A9BC;
extern s32 data_0070A9C4;
extern TimeoutConstants sEnemyHagureHeadTimeouts;
extern f32* sEnemyJellyGiiboBaseScale;
extern TimeoutConstants sEnemyJellyGiiboTimeouts;
extern TimeoutConstants sEnemyReactionTimeouts;
extern f32* sEnemySalamanderBaseScale;
extern TimeoutConstants sEnemySalamanderTimeouts;
extern f32* sEnemyShadowLinkBaseScale;
extern TimeoutConstants sEnemyShadowLinkTimeouts;
extern f32* sEnemyWirtShieldBaseScale;
extern f32* sEnemyUraWirtShieldBaseScale;
extern TimeoutConstants sEnemyWirtShieldTimeouts;
extern TimeoutConstants sTimeouts_0070B778;
extern TimeoutConstants sTimeouts_0070B840;
extern TimeoutConstants sMapSlitsTimeouts;
extern TimeoutConstants sColorSetTimeouts;
extern TimeoutConstants sTimeouts_0070B9D8;
extern TimeoutConstants sDefaultShaderMgrTimeouts;
extern TimeoutConstants sOffscreenMgrTimeouts;
extern TimeoutConstants sShadowMgrTimeouts;
extern TimeoutConstants sTimeouts_0070BD18;
extern TimeoutConstants sMapLoruleCastleTimeouts;
extern f32* sMiniGameRSPeaceBaseScale;
extern TimeoutConstants sMiniGameRSPeaceTimeouts;
extern TimeoutConstants sTimeouts_00712910;
extern u8 data_00712941;
extern TimeoutConstants sTaskFileSelectTimeouts;
extern TimeoutConstants sTaskPlayRecordTimeouts;
extern TimeoutConstants sTimeouts_007131D0;
extern TimeoutConstants sTimeouts_007133A0;
extern TimeoutConstants sFieldMapTimeouts;
extern TimeoutConstants sMessageWindowBoardTimeouts;
extern TimeoutConstants sBottomScreenTimeouts;
extern TimeoutConstants sStaffCreditMgrTimeouts;
extern s32 sRequestZeroTimeoutLow;
extern s32 sRequestZeroTimeoutHigh;
extern TimeoutConstants sCecMessageBoxTimeouts;
extern TimeoutConstants sTimeouts_00714AC8;
extern TimeoutConstants sTimeouts_00714DE8;
extern TimeoutConstants sTimeouts_00714F80;
extern TimeoutConstants sTimeouts_00715048;
extern TimeoutConstants sTimeouts_007151A8;
extern TimeoutConstants sMessageSetTimeouts;
extern TimeoutConstants sSafeStringTimeouts;
extern TimeoutConstants sTimeouts_00715378;
extern TimeoutConstants sTimeouts_007153B0;
extern TimeoutConstants sAppletLockTimeouts;
extern TimeoutConstants sTimeouts_007158A0;
extern TimeoutConstants sTimeouts_007159C8;
extern TimeoutConstants sTimeouts_00716278;
extern TimeoutConstants sTimeouts_00716580;
extern TimeoutConstants sTimeouts_007165F8;
extern TimeoutConstants sTimeouts_00716688;
extern s32 data_0071669C;
extern TimeoutConstants sTextWriterTimeouts;
extern TimeoutConstants sTimeouts_007257F0;
extern f32 data_00725800;
extern f32 data_00725804;
extern sead::WSafeString sEmptyWideString;
extern s32 data_007279F8;
extern s32 data_00727A00;
extern s32 data_00727A08;
extern ActionSlotNames sAreaChangeSceneActionSlotNames;
extern u8 data_0072B65C[];
extern ActorProfile sAreaChangeSceneProfile;
extern ActionSlotNames sAreaLoadActionSlotNames;
extern u8 data_0072B8C4[];
extern ActorProfile sAreaLoadProfile;
extern ActionSlotNames sAreaFixedCameraActionSlotNames;
extern u8 data_0072E990[];
extern ActorProfile sAreaFixedCameraProfile;
extern ActionSlotNames sAreaGroundColorActionSlotNames;
extern u8 data_0072EBF8[];
extern ActorProfile sAreaGroundColorProfile;
extern f32 data_0072EE54;
extern f32 data_0072EE58;
extern f32 data_0072EE5C;
extern ActionSlotNames sAreaRockCheckerActionSlotNames;
extern u8 data_0072EE6C[];
extern ActorProfile sAreaRockCheckerProfile;
extern ActionSlotNames sEnemyFallMasterActionSlotNames;
extern u8 data_0073B460[];
extern ActorProfile sEnemyFallMasterProfile;
extern ActionSlotNames sEnemyHagureBossActionSlotNames;
extern u8 data_0073CBF4[];
extern ActorProfile sEnemyHagureBossProfile;
extern u8 data_0073CE58[];
extern u8 data_0073CE60[];
extern u8 data_0073CE70[];
extern u8 data_0073CE78[];
extern u8 data_0073CE80[];
extern u8 data_0073CE88[];
extern u8 data_0073CE90[];
extern u8 data_0073CE98[];
extern u8 data_0073CEA0[];
extern u8 data_0073CEA8[];
extern u8 data_0073CEB0[];
extern u8 data_0073CEB8[];
extern u8 data_0073CEC0[];
extern u8 data_0073CEC8[];
extern u8 data_0073CED0[];
extern u8 data_0073CED8[];
extern u8 data_0073CEE0[];
extern u8 data_0073CEE8[];
extern u8 data_0073CEF0[];
extern u8 data_0073CEF8[];
extern u8 data_0073CF00[];
extern u8 data_0073CF08[];
extern u8 data_0073CF10[];
extern u8 data_0073CF18[];
extern u8 data_0073CF20[];
extern u8 data_0073CF28[];
extern u8 data_0073CF30[];
extern u8 data_0073CF38[];
extern u8 data_0073CF40[];
extern u8 data_0073CF48[];
extern u8 data_0073CF50[];
extern u8 data_0073CF58[];
extern u8 data_0073CF60[];
extern u8 data_0073CF68[];
extern u8 data_0073CF78[];
extern u8 data_0073CF80[];
extern u8 data_0073CF88[];
extern u8 data_0073CF90[];
extern u8 data_0073CFA0[];
extern u8 data_0073CFA8[];
extern u8 data_0073CFB0[];
extern u8 data_0073CFB8[];
extern ActionSlotNames sEnemyHagureHeadActionSlotNames;
extern u8 data_0073D0E0[];
extern ActorProfile sEnemyHagureHeadProfile;
extern u8 data_0073D344[];
extern ActionSlotNames sEnemyJellyGiiboActionSlotNames;
extern u8 data_0073F8BC[];
extern ActorProfile sEnemyJellyGiiboProfile;
extern u8 data_0073FB20[];
extern u8 data_0073FB28[];
extern u8 data_0073FB30[];
extern u8 data_0073FB38[];
extern u8 data_0073FB40[];
extern u8 data_0073FB48[];
extern u8 data_0073FB50[];
extern ActionSlotNames sEnemySalamanderActionSlotNames;
extern u8 data_0074619C[];
extern ActorProfile sEnemySalamanderProfile;
extern u8 data_00746400[];
extern u8 data_00746408[];
extern u8 data_00746410[];
extern u8 data_00746418[];
extern u8 data_00746420[];
extern u8 data_00746428[];
extern u8 data_00746430[];
extern u8 data_00746438[];
extern u8 data_00746440[];
extern u8 data_00746450[];
extern u8 data_00746458[];
extern u8 data_00746B10[];
extern u8 data_00746B18[];
extern u8 data_00746B20[];
extern u8 data_00746B28[];
extern u8 data_00746B30[];
extern u8 data_00746B38[];
extern u8 data_00746B40[];
extern u8 data_00746B48[];
extern u8 data_00746B50[];
extern u8 data_00746B58[];
extern u8 data_00746B60[];
extern u8 data_00746B68[];
extern u8 data_00746B70[];
extern u8 data_00746B78[];
extern u8 data_00746B80[];
extern u8 data_00746B88[];
extern u8 data_00746B90[];
extern u8 data_00746B98[];
extern u8 data_00746BA0[];
extern u8 data_00746BA8[];
extern u8 data_00746BB0[];
extern u8 data_00746BB8[];
extern u8 data_00746BC0[];
extern u8 data_00746BC8[];
extern u8 data_00746BD0[];
extern u8 data_00746BD8[];
extern u8 data_00746BE0[];
extern u8 data_00746BE8[];
extern u8 data_00746BF0[];
extern u8 data_00746BF8[];
extern u8 data_00746C00[];
extern ActionSlotNames sEnemyShadowLinkActionSlotNames;
extern u8 data_00746C14[];
extern ActorProfile sEnemyShadowLinkProfile;
extern f32 data_00746EB8;
extern f32 data_00746EBC;
extern f32 data_00746EC0;
extern ActionSlotNames sEnemyWirtShieldActionSlotNames;
extern u8 data_0074DA70[];
extern ActorProfile sEnemyWirtShieldProfile;
extern ActionSlotNames sEnemyUraWirtShieldActionSlotNames;
extern u8 data_0074DCD8[];
extern ActorProfile sEnemyUraWirtShieldProfile;
extern u8 data_0074DF3C[];
extern u8 data_0074DF44[];
extern u8 data_0074DF4C[];
extern u8 data_0074DF54[];
extern u8 data_0074DF5C[];
extern u8 data_0074DF64[];
extern u8 data_0074DF6C[];
extern u8 data_0074DF74[];
extern u8 data_0074DF7C[];
extern u8 data_0074DF84[];
extern u8 data_0074DF8C[];
extern u8 data_0074DF94[];
extern u8 data_0074DF9C[];
extern u8 data_0074DFA4[];
extern u8 data_0074F560[];
extern u8 data_0074F568[];
extern u8 data_0074F570[];
extern u8 data_0074F7F0[];
extern u8 data_0074F7F8[];
extern u8 data_0074F800[];
extern u8 data_0074F808[];
extern u8 data_0074F810[];
extern u8 data_0074F818[];
extern u8 data_0074F820[];
extern f32 data_0074F828;
extern f32 data_0074F82C;
extern f32 data_0074F830;
extern f32 data_0074F834;
extern ActionSlotNames sMapLoruleCastleActionSlotNames;
extern u8 data_007676BC[];
extern ActorProfile sMapLoruleCastleProfile;
extern ActionSlotNames sMiniGameRSPeaceActionSlotNames;
extern u8 data_0076F9CC[];
extern ActorProfile sMiniGameRSPeaceProfile;
extern u8 data_0076FC30[];
extern u8 data_0076FC38[];
extern u8 data_0076FC40[];
extern u8 data_0076FC50[];
extern u8 data_0076FC58[];
extern f32 data_0079B860;
extern f32 data_0079B864;
extern f32 data_0079B868;
extern f32 data_0079B86C;
extern f32 data_0079B870;
extern f32 data_0079B874;
extern StageLocation sFileSelectLocations0[2];
extern StageLocation sFileSelectLocations1[3];
extern StageLocation sFileSelectLocations2[2];
extern StageLocation sFileSelectLocations3[4];
extern StageLocation sFileSelectLocations4[7];
extern StageLocation sFileSelectLocations5[8];
extern u8 data_0079BBC8[];
extern u8 data_0079BBD0[];
extern u8 data_0079BBD8[];
extern u8 data_0079C6A4[];
extern u8 data_0079C6AC[];
extern u8 data_0079C6B4[];
extern u8 data_0079CC50[];
extern s32 data_007A0340;
extern s32 data_007A0344;
extern s32 data_007A0348;
extern s32 data_007A034C;
extern s32 data_007A0350;
extern s32 data_007A0354;
extern s32 data_007A0358;
extern s32 data_007A0394;
extern s32 data_007A0398;
extern s32 data_007A039C;
extern s32 data_007A03A0;
extern s32 data_007A03A4;
extern u8 data_007A03A8;
extern s32 data_007A03AC;
extern u8 data_007A03B0;

void initTimeouts_005CAAA8()
{
    sTimeouts_00712910.mInfiniteLow = -1;
    sTimeouts_00712910.mInfiniteHigh = -1;
    sTimeouts_00712910.mZeroLow = 0;
    sTimeouts_00712910.mZeroHigh = 0;
}

// The places behind the file selection, by how far the save file has come, and the flags that each is shown with.
void initTaskFileSelectStatics()
{
    sTaskFileSelectTimeouts.mInfiniteLow = -1;
    sTaskFileSelectTimeouts.mInfiniteHigh = -1;
    sTaskFileSelectTimeouts.mZeroLow = 0;
    sTaskFileSelectTimeouts.mZeroHigh = 0;
    data_0079B860 = 64.0f;
    data_0079B864 = 120.0f;
    data_0079B868 = 160.0f;
    data_0079B86C = 120.0f;
    data_0079B870 = 256.0f;
    data_0079B874 = 120.0f;
    sFileSelectLocations0[0].mCourse = cCourse_FieldLight;
    sFileSelectLocations0[0].mStage = 0x11;
    sFileSelectLocations0[0].mEntrance = 0;
    sFileSelectLocations0[0].mHasEntrance = true;
    sFileSelectLocations0[1].mCourse = cCourse_FieldLight;
    sFileSelectLocations0[1].mStage = 0x1A;
    sFileSelectLocations0[1].mEntrance = 0;
    sFileSelectLocations0[1].mHasEntrance = true;
    sFileSelectLocations1[0].mCourse = cCourse_FieldLight;
    sFileSelectLocations1[0].mStage = 0x11;
    sFileSelectLocations1[0].mEntrance = 0;
    sFileSelectLocations1[0].mHasEntrance = true;
    sFileSelectLocations1[1].mCourse = cCourse_FieldLight;
    sFileSelectLocations1[1].mStage = 0x1A;
    sFileSelectLocations1[1].mEntrance = 0;
    sFileSelectLocations1[1].mHasEntrance = true;
    sFileSelectLocations1[2].mCourse = cCourse_FieldLight;
    sFileSelectLocations1[2].mStage = 0x14;
    sFileSelectLocations1[2].mEntrance = 0;
    sFileSelectLocations1[2].mHasEntrance = true;
    sFileSelectLocations2[0].mCourse = cCourse_FieldLight;
    sFileSelectLocations2[0].mStage = 0x11;
    sFileSelectLocations2[0].mEntrance = 0;
    sFileSelectLocations2[0].mHasEntrance = true;
    sFileSelectLocations2[1].mCourse = cCourse_FieldLight;
    sFileSelectLocations2[1].mStage = 0x1A;
    sFileSelectLocations2[1].mEntrance = 0;
    sFileSelectLocations2[1].mHasEntrance = true;
    sFileSelectLocations3[0].mCourse = cCourse_FieldLight;
    sFileSelectLocations3[0].mStage = 0x11;
    sFileSelectLocations3[0].mEntrance = 0;
    sFileSelectLocations3[0].mHasEntrance = true;
    sFileSelectLocations3[1].mCourse = cCourse_FieldLight;
    sFileSelectLocations3[1].mStage = 0x18;
    sFileSelectLocations3[1].mEntrance = 0;
    sFileSelectLocations3[1].mHasEntrance = true;
    sFileSelectLocations3[2].mCourse = cCourse_FieldLight;
    sFileSelectLocations3[2].mStage = 0x14;
    sFileSelectLocations3[2].mEntrance = 0;
    sFileSelectLocations3[2].mHasEntrance = true;
    sFileSelectLocations3[3].mCourse = cCourse_FieldLight;
    sFileSelectLocations3[3].mStage = 0xF;
    sFileSelectLocations3[3].mEntrance = 0;
    sFileSelectLocations3[3].mHasEntrance = true;
    sFileSelectLocations4[0].mCourse = cCourse_FieldLight;
    sFileSelectLocations4[0].mStage = 0x11;
    sFileSelectLocations4[0].mEntrance = 0;
    sFileSelectLocations4[0].mHasEntrance = true;
    sFileSelectLocations4[1].mCourse = cCourse_FieldLight;
    sFileSelectLocations4[1].mStage = 0x18;
    sFileSelectLocations4[1].mEntrance = 0;
    sFileSelectLocations4[1].mHasEntrance = true;
    sFileSelectLocations4[2].mCourse = cCourse_FieldLight;
    sFileSelectLocations4[2].mStage = 0x14;
    sFileSelectLocations4[2].mEntrance = 0;
    sFileSelectLocations4[2].mHasEntrance = true;
    sFileSelectLocations4[3].mCourse = cCourse_FieldLight;
    sFileSelectLocations4[3].mStage = 0xD;
    sFileSelectLocations4[3].mEntrance = 0;
    sFileSelectLocations4[3].mHasEntrance = true;
    sFileSelectLocations4[4].mCourse = cCourse_FieldLight;
    sFileSelectLocations4[4].mStage = 1;
    sFileSelectLocations4[4].mEntrance = 0;
    sFileSelectLocations4[4].mHasEntrance = true;
    sFileSelectLocations4[5].mCourse = cCourse_FieldLight;
    sFileSelectLocations4[5].mStage = 6;
    sFileSelectLocations4[5].mEntrance = 0;
    sFileSelectLocations4[5].mHasEntrance = true;
    sFileSelectLocations4[6].mCourse = cCourse_FieldLight;
    sFileSelectLocations4[6].mStage = 0xF;
    sFileSelectLocations4[6].mEntrance = 0;
    sFileSelectLocations4[6].mHasEntrance = true;
    sFileSelectLocations5[0].mCourse = cCourse_FieldLight;
    sFileSelectLocations5[0].mStage = 0x11;
    sFileSelectLocations5[0].mEntrance = 0;
    sFileSelectLocations5[0].mHasEntrance = true;
    sFileSelectLocations5[1].mCourse = cCourse_FieldDark;
    sFileSelectLocations5[1].mStage = 0x11;
    sFileSelectLocations5[1].mEntrance = 0;
    sFileSelectLocations5[1].mHasEntrance = true;
    sFileSelectLocations5[2].mCourse = cCourse_FieldLight;
    sFileSelectLocations5[2].mStage = 0x18;
    sFileSelectLocations5[2].mEntrance = 0;
    sFileSelectLocations5[2].mHasEntrance = true;
    sFileSelectLocations5[3].mCourse = cCourse_FieldLight;
    sFileSelectLocations5[3].mStage = 0x14;
    sFileSelectLocations5[3].mEntrance = 0;
    sFileSelectLocations5[3].mHasEntrance = true;
    sFileSelectLocations5[4].mCourse = cCourse_FieldLight;
    sFileSelectLocations5[4].mStage = 0xD;
    sFileSelectLocations5[4].mEntrance = 0;
    sFileSelectLocations5[4].mHasEntrance = true;
    sFileSelectLocations5[5].mCourse = cCourse_FieldLight;
    sFileSelectLocations5[5].mStage = 1;
    sFileSelectLocations5[5].mEntrance = 0;
    sFileSelectLocations5[5].mHasEntrance = true;
    sFileSelectLocations5[6].mCourse = cCourse_FieldLight;
    sFileSelectLocations5[6].mStage = 6;
    sFileSelectLocations5[6].mEntrance = 0;
    sFileSelectLocations5[6].mHasEntrance = true;
    sFileSelectLocations5[7].mCourse = cCourse_FieldLight;
    sFileSelectLocations5[7].mStage = 0xF;
    sFileSelectLocations5[7].mEntrance = 0;
    sFileSelectLocations5[7].mHasEntrance = true;
    sFileSelectBackgroundFlags[0].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[0].mLocation.mStage = 2;
    sFileSelectBackgroundFlags[0].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[0].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[1].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[1].mLocation.mStage = 3;
    sFileSelectBackgroundFlags[1].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[1].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[2].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[2].mLocation.mStage = 0xD;
    sFileSelectBackgroundFlags[2].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[2].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[3].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[3].mLocation.mStage = 0x13;
    sFileSelectBackgroundFlags[3].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[3].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[4].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[4].mLocation.mStage = 0xF;
    sFileSelectBackgroundFlags[4].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[4].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[5].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[5].mLocation.mStage = 0x1E;
    sFileSelectBackgroundFlags[5].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[5].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[6].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[6].mLocation.mStage = 0x1A;
    sFileSelectBackgroundFlags[6].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[6].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[7].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[7].mLocation.mStage = 0x22;
    sFileSelectBackgroundFlags[7].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[7].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[8].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[8].mLocation.mStage = 0xA;
    sFileSelectBackgroundFlags[8].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[8].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[9].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[9].mLocation.mStage = 0x11;
    sFileSelectBackgroundFlags[9].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[9].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[10].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[10].mLocation.mStage = 0x18;
    sFileSelectBackgroundFlags[10].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[10].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[11].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[11].mLocation.mStage = 0x14;
    sFileSelectBackgroundFlags[11].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[11].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[12].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[12].mLocation.mStage = 6;
    sFileSelectBackgroundFlags[12].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[12].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[13].mLocation.mCourse = cCourse_FieldLight;
    sFileSelectBackgroundFlags[13].mLocation.mStage = 1;
    sFileSelectBackgroundFlags[13].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[13].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[14].mLocation.mCourse = cCourse_FieldDark;
    sFileSelectBackgroundFlags[14].mLocation.mStage = 2;
    sFileSelectBackgroundFlags[14].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[14].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[15].mLocation.mCourse = cCourse_FieldDark;
    sFileSelectBackgroundFlags[15].mLocation.mStage = 4;
    sFileSelectBackgroundFlags[15].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[15].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[16].mLocation.mCourse = cCourse_FieldDark;
    sFileSelectBackgroundFlags[16].mLocation.mStage = 0;
    sFileSelectBackgroundFlags[16].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[16].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[17].mLocation.mCourse = cCourse_FieldDark;
    sFileSelectBackgroundFlags[17].mLocation.mStage = 0xF;
    sFileSelectBackgroundFlags[17].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[17].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[18].mLocation.mCourse = cCourse_FieldDark;
    sFileSelectBackgroundFlags[18].mLocation.mStage = 0x1E;
    sFileSelectBackgroundFlags[18].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[18].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[19].mLocation.mCourse = cCourse_FieldDark;
    sFileSelectBackgroundFlags[19].mLocation.mStage = 32;
    sFileSelectBackgroundFlags[19].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[19].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[20].mLocation.mCourse = cCourse_FieldDark;
    sFileSelectBackgroundFlags[20].mLocation.mStage = 0x14;
    sFileSelectBackgroundFlags[20].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[20].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[21].mLocation.mCourse = cCourse_FieldDark;
    sFileSelectBackgroundFlags[21].mLocation.mStage = 0x1A;
    sFileSelectBackgroundFlags[21].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[21].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[22].mLocation.mCourse = cCourse_FieldDark;
    sFileSelectBackgroundFlags[22].mLocation.mStage = 0x22;
    sFileSelectBackgroundFlags[22].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[22].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[23].mLocation.mCourse = cCourse_FieldDark;
    sFileSelectBackgroundFlags[23].mLocation.mStage = 0x13;
    sFileSelectBackgroundFlags[23].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[23].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[24].mLocation.mCourse = cCourse_FieldDark;
    sFileSelectBackgroundFlags[24].mLocation.mStage = 0x11;
    sFileSelectBackgroundFlags[24].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[24].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[25].mLocation.mCourse = cCourse_FieldDark;
    sFileSelectBackgroundFlags[25].mLocation.mStage = 0xB;
    sFileSelectBackgroundFlags[25].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[25].mLocation.mHasEntrance = true;
    sFileSelectBackgroundFlags[26].mLocation.mCourse = cCourse_FieldDark;
    sFileSelectBackgroundFlags[26].mLocation.mStage = 3;
    sFileSelectBackgroundFlags[26].mLocation.mEntrance = 0;
    sFileSelectBackgroundFlags[26].mLocation.mHasEntrance = true;
    (u8&)sFileSelectBgmInfo = 0;
    data_00712941 = 0;
}

void initTaskPlayRecordStatics()
{
    sTaskPlayRecordTimeouts.mInfiniteLow = -1;
    sTaskPlayRecordTimeouts.mInfiniteHigh = -1;
    sTaskPlayRecordTimeouts.mZeroLow = 0;
    sTaskPlayRecordTimeouts.mZeroHigh = 0;
}

void initTimeouts_005CB048()
{
    sTimeouts_007131D0.mInfiniteLow = -1;
    sTimeouts_007131D0.mInfiniteHigh = -1;
    sTimeouts_007131D0.mZeroLow = 0;
    sTimeouts_007131D0.mZeroHigh = 0;
}

void initTimeouts_005CB074()
{
    sTimeouts_007133A0.mInfiniteLow = -1;
    sTimeouts_007133A0.mInfiniteHigh = -1;
    sTimeouts_007133A0.mZeroLow = 0;
    sTimeouts_007133A0.mZeroHigh = 0;
}

void initFieldMapStatics()
{
    sFieldMapTimeouts.mInfiniteLow = -1;
    sFieldMapTimeouts.mInfiniteHigh = -1;
    sFieldMapTimeouts.mZeroLow = 0;
    sFieldMapTimeouts.mZeroHigh = 0;
    new ((void*)sFieldMapArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079BBC8) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079BBD0) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079BBD8) sead::SafeString("N_ArrowR_00");
    new ((void*)&sFieldMapLayoutName) sead::SafeString("Gm_FieldMap");
    sLinkPlaceIndoorLight0.x = 12.0f;
    sLinkPlaceIndoorLight0.y = 3.0f;
    sLinkPlaceIndoorLight0.z = 50.0f;
    sLinkPlaceCaveDark4.x = -10.0f;
    sLinkPlaceCaveDark4.y = 0.0f;
    sLinkPlaceCaveDark4.z = -58.5f;
    sLinkPlaceCaveLight17.x = 16.5f;
    sLinkPlaceCaveLight17.y = 0.0f;
    sLinkPlaceCaveLight17.z = -47.5f;
    sLinkPlaceAttractionDark1.x = 26.0f;
    sLinkPlaceAttractionDark1.y = 0.0f;
    sLinkPlaceAttractionDark1.z = -50.3f;
    sLinkPlaceFieldLight37.x = -116.0f;
    sLinkPlaceFieldLight37.y = 0.0f;
    sLinkPlaceFieldLight37.z = -114.5f;
    sLinkPlaceIndoorDark3.x = -50.0f;
    sLinkPlaceIndoorDark3.y = 0.0f;
    sLinkPlaceIndoorDark3.z = 9.5f;
    sLinkPlaceFieldLight44.x = -105.0f;
    sLinkPlaceFieldLight44.y = 0.0f;
    sLinkPlaceFieldLight44.z = 61.5f;
    sLinkPlaceIndoorLight13.x = -105.0f;
    sLinkPlaceIndoorLight13.y = 0.0f;
    sLinkPlaceIndoorLight13.z = 10.0f;
}

void initMessageWindowBoardStatics()
{
    sMessageWindowBoardTimeouts.mInfiniteLow = -1;
    sMessageWindowBoardTimeouts.mInfiniteHigh = -1;
    sMessageWindowBoardTimeouts.mZeroLow = 0;
    sMessageWindowBoardTimeouts.mZeroHigh = 0;
}

void initBottomScreenStatics()
{
    sBottomScreenTimeouts.mInfiniteLow = -1;
    sBottomScreenTimeouts.mInfiniteHigh = -1;
    sBottomScreenTimeouts.mZeroLow = 0;
    sBottomScreenTimeouts.mZeroHigh = 0;
    new ((void*)sScreenBArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C6A4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C6AC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C6B4) sead::SafeString("N_ArrowR_00");
    new ((void*)&sBottomScreenLayoutName) sead::SafeString("Cm_ScreenB");
    __aeabi_atexit();
}

void initStaffCreditMgrStatics()
{
    sStaffCreditMgrTimeouts.mInfiniteLow = -1;
    sStaffCreditMgrTimeouts.mInfiniteHigh = -1;
    sStaffCreditMgrTimeouts.mZeroLow = 0;
    sStaffCreditMgrTimeouts.mZeroHigh = 0;
}

void initAppletLockStatics()
{
    sAppletLockTimeouts.mInfiniteLow = -1;
    sAppletLockTimeouts.mInfiniteHigh = -1;
    sAppletLockTimeouts.mZeroLow = 0;
    sAppletLockTimeouts.mZeroHigh = 0;
    sAppletLock = 0;
    __aeabi_atexit();
}

void initAppletCallbackStatics()
{
    sRequestTimeoutLow = -1;
    sRequestTimeoutHigh = -1;
    sRequestZeroTimeoutLow = 0;
    sRequestZeroTimeoutHigh = 0;
    __aeabi_vec_ctor_nocookie_nodtor((void*)data_0079CC50, (void*)&func_003E4484, 0xC, 2);
    sSleepAcceptedCallbackLock.mLock = 0;
    sSleepAcceptedCallbackLock.initialize();
    __aeabi_atexit();
}

// Sets up a heap that nothing uses.
void initUnusedHeapStatics()
{
    data_007A0344 = 0;
    data_007A0348 = 0;
    data_007A034C = 0;
    data_007A0350 = 0;
    data_007A0354 = 0;
    data_007A0358 = 0;
    data_007A0340 = (s32)data_006EFC8C;
    data_007A0394 = 0;
    data_007A0398 = 0;
    data_007A039C = 0;
    data_007A03A0 = 0;
    data_007A03A4 = 0;
    data_007A03A8 = 0;
    data_007A03AC = 0;
    data_007A03B0 = 0;
    __aeabi_atexit();
}

void initCecMessageBoxStatics()
{
    sCecMessageBoxTimeouts.mInfiniteLow = -1;
    sCecMessageBoxTimeouts.mInfiniteHigh = -1;
    sCecMessageBoxTimeouts.mZeroLow = 0;
    sCecMessageBoxTimeouts.mZeroHigh = 0;
    sCecBoxLock.mLock = 0;
    sCecBoxLock.initialize();
    sCecBufferLock.mLock = 0;
    sCecBufferLock.initialize();
    __aeabi_atexit();
}

void initTimeouts_005CB590()
{
    sTimeouts_007158A0.mInfiniteLow = -1;
    sTimeouts_007158A0.mInfiniteHigh = -1;
    sTimeouts_007158A0.mZeroLow = 0;
    sTimeouts_007158A0.mZeroHigh = 0;
}

void initTimeouts_005CB5BC()
{
    sTimeouts_00716278.mInfiniteLow = -1;
    sTimeouts_00716278.mInfiniteHigh = -1;
    sTimeouts_00716278.mZeroLow = 0;
    sTimeouts_00716278.mZeroHigh = 0;
}

void initTimeouts_005CB5E8()
{
    sTimeouts_00714AC8.mInfiniteLow = -1;
    sTimeouts_00714AC8.mInfiniteHigh = -1;
    sTimeouts_00714AC8.mZeroLow = 0;
    sTimeouts_00714AC8.mZeroHigh = 0;
}

void initTimeouts_005CB614()
{
    sTimeouts_007159C8.mInfiniteLow = -1;
    sTimeouts_007159C8.mInfiniteHigh = -1;
    sTimeouts_007159C8.mZeroLow = 0;
    sTimeouts_007159C8.mZeroHigh = 0;
}

void initTimeouts_005CB640()
{
    sTimeouts_007153B0.mInfiniteLow = -1;
    sTimeouts_007153B0.mInfiniteHigh = -1;
    sTimeouts_007153B0.mZeroLow = 0;
    sTimeouts_007153B0.mZeroHigh = 0;
}

void initTimeouts_005CB66C()
{
    sTimeouts_00716580.mInfiniteLow = -1;
    sTimeouts_00716580.mInfiniteHigh = -1;
    sTimeouts_00716580.mZeroLow = 0;
    sTimeouts_00716580.mZeroHigh = 0;
}

void initTimeouts_005CB698()
{
    sTimeouts_00714DE8.mInfiniteLow = -1;
    sTimeouts_00714DE8.mInfiniteHigh = -1;
    sTimeouts_00714DE8.mZeroLow = 0;
    sTimeouts_00714DE8.mZeroHigh = 0;
}

void initTimeouts_005CB6C4()
{
    sTimeouts_007165F8.mInfiniteLow = -1;
    sTimeouts_007165F8.mInfiniteHigh = -1;
    sTimeouts_007165F8.mZeroLow = 0;
    sTimeouts_007165F8.mZeroHigh = 0;
}

void initTimeouts_005CB6F0()
{
    sTimeouts_00714F80.mInfiniteLow = -1;
    sTimeouts_00714F80.mInfiniteHigh = -1;
    sTimeouts_00714F80.mZeroLow = 0;
    sTimeouts_00714F80.mZeroHigh = 0;
}

void initMessageSetStatics()
{
    sMessageSetTimeouts.mInfiniteLow = -1;
    sMessageSetTimeouts.mInfiniteHigh = -1;
    sMessageSetTimeouts.mZeroLow = 0;
    sMessageSetTimeouts.mZeroHigh = 0;
}

void initTimeouts_005CB748()
{
    sTimeouts_00715048.mInfiniteLow = -1;
    sTimeouts_00715048.mInfiniteHigh = -1;
    sTimeouts_00715048.mZeroLow = 0;
    sTimeouts_00715048.mZeroHigh = 0;
}

void initTimeouts_005CB774()
{
    sTimeouts_007151A8.mInfiniteLow = -1;
    sTimeouts_007151A8.mInfiniteHigh = -1;
    sTimeouts_007151A8.mZeroLow = 0;
    sTimeouts_007151A8.mZeroHigh = 0;
}

void initSafeStringStatics()
{
    sSafeStringTimeouts.mInfiniteLow = -1;
    sSafeStringTimeouts.mInfiniteHigh = -1;
    sSafeStringTimeouts.mZeroLow = 0;
    sSafeStringTimeouts.mZeroHigh = 0;
    new ((void*)&sEmptyString) sead::SafeString("");
    (s32&)sEmptyWideString = (s32)data_006F599C;
    sEmptyWideString.mStringTop = (const char16*)data_006A8B52;
    __aeabi_atexit();
}

// The two numbers after the waiting times are not read anywhere.
void initTimeouts_005CB834()
{
    sTimeouts_007257F0.mInfiniteLow = -1;
    sTimeouts_007257F0.mInfiniteHigh = -1;
    sTimeouts_007257F0.mZeroLow = 0;
    sTimeouts_007257F0.mZeroHigh = 0;
    data_00725800 = 76.8f;
    data_00725804 = 46.08f;
}

void initTimeouts_005CB878()
{
    sTimeouts_00715378.mInfiniteLow = -1;
    sTimeouts_00715378.mInfiniteHigh = -1;
    sTimeouts_00715378.mZeroLow = 0;
    sTimeouts_00715378.mZeroHigh = 0;
}

void initTextWriterStatics()
{
    sTextWriterTimeouts.mInfiniteLow = -1;
    sTextWriterTimeouts.mInfiniteHigh = -1;
    sTextWriterTimeouts.mZeroLow = 0;
    sTextWriterTimeouts.mZeroHigh = 0;
    data_0071669C = (s32)data_006BDFA8;
    new ((void*)&sTextWriterGraphicsContext) sead::GraphicsContext();
    (s32&)sTextWriterGraphicsContext = (s32)data_006BDFD4;
    sTextWriterGraphicsContext.mCullingMode = -0x10;
    sTextWriterGraphicsContext.mRenderState.mCullingTest.mIsEnabled = false;
    sTextWriterGraphicsContext.mDepthTestEnable = false;
    sTextWriterGraphicsContext.mRenderState.mDepthTest.mIsEnabled = false;
    sTextWriterGraphicsContext.mDepthWriteEnable = false;
    sTextWriterGraphicsContext.mRenderState.mDepthTest.mIsWriting = false;
    __aeabi_atexit();
}

void initTimeouts_005CB940()
{
    sTimeouts_00716688.mInfiniteLow = -1;
    sTimeouts_00716688.mInfiniteHigh = -1;
    sTimeouts_00716688.mZeroLow = 0;
    sTimeouts_00716688.mZeroHigh = 0;
}

void initBasicSoundStatics()
{
    sBasicSoundTypeInfo = NULL;
}

void initTimeouts_005CB980()
{
    sTimeouts_00706DC0.mInfiniteLow = -1;
    sTimeouts_00706DC0.mInfiniteHigh = -1;
    sTimeouts_00706DC0.mZeroLow = 0;
    sTimeouts_00706DC0.mZeroHigh = 0;
    new ((void*)sArrowPaneNames9) sead::SafeString("N_ArrowT_00");
    new ((void*)&data_007279F8) sead::SafeString("N_ArrowB_00");
    new ((void*)&data_00727A00) sead::SafeString("N_ArrowL_00");
    new ((void*)&data_00727A08) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initAreaChangeSceneStatics()
{
    sAreaChangeSceneTimeouts.mInfiniteLow = -1;
    sAreaChangeSceneTimeouts.mInfiniteHigh = -1;
    sAreaChangeSceneTimeouts.mZeroLow = 0;
    sAreaChangeSceneTimeouts.mZeroHigh = 0;
    sAreaChangeSceneActionSlotNames.mPtrNumMax = 5;
    sAreaChangeSceneActionSlotNames.mPtrs = (void**)data_0072B65C;
    sAreaChangeSceneActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaChangeSceneProfile) ActorProfile((s32)&createAreaChangeScene, cActorId_AreaChangeScene, "AreaChangeScene", (sead::PtrArrayImpl*)&sAreaChangeSceneActionSlotNames, "\203\126\201\133\203\223\220\330\202\350\221\326\202\246\203\107\203\212\203\101" /* シーン切り替えエリア */, NULL);
    sAreaLoadActionSlotNames.mPtrs = (void**)data_0072B8C4;
    sAreaLoadActionSlotNames.mPtrNumMax = 5;
    sAreaLoadActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaLoadProfile) ActorProfile((s32)&createAreaLoad, cActorId_AreaLoad, "AreaLoad", (sead::PtrArrayImpl*)&sAreaLoadActionSlotNames, "\203\215\201\133\203\150\203\107\203\212\203\101" /* ロードエリア */, NULL);
    data_007087C8 = degToAngle(20.0f);
}

void initAreaFixedCameraStatics()
{
    sAreaFixedCameraTimeouts.mInfiniteLow = -1;
    sAreaFixedCameraTimeouts.mInfiniteHigh = -1;
    sAreaFixedCameraTimeouts.mZeroLow = 0;
    sAreaFixedCameraTimeouts.mZeroHigh = 0;
    sAreaFixedCameraActionSlotNames.mPtrNum = 0;
    sAreaFixedCameraActionSlotNames.mPtrNumMax = 5;
    sAreaFixedCameraActionSlotNames.mPtrs = (void**)data_0072E990;
    new ((void*)&sAreaFixedCameraProfile) ActorProfile((s32)&createAreaFixedCamera, cActorId_AreaFixedCamera, "AreaFixedCamera", (sead::PtrArrayImpl*)&sAreaFixedCameraActionSlotNames, "\214\305\222\350\203\112\203\201\203\211\203\107\203\212\203\101" /* 固定カメラエリア */, NULL);
}

void initAreaGroundColorStatics()
{
    sAreaGroundColorTimeouts.mInfiniteLow = -1;
    sAreaGroundColorTimeouts.mInfiniteHigh = -1;
    sAreaGroundColorTimeouts.mZeroLow = 0;
    sAreaGroundColorTimeouts.mZeroHigh = 0;
    sAreaGroundColorActionSlotNames.mPtrNum = 0;
    sAreaGroundColorActionSlotNames.mPtrNumMax = 5;
    sAreaGroundColorActionSlotNames.mPtrs = (void**)data_0072EBF8;
    new ((void*)&sAreaGroundColorProfile) ActorProfile((s32)&createAreaGroundColor, cActorId_AreaGroundColor, "AreaGroundColor", (sead::PtrArrayImpl*)&sAreaGroundColorActionSlotNames, "\222\156\226\312\203\112\203\211\201\133\203\107\203\212\203\101" /* 地面カラーエリア */, NULL);
    data_0072EE54 = 0.0f;
    data_0072EE58 = 0.0f;
    data_0072EE5C = 0.0f;
}

void initAreaRockCheckerStatics()
{
    sAreaRockCheckerTimeouts.mInfiniteLow = -1;
    sAreaRockCheckerTimeouts.mInfiniteHigh = -1;
    sAreaRockCheckerTimeouts.mZeroLow = 0;
    sAreaRockCheckerTimeouts.mZeroHigh = 0;
    sAreaRockCheckerActionSlotNames.mPtrNum = 0;
    sAreaRockCheckerActionSlotNames.mPtrNumMax = 5;
    sAreaRockCheckerActionSlotNames.mPtrs = (void**)data_0072EE6C;
    new ((void*)&sAreaRockCheckerProfile) ActorProfile((s32)&createAreaRockChecker, cActorId_AreaRockChecker, "AreaRockChecker", (sead::PtrArrayImpl*)&sAreaRockCheckerActionSlotNames, "\212\342\203\140\203\106\203\142\203\116\203\107\203\212\203\101" /* 岩チェックエリア */, NULL);
}

void initTimeouts_005CBE70()
{
    sTimeouts_00708910.mInfiniteLow = -1;
    sTimeouts_00708910.mInfiniteHigh = -1;
    sTimeouts_00708910.mZeroLow = 0;
    sTimeouts_00708910.mZeroHigh = 0;
}

void initCameraLimitAreaMgrStatics()
{
    sCameraLimitAreaMgrTimeouts.mInfiniteLow = -1;
    sCameraLimitAreaMgrTimeouts.mInfiniteHigh = -1;
    sCameraLimitAreaMgrTimeouts.mZeroLow = 0;
    sCameraLimitAreaMgrTimeouts.mZeroHigh = 0;
    data_00708970 = 0;
    data_00708971 = 0;
}

void initTimeouts_005CBED8()
{
    sTimeouts_00709C68.mInfiniteLow = -1;
    sTimeouts_00709C68.mInfiniteHigh = -1;
    sTimeouts_00709C68.mZeroLow = 0;
    sTimeouts_00709C68.mZeroHigh = 0;
}

void initTimeouts_005CBF04()
{
    sTimeouts_00709E30.mInfiniteLow = -1;
    sTimeouts_00709E30.mInfiniteHigh = -1;
    sTimeouts_00709E30.mZeroLow = 0;
    sTimeouts_00709E30.mZeroHigh = 0;
}

void initFileSelectShadowLinkListStatics()
{
    sFileSelectShadowLinkListTimeouts.mInfiniteLow = -1;
    sFileSelectShadowLinkListTimeouts.mInfiniteHigh = -1;
    sFileSelectShadowLinkListTimeouts.mZeroLow = 0;
    sFileSelectShadowLinkListTimeouts.mZeroHigh = 0;
}

void initEnemyFallMasterStatics()
{
    EnemyShapeIndices shapes;
    sEnemyFallMasterTimeouts.mInfiniteLow = -1;
    sEnemyFallMasterTimeouts.mInfiniteHigh = -1;
    sEnemyFallMasterTimeouts.mZeroLow = 0;
    sEnemyFallMasterTimeouts.mZeroHigh = 0;
    sEnemyFallMasterActionSlotNames.mPtrs = (void**)data_0073B460;
    sEnemyFallMasterActionSlotNames.mPtrNumMax = 5;
    sEnemyFallMasterActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyFallMasterBaseScale;
    if (!baseScale) baseScale = &sEnemyFallMasterDefaultBaseScale;
    new ((void*)&sEnemyFallMasterProfile) ActorProfile((s32)&createEnemyFallMaster, cActorId_EnemyFallMaster, "EnemyFallMaster", (sead::PtrArrayImpl*)&sEnemyFallMasterActionSlotNames, "\203\164\203\110\201\133\203\213\203\175\203\130\203\136" /* フォールマスタ */, baseScale);
    shapes.mAttack = 1;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyFallMasterParam) EnemyParam(4, 0, 0, 0, &shapes, 0xB);
}

// The angles are floats that were made integers of 1/2^32 of a turn.
void initEnemyHagureBossStatics()
{
    EnemyShapeIndices shapes;
    sEnemyHagureBossTimeouts.mInfiniteLow = -1;
    sEnemyHagureBossTimeouts.mInfiniteHigh = -1;
    sEnemyHagureBossTimeouts.mZeroLow = 0;
    sEnemyHagureBossTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyHagureBossModelNames) sead::SafeString("HagureBoss");
    new ((void*)data_0073CE58) sead::SafeString("HagureBoss_shield");
    new ((void*)data_0073CE60) sead::SafeString("HagureBoss_sword");
    new ((void*)sEnemyHagureBossAnimNames) sead::SafeString("walk0");
    new ((void*)data_0073CE70) sead::SafeString("walk_gachi");
    new ((void*)data_0073CE78) sead::SafeString("walk_tate0");
    new ((void*)data_0073CE80) sead::SafeString("attack_sword0");
    new ((void*)data_0073CE88) sead::SafeString("attack_sword_kaeshi0");
    new ((void*)data_0073CE90) sead::SafeString("attack_sword_ed");
    new ((void*)data_0073CE98) sead::SafeString("attack_sword_tate0");
    new ((void*)data_0073CEA0) sead::SafeString("kaiten_st");
    new ((void*)data_0073CEA8) sead::SafeString("kaiten");
    new ((void*)data_0073CEB0) sead::SafeString("kaiten_ed");
    new ((void*)data_0073CEB8) sead::SafeString("fire_st");
    new ((void*)data_0073CEC0) sead::SafeString("fire");
    new ((void*)data_0073CEC8) sead::SafeString("fire_ed");
    new ((void*)data_0073CED0) sead::SafeString("find");
    new ((void*)data_0073CED8) sead::SafeString("lost0");
    new ((void*)data_0073CEE0) sead::SafeString("lost_walk0");
    new ((void*)data_0073CEE8) sead::SafeString("chance0");
    new ((void*)data_0073CEF0) sead::SafeString("throw0");
    new ((void*)data_0073CEF8) sead::SafeString("separate");
    new ((void*)data_0073CF00) sead::SafeString("warp");
    new ((void*)data_0073CF08) sead::SafeString("warp_ed");
    new ((void*)data_0073CF10) sead::SafeString("wait_last");
    new ((void*)data_0073CF18) sead::SafeString("attack_sword_last_st");
    new ((void*)data_0073CF20) sead::SafeString("attack_sword_last0");
    new ((void*)data_0073CF28) sead::SafeString("attack_sword_last_ed");
    new ((void*)data_0073CF30) sead::SafeString("lost_damage0");
    new ((void*)data_0073CF38) sead::SafeString("lost_damage0");
    new ((void*)data_0073CF40) sead::SafeString("lost_damage_ed");
    new ((void*)data_0073CF48) sead::SafeString("end_st");
    new ((void*)data_0073CF50) sead::SafeString("end_ed");
    new ((void*)data_0073CF58) sead::SafeString("walk_tate_st");
    new ((void*)data_0073CF60) sead::SafeString("appear");
    new ((void*)data_0073CF68) sead::SafeString("opening");
    new ((void*)sEnemyHagureBossHardFireNames) sead::SafeString("FireTHard");
    new ((void*)data_0073CF78) sead::SafeString("FireLHard");
    new ((void*)data_0073CF80) sead::SafeString("FireRHard");
    new ((void*)data_0073CF88) sead::SafeString("FireHeadHard");
    new ((void*)data_0073CF90) sead::SafeString("FireBHard");
    new ((void*)sEnemyHagureBossSoftFireNames) sead::SafeString("FireTSoft");
    new ((void*)data_0073CFA0) sead::SafeString("FireLSoft");
    new ((void*)data_0073CFA8) sead::SafeString("FireRSoft");
    new ((void*)data_0073CFB0) sead::SafeString("FireHeadSoft");
    new ((void*)data_0073CFB8) sead::SafeString("FireBSoft");
    sEnemyHagureBossAreaMin.x = 17.0f;
    sEnemyHagureBossAreaMin.y = 0.0f;
    sEnemyHagureBossAreaMin.z = -27.5f;
    sEnemyHagureBossAreaMax.x = 34.0f;
    sEnemyHagureBossAreaMax.y = 0.0f;
    sEnemyHagureBossAreaMax.z = -7.5f;
    s32 degrees0 = degToAngle(0.0f);
    sEnemyHagureBossWarpTurnMinStep = degrees0;
    s32 degrees5 = degToAngle(5.0f);
    sEnemyHagureBossWarpTurnMaxStep = degrees5;
    data_0070A91C = degToAngle(90.0f);
    s32 degrees1 = degToAngle(1.0f);
    sEnemyHagureBossShakeRate = degrees1;
    s32 degrees10 = degToAngle(10.0f);
    sEnemyHagureBossShakeStep = degrees10;
    sEnemyHagureBossArmShakeRate = degrees1;
    sEnemyHagureBossArmShakeStep = degrees10;
    sEnemyHagureBossShieldShadowScale.x = 1.8f;
    sEnemyHagureBossShieldShadowScale.y = 15.0f;
    sEnemyHagureBossShieldShadowScale.z = 4.0f;
    sEnemyHagureBossSwordShadowScale.x = 1.2f;
    (f32&)data_0073CFE8 = 15.0f;
    (f32&)data_0073CFEC = 3.2f;
    sEnemyHagureBossShieldFront.x = 0.6f;
    sEnemyHagureBossShieldFront.y = 0.0f;
    sEnemyHagureBossShieldFront.z = -0.5f;
    sEnemyHagureBossShieldBack.x = 0.6f;
    sEnemyHagureBossShieldBack.y = 0.0f;
    sEnemyHagureBossShieldBack.z = 0.5f;
    sEnemyHagureBossShieldShadowAngle = degrees0;
    s32 degrees2 = degToAngle(2.0f);
    sEnemyHagureBossFindTurnSpeed = degrees2;
    s32 degrees0_5 = degToAngle(0.5f);
    sEnemyHagureBossFindTurnEndSpeed = degrees0_5;
    s32 degrees0_001 = degToAngle(0.001f);
    sEnemyHagureBossFindTurnMinStep = degrees0_001;
    sEnemyHagureBossEntryTurnSpeed = degrees2;
    s32 degrees0_1 = degToAngle(0.1f);
    sEnemyHagureBossEntryTurnEndSpeed = degrees0_1;
    sEnemyHagureBossEntryTurnMinStep = degrees0_001;
    sEnemyHagureBossSpinTurnMinStep = degrees0_5;
    s32 degrees4 = degToAngle(4.0f);
    sEnemyHagureBossSpinTurnMaxStep = degrees4;
    sEnemyHagureBossSpinSpeed = degToAngle(19.0f);
    data_0070A958 = degrees1;
    sEnemyHagureBossAttack6TurnMaxStep = degrees4;
    sEnemyHagureBossSwayRate = degToAngle(0.05f);
    sEnemyHagureBossSwayStep = degrees2;
    sEnemyHagureBossSlowTurnSpeed = degrees0_5;
    sEnemyHagureBossTurnSpeed = degrees4;
    sEnemyHagureBossTurnAcceleration = degrees0_1;
    sEnemyHagureBossTurnStartMargin = degToAngle(3.0f);
    sEnemyHagureBossSeekTurnSpeed = degToAngle(2.5f);
    s32 degrees45 = degToAngle(45.0f);
    sEnemyHagureBossSeekViewMargin = degrees45;
    sEnemyHagureBossBackHitAngle = degrees45;
    s32 degrees20 = degToAngle(20.0f);
    sEnemyHagureBossFacingAngle = degrees20;
    sEnemyHagureBossAttack3Margin = degToAngle(-10.0f);
    sEnemyHagureBossShieldShapeOffset.x = 1.0f;
    sEnemyHagureBossShieldShapeOffset.y = 0.0f;
    sEnemyHagureBossShieldShapeOffset.z = 0.0f;
    sEnemyHagureBossShieldShapeSize.x = 1.0f;
    sEnemyHagureBossShieldShapeSize.y = 3.5f;
    sEnemyHagureBossShieldShapeSize.z = 3.5f;
    sEnemyHagureBossSwordTipOffset.x = 0.0f;
    sEnemyHagureBossSwordTipOffset.y = -3.3f;
    sEnemyHagureBossSwordTipOffset.z = 0.0f;
    sEnemyHagureBossSwordBaseOffset.x = 0.0f;
    sEnemyHagureBossSwordBaseOffset.y = 1.0f;
    sEnemyHagureBossSwordBaseOffset.z = 0.0f;
    sEnemyHagureBossFirePitch = degrees20;
    sEnemyHagureBossFocusOffset.x = 0.0f;
    sEnemyHagureBossFocusOffset.y = 0.0f;
    sEnemyHagureBossFocusOffset.z = 0.0f;
    sEnemyHagureBossEntryCameraOffset.x = 0.0f;
    sEnemyHagureBossEntryCameraOffset.y = 1.0f;
    sEnemyHagureBossEntryCameraOffset.z = 0.5f;
    sEnemyHagureBossEntryEndCameraOffset.z = 2.0f;
    sEnemyHagureBossEntryEndCameraOffset.x = -2.0f;
    sEnemyHagureBossEntryEndCameraOffset.y = 8.0f;
    sEnemyHagureBossOffShieldCameraOffset.x = 0.0f;
    sEnemyHagureBossOffShieldCameraOffset.y = 10.0f;
    sEnemyHagureBossOffShieldCameraOffset.z = 1.5f;
    sEnemyHagureBossSeparationCameraOffset.x = 0.0f;
    sEnemyHagureBossSeparationCameraOffset.y = 8.0f;
    sEnemyHagureBossSeparationCameraOffset.z = 1.5f;
    sEnemyHagureBossDieCameraOffset.z = 1.0f;
    sEnemyHagureBossDieCameraOffset.x = 0.0f;
    sEnemyHagureBossDieCameraOffset.y = 5.0f;
    sEnemyHagureBossDemoTurnMaxStep = degrees5;
    sEnemyHagureBossShieldOffset.x = 0.0f;
    sEnemyHagureBossShieldOffset.y = 0.0f;
    sEnemyHagureBossShieldOffset.z = 0.0f;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mAttack2 = -1;
    shapes.mBody2 = -1;
    new ((void*)&sEnemyHagureBossParam) EnemyParam(sEnemyHagureBossModelNames[0], 0, 1, 0, &shapes, 0xB);
    sEnemyHagureBossActionSlotNames.mPtrs = (void**)data_0073CBF4;
    sEnemyHagureBossActionSlotNames.mPtrNumMax = 5;
    sEnemyHagureBossActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyHagureBossBaseScale;
    if (!baseScale) baseScale = &sEnemyHagureBossDefaultBaseScale;
    new ((void*)&sEnemyHagureBossProfile) ActorProfile((s32)&createEnemyHagureBoss, cActorId_EnemyHagureBoss, "EnemyHagureBoss", (sead::PtrArrayImpl*)&sEnemyHagureBossActionSlotNames, "\202\315\202\256\202\352\203\173\203\130" /* はぐれボス */, baseScale);
}

void initEnemyHagureHeadStatics()
{
    EnemyShapeIndices shapes;
    sEnemyHagureHeadTimeouts.mInfiniteLow = -1;
    sEnemyHagureHeadTimeouts.mInfiniteHigh = -1;
    sEnemyHagureHeadTimeouts.mZeroLow = 0;
    sEnemyHagureHeadTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyHagureHeadAnimNames) sead::SafeString("fire_head");
    new ((void*)data_0073D344) sead::SafeString("end_head");
    sEnemyHagureHeadDriftStepX = degToAngle(1.0f);
    s32 degrees2 = degToAngle(2.0f);
    sEnemyHagureHeadDriftStepZ = degrees2;
    sEnemyHagureHeadSpinStep = degToAngle(5.0f);
    data_0070A9B8 = degToAngle(0.0f);
    data_0070A9BC = degToAngle(10.0f);
    sEnemyHagureHeadFirePitch = degToAngle(20.0f);
    data_0070A9C4 = degrees2;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyHagureHeadParam) EnemyParam("HagureBoss_head", 2, 1, 0, &shapes, 0xB);
    sEnemyHagureHeadActionSlotNames.mPtrs = (void**)data_0073D0E0;
    sEnemyHagureHeadActionSlotNames.mPtrNumMax = 5;
    sEnemyHagureHeadActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyHagureHeadBaseScale;
    if (!baseScale) baseScale = &sEnemyHagureHeadDefaultBaseScale;
    new ((void*)&sEnemyHagureHeadProfile) ActorProfile((s32)&createEnemyHagureHead, cActorId_EnemyHagureHead, "EnemyHagureHead", (sead::PtrArrayImpl*)&sEnemyHagureHeadActionSlotNames, "\202\315\202\256\202\352\203\173\203\130\223\252" /* はぐれボス頭 */, baseScale);
}

void initEnemyJellyGiiboStatics()
{
    EnemyShapeIndices shapes;
    sEnemyJellyGiiboTimeouts.mInfiniteLow = -1;
    sEnemyJellyGiiboTimeouts.mInfiniteHigh = -1;
    sEnemyJellyGiiboTimeouts.mZeroLow = 0;
    sEnemyJellyGiiboTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyJellyGiiboAnimNames) sead::SafeString("wait");
    new ((void*)data_0073FB20) sead::SafeString("division");
    new ((void*)data_0073FB28) sead::SafeString("union");
    new ((void*)data_0073FB30) sead::SafeString("rebound");
    new ((void*)data_0073FB38) sead::SafeString("damage");
    new ((void*)data_0073FB40) sead::SafeString("jitabata");
    new ((void*)data_0073FB48) sead::SafeString("piyopiyo");
    new ((void*)data_0073FB50) sead::SafeString("dead");
    sEnemyJellyGiiboTurnStep = degToAngle(1.0f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyJellyGiiboParam) EnemyParam("Giibo", 0, 1, 0, &shapes, 0xB);
    sEnemyJellyGiiboActionSlotNames.mPtrNumMax = 5;
    sEnemyJellyGiiboActionSlotNames.mPtrs = (void**)data_0073F8BC;
    sEnemyJellyGiiboActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyJellyGiiboBaseScale;
    if (!baseScale) baseScale = &sEnemyJellyGiiboDefaultBaseScale;
    new ((void*)&sEnemyJellyGiiboProfile) ActorProfile((s32)&createEnemyJellyGiibo, cActorId_EnemyJellyGiibo, "EnemyJellyGiibo", (sead::PtrArrayImpl*)&sEnemyJellyGiiboActionSlotNames, "\203\115\201\133\203\173(\212\117\221\244)" /* ギーボ(外側) */, baseScale);
}

void initEnemyReactionStatics()
{
    sEnemyReactionTimeouts.mInfiniteLow = -1;
    sEnemyReactionTimeouts.mInfiniteHigh = -1;
    sEnemyReactionTimeouts.mZeroLow = 0;
    sEnemyReactionTimeouts.mZeroHigh = 0;
    sIceColor0.r = 0xFF;
    sIceColor0.g = 0x7F;
    sIceColor0.b = 0x3F;
    sIceColor0.a = 0x7F;
    sIceColor.r = 0xFF;
    sIceColor.g = 0xFF;
    sIceColor.b = 0xCC;
    sIceColor.a = 0x93;
}

void initEnemySalamanderStatics()
{
    EnemyShapeIndices shapes;
    sEnemySalamanderTimeouts.mInfiniteLow = -1;
    sEnemySalamanderTimeouts.mInfiniteHigh = -1;
    sEnemySalamanderTimeouts.mZeroLow = 0;
    sEnemySalamanderTimeouts.mZeroHigh = 0;
    new ((void*)sEnemySalamanderAnimNames) sead::SafeString("wait00");
    new ((void*)data_00746400) sead::SafeString("walk00");
    new ((void*)data_00746408) sead::SafeString("wind00");
    new ((void*)data_00746410) sead::SafeString("wait01");
    new ((void*)data_00746418) sead::SafeString("walk01");
    new ((void*)data_00746420) sead::SafeString("pre_burn00");
    new ((void*)data_00746428) sead::SafeString("burn00");
    new ((void*)data_00746430) sead::SafeString("piyopiyo00");
    new ((void*)data_00746438) sead::SafeString("damage00");
    new ((void*)data_00746440) sead::SafeString("end00");
    new ((void*)sEnemySalamanderMaterialAnimNames) sead::SafeString("wind00");
    new ((void*)data_00746450) sead::SafeString("burn00");
    new ((void*)data_00746458) sead::SafeString("end00");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemySalamanderParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemySalamanderActionSlotNames.mPtrNumMax = 5;
    sEnemySalamanderActionSlotNames.mPtrs = (void**)data_0074619C;
    sEnemySalamanderActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemySalamanderBaseScale;
    if (!baseScale) baseScale = &sEnemySalamanderDefaultBaseScale;
    new ((void*)&sEnemySalamanderProfile) ActorProfile((s32)&createEnemySalamander, cActorId_EnemySalamander, "EnemySalamander", (sead::PtrArrayImpl*)&sEnemySalamanderActionSlotNames, "\203\124\203\211\203\175\203\223\203\137\201\133" /* サラマンダー */, baseScale);
}

void initEnemyShadowLinkStatics()
{
    EnemyShapeIndices shapes;
    sEnemyShadowLinkTimeouts.mInfiniteLow = -1;
    sEnemyShadowLinkTimeouts.mInfiniteHigh = -1;
    sEnemyShadowLinkTimeouts.mZeroLow = 0;
    sEnemyShadowLinkTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyShadowLinkItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00746B10) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00746B18) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00746B20) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00746B28) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00746B30) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00746B38) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00746B40) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00746B48) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00746B50) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00746B58) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00746B60) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00746B68) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00746B70) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00746B78) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00746B80) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00746B88) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00746B90) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00746B98) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00746BA0) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00746BA8) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00746BB0) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00746BB8) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00746BC0) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00746BC8) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00746BD0) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00746BD8) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00746BE0) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00746BE8) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00746BF0) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00746BF8) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00746C00) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyShadowLinkParam) EnemyParam(5, 0, 0, 0, &shapes, 0xB);
    data_00746EB8 = 0.0f;
    data_00746EBC = 0.5f;
    data_00746EC0 = -0.3f;
    sEnemyShadowLinkActionSlotNames.mPtrNumMax = 5;
    sEnemyShadowLinkActionSlotNames.mPtrs = (void**)data_00746C14;
    sEnemyShadowLinkActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyShadowLinkBaseScale;
    if (!baseScale) baseScale = &sEnemyShadowLinkDefaultBaseScale;
    new ((void*)&sEnemyShadowLinkProfile) ActorProfile((s32)&createEnemyShadowLink, cActorId_EnemyShadowLink, "EnemyShadowLink", (sead::PtrArrayImpl*)&sEnemyShadowLinkActionSlotNames, "\223\107\203\126\203\203\203\150\203\105\203\212\203\223\203\116" /* 敵シャドウリンク */, baseScale);
}

void initEnemyWirtShieldStatics()
{
    EnemyShapeIndices shapes;
    sEnemyWirtShieldTimeouts.mInfiniteLow = -1;
    sEnemyWirtShieldTimeouts.mInfiniteHigh = -1;
    sEnemyWirtShieldTimeouts.mZeroLow = 0;
    sEnemyWirtShieldTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyWirtShieldAnimNames) sead::SafeString("opening");
    new ((void*)data_0074DF3C) sead::SafeString("opening_l");
    new ((void*)data_0074DF44) sead::SafeString("opening_r");
    new ((void*)data_0074DF4C) sead::SafeString("wait");
    new ((void*)data_0074DF54) sead::SafeString("wait_water");
    new ((void*)data_0074DF5C) sead::SafeString("walk_st");
    new ((void*)data_0074DF64) sead::SafeString("walk_md");
    new ((void*)data_0074DF6C) sead::SafeString("walk_ed");
    new ((void*)data_0074DF74) sead::SafeString("attack_st");
    new ((void*)data_0074DF7C) sead::SafeString("attack_md");
    new ((void*)data_0074DF84) sead::SafeString("attack_ed");
    new ((void*)data_0074DF8C) sead::SafeString("revive");
    new ((void*)data_0074DF94) sead::SafeString("wait_water");
    new ((void*)data_0074DF9C) sead::SafeString("damage");
    new ((void*)data_0074DFA4) sead::SafeString("dead");
    sEnemyWirtShieldAttackSize.x = 1.0f;
    sEnemyWirtShieldAttackSize.y = 1.0f;
    sEnemyWirtShieldAttackSize.z = 1.0f;
    sEnemyWirtShieldBodySize.x = 1.5f;
    sEnemyWirtShieldBodySize.y = 1.5f;
    sEnemyWirtShieldBodySize.z = 1.5f;
    s32 degrees10 = degToAngle(10.0f);
    sWirtShieldTurnSpeed = degrees10;
    sWirtShieldFullTurnAngle = degrees10;
    shapes.mAttack = 0;
    shapes.mBody = 1;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyWirtShieldParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemyWirtShieldActionSlotNames.mPtrNumMax = 5;
    sEnemyWirtShieldActionSlotNames.mPtrs = (void**)data_0074DA70;
    sEnemyWirtShieldActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyWirtShieldBaseScale;
    if (!baseScale) baseScale = &sEnemyWirtShieldDefaultBaseScale;
    new ((void*)&sEnemyWirtShieldProfile) ActorProfile((s32)&createEnemyWirtShield, cActorId_EnemyWirtShield, "EnemyWirtShield", (sead::PtrArrayImpl*)&sEnemyWirtShieldActionSlotNames, "\203\217\201\133\203\147\202\314\203\126\201\133\203\213\203\150" /* ワートのシールド */, baseScale);
    sEnemyUraWirtShieldActionSlotNames.mPtrs = (void**)data_0074DCD8;
    sEnemyUraWirtShieldActionSlotNames.mPtrNumMax = 5;
    sEnemyUraWirtShieldActionSlotNames.mPtrNum = 0;
    f32* uraBaseScale = sEnemyUraWirtShieldBaseScale;
    if (!uraBaseScale) uraBaseScale = &sEnemyUraWirtShieldDefaultBaseScale;
    new ((void*)&sEnemyUraWirtShieldProfile) ActorProfile((s32)&createEnemyWirtShield, cActorId_EnemyUraWirtShield, "EnemyUraWirtShield", (sead::PtrArrayImpl*)&sEnemyUraWirtShieldActionSlotNames, "\203\215\203\105\203\211\203\213\227\160\203\217\201\133\203\147\202\314\203\126\201\133\203\213\203\150" /* ロウラル用ワートのシールド */, uraBaseScale);
}

void initTimeouts_005CD9C0()
{
    sTimeouts_0070B778.mInfiniteLow = -1;
    sTimeouts_0070B778.mInfiniteHigh = -1;
    sTimeouts_0070B778.mZeroLow = 0;
    sTimeouts_0070B778.mZeroHigh = 0;
    new ((void*)sArrowPaneNames55) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0074F560) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0074F568) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0074F570) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005CDA70()
{
    sTimeouts_0070B840.mInfiniteLow = -1;
    sTimeouts_0070B840.mInfiniteHigh = -1;
    sTimeouts_0070B840.mZeroLow = 0;
    sTimeouts_0070B840.mZeroHigh = 0;
}

void initMapSlitsStatics()
{
    sMapSlitsTimeouts.mInfiniteLow = -1;
    sMapSlitsTimeouts.mInfiniteHigh = -1;
    sMapSlitsTimeouts.mZeroLow = 0;
    sMapSlitsTimeouts.mZeroHigh = 0;
    sMapSlitsCenterX = 145.0f;
    sMapSlitsCenterY = -102.0f;
}

void initColorSetStatics()
{
    sColorSetTimeouts.mInfiniteLow = -1;
    sColorSetTimeouts.mInfiniteHigh = -1;
    sColorSetTimeouts.mZeroLow = 0;
    sColorSetTimeouts.mZeroHigh = 0;
}

void initTimeouts_005CDB0C()
{
    sTimeouts_0070B9D8.mInfiniteLow = -1;
    sTimeouts_0070B9D8.mInfiniteHigh = -1;
    sTimeouts_0070B9D8.mZeroLow = 0;
    sTimeouts_0070B9D8.mZeroHigh = 0;
}

void initDefaultShaderMgrStatics()
{
    sDefaultShaderMgrTimeouts.mInfiniteLow = -1;
    sDefaultShaderMgrTimeouts.mInfiniteHigh = -1;
    sDefaultShaderMgrTimeouts.mZeroLow = 0;
    sDefaultShaderMgrTimeouts.mZeroHigh = 0;
    sHiddenDefaultShaderDrawables = 0;
}

// The size of the pictures drawn off the screen: that of the top screen, which lies on its side.
void initOffscreenMgrStatics()
{
    sOffscreenMgrTimeouts.mInfiniteLow = -1;
    sOffscreenMgrTimeouts.mInfiniteHigh = -1;
    sOffscreenMgrTimeouts.mZeroLow = 0;
    sOffscreenMgrTimeouts.mZeroHigh = 0;
    sOffscreenWidth = 0xF0;
    sOffscreenHeight = 0x190;
}

void initShadowMgrStatics()
{
    sShadowMgrTimeouts.mInfiniteLow = -1;
    sShadowMgrTimeouts.mInfiniteHigh = -1;
    sShadowMgrTimeouts.mZeroLow = 0;
    sShadowMgrTimeouts.mZeroHigh = 0;
    new ((void*)sShadowModelNames) sead::SafeString("cone");
    new ((void*)data_0074F7F0) sead::SafeString("pyramid");
    new ((void*)data_0074F7F8) sead::SafeString("cube");
    new ((void*)data_0074F800) sead::SafeString("cylinder");
    new ((void*)data_0074F808) sead::SafeString("ShadowBoomerang");
    new ((void*)data_0074F810) sead::SafeString("KnucleMaster");
    new ((void*)data_0074F818) sead::SafeString("Togegoma");
    new ((void*)data_0074F820) sead::SafeString("DeguRock");
    data_0074F828 = 0.0f;
    data_0074F82C = 0.0f;
    data_0074F830 = 0.0f;
    data_0074F834 = 1.0f;
}

void initTimeouts_005CDCE0()
{
    sTimeouts_0070BD18.mInfiniteLow = -1;
    sTimeouts_0070BD18.mInfiniteHigh = -1;
    sTimeouts_0070BD18.mZeroLow = 0;
    sTimeouts_0070BD18.mZeroHigh = 0;
}

void initMapLoruleCastleStatics()
{
    sMapLoruleCastleTimeouts.mInfiniteLow = -1;
    sMapLoruleCastleTimeouts.mInfiniteHigh = -1;
    sMapLoruleCastleTimeouts.mZeroLow = 0;
    sMapLoruleCastleTimeouts.mZeroHigh = 0;
    sMapLoruleCastleActionSlotNames.mPtrNum = 0;
    sMapLoruleCastleActionSlotNames.mPtrNumMax = 5;
    sMapLoruleCastleActionSlotNames.mPtrs = (void**)data_007676BC;
    new ((void*)&sMapLoruleCastleProfile) ActorProfile((s32)&createMapLoruleCastle, cActorId_MapLoruleCastle, "MapLoruleCastle", (sead::PtrArrayImpl*)&sMapLoruleCastleActionSlotNames, "\203\215\203\105\203\211\203\213\217\351[\222\156\214\140]" /* ロウラル城[地形] */, NULL);
}

void initMiniGameRSPeaceStatics()
{
    EnemyShapeIndices shapes;
    sMiniGameRSPeaceTimeouts.mInfiniteLow = -1;
    sMiniGameRSPeaceTimeouts.mInfiniteHigh = -1;
    sMiniGameRSPeaceTimeouts.mZeroLow = 0;
    sMiniGameRSPeaceTimeouts.mZeroHigh = 0;
    new ((void*)sMiniGameRSPeaceArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0076FC30) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0076FC38) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0076FC40) sead::SafeString("N_ArrowR_00");
    new ((void*)sMiniGameRSPeaceAnimNames) sead::SafeString("wait");
    new ((void*)data_0076FC50) sead::SafeString("lowral_walk");
    new ((void*)data_0076FC58) sead::SafeString("damage");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sMiniGameRSPeaceParam) EnemyParam(0, 0, 0, 0, &shapes, 0xB);
    sMiniGameRSPeaceActionSlotNames.mPtrNumMax = 5;
    sMiniGameRSPeaceActionSlotNames.mPtrs = (void**)data_0076F9CC;
    sMiniGameRSPeaceActionSlotNames.mPtrNum = 0;
    f32* baseScale = sMiniGameRSPeaceBaseScale;
    if (!baseScale) baseScale = &sMiniGameRSPeaceDefaultBaseScale;
    new ((void*)&sMiniGameRSPeaceProfile) ActorProfile((s32)&createMiniGameRSPeace, cActorId_MiniGameRSPeace, "MiniGameRSPeace", (sead::PtrArrayImpl*)&sMiniGameRSPeaceActionSlotNames, "\203\130\203\136\203\127\203\101\203\200\227\160\203\163\201\133\203\130" /* スタジアム用ピース */, baseScale);
}
