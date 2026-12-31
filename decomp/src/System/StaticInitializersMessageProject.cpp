#include "System/StaticInitializersMessageProject.hpp"

#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorFactories6.hpp"
#include "Actor/ActorFactories7.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Object/ObjEventStoneBeautyStates.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Hud/KinStaCounter.hpp"
#include "Hud/KinStaCounterNumber.hpp"
#include "Hud/LiverCounterParts.hpp"
#include "Input/PadStatus.hpp"
#include "Library/FontCharTagProcessor.hpp"
#include "Library/FontTagProcessor.hpp"
#include "Library/GxCommands.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/PaneVisitor.hpp"
#include "Math/Angle.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/SRCSignBoardTextSearcher.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/Sound3DEngine.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays19.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

void func_00100AB0(s32, s32, s32);
void func_00118648();
void func_003CDBA4();
void func_00680970();
extern u8 data_006F05D4[];
extern u8 data_006F05E8[];
extern u8 data_006F065C[];
extern u8 data_006F06AC[];
extern u8 data_006F06C0[];
extern TimeoutConstants sActorHeapTimeouts;
extern TimeoutConstants sRotationTrackerTimeouts;
extern TimeoutConstants sPickupItemTimeouts;
extern TimeoutConstants sReactionReleaseTimeouts;
extern TimeoutConstants sActorTalkerTimeouts;
extern TimeoutConstants sAreaEventTalkTutorialTimeouts;
extern TimeoutConstants sAreaFixedAngleCameraTimeouts;
extern TimeoutConstants sPlayerCameraOffsetTimeouts;
extern TimeoutConstants sTimeouts_0070A198;
extern TimeoutConstants sTimeouts_0070BB40;
extern TimeoutConstants sMojColiseumAudienceTimeouts;
extern TimeoutConstants sMassBlockColorWidthTimeouts;
extern TimeoutConstants sObjBlackShueyesBallTimeouts;
extern TimeoutConstants sObjEventStoneBeautyTimeouts;
extern TimeoutConstants sStaffrollPictureTimeouts;
extern TimeoutConstants sPlayerPathCheckTimeouts;
extern TimeoutConstants sPlayerActionInfoTimeouts;
extern u8 data_00710E1C[];
extern u8 data_00710E28[];
extern u8 data_00710E34[];
extern u8 data_00710E40[];
extern u8 data_00710E4C[];
extern u8 data_00710E58[];
extern u8 data_00710E64[];
extern u8 data_00710E70[];
extern u8 data_00710E7C[];
extern u8 data_00710E88[];
extern u8 data_00710E94[];
extern u8 data_00710EA0[];
extern u8 data_00710EAC[];
extern u8 data_00710EB8[];
extern u8 data_00710EC4[];
extern u8 data_00710ED0[];
extern u8 data_00710EDC[];
extern u8 data_00710EE8[];
extern u8 data_00710EF4[];
extern u8 data_00710F00[];
extern u8 data_00710F0C[];
extern u8 data_00710F18[];
extern u8 data_00710F24[];
extern u8 data_00710F30[];
extern u8 data_00710F3C[];
extern u8 data_00710F48[];
extern u8 data_00710F54[];
extern TimeoutConstants sPlayerBellTimeouts;
extern TimeoutConstants sPlayerStateHookShotTimeouts;
extern TimeoutConstants sPlayerStatePushPullTimeouts;
extern TimeoutConstants sTimeouts_00711F20;
extern TimeoutConstants sTimeouts_007123D0;
extern TimeoutConstants sTagCameraFocusEnemyTimeouts;
extern TimeoutConstants sTagCaveBombEntranceTimeouts;
extern TimeoutConstants sTagHolocaustCheckerTimeouts;
extern TimeoutConstants sTagOverwriteRestartTimeouts;
extern TimeoutConstants sTaskCircleWipeTimeouts;
extern TimeoutConstants sTaskFileFormatCheckTimeouts;
extern TimeoutConstants sTimeouts_00713260;
extern TimeoutConstants sKinStaCounterTimeouts;
extern TimeoutConstants sArrowPaneNames35Timeouts;
extern TimeoutConstants sPinStickedTimeouts;
extern TimeoutConstants sSRCSignBoardTimeouts;
extern TimeoutConstants sFileSelectTTimeouts;
extern TimeoutConstants sGetWindowTimeouts;
extern TimeoutConstants sItemShortCutTimeouts;
extern TimeoutConstants sWipeTimeouts;
extern TimeoutConstants sTimeouts_007145B0;
extern TimeoutConstants sTimeouts_00714770;
extern TimeoutConstants sTimeouts_00714A10;
extern TimeoutConstants sTimeouts_00714A90;
extern TimeoutConstants sTimeouts_00714CD8;
extern TimeoutConstants sTimeouts_00714CE8;
extern TimeoutConstants sAudio3DActorTimeouts;
extern TimeoutConstants sAudioFxParamTimeouts;
extern sead::SafeString sNwReverbParamName;
extern sead::SafeString sNwDelayParamName;
extern sead::SafeString sSdkReverbParamName;
extern sead::SafeString sSdkDelayParamName;
extern sead::SafeString sDspReverbParamName;
extern sead::SafeString sDspDelayParamName;
extern TimeoutConstants sTimeouts_007150C8;
extern TimeoutConstants sTimeouts_00715180;
extern TimeoutConstants sMessageProjectTimeouts;
extern TimeoutConstants sTimeouts_007153E8;
extern TimeoutConstants sTimeouts_007153F8;
extern TimeoutConstants sTimeouts_007157E8;
extern s32 data_00715810;
extern TimeoutConstants sAppletNotificationTimeouts;
extern TimeoutConstants sTimeouts_007165E8;
extern TimeoutConstants sTimeouts_00716760;
extern TimeoutConstants sGyroscopeReaderTimeouts;
extern TimeoutConstants sDebugFontMgrTimeouts;
extern TimeoutConstants sTimeouts_00725848;
extern s32 sDefaultCharTagProcessorGuard;
extern nw::font::CharTagProcessor sDefaultCharTagProcessor;
extern s32 sDefaultTagProcessorGuard;
extern s32 sIdentityMtx33Guard;
extern u8 data_0072AA70[];
extern u8 data_0072AA78[];
extern u8 data_0072AA80[];
extern u8 data_0072AA88[];
extern u8 data_0072AA90[];
extern u8 data_0072AA98[];
extern u8 data_0072AAA0[];
extern u8 data_0072AAA8[];
extern u8 data_0072AAB0[];
extern u8 data_0072AAB8[];
extern u8 data_0072AAC0[];
extern u8 data_0072AAC8[];
extern u8 data_0072AAD0[];
extern u8 data_0072AAD8[];
extern u8 data_0072AAE0[];
extern u8 data_0072AAE8[];
extern u8 data_0072AAF0[];
extern u8 data_0072AAF8[];
extern u8 data_0072AB00[];
extern u8 data_0072AB08[];
extern u8 data_0072AB10[];
extern u8 data_0072AB18[];
extern u8 data_0072AB20[];
extern u8 data_0072AB28[];
extern u8 data_0072AB30[];
extern u8 data_0072AB38[];
extern u8 data_0072AB40[];
extern u8 data_0072AB48[];
extern u8 data_0072AB50[];
extern u8 data_0072AB58[];
extern u8 data_0072AB60[];
extern u8 data_0072AB70[];
extern u8 data_0072AB78[];
extern u8 data_0072AB80[];
extern ActionSlotNames sAreaEventTalkTutorialActionSlotNames;
extern u8 data_0072DAC0[];
extern ActorProfile sAreaEventTalkTutorialProfile;
extern ActionSlotNames sAreaEventTalkMSGetAfterActionSlotNames;
extern u8 data_0072DD28[];
extern ActorProfile sAreaEventTalkMSGetAfterProfile;
extern ActionSlotNames sAreaEventTalkCollectSandRodActionSlotNames;
extern u8 data_0072DF90[];
extern ActorProfile sAreaEventTalkCollectSandRodProfile;
extern u8 data_0072E1F4[];
extern u8 data_0072E1FC[];
extern u8 data_0072E204[];
extern ActionSlotNames sAreaFixedAngleCameraActionSlotNames;
extern u8 data_0072E728[];
extern ActorProfile sAreaFixedAngleCameraProfile;
extern ActionSlotNames sMojColiseumAudienceActionSlotNames;
extern u8 data_0075293C[];
extern ActorProfile sMojColiseumAudienceProfile;
extern ActionSlotNames sMassBlockColorWidthBlueActionSlotNames;
extern u8 data_007693DC[];
extern ActorProfile sMassBlockColorWidthBlueProfile;
extern ActionSlotNames sMassBlockColorWidthRedActionSlotNames;
extern u8 data_00769644[];
extern ActorProfile sMassBlockColorWidthRedProfile;
extern ActionSlotNames sObjBlackShueyesBallActionSlotNames;
extern u8 data_007825AC[];
extern ActorProfile sObjBlackShueyesBallProfile;
extern ActionSlotNames sObjEventStoneBeautyActionSlotNames;
extern u8 data_0078585C[];
extern ActorProfile sObjEventStoneBeautyProfile;
extern f32 data_00785ABC;
extern f32 data_00785AC0;
extern ActionSlotNames sTagCameraFocusEnemyActionSlotNames;
extern u8 data_00797440[];
extern ActorProfile sTagCameraFocusEnemyProfile;
extern ActionSlotNames sTagCaveBombEntranceActionSlotNames;
extern u8 data_00797DE0[];
extern ActorProfile sTagCaveBombEntranceProfile;
extern ActionSlotNames sTagHolocaustCheckerActionSlotNames;
extern u8 data_00799140[];
extern ActorProfile sTagHolocaustCheckerProfile;
extern ActionSlotNames sTagHolocaustOnEventCheckerActionSlotNames;
extern u8 data_007993A8[];
extern ActorProfile sTagHolocaustOnEventCheckerProfile;
extern ActionSlotNames sTagOverwriteRestartActionSlotNames;
extern u8 data_0079A264[];
extern ActorProfile sTagOverwriteRestartProfile;
extern u8 data_0079BA30[];
extern u8 data_0079BA38[];
extern u8 data_0079BA40[];
extern u8 data_0079BA9C[];
extern u8 data_0079BAA4[];
extern u8 data_0079BAAC[];
extern u8 data_0079BC48[];
extern u8 data_0079BC50[];
extern u8 data_0079BC58[];
extern u8 data_0079BFE4[];
extern u8 data_0079BFEC[];
extern u8 data_0079BFF4[];
extern u8 data_0079BFFC[];
extern u8 data_0079C004[];
extern u8 data_0079C00C[];
extern u8 data_0079C014[];
extern u8 data_0079C024[];
extern u8 data_0079C02C[];
extern u8 data_0079C034[];
extern u8 data_0079C5C4[];
extern u8 data_0079C5CC[];
extern u8 data_0079C5D4[];
extern u8 data_0079C624[];
extern u8 data_0079C62C[];
extern u8 data_0079C634[];
extern u8 data_007A3D58[];
extern s32 data_007A3D90;
extern s32 data_007A3D94;
extern s32 data_007A3D98;
extern f32 sIdentityMtx33[9];

void initMessageProjectStatics()
{
    sMessageProjectTimeouts.mInfiniteLow = -1;
    sMessageProjectTimeouts.mInfiniteHigh = -1;
    sMessageProjectTimeouts.mZeroLow = 0;
    sMessageProjectTimeouts.mZeroHigh = 0;
}

void initTimeouts_005EDEF0()
{
    sTimeouts_00714CD8.mInfiniteLow = -1;
    sTimeouts_00714CD8.mInfiniteHigh = -1;
    sTimeouts_00714CD8.mZeroLow = 0;
    sTimeouts_00714CD8.mZeroHigh = 0;
}

void initSound3DManagerStatics()
{
    new ((void*)&sDefaultSound3DEngine) nw::snd::Sound3DEngine();
    __aeabi_atexit();
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initActorHeapStatics()
{
    sActorHeapTimeouts.mInfiniteLow = -1;
    sActorHeapTimeouts.mInfiniteHigh = -1;
    sActorHeapTimeouts.mZeroLow = 0;
    sActorHeapTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initRotationTrackerStatics()
{
    sRotationTrackerTimeouts.mInfiniteLow = -1;
    sRotationTrackerTimeouts.mInfiniteHigh = -1;
    sRotationTrackerTimeouts.mZeroLow = 0;
    sRotationTrackerTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initActorTalkerStatics()
{
    sActorTalkerTimeouts.mInfiniteLow = -1;
    sActorTalkerTimeouts.mInfiniteHigh = -1;
    sActorTalkerTimeouts.mZeroLow = 0;
    sActorTalkerTimeouts.mZeroHigh = 0;
}

void initAreaEventTalkTutorialStatics()
{
    sAreaEventTalkTutorialTimeouts.mInfiniteLow = -1;
    sAreaEventTalkTutorialTimeouts.mInfiniteHigh = -1;
    sAreaEventTalkTutorialTimeouts.mZeroLow = 0;
    sAreaEventTalkTutorialTimeouts.mZeroHigh = 0;
    new ((void*)sAreaEventTalkTutorialArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0072E1F4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0072E1FC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0072E204) sead::SafeString("N_ArrowR_00");
    sAreaEventTalkTutorialActionSlotNames.mPtrNumMax = 5;
    sAreaEventTalkTutorialActionSlotNames.mPtrs = (void**)data_0072DAC0;
    sAreaEventTalkTutorialActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaEventTalkTutorialProfile) ActorProfile((s32)&createAreaEventTalk_00609088, cActorId_AreaEventTalkTutorial, "AreaEventTalkTutorial", (sead::PtrArrayImpl*)&sAreaEventTalkTutorialActionSlotNames, "\203\140\203\205\201\133\203\147\203\212\203\101\203\213\211\357\230\142\203\107\203\212\203\101" /* チュートリアル会話エリア */, NULL);
    sAreaEventTalkMSGetAfterActionSlotNames.mPtrNumMax = 5;
    sAreaEventTalkMSGetAfterActionSlotNames.mPtrs = (void**)data_0072DD28;
    sAreaEventTalkMSGetAfterActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaEventTalkMSGetAfterProfile) ActorProfile((s32)&createAreaEventTalk_00609088, cActorId_AreaEventTalkMSGetAfter, "AreaEventTalkMSGetAfter", (sead::PtrArrayImpl*)&sAreaEventTalkMSGetAfterActionSlotNames, "\203\175\203\130\203\136\201\133\203\134\201\133\203\150\216\346\223\276\214\343\211\357\230\142\203\107\203\212\203\101" /* マスターソード取得後会話エリア */, NULL);
    sAreaEventTalkCollectSandRodActionSlotNames.mPtrNumMax = 5;
    sAreaEventTalkCollectSandRodActionSlotNames.mPtrs = (void**)data_0072DF90;
    sAreaEventTalkCollectSandRodActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaEventTalkCollectSandRodProfile) ActorProfile((s32)&createAreaEventTalk_00609088, cActorId_AreaEventTalkCollectSandRod, "AreaEventTalkCollectSandRod", (sead::PtrArrayImpl*)&sAreaEventTalkCollectSandRodActionSlotNames, "\203\124\203\223\203\150\203\215\203\142\203\150\211\361\216\373\227\160\211\357\230\142\203\107\203\212\203\101" /* サンドロッド回収用会話エリア */, NULL);
}

void initPlayerCameraOffsetStatics()
{
    sPlayerCameraOffsetTimeouts.mInfiniteLow = -1;
    sPlayerCameraOffsetTimeouts.mInfiniteHigh = -1;
    sPlayerCameraOffsetTimeouts.mZeroLow = 0;
    sPlayerCameraOffsetTimeouts.mZeroHigh = 0;
    sOffsetStartRate = 0.04083371f;
    sOffsetRate = 0.012579083f;
    sWallOffsetRate = 0.02532059f;
    sOffsetRateChange = 0.10557282f;
}

// By its place probably ShadowLinkEntry's; nothing uses what it sets.
void initTimeouts_005EE2E8()
{
    sTimeouts_0070A198.mInfiniteLow = -1;
    sTimeouts_0070A198.mInfiniteHigh = -1;
    sTimeouts_0070A198.mZeroLow = 0;
    sTimeouts_0070A198.mZeroHigh = 0;
}

void initTimeouts_005EE314()
{
    sTimeouts_0070BB40.mInfiniteLow = -1;
    sTimeouts_0070BB40.mInfiniteHigh = -1;
    sTimeouts_0070BB40.mZeroLow = 0;
    sTimeouts_0070BB40.mZeroHigh = 0;
}

void initMassBlockColorWidthStatics()
{
    sMassBlockColorWidthTimeouts.mInfiniteLow = -1;
    sMassBlockColorWidthTimeouts.mInfiniteHigh = -1;
    sMassBlockColorWidthTimeouts.mZeroLow = 0;
    sMassBlockColorWidthTimeouts.mZeroHigh = 0;
    sMassBlockColorWidthBlueActionSlotNames.mPtrNumMax = 5;
    sMassBlockColorWidthBlueActionSlotNames.mPtrs = (void**)data_007693DC;
    sMassBlockColorWidthBlueActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassBlockColorWidthBlueProfile) ActorProfile((s32)&createMassBlockColorWidthBlue, cActorId_MassBlockColorWidthBlue, "MassBlockColorWidthBlue", (sead::PtrArrayImpl*)&sMassBlockColorWidthBlueActionSlotNames, "\220\302\203\165\203\215\203\142\203\116\201\151\211\241\201\152" /* 青ブロック（横） */, NULL);
    sMassBlockColorWidthRedActionSlotNames.mPtrNumMax = 5;
    sMassBlockColorWidthRedActionSlotNames.mPtrs = (void**)data_00769644;
    sMassBlockColorWidthRedActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassBlockColorWidthRedProfile) ActorProfile((s32)&createMassBlockColorWidthRed, cActorId_MassBlockColorWidthRed, "MassBlockColorWidthRed", (sead::PtrArrayImpl*)&sMassBlockColorWidthRedActionSlotNames, "\220\324\203\165\203\215\203\142\203\116\201\151\211\241\201\152" /* 赤ブロック（横） */, NULL);
}

void initMojColiseumAudienceStatics()
{
    sMojColiseumAudienceTimeouts.mInfiniteLow = -1;
    sMojColiseumAudienceTimeouts.mInfiniteHigh = -1;
    sMojColiseumAudienceTimeouts.mZeroLow = 0;
    sMojColiseumAudienceTimeouts.mZeroHigh = 0;
    sMojColiseumAudienceActionSlotNames.mPtrNum = 0;
    sMojColiseumAudienceActionSlotNames.mPtrNumMax = 5;
    sMojColiseumAudienceActionSlotNames.mPtrs = (void**)data_0075293C;
    new ((void*)&sMojColiseumAudienceProfile) ActorProfile((s32)&createMojColiseumAudience, cActorId_MojColiseumAudience, "MojColiseumAudience", (sead::PtrArrayImpl*)&sMojColiseumAudienceActionSlotNames, "\203\122\203\215\203\126\203\101\203\200\202\314\212\317\213\161" /* コロシアムの観客 */, NULL);
}

void initObjBlackShueyesBallStatics()
{
    sObjBlackShueyesBallTimeouts.mInfiniteLow = -1;
    sObjBlackShueyesBallTimeouts.mInfiniteHigh = -1;
    sObjBlackShueyesBallTimeouts.mZeroLow = 0;
    sObjBlackShueyesBallTimeouts.mZeroHigh = 0;
    sBlackShueyesBallTurnStep = degToAngle(5.0f);
    sBlackShueyesBallTurnStepShot = degToAngle(10.0f);
    sObjBlackShueyesBallActionSlotNames.mPtrNum = 0;
    sObjBlackShueyesBallActionSlotNames.mPtrNumMax = 5;
    sObjBlackShueyesBallActionSlotNames.mPtrs = (void**)data_007825AC;
    new ((void*)&sObjBlackShueyesBallProfile) ActorProfile((s32)&createObjBlackShueyesBall, cActorId_ObjBlackShueyesBall, "ObjBlackShueyesBall", (sead::PtrArrayImpl*)&sObjBlackShueyesBallActionSlotNames, "\225\130\203\173\203\130\202\314\222\145" /* 氷ボスの弾 */, NULL);
}

void initObjEventStoneBeautyStatics()
{
    sObjEventStoneBeautyTimeouts.mInfiniteLow = -1;
    sObjEventStoneBeautyTimeouts.mInfiniteHigh = -1;
    sObjEventStoneBeautyTimeouts.mZeroLow = 0;
    sObjEventStoneBeautyTimeouts.mZeroHigh = 0;
    data_00785AB8 = 1.2f;
    data_00785ABC = 10.0f;
    data_00785AC0 = 0.85f;
    sObjEventStoneBeautyShadowAngle = degToAngle(45.0f);
    sObjEventStoneBeautyActionSlotNames.mPtrNum = 0;
    sObjEventStoneBeautyActionSlotNames.mPtrNumMax = 5;
    sObjEventStoneBeautyActionSlotNames.mPtrs = (void**)data_0078585C;
    new ((void*)&sObjEventStoneBeautyProfile) ActorProfile((s32)&createObjEventStoneBeauty, cActorId_ObjEventStoneBeauty, "ObjEventStoneBeauty", (sead::PtrArrayImpl*)&sObjEventStoneBeautyActionSlotNames, "\203\103\203\170\203\223\203\147\227\160\202\267\202\327\202\267\202\327\220\316" /* イベント用すべすべ石 */, NULL);
}

void initStaffrollPictureStatics()
{
    sStaffrollPictureTimeouts.mInfiniteLow = -1;
    sStaffrollPictureTimeouts.mInfiniteHigh = -1;
    sStaffrollPictureTimeouts.mZeroLow = 0;
    sStaffrollPictureTimeouts.mZeroHigh = 0;
    sStaffrollPictureLightPosition.x = 0.5f;
    sStaffrollPictureLightPosition.y = 1.0f;
    sStaffrollPictureLightPosition.z = 1.0f;
    sStaffrollPictureCameraAt.x = 0.0f;
    sStaffrollPictureCameraAt.y = 0.0f;
    sStaffrollPictureCameraAt.z = 0.0f;
    sStaffrollPictureCameraPosition.x = 0.0f;
    sStaffrollPictureCameraPosition.y = 0.0f;
    sStaffrollPictureCameraPosition.z = 10.0f;
    sStaffrollPictureFovy = 0.43633232f;
    sStaffrollPicturePosition.x = 1.5f;
    (f32&)data_0078EF04 = 0.0f;
    data_0078EF08 = 0.0f;
    sStaffrollStencilScale.x = 4000.0f;
    (f32&)data_0078EF10 = 4000.0f;
    (f32&)data_0078EF14 = 1.0f;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPlayerPathCheckStatics()
{
    sPlayerPathCheckTimeouts.mInfiniteLow = -1;
    sPlayerPathCheckTimeouts.mInfiniteHigh = -1;
    sPlayerPathCheckTimeouts.mZeroLow = 0;
    sPlayerPathCheckTimeouts.mZeroHigh = 0;
}

void initPlayerActionInfoStatics()
{
    sPlayerActionInfoTimeouts.mInfiniteLow = -1;
    sPlayerActionInfoTimeouts.mInfiniteHigh = -1;
    sPlayerActionInfoTimeouts.mZeroLow = 0;
    sPlayerActionInfoTimeouts.mZeroHigh = 0;
    new ((void*)sActionInfos) sead::SafeString("");
    new ((void*)data_00710E1C) sead::SafeString("cmn_action_open");
    new ((void*)data_00710E28) sead::SafeString("cmn_action_open");
    new ((void*)data_00710E34) sead::SafeString("cmn_action_open");
    new ((void*)data_00710E40) sead::SafeString("cmn_action_hold");
    new ((void*)data_00710E4C) sead::SafeString("cmn_action_hold");
    new ((void*)data_00710E58) sead::SafeString("cmn_action_hold");
    new ((void*)data_00710E64) sead::SafeString("cmn_action_throw");
    new ((void*)data_00710E70) sead::SafeString("cmn_action_enter");
    new ((void*)data_00710E7C) sead::SafeString("cmn_action_leave");
    new ((void*)data_00710E88) sead::SafeString("cmn_action_swim");
    new ((void*)data_00710E94) sead::SafeString("cmn_action_talk");
    new ((void*)data_00710EA0) sead::SafeString("cmn_action_read");
    new ((void*)data_00710EAC) sead::SafeString("cmn_action_look");
    new ((void*)data_00710EB8) sead::SafeString("cmn_action_check");
    new ((void*)data_00710EC4) sead::SafeString("cmn_action_grasp");
    new ((void*)data_00710ED0) sead::SafeString("cmn_action_touch");
    new ((void*)data_00710EDC) sead::SafeString("cmn_action_touch");
    new ((void*)data_00710EE8) sead::SafeString("cmn_action_pullup");
    new ((void*)data_00710EF4) sead::SafeString("cmn_action_pullgrasp");
    new ((void*)data_00710F00) sead::SafeString("cmn_action_hold");
    new ((void*)data_00710F0C) sead::SafeString("cmn_action_takealong");
    new ((void*)data_00710F18) sead::SafeString("cmn_action_takealong");
    new ((void*)data_00710F24) sead::SafeString("cmn_action_keepwait");
    new ((void*)data_00710F30) sead::SafeString("cmn_action_get");
    new ((void*)data_00710F3C) sead::SafeString("cmn_action_swing");
    new ((void*)data_00710F48) sead::SafeString("cmn_action_getpouch");
    new ((void*)data_00710F54) sead::SafeString("cmn_action_check");
    __aeabi_atexit();
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPlayerBellStatics()
{
    sPlayerBellTimeouts.mInfiniteLow = -1;
    sPlayerBellTimeouts.mInfiniteHigh = -1;
    sPlayerBellTimeouts.mZeroLow = 0;
    sPlayerBellTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPlayerStateHookShotStatics()
{
    sPlayerStateHookShotTimeouts.mInfiniteLow = -1;
    sPlayerStateHookShotTimeouts.mInfiniteHigh = -1;
    sPlayerStateHookShotTimeouts.mZeroLow = 0;
    sPlayerStateHookShotTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPlayerStatePushPullStatics()
{
    sPlayerStatePushPullTimeouts.mInfiniteLow = -1;
    sPlayerStatePushPullTimeouts.mInfiniteHigh = -1;
    sPlayerStatePushPullTimeouts.mZeroLow = 0;
    sPlayerStatePushPullTimeouts.mZeroHigh = 0;
}

void initTimeouts_005EEC3C()
{
    sTimeouts_00711F20.mInfiniteLow = -1;
    sTimeouts_00711F20.mInfiniteHigh = -1;
    sTimeouts_00711F20.mZeroLow = 0;
    sTimeouts_00711F20.mZeroHigh = 0;
}

void initTimeouts_005EEC68()
{
    sTimeouts_007123D0.mInfiniteLow = -1;
    sTimeouts_007123D0.mInfiniteHigh = -1;
    sTimeouts_007123D0.mZeroLow = 0;
    sTimeouts_007123D0.mZeroHigh = 0;
}

void initTagCameraFocusEnemyStatics()
{
    sTagCameraFocusEnemyTimeouts.mInfiniteLow = -1;
    sTagCameraFocusEnemyTimeouts.mInfiniteHigh = -1;
    sTagCameraFocusEnemyTimeouts.mZeroLow = 0;
    sTagCameraFocusEnemyTimeouts.mZeroHigh = 0;
    sTagCameraFocusEnemyActionSlotNames.mPtrNum = 0;
    sTagCameraFocusEnemyActionSlotNames.mPtrNumMax = 5;
    sTagCameraFocusEnemyActionSlotNames.mPtrs = (void**)data_00797440;
    new ((void*)&sTagCameraFocusEnemyProfile) ActorProfile((s32)&createTagCameraFocusEnemy, cActorId_TagCameraFocusEnemy, "TagCameraFocusEnemy", (sead::PtrArrayImpl*)&sTagCameraFocusEnemyActionSlotNames, "\223\107\222\215\226\332\203\112\203\201\203\211\203\136\203\117" /* 敵注目カメラタグ */, NULL);
}

void initTagCaveBombEntranceStatics()
{
    sTagCaveBombEntranceTimeouts.mInfiniteLow = -1;
    sTagCaveBombEntranceTimeouts.mInfiniteHigh = -1;
    sTagCaveBombEntranceTimeouts.mZeroLow = 0;
    sTagCaveBombEntranceTimeouts.mZeroHigh = 0;
    sTagCaveBombEntranceActionSlotNames.mPtrNum = 0;
    sTagCaveBombEntranceActionSlotNames.mPtrNumMax = 5;
    sTagCaveBombEntranceActionSlotNames.mPtrs = (void**)data_00797DE0;
    new ((void*)&sTagCaveBombEntranceProfile) ActorProfile((s32)&createTagCaveBombEntrance, cActorId_TagCaveBombEntrance, "TagCaveBombEntrance", (sead::PtrArrayImpl*)&sTagCaveBombEntranceActionSlotNames, "\223\264\214\101\224\232\222\145\223\301\216\352\203\136\203\117" /* 洞窟爆弾特殊タグ */, NULL);
}

void initTagHolocaustCheckerStatics()
{
    sTagHolocaustCheckerTimeouts.mInfiniteLow = -1;
    sTagHolocaustCheckerTimeouts.mInfiniteHigh = -1;
    sTagHolocaustCheckerTimeouts.mZeroLow = 0;
    sTagHolocaustCheckerTimeouts.mZeroHigh = 0;
    sTagHolocaustCheckerActionSlotNames.mPtrNumMax = 5;
    sTagHolocaustCheckerActionSlotNames.mPtrs = (void**)data_00799140;
    sTagHolocaustCheckerActionSlotNames.mPtrNum = 0;
    new ((void*)&sTagHolocaustCheckerProfile) ActorProfile((s32)&createTagHolocaustChecker, cActorId_TagHolocaustChecker, "TagHolocaustChecker", (sead::PtrArrayImpl*)&sTagHolocaustCheckerActionSlotNames, "\221\123\226\305\203\140\203\106\203\142\203\112" /* 全滅チェッカ */, NULL);
    sTagHolocaustOnEventCheckerActionSlotNames.mPtrNumMax = 5;
    sTagHolocaustOnEventCheckerActionSlotNames.mPtrs = (void**)data_007993A8;
    sTagHolocaustOnEventCheckerActionSlotNames.mPtrNum = 0;
    new ((void*)&sTagHolocaustOnEventCheckerProfile) ActorProfile((s32)&createTagHolocaustOnEventChecker, cActorId_TagHolocaustOnEventChecker, "TagHolocaustOnEventChecker", (sead::PtrArrayImpl*)&sTagHolocaustOnEventCheckerActionSlotNames, "\221\123\226\305\203\140\203\106\203\142\203\112(\203\103\203\170\203\223\203\147)" /* 全滅チェッカ(イベント) */, NULL);
}

void initTagOverwriteRestartStatics()
{
    sTagOverwriteRestartTimeouts.mInfiniteLow = -1;
    sTagOverwriteRestartTimeouts.mInfiniteHigh = -1;
    sTagOverwriteRestartTimeouts.mZeroLow = 0;
    sTagOverwriteRestartTimeouts.mZeroHigh = 0;
    sTagOverwriteRestartActionSlotNames.mPtrNum = 0;
    sTagOverwriteRestartActionSlotNames.mPtrNumMax = 5;
    sTagOverwriteRestartActionSlotNames.mPtrs = (void**)data_0079A264;
    new ((void*)&sTagOverwriteRestartProfile) ActorProfile((s32)&createTagOverwriteRestart, cActorId_TagOverwriteRestart, "TagOverwriteRestart", (sead::PtrArrayImpl*)&sTagOverwriteRestartActionSlotNames, "\203\212\203\130\203\136\201\133\203\147\217\343\217\221\202\253" /* リスタート上書き */, NULL);
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initTaskCircleWipeStatics()
{
    sTaskCircleWipeTimeouts.mInfiniteLow = -1;
    sTaskCircleWipeTimeouts.mInfiniteHigh = -1;
    sTaskCircleWipeTimeouts.mZeroLow = 0;
    sTaskCircleWipeTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initTaskFileFormatCheckStatics()
{
    sTaskFileFormatCheckTimeouts.mInfiniteLow = -1;
    sTaskFileFormatCheckTimeouts.mInfiniteHigh = -1;
    sTaskFileFormatCheckTimeouts.mZeroLow = 0;
    sTaskFileFormatCheckTimeouts.mZeroHigh = 0;
}

void initTimeouts_005EF120()
{
    sTimeouts_00713260.mInfiniteLow = -1;
    sTimeouts_00713260.mInfiniteHigh = -1;
    sTimeouts_00713260.mZeroLow = 0;
    sTimeouts_00713260.mZeroHigh = 0;
}

void initKinStaCounterStatics()
{
    sKinStaCounterTimeouts.mInfiniteLow = -1;
    sKinStaCounterTimeouts.mInfiniteHigh = -1;
    sKinStaCounterTimeouts.mZeroLow = 0;
    sKinStaCounterTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames52) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079BA30) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079BA38) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079BA40) sead::SafeString("N_ArrowR_00");
    new ((void*)&sKinStaCounterNumberPaneName) sead::SafeString("L_NumKinsuta_00");
    new ((void*)&sKinStaCounterPaneName) sead::SafeString("N_Kinsuta_00");
    new ((void*)&sKinStaCounterSoundName) sead::SafeString("SE_S_KINSTA_COUNT");
    __aeabi_atexit();
}

void initArrowPaneNames35()
{
    sArrowPaneNames35Timeouts.mInfiniteLow = -1;
    sArrowPaneNames35Timeouts.mInfiniteHigh = -1;
    sArrowPaneNames35Timeouts.mZeroLow = 0;
    sArrowPaneNames35Timeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames35) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079BA9C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079BAA4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079BAAC) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initPinStickedStatics()
{
    sPinStickedTimeouts.mInfiniteLow = -1;
    sPinStickedTimeouts.mInfiniteHigh = -1;
    sPinStickedTimeouts.mZeroLow = 0;
    sPinStickedTimeouts.mZeroHigh = 0;
    new ((void*)sPinStickedArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079BC48) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079BC50) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079BC58) sead::SafeString("N_ArrowR_00");
    new ((void*)&sPinStickedLayoutName) sead::SafeString("Gm_PinSticked");
    __aeabi_atexit();
}

void initSRCSignBoardStatics()
{
    sSRCSignBoardTimeouts.mInfiniteLow = -1;
    sSRCSignBoardTimeouts.mInfiniteHigh = -1;
    sSRCSignBoardTimeouts.mZeroLow = 0;
    sSRCSignBoardTimeouts.mZeroHigh = 0;
    new ((void*)&sSRCSignBoardTLayoutName) sead::SafeString("Gm_SRCSignBoardT");
    new ((void*)&sSRCSignBoardTMessagePaneName) sead::SafeString("T_Message_00");
    new ((void*)sSRCSignBoardTAnimNames) sead::SafeString("In");
    new ((void*)data_0079BFE4) sead::SafeString("Out");
    new ((void*)data_0079BFEC) sead::SafeString("InGuide");
    new ((void*)data_0079BFF4) sead::SafeString("OutGuide");
    new ((void*)data_0079BFFC) sead::SafeString("DecideGuide");
    new ((void*)data_0079C004) sead::SafeString("Pos");
    new ((void*)data_0079C00C) sead::SafeString("OutPos");
    new ((void*)data_0079C014) sead::SafeString("Loop");
    new ((void*)sSRCSignBoardTLevelAnimNames) sead::SafeString("Lv1");
    new ((void*)data_0079C024) sead::SafeString("Lv2");
    new ((void*)data_0079C02C) sead::SafeString("Lv3");
    new ((void*)data_0079C034) sead::SafeString("Lv4");
    __aeabi_atexit();
}

void initFileSelectTStatics()
{
    sFileSelectTTimeouts.mInfiniteLow = -1;
    sFileSelectTTimeouts.mInfiniteHigh = -1;
    sFileSelectTTimeouts.mZeroLow = 0;
    sFileSelectTTimeouts.mZeroHigh = 0;
    new ((void*)&sFileSelectTName) sead::SafeString("Mn_FileSelectT");
    new ((void*)&sFileNumberPaneName) sead::SafeString("T_FileNumber_00");
    new ((void*)&sSavePlacePaneName) sead::SafeString("T_SavePlace_00");
    new ((void*)&sRupeePaneName) sead::SafeString("T_Rupy_00");
    new ((void*)&sRupeeLabel) sead::SafeString("T_Rupee_00");
    new ((void*)&sAttentionTextPaneName) sead::SafeString("N_AttentionText_00");
    new ((void*)&sHardModeAttentionPaneName) sead::SafeString("T_HardModeAttention_00");
    new ((void*)&sNextAttentionIconPaneName) sead::SafeString("P_HardModeAttention_01");
    new ((void*)&sNextAttentionTextPaneName) sead::SafeString("T_HardModeAttention_01");
    new ((void*)&sFileNumberLabel) sead::SafeString("T_FileNumber_00");
    new ((void*)&sFileNumberHardLabel) sead::SafeString("T_FileNumber_Hard_00");
    __aeabi_atexit();
}

void initGetWindowStatics()
{
    sGetWindowTimeouts.mInfiniteLow = -1;
    sGetWindowTimeouts.mInfiniteHigh = -1;
    sGetWindowTimeouts.mZeroLow = 0;
    sGetWindowTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames23) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C5C4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C5CC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C5D4) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initItemShortCutStatics()
{
    sItemShortCutTimeouts.mInfiniteLow = -1;
    sItemShortCutTimeouts.mInfiniteHigh = -1;
    sItemShortCutTimeouts.mZeroLow = 0;
    sItemShortCutTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames5) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C624) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C62C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C634) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initWipeStatics()
{
    sWipeTimeouts.mInfiniteLow = -1;
    sWipeTimeouts.mInfiniteHigh = -1;
    sWipeTimeouts.mZeroLow = 0;
    sWipeTimeouts.mZeroHigh = 0;
    new ((void*)&sWipeLayoutName) sead::SafeString("Cm_Wipe");
    __aeabi_atexit();
}

void initTimeouts_005EFA00()
{
    sTimeouts_007145B0.mInfiniteLow = -1;
    sTimeouts_007145B0.mInfiniteHigh = -1;
    sTimeouts_007145B0.mZeroLow = 0;
    sTimeouts_007145B0.mZeroHigh = 0;
}

void initTimeouts_005EFA2C()
{
    sTimeouts_00714770.mInfiniteLow = -1;
    sTimeouts_00714770.mInfiniteHigh = -1;
    sTimeouts_00714770.mZeroLow = 0;
    sTimeouts_00714770.mZeroHigh = 0;
}

void initTimeouts_005EFA58()
{
    sTimeouts_007157E8.mInfiniteLow = -1;
    sTimeouts_007157E8.mInfiniteHigh = -1;
    sTimeouts_007157E8.mZeroLow = 0;
    sTimeouts_007157E8.mZeroHigh = 0;
}

void initAppletNotificationStatics()
{
    sAppletNotificationTimeouts.mInfiniteLow = -1;
    sAppletNotificationTimeouts.mInfiniteHigh = -1;
    sAppletNotificationTimeouts.mZeroLow = 0;
    sAppletNotificationTimeouts.mZeroHigh = 0;
    __aeabi_vec_ctor_nocookie_nodtor((void*)sAppletEvents, (void*)&func_003CDBA4, 4, 3);
    sAppletNotificationThread.mHandle = 0;
    sAppletNotificationThread.mIsJoined = true;
    sAppletParameterEvent.unk0 = 0;
    data_00715810 = 0;
    __aeabi_atexit();
}

void initTimeouts_005EFB30()
{
    sTimeouts_00714A90.mInfiniteLow = -1;
    sTimeouts_00714A90.mInfiniteHigh = -1;
    sTimeouts_00714A90.mZeroLow = 0;
    sTimeouts_00714A90.mZeroHigh = 0;
}

// The tag processors that text gets if nobody gives it another one.
void initTextWriterBaseStatics()
{
    if ((sDefaultCharTagProcessorGuard & 1) != 0) {
        if ((sDefaultTagProcessorGuard & 1) != 0) return;
    } else if (__cxa_guard_acquire(&sDefaultCharTagProcessorGuard) == 0) {
        if ((sDefaultTagProcessorGuard & 1) != 0) return;
    } else {
        new ((void*)&sDefaultCharTagProcessor) nw::font::CharTagProcessor();
        if ((sDefaultTagProcessorGuard & 1) != 0) return;
    }
    if (__cxa_guard_acquire(&sDefaultTagProcessorGuard) != 0) {
        new ((void*)&sDefaultTagProcessor) nw::font::TagProcessorBase();
        func_00100AB0((s32)&sDefaultTagProcessorGuard, (s32)&func_00680970, 0x100000);
    }
}

void initTimeouts_005EFC00()
{
    sTimeouts_00725848.mInfiniteLow = -1;
    sTimeouts_00725848.mInfiniteHigh = -1;
    sTimeouts_00725848.mZeroLow = 0;
    sTimeouts_00725848.mZeroHigh = 0;
}

// What the reader of the gyroscope compares with: no acceleration, and a direction without any turn.
void initGyroscopeReaderStatics()
{
    f32 x;
    nn::hid::Direction* direction;
    sGyroscopeReaderTimeouts.mInfiniteLow = -1;
    sGyroscopeReaderTimeouts.mInfiniteHigh = -1;
    sGyroscopeReaderTimeouts.mZeroLow = 0;
    sGyroscopeReaderTimeouts.mZeroHigh = 0;
    if ((sZeroVector3Guard & 1) != 0) {
        direction = &sGyroscopeIdentityDirection;
        *&sGyroscopeZeroVector = *&sZeroVector3;
        if ((sIdentityMtx33Guard & 1) != 0) goto L34;
    } else if (__cxa_guard_acquire(&sZeroVector3Guard) == 0) {
        direction = &sGyroscopeIdentityDirection;
        *&sGyroscopeZeroVector = *&sZeroVector3;
        if ((sIdentityMtx33Guard & 1) != 0) goto L34;
    } else {
        sZeroVector3.x = 0.0f;
        sZeroVector3.y = 0.0f;
        sZeroVector3.z = 0.0f;
        direction = &sGyroscopeIdentityDirection;
        *&sGyroscopeZeroVector = *&sZeroVector3;
        if ((sIdentityMtx33Guard & 1) != 0) goto L34;
    }
    if (__cxa_guard_acquire(&sIdentityMtx33Guard) != 0) {
        sIdentityMtx33[0] = 1.0f;
        sIdentityMtx33[1] = 0.0f;
        sIdentityMtx33[2] = 0.0f;
        sIdentityMtx33[3] = 0.0f;
        sIdentityMtx33[4] = 1.0f;
        sIdentityMtx33[5] = 0.0f;
        sIdentityMtx33[6] = 0.0f;
        sIdentityMtx33[7] = 0.0f;
        sIdentityMtx33[8] = 1.0f;
    }
L34:;
    direction->mX.x = sIdentityMtx33[0];
    direction->mX.y = sIdentityMtx33[1];
    direction->mX.z = sIdentityMtx33[2];
    direction->mY.x = sIdentityMtx33[3];
    direction->mY.y = sIdentityMtx33[4];
    direction->mY.z = sIdentityMtx33[5];
    direction->mZ.x = sIdentityMtx33[6];
    direction->mZ.y = sIdentityMtx33[7];
    direction->mZ.z = sIdentityMtx33[8];
    (s32&)sGyroscopeStartTick = 0;
    data_00722A6C = 0;
}

void initTimeouts_005EFD8C()
{
    sTimeouts_00714A10.mInfiniteLow = -1;
    sTimeouts_00714A10.mInfiniteHigh = -1;
    sTimeouts_00714A10.mZeroLow = 0;
    sTimeouts_00714A10.mZeroHigh = 0;
}

void initAudio3DActorStatics()
{
    sAudio3DActorTimeouts.mInfiniteLow = -1;
    sAudio3DActorTimeouts.mInfiniteHigh = -1;
    sAudio3DActorTimeouts.mZeroLow = 0;
    sAudio3DActorTimeouts.mZeroHigh = 0;
}

void initAudioFxParamStatics()
{
    sAudioFxParamTimeouts.mInfiniteLow = -1;
    sAudioFxParamTimeouts.mInfiniteHigh = -1;
    sAudioFxParamTimeouts.mZeroLow = 0;
    sAudioFxParamTimeouts.mZeroHigh = 0;
    new ((void*)&sNwReverbParamName) sead::SafeString("ReverbParam(NW)");
    new ((void*)&sNwDelayParamName) sead::SafeString("DelayParam(NW)");
    new ((void*)&sSdkReverbParamName) sead::SafeString("ReverbParam(SDK)");
    new ((void*)&sSdkDelayParamName) sead::SafeString("DelayParam(SDK)");
    new ((void*)&sDspReverbParamName) sead::SafeString("ReverbParam(DSP)");
    new ((void*)&sDspDelayParamName) sead::SafeString("DelayParam(DSP)");
    __aeabi_atexit();
}

void initTimeouts_005EFF48()
{
    sTimeouts_007165E8.mInfiniteLow = -1;
    sTimeouts_007165E8.mInfiniteHigh = -1;
    sTimeouts_007165E8.mZeroLow = 0;
    sTimeouts_007165E8.mZeroHigh = 0;
}

void initDebugFontMgrStatics()
{
    sDebugFontMgrTimeouts.mInfiniteLow = -1;
    sDebugFontMgrTimeouts.mInfiniteHigh = -1;
    sDebugFontMgrTimeouts.mZeroLow = 0;
    sDebugFontMgrTimeouts.mZeroHigh = 0;
}

void initTimeouts_005EFFA0()
{
    sTimeouts_007150C8.mInfiniteLow = -1;
    sTimeouts_007150C8.mInfiniteHigh = -1;
    sTimeouts_007150C8.mZeroLow = 0;
    sTimeouts_007150C8.mZeroHigh = 0;
}

void initTimeouts_005EFFCC()
{
    sTimeouts_00715180.mInfiniteLow = -1;
    sTimeouts_00715180.mInfiniteHigh = -1;
    sTimeouts_00715180.mZeroLow = 0;
    sTimeouts_00715180.mZeroHigh = 0;
}

void initTimeouts_005EFFF8()
{
    sTimeouts_00716760.mInfiniteLow = -1;
    sTimeouts_00716760.mInfiniteHigh = -1;
    sTimeouts_00716760.mZeroLow = 0;
    sTimeouts_00716760.mZeroHigh = 0;
}

void initTimeouts_005F0024()
{
    sTimeouts_007153E8.mInfiniteLow = -1;
    sTimeouts_007153E8.mInfiniteHigh = -1;
    sTimeouts_007153E8.mZeroLow = 0;
    sTimeouts_007153E8.mZeroHigh = 0;
}

void initTimeouts_005F0050()
{
    sTimeouts_007153F8.mInfiniteLow = -1;
    sTimeouts_007153F8.mInfiniteHigh = -1;
    sTimeouts_007153F8.mZeroLow = 0;
    sTimeouts_007153F8.mZeroHigh = 0;
}

void initTimeouts_005F007C()
{
    sTimeouts_00714CE8.mInfiniteLow = -1;
    sTimeouts_00714CE8.mInfiniteHigh = -1;
    sTimeouts_00714CE8.mZeroLow = 0;
    sTimeouts_00714CE8.mZeroHigh = 0;
}

void initHardwareManagerStatics()
{
    __aeabi_vec_ctor_nocookie_nodtor((void*)data_007A3D58, (void*)&func_00118648, 8, 7);
    data_007A3D90 = 0;
    data_007A3D94 = 0;
    data_007A3D98 = 0;
    (s32&)sBiquadFilterLpf = (s32)data_006F05E8;
    (s32&)sBiquadFilterHpf = (s32)data_006F05D4;
    (s32&)sBiquadFilterBpf512 = (s32)data_006F065C;
    (s32&)sBiquadFilterBpf1024 = (s32)data_006F06AC;
    (s32&)sBiquadFilterBpf2048 = (s32)data_006F06C0;
    new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
}

void initPickupItemStatics()
{
    sPickupItemTimeouts.mInfiniteLow = -1;
    sPickupItemTimeouts.mInfiniteHigh = -1;
    sPickupItemTimeouts.mZeroLow = 0;
    sPickupItemTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames17) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0072AA70) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_0072AA78) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_0072AA80) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_0072AA88) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_0072AA90) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_0072AA98) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_0072AAA0) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_0072AAA8) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_0072AAB0) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_0072AAB8) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_0072AAC0) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_0072AAC8) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_0072AAD0) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_0072AAD8) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0072AAE0) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_0072AAE8) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0072AAF0) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_0072AAF8) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0072AB00) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_0072AB08) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0072AB10) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_0072AB18) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0072AB20) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_0072AB28) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0072AB30) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_0072AB38) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0072AB40) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_0072AB48) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0072AB50) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_0072AB58) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0072AB60) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    new ((void*)sArrowPaneNames29) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0072AB70) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0072AB78) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0072AB80) sead::SafeString("N_ArrowR_00");
    sItemStopVelocity.x = 0.0f;
    sItemStopVelocity.y = -0.001f;
    sItemStopVelocity.z = 0.0f;
}

void initReactionReleaseStatics()
{
    sReactionReleaseTimeouts.mInfiniteLow = -1;
    sReactionReleaseTimeouts.mInfiniteHigh = -1;
    sReactionReleaseTimeouts.mZeroLow = 0;
    sReactionReleaseTimeouts.mZeroHigh = 0;
}

void initAreaFixedAngleCameraStatics()
{
    sAreaFixedAngleCameraTimeouts.mInfiniteLow = -1;
    sAreaFixedAngleCameraTimeouts.mInfiniteHigh = -1;
    sAreaFixedAngleCameraTimeouts.mZeroLow = 0;
    sAreaFixedAngleCameraTimeouts.mZeroHigh = 0;
    sAreaFixedAngleCameraActionSlotNames.mPtrNum = 0;
    sAreaFixedAngleCameraActionSlotNames.mPtrNumMax = 5;
    sAreaFixedAngleCameraActionSlotNames.mPtrs = (void**)data_0072E728;
    new ((void*)&sAreaFixedAngleCameraProfile) ActorProfile((s32)&createAreaFixedAngleCamera, cActorId_AreaFixedAngleCamera, "AreaFixedAngleCamera", (sead::PtrArrayImpl*)&sAreaFixedAngleCameraActionSlotNames, "\212\160\223\170\214\305\222\350\203\112\203\201\203\211\203\107\203\212\203\101" /* 角度固定カメラエリア */, NULL);
}
