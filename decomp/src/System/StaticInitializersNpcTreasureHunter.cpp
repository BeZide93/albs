#include "System/StaticInitializersNpcTreasureHunter.hpp"

#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorFactories6.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemySalamanderWalk.hpp"
#include "Actor/Npc/NpcBirdLiftCollectStart.hpp"
#include "Actor/Npc/NpcTreasureHunter.hpp"
#include "Actor/Object/ObjStopGoroNeedle.hpp"
#include "Camera/CameraFollowParam.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/VsGanonView.hpp"
#include "Library/GxCommands.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/RomArchiveMount.hpp"
#include "Library/RomFsArchiveInit.hpp"
#include "Library/SndMasterSettingsAuxEffects.hpp"
#include "Library/Sound/AdshrCurve.hpp"
#include "Library/UnitHeap.hpp"
#include "Math/Angle.hpp"
#include "Menu/DungeonMapIconParts.hpp"
#include "Menu/PauseWindow.hpp"
#include "Menu/WarpBalloonParts.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/SequenceSoundHandleDetach.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/S_0079DD5C.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays15.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays17.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

void func_003C8E3C();
extern u8 data_007046C0[];
extern u8 data_007047C0[];
extern u8 data_007048C0[];
extern s32 data_007089E0;
extern TimeoutConstants sPlayerCameraTimeouts;
extern TimeoutConstants sNpcTreasureHunterTimeouts;
extern u8 data_0070EF5C[];
extern u8 data_0070EF68[];
extern u8 data_0070EF74[];
extern u8 data_0070EF8C[];
extern u8 data_0070EF98[];
extern u8 data_0070EFA4[];
extern u8 data_0070EFBC[];
extern u8 data_0070EFC8[];
extern TimeoutConstants sObjDropRentalItemTimeouts;
extern TimeoutConstants sObjFlatLightArrowTimeouts;
extern TimeoutConstants sObjMoriblinShieldTimeouts;
extern TimeoutConstants sObjSalamanderFireTimeouts;
extern TimeoutConstants sObjStopGoroNeedleTimeouts;
extern TimeoutConstants sFollowParamTimeouts;
extern s32 data_00710D40;
extern s32 data_00710D44;
extern s32 data_00710D48;
extern TimeoutConstants sTimeouts_00710D50;
extern f32 data_00710D60;
extern f32 data_00710D64;
extern TimeoutConstants sArrowPaneNames28Timeouts;
extern TimeoutConstants sTimeouts_00711040;
extern TimeoutConstants sPlayerStateHammerTimeouts;
extern TimeoutConstants sPlayerStateIceRodTimeouts;
extern TimeoutConstants sPlayerStateMoveTimeouts;
extern f32 data_00711CD8;
extern f32 data_00711CDC;
extern TimeoutConstants sPlayerStateShieldTimeouts;
extern TimeoutConstants sGameCoinThreadTimeouts;
extern TimeoutConstants sTagCameraAdjusterTimeouts;
extern TimeoutConstants sBootLoadFaderTimeouts;
extern TimeoutConstants sTimeouts_00713190;
extern TimeoutConstants sTimeouts_00713240;
extern TimeoutConstants sTimeouts_00713370;
extern TimeoutConstants sDungeonMapIconTimeouts;
extern TimeoutConstants sWarpBalloonTimeouts;
extern TimeoutConstants sScreenBTimeouts;
extern TimeoutConstants sDungeonNameTimeouts;
extern TimeoutConstants sLoadingWindowTimeouts;
extern TimeoutConstants sMainSystemBaseTimeouts;
extern TimeoutConstants sArrowPaneNames8Timeouts;
extern TimeoutConstants sPauseWindowTimeouts;
extern sead::SafeString sPauseWindowGameOverPaneName;
extern TimeoutConstants sSRCResultTimeouts;
extern TimeoutConstants sGuideWindowTimeouts;
extern TimeoutConstants sTimeouts_00714178;
extern TimeoutConstants sTimeouts_007143E0;
extern TimeoutConstants sUserInstanceELinkTimeouts;
extern TimeoutConstants sUserInstanceSLinkTimeouts;
extern TimeoutConstants sAudio3DMgrTimeouts;
extern sead::SafeString sAudio3DMgrName;
extern TimeoutConstants sAudioFxObjectTimeouts;
extern sead::SafeString sAudioFxObjectName;
extern TimeoutConstants sAudioFxSocketTimeouts;
extern sead::SafeString sAudioFxSocketName;
extern TimeoutConstants sControllerMgrTimeouts;
extern TimeoutConstants sTimeouts_00714F60;
extern TimeoutConstants sFileDeviceMgrTimeouts;
extern TimeoutConstants sTimeouts_00714FE8;
extern TimeoutConstants sTimeouts_00715038;
extern TimeoutConstants sTimeouts_00715290;
extern TimeoutConstants sTimeouts_007152B0;
extern s32 sTypeInfo_00716144;
extern s32 sTypeInfo_0071614C;
extern TimeoutConstants sSoundThreadTimeouts;
extern TimeoutConstants sUserResourceELinkTimeouts;
extern TimeoutConstants sEmitterVolumeTimeouts;
extern TimeoutConstants sEmitterTablesTimeouts;
extern TimeoutConstants sUserResourceSLinkTimeouts;
extern TimeoutConstants sTimeouts_00716628;
extern TimeoutConstants sTimeouts_00716678;
extern TimeoutConstants sTimeouts_00725690;
extern TimeoutConstants sTimeouts_007258C8;
extern f32 data_007306CC;
extern f32 data_007306D0;
extern f32 data_007306D4;
extern f32 data_007306D8;
extern ActionSlotNames sNpcTreasureHunterLightActionSlotNames;
extern u8 data_0078028C[];
extern ActorProfile sNpcTreasureHunterLightProfile;
extern ActionSlotNames sNpcTreasureHunterDarkActionSlotNames;
extern u8 data_007804F4[];
extern ActorProfile sNpcTreasureHunterDarkProfile;
extern ActionSlotNames sNpcTreasureHunterGraveActionSlotNames;
extern u8 data_0078075C[];
extern ActorProfile sNpcTreasureHunterGraveProfile;
extern u8 data_007809C0[];
extern u8 data_007809C8[];
extern u8 data_007809D0[];
extern ActionSlotNames sObjDropRentalItemActionSlotNames;
extern u8 data_00784C34[];
extern ActorProfile sObjDropRentalItemProfile;
extern ActionSlotNames sObjFlatLightArrowActionSlotNames;
extern u8 data_007865C8[];
extern ActorProfile sObjFlatLightArrowProfile;
extern ActionSlotNames sObjMoriblinShieldActionSlotNames;
extern u8 data_0078CEB8[];
extern ActorProfile sObjMoriblinShieldProfile;
extern ActionSlotNames sObjSalamanderFireActionSlotNames;
extern u8 data_00790F18[];
extern ActorProfile sObjSalamanderFireProfile;
extern ActionSlotNames sObjStopGoroNeedleActionSlotNames;
extern u8 data_00793CF4[];
extern ActorProfile sObjStopGoroNeedleProfile;
extern u8 data_0079612C[];
extern u8 data_00796134[];
extern u8 data_0079613C[];
extern u8 data_00796574[];
extern u8 data_0079657C[];
extern u8 data_00796584[];
extern ActionSlotNames sTagCameraAdjusterActionSlotNames;
extern u8 data_00796F70[];
extern ActorProfile sTagCameraAdjusterProfile;
extern u8 data_0079C644[];
extern u8 data_0079C64C[];
extern u8 data_0079C654[];
extern u8 data_0079C664[];
extern u8 data_0079C66C[];
extern u8 data_0079C674[];
extern u8 data_0079C6C4[];
extern u8 data_0079C6CC[];
extern u8 data_0079C6D4[];
extern u8 data_0079C6E4[];
extern u8 data_0079C6F4[];
extern u8 data_0079C724[];
extern u8 data_0079C72C[];
extern u8 data_0079C734[];
extern u8 data_0079C744[];
extern u8 data_0079C74C[];
extern u8 data_0079C754[];
extern u8 data_0079C764[];
extern u8 data_0079C76C[];
extern u8 data_0079C774[];
extern s32 data_0079CE08;
extern s32 data_0079CE0C;
extern s32 data_0079CE44;
extern s32 data_0079CE48;
extern s32 data_0079CE80;
extern s32 data_0079CE84;
extern u8 data_0079D788[];
extern s32 data_0079DD58;
extern S_0079DD5C* data_0079DD5C;
extern s32 data_0079DD60;
extern u8 data_0079DD64[];

void initNpcTreasureHunterStatics()
{
    sNpcTreasureHunterTimeouts.mInfiniteLow = -1;
    sNpcTreasureHunterTimeouts.mInfiniteHigh = -1;
    sNpcTreasureHunterTimeouts.mZeroLow = 0;
    sNpcTreasureHunterTimeouts.mZeroHigh = 0;
    new ((void*)sNpcTreasureHunterArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007809C0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007809C8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007809D0) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcTreasureHunterLightAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EF5C) sead::SafeString("talk");
    new ((void*)data_0070EF68) sead::SafeString("step");
    new ((void*)data_0070EF74) sead::SafeString("search");
    new ((void*)sNpcTreasureHunterDarkAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EF8C) sead::SafeString("talk");
    new ((void*)data_0070EF98) sead::SafeString("step");
    new ((void*)data_0070EFA4) sead::SafeString("search");
    new ((void*)sNpcTreasureHunterGraveAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EFBC) sead::SafeString("talk");
    new ((void*)data_0070EFC8) sead::SafeString("step");
    sNpcTreasureHunterLightParam.mWalkSpeed = 0.02f;
    sNpcTreasureHunterLightParam.mScale = 1.0f;
    sNpcTreasureHunterLightParam.mLookTurnMin = 1.5f;
    sNpcTreasureHunterLightParam.mLookTurnMax = 5.0f;
    sNpcTreasureHunterLightParam.mLookDistance = 3.0f;
    sNpcTreasureHunterLightParam.mInteractRadius = 0.8f;
    sNpcTreasureHunterLightParam.mBlendFrames = 0xF;
    sNpcTreasureHunterLightParam.mLookAngle = 0x5F;
    sNpcTreasureHunterLightParam.mTalkAngle = 0xB4;
    sNpcTreasureHunterLightParam.mCameraPitch = 0xEE;
    sNpcTreasureHunterLightParam.mMinHeadPitch = 0xEC;
    sNpcTreasureHunterLightParam.mMaxHeadPitch = 0xF;
    sNpcTreasureHunterLightParam.mMaxHeadYaw = 0x28;
    sNpcTreasureHunterLightParam.mMaxSpineYaw = 5;
    sNpcTreasureHunterDarkParam.mWalkSpeed = 0.02f;
    sNpcTreasureHunterDarkParam.mScale = 1.0f;
    sNpcTreasureHunterDarkParam.mLookTurnMin = 1.5f;
    sNpcTreasureHunterDarkParam.mLookTurnMax = 5.0f;
    sNpcTreasureHunterDarkParam.mLookDistance = 3.0f;
    sNpcTreasureHunterDarkParam.mInteractRadius = 0.8f;
    sNpcTreasureHunterDarkParam.mBlendFrames = 0xF;
    sNpcTreasureHunterDarkParam.mLookAngle = 0x5F;
    sNpcTreasureHunterDarkParam.mTalkAngle = 0xB4;
    sNpcTreasureHunterDarkParam.mCameraPitch = 0xEE;
    sNpcTreasureHunterDarkParam.mMinHeadPitch = 0xEC;
    sNpcTreasureHunterDarkParam.mMaxHeadPitch = 0xF;
    sNpcTreasureHunterDarkParam.mMaxHeadYaw = 0x28;
    sNpcTreasureHunterDarkParam.mMaxSpineYaw = 5;
    sNpcTreasureHunterGraveParam.mWalkSpeed = 0.02f;
    sNpcTreasureHunterGraveParam.mScale = 1.0f;
    sNpcTreasureHunterGraveParam.mLookTurnMin = 1.5f;
    sNpcTreasureHunterGraveParam.mLookTurnMax = 5.0f;
    sNpcTreasureHunterGraveParam.mLookDistance = 3.0f;
    sNpcTreasureHunterGraveParam.mInteractRadius = 0.5f;
    sNpcTreasureHunterGraveParam.mBlendFrames = 0xA;
    sNpcTreasureHunterGraveParam.mLookAngle = 0x5F;
    sNpcTreasureHunterGraveParam.mTalkAngle = 0xB4;
    sNpcTreasureHunterGraveParam.mCameraPitch = 0xEE;
    sNpcTreasureHunterGraveParam.mMinHeadPitch = 0xEC;
    sNpcTreasureHunterGraveParam.mMaxHeadPitch = 0xF;
    sNpcTreasureHunterGraveParam.mMaxHeadYaw = 0x28;
    sNpcTreasureHunterGraveParam.mMaxSpineYaw = 5;
    sNpcTreasureHunterLightActionSlotNames.mPtrNum = 0;
    sNpcTreasureHunterLightActionSlotNames.mPtrNumMax = 5;
    sNpcTreasureHunterLightActionSlotNames.mPtrs = (void**)data_0078028C;
    new ((void*)&sNpcTreasureHunterLightProfile) ActorProfile((s32)&createNpcTreasureHunterLight, cActorId_NpcTreasureHunterLight, "NpcTreasureHunterLight", (sead::PtrArrayImpl*)&sNpcTreasureHunterLightActionSlotNames, "NPC\203\147\203\214\203\127\203\203\201\133\203\156\203\223\203\136\201\133(\214\365)" /* NPCトレジャーハンター(光) */, NULL);
    sNpcTreasureHunterDarkActionSlotNames.mPtrNumMax = 5;
    sNpcTreasureHunterDarkActionSlotNames.mPtrs = (void**)data_007804F4;
    sNpcTreasureHunterDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcTreasureHunterDarkProfile) ActorProfile((s32)&createNpcTreasureHunterDark, cActorId_NpcTreasureHunterDark, "NpcTreasureHunterDark", (sead::PtrArrayImpl*)&sNpcTreasureHunterDarkActionSlotNames, "NPC\203\147\203\214\203\127\203\203\201\133\203\156\203\223\203\136\201\133(\210\305)" /* NPCトレジャーハンター(闇) */, NULL);
    sNpcTreasureHunterGraveActionSlotNames.mPtrNumMax = 5;
    sNpcTreasureHunterGraveActionSlotNames.mPtrs = (void**)data_0078075C;
    sNpcTreasureHunterGraveActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcTreasureHunterGraveProfile) ActorProfile((s32)&createNpcTreasureHunterGrave, cActorId_NpcTreasureHunterGrave, "NpcTreasureHunterGrave", (sead::PtrArrayImpl*)&sNpcTreasureHunterGraveActionSlotNames, "NPC\203\147\203\214\203\127\203\203\201\133\203\156\203\223\203\136\201\133(\202\250\225\346)" /* NPCトレジャーハンター(お墓) */, NULL);
}

void initObjDropRentalItemStatics()
{
    sObjDropRentalItemTimeouts.mInfiniteLow = -1;
    sObjDropRentalItemTimeouts.mInfiniteHigh = -1;
    sObjDropRentalItemTimeouts.mZeroLow = 0;
    sObjDropRentalItemTimeouts.mZeroHigh = 0;
    s32 tiltAngle = degToAngle(315.0f);
    sObjDropRentalItemTiltAngle = tiltAngle;
    sObjDropRentalItemSecondAngleX = degToAngle(297.0f);
    sObjDropRentalItemSecondAngleY = degToAngle(170.0f);
    sObjDropRentalItemSecondAngleZ = tiltAngle;
    sObjDropRentalItemSecondOffset.x = -0.01f;
    sObjDropRentalItemSecondOffset.y = -0.06f;
    sObjDropRentalItemSecondOffset.z = -0.09f;
    sObjDropRentalItemActionSlotNames.mPtrNum = 0;
    sObjDropRentalItemActionSlotNames.mPtrNumMax = 5;
    sObjDropRentalItemActionSlotNames.mPtrs = (void**)data_00784C34;
    new ((void*)&sObjDropRentalItemProfile) ActorProfile((s32)&createObjDropRentalItem, cActorId_ObjDropRentalItem, "ObjDropRentalItem", (sead::PtrArrayImpl*)&sObjDropRentalItemActionSlotNames, "\227\216\202\306\202\265\202\275\203\214\203\223\203\136\203\213\203\101\203\103\203\145\203\200" /* 落としたレンタルアイテム */, NULL);
}

void initObjFlatLightArrowStatics()
{
    sObjFlatLightArrowTimeouts.mInfiniteLow = -1;
    sObjFlatLightArrowTimeouts.mInfiniteHigh = -1;
    sObjFlatLightArrowTimeouts.mZeroLow = 0;
    sObjFlatLightArrowTimeouts.mZeroHigh = 0;
    sObjFlatLightArrowActionSlotNames.mPtrNum = 0;
    sObjFlatLightArrowActionSlotNames.mPtrNumMax = 5;
    sObjFlatLightArrowActionSlotNames.mPtrs = (void**)data_007865C8;
    new ((void*)&sObjFlatLightArrowProfile) ActorProfile((s32)&createObjFlatLightArrow, cActorId_ObjFlatLightArrow, "ObjFlatLightArrow", (sead::PtrArrayImpl*)&sObjFlatLightArrowActionSlotNames, "\225\307\223\340\202\314\214\365\202\314\226\356" /* 壁内の光の矢 */, NULL);
}

void initObjMoriblinShieldStatics()
{
    sObjMoriblinShieldTimeouts.mInfiniteLow = -1;
    sObjMoriblinShieldTimeouts.mInfiniteHigh = -1;
    sObjMoriblinShieldTimeouts.mZeroLow = 0;
    sObjMoriblinShieldTimeouts.mZeroHigh = 0;
    sMoriblinShieldDropAngle = degToAngle(120.0f);
    sMoriblinShieldHookDropAngle = degToAngle(-60.0f);
    sObjMoriblinShieldActionSlotNames.mPtrNum = 0;
    sObjMoriblinShieldActionSlotNames.mPtrNumMax = 5;
    sObjMoriblinShieldActionSlotNames.mPtrs = (void**)data_0078CEB8;
    new ((void*)&sObjMoriblinShieldProfile) ActorProfile((s32)&createObjMoriblinShield, cActorId_ObjMoriblinShield, "ObjMoriblinShield", (sead::PtrArrayImpl*)&sObjMoriblinShieldActionSlotNames, "\203\202\203\212\203\165\203\212\203\223\201\105\203\215\203\105\203\211\203\213\225\272\216\155\202\314\217\202" /* モリブリン・ロウラル兵士の盾 */, NULL);
}

void initObjSalamanderFireStatics()
{
    sObjSalamanderFireTimeouts.mInfiniteLow = -1;
    sObjSalamanderFireTimeouts.mInfiniteHigh = -1;
    sObjSalamanderFireTimeouts.mZeroLow = 0;
    sObjSalamanderFireTimeouts.mZeroHigh = 0;
    sObjSalamanderFireActionSlotNames.mPtrNum = 0;
    sObjSalamanderFireActionSlotNames.mPtrNumMax = 5;
    sObjSalamanderFireActionSlotNames.mPtrs = (void**)data_00790F18;
    new ((void*)&sObjSalamanderFireProfile) ActorProfile((s32)&createObjSalamanderFire, cActorId_ObjSalamanderFire, "ObjSalamanderFire", (sead::PtrArrayImpl*)&sObjSalamanderFireActionSlotNames, "\203\124\203\211\203\175\203\223\203\137\201\133\202\314\211\316" /* サラマンダーの火 */, NULL);
}

void initObjStopGoroNeedleStatics()
{
    sObjStopGoroNeedleTimeouts.mInfiniteLow = -1;
    sObjStopGoroNeedleTimeouts.mInfiniteHigh = -1;
    sObjStopGoroNeedleTimeouts.mZeroLow = 0;
    sObjStopGoroNeedleTimeouts.mZeroHigh = 0;
    sObjStopGoroNeedleActionSlotNames.mPtrNum = 0;
    sObjStopGoroNeedleActionSlotNames.mPtrNumMax = 5;
    sObjStopGoroNeedleActionSlotNames.mPtrs = (void**)data_00793CF4;
    new ((void*)&sObjStopGoroNeedleProfile) ActorProfile((s32)&createObjStopGoroNeedle, cActorId_ObjStopGoroNeedle, "ObjStopGoroNeedle", (sead::PtrArrayImpl*)&sObjStopGoroNeedleActionSlotNames, "\216\176\202\337\203\123\203\215\203\147\203\121\223\123\213\205" /* 止めゴロトゲ鉄球 */, NULL);
    sObjStopGoroNeedleNoPush[0].x = 0.0f;
    sObjStopGoroNeedleNoPush[1].x = 0.0f;
    sObjStopGoroNeedleNoPush[0].y = 0.0f;
    sObjStopGoroNeedleNoPush[1].y = 0.0f;
    sObjStopGoroNeedleNoPush[0].z = 0.0f;
    sObjStopGoroNeedleNoPush[1].z = 0.0f;
}

// No limit for the camera's steps with any kind of player.
void initFollowParamStatics()
{
    sFollowParamTimeouts.mInfiniteLow = -1;
    sFollowParamTimeouts.mInfiniteHigh = -1;
    sFollowParamTimeouts.mZeroLow = 0;
    sFollowParamTimeouts.mZeroHigh = 0;
    sFollowParams[0].mMaxStep = 3.40282347e38f;
    sFollowParams[1].mMaxStep = 3.40282347e38f;
    sFollowParams[2].mMaxStep = 3.40282347e38f;
    sFollowParams[3].mMaxStep = 3.40282347e38f;
    sFollowParams[4].mMaxStep = 3.40282347e38f;
    sFollowParams[5].mMaxStep = 3.40282347e38f;
    sFollowParams[6].mMaxStep = 3.40282347e38f;
    sFollowParams[7].mMaxStep = 3.40282347e38f;
    sFollowParams[8].mMaxStep = 3.40282347e38f;
}

// A quarter turn to each side and a half turn that nothing uses; by its place perhaps PlayerMover's.
void func_005EA838()
{
    sTimeouts_00710D50.mInfiniteLow = -1;
    sTimeouts_00710D50.mInfiniteHigh = -1;
    sTimeouts_00710D50.mZeroLow = 0;
    sTimeouts_00710D50.mZeroHigh = 0;
    data_00710D60 = 1.4f;
    data_00710D64 = 1.4f;
    data_00710D40 = 0x40000000;
    data_00710D44 = (s32)(s32)0xC0000000;
    data_00710D48 = (s32)(s32)0x80000000;
}

void initArrowPaneNames28()
{
    sArrowPaneNames28Timeouts.mInfiniteLow = -1;
    sArrowPaneNames28Timeouts.mInfiniteHigh = -1;
    sArrowPaneNames28Timeouts.mZeroLow = 0;
    sArrowPaneNames28Timeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames28) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079612C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00796134) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079613C) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005EA94C()
{
    sTimeouts_00711040.mInfiniteLow = -1;
    sTimeouts_00711040.mInfiniteHigh = -1;
    sTimeouts_00711040.mZeroLow = 0;
    sTimeouts_00711040.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPlayerStateHammerStatics()
{
    sPlayerStateHammerTimeouts.mInfiniteLow = -1;
    sPlayerStateHammerTimeouts.mInfiniteHigh = -1;
    sPlayerStateHammerTimeouts.mZeroLow = 0;
    sPlayerStateHammerTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPlayerStateIceRodStatics()
{
    sPlayerStateIceRodTimeouts.mInfiniteLow = -1;
    sPlayerStateIceRodTimeouts.mInfiniteHigh = -1;
    sPlayerStateIceRodTimeouts.mZeroLow = 0;
    sPlayerStateIceRodTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPlayerStateMoveStatics()
{
    sPlayerStateMoveTimeouts.mInfiniteLow = -1;
    sPlayerStateMoveTimeouts.mInfiniteHigh = -1;
    sPlayerStateMoveTimeouts.mZeroLow = 0;
    sPlayerStateMoveTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames16) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00796574) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079657C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00796584) sead::SafeString("N_ArrowR_00");
    data_00711CD8 = 60.0f;
    data_00711CDC = 60.0f;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPlayerStateShieldStatics()
{
    sPlayerStateShieldTimeouts.mInfiniteLow = -1;
    sPlayerStateShieldTimeouts.mInfiniteHigh = -1;
    sPlayerStateShieldTimeouts.mZeroLow = 0;
    sPlayerStateShieldTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initGameCoinThreadStatics()
{
    sGameCoinThreadTimeouts.mInfiniteLow = -1;
    sGameCoinThreadTimeouts.mInfiniteHigh = -1;
    sGameCoinThreadTimeouts.mZeroLow = 0;
    sGameCoinThreadTimeouts.mZeroHigh = 0;
}

void initTagCameraAdjusterStatics()
{
    sTagCameraAdjusterTimeouts.mInfiniteLow = -1;
    sTagCameraAdjusterTimeouts.mInfiniteHigh = -1;
    sTagCameraAdjusterTimeouts.mZeroLow = 0;
    sTagCameraAdjusterTimeouts.mZeroHigh = 0;
    sTagCameraAdjusterActionSlotNames.mPtrNum = 0;
    sTagCameraAdjusterActionSlotNames.mPtrNumMax = 5;
    sTagCameraAdjusterActionSlotNames.mPtrs = (void**)data_00796F70;
    new ((void*)&sTagCameraAdjusterProfile) ActorProfile((s32)&createTagCameraAdjuster, cActorId_TagCameraAdjuster, "TagCameraAdjuster", (sead::PtrArrayImpl*)&sTagCameraAdjusterActionSlotNames, "\203\112\203\201\203\211\203\101\203\127\203\203\203\130\203\136" /* カメラアジャスタ */, NULL);
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initBootLoadFaderStatics()
{
    sBootLoadFaderTimeouts.mInfiniteLow = -1;
    sBootLoadFaderTimeouts.mInfiniteHigh = -1;
    sBootLoadFaderTimeouts.mZeroLow = 0;
    sBootLoadFaderTimeouts.mZeroHigh = 0;
}

void initTimeouts_005EAC04()
{
    sTimeouts_00713190.mInfiniteLow = -1;
    sTimeouts_00713190.mInfiniteHigh = -1;
    sTimeouts_00713190.mZeroLow = 0;
    sTimeouts_00713190.mZeroHigh = 0;
}

void initTimeouts_005EAC30()
{
    sTimeouts_00713240.mInfiniteLow = -1;
    sTimeouts_00713240.mInfiniteHigh = -1;
    sTimeouts_00713240.mZeroLow = 0;
    sTimeouts_00713240.mZeroHigh = 0;
}

void initTimeouts_005EAC5C()
{
    sTimeouts_00713370.mInfiniteLow = -1;
    sTimeouts_00713370.mInfiniteHigh = -1;
    sTimeouts_00713370.mZeroLow = 0;
    sTimeouts_00713370.mZeroHigh = 0;
}

void initDungeonMapIconStatics()
{
    sDungeonMapIconTimeouts.mInfiniteLow = -1;
    sDungeonMapIconTimeouts.mInfiniteHigh = -1;
    sDungeonMapIconTimeouts.mZeroLow = 0;
    sDungeonMapIconTimeouts.mZeroHigh = 0;
    new ((void*)&sDungeonIconBLayoutName) sead::SafeString("Gm_DungeonIconB");
    __aeabi_atexit();
}

void initWarpBalloonStatics()
{
    sWarpBalloonTimeouts.mInfiniteLow = -1;
    sWarpBalloonTimeouts.mInfiniteHigh = -1;
    sWarpBalloonTimeouts.mZeroLow = 0;
    sWarpBalloonTimeouts.mZeroHigh = 0;
    new ((void*)&sWarpBalloonLayoutName) sead::SafeString("Gm_WarpBalloon");
    new ((void*)&sWarpBalloonTextPaneName) sead::SafeString("T_DungeonName_00");
    __aeabi_atexit();
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initScreenBStatics()
{
    sScreenBTimeouts.mInfiniteLow = -1;
    sScreenBTimeouts.mInfiniteHigh = -1;
    sScreenBTimeouts.mZeroLow = 0;
    sScreenBTimeouts.mZeroHigh = 0;
}

void initDungeonNameStatics()
{
    sDungeonNameTimeouts.mInfiniteLow = -1;
    sDungeonNameTimeouts.mInfiniteHigh = -1;
    sDungeonNameTimeouts.mZeroLow = 0;
    sDungeonNameTimeouts.mZeroHigh = 0;
    new ((void*)&sDungeonNameLayoutName) sead::SafeString("Gm_DungeonNameT");
    new ((void*)&sDungeonNamePaneName) sead::SafeString("T_DungeonName_00");
    __aeabi_atexit();
}

void initLoadingWindowStatics()
{
    sLoadingWindowTimeouts.mInfiniteLow = -1;
    sLoadingWindowTimeouts.mInfiniteHigh = -1;
    sLoadingWindowTimeouts.mZeroLow = 0;
    sLoadingWindowTimeouts.mZeroHigh = 0;
    new ((void*)&sLoadingWindowLayoutName) sead::SafeString("Cm_LoadIconT");
    __aeabi_atexit();
}

void initMainSystemBaseStatics()
{
    sMainSystemBaseTimeouts.mInfiniteLow = -1;
    sMainSystemBaseTimeouts.mInfiniteHigh = -1;
    sMainSystemBaseTimeouts.mZeroLow = 0;
    sMainSystemBaseTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames15) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C644) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C64C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C654) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initArrowPaneNames8()
{
    sArrowPaneNames8Timeouts.mInfiniteLow = -1;
    sArrowPaneNames8Timeouts.mInfiniteHigh = -1;
    sArrowPaneNames8Timeouts.mZeroLow = 0;
    sArrowPaneNames8Timeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames8) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C664) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C66C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C674) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initPauseWindowStatics()
{
    sPauseWindowTimeouts.mInfiniteLow = -1;
    sPauseWindowTimeouts.mInfiniteHigh = -1;
    sPauseWindowTimeouts.mZeroLow = 0;
    sPauseWindowTimeouts.mZeroHigh = 0;
    new ((void*)sPauseTArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C6C4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C6CC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C6D4) sead::SafeString("N_ArrowR_00");
    new ((void*)&sPauseWindowFileName) sead::SafeString("Gm_PauseT");
    new ((void*)&sPauseWindowCautionPaneName) sead::SafeString("T_Message_00");
    new ((void*)&sPauseWindowGameOverPaneName) sead::SafeString("T_GmOvr_00");
    new ((void*)sPauseTFirstButtonNames) sead::SafeString("L_Btn_01_T_GmOvr_00");
    new ((void*)data_0079C6E4) sead::SafeString("L_Btn_00_T_GmOvr_00");
    new ((void*)sPauseTSecondButtonNames) sead::SafeString("L_Btn_02_T_GmOvr_00");
    new ((void*)data_0079C6F4) sead::SafeString("L_Btn_03_T_GmOvr_00");
    __aeabi_atexit();
}

void initSRCResultStatics()
{
    sSRCResultTimeouts.mInfiniteLow = -1;
    sSRCResultTimeouts.mInfiniteHigh = -1;
    sSRCResultTimeouts.mZeroLow = 0;
    sSRCResultTimeouts.mZeroHigh = 0;
    new ((void*)sSRCResultTArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C724) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C72C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C734) sead::SafeString("N_ArrowR_00");
    new ((void*)&sSRCResultTName) sead::SafeString("Gm_SRCResultT");
    new ((void*)&sSRCResultTRewardPartName) sead::SafeString("L_RupeeNumS_00");
    new ((void*)&sSRCResultTRupeePartName) sead::SafeString("L_RupeeNumL_00");
    new ((void*)sSRCResultTAnimNames) sead::SafeString("In");
    new ((void*)data_0079C744) sead::SafeString("CountEnd");
    new ((void*)data_0079C74C) sead::SafeString("Out");
    new ((void*)data_0079C754) sead::SafeString("LinkColor");
    new ((void*)sSRCResultTLevelAnimNames) sead::SafeString("Lv1");
    new ((void*)data_0079C764) sead::SafeString("Lv2");
    new ((void*)data_0079C76C) sead::SafeString("Lv3");
    new ((void*)data_0079C774) sead::SafeString("Lv4");
    __aeabi_atexit();
}

void initGuideWindowStatics()
{
    sGuideWindowTimeouts.mInfiniteLow = -1;
    sGuideWindowTimeouts.mInfiniteHigh = -1;
    sGuideWindowTimeouts.mZeroLow = 0;
    sGuideWindowTimeouts.mZeroHigh = 0;
}

void initTimeouts_005EB458()
{
    sTimeouts_00714178.mInfiniteLow = -1;
    sTimeouts_00714178.mInfiniteHigh = -1;
    sTimeouts_00714178.mZeroLow = 0;
    sTimeouts_00714178.mZeroHigh = 0;
}

void initTimeouts_005EB484()
{
    sTimeouts_007143E0.mInfiniteLow = -1;
    sTimeouts_007143E0.mInfiniteHigh = -1;
    sTimeouts_007143E0.mZeroLow = 0;
    sTimeouts_007143E0.mZeroHigh = 0;
}

void initEmitterVolumeStatics()
{
    sEmitterVolumeTimeouts.mInfiniteLow = -1;
    sEmitterVolumeTimeouts.mInfiniteHigh = -1;
    sEmitterVolumeTimeouts.mZeroLow = 0;
    sEmitterVolumeTimeouts.mZeroHigh = 0;
}

void initEmitterTablesStatics()
{
    sEmitterTablesTimeouts.mInfiniteLow = -1;
    sEmitterTablesTimeouts.mInfiniteHigh = -1;
    sEmitterTablesTimeouts.mZeroLow = 0;
    sEmitterTablesTimeouts.mZeroHigh = 0;
}

void initUserInstanceELinkStatics()
{
    sUserInstanceELinkTimeouts.mInfiniteLow = -1;
    sUserInstanceELinkTimeouts.mInfiniteHigh = -1;
    sUserInstanceELinkTimeouts.mZeroLow = 0;
    sUserInstanceELinkTimeouts.mZeroHigh = 0;
}

void initUserResourceELinkStatics()
{
    sUserResourceELinkTimeouts.mInfiniteLow = -1;
    sUserResourceELinkTimeouts.mInfiniteHigh = -1;
    sUserResourceELinkTimeouts.mZeroLow = 0;
    sUserResourceELinkTimeouts.mZeroHigh = 0;
}

void initFsArchiveStatics()
{
    __aeabi_vec_ctor_nocookie_nodtor((void*)sArchiveEntries, (void*)&func_003C8E3C, 16, 32);
    sFsSession = 0;
    sArchiveHeapLock.mLock = 0;
    sArchiveHeapLock.initialize();
    sServerArchiveUnitHeap.mNode.mPrev = NULL;
    sServerArchiveUnitHeap.mNode.mNext = NULL;
    sServerArchiveUnitHeap.mParent = NULL;
    sServerArchiveUnitHeap.mChildren = NULL;
    sServerArchiveUnitHeap.mOptions = 0;
    data_0079CDF8 = NULL;
    data_0079CE04 = 0;
    data_0079CE08 = 0;
    data_0079CE0C = -1;
    (s32&)sServerArchiveUnitHeap = (s32)data_006EFCEC;
    sServerArchiveUnitHeap.initialize(16, (s32)data_007046C0, 0x100, 4, 0);
    ((nn::os::CriticalSection*)&data_0079CE04)->initialize();
    sFileStorageUnitHeap.mNode.mPrev = NULL;
    sFileStorageUnitHeap.mNode.mNext = NULL;
    sFileStorageUnitHeap.mParent = NULL;
    sFileStorageUnitHeap.mChildren = NULL;
    sFileStorageUnitHeap.mOptions = 0;
    data_0079CE34 = NULL;
    data_0079CE40 = 0;
    data_0079CE44 = 0;
    data_0079CE48 = -1;
    (s32&)sFileStorageUnitHeap = (s32)data_006EFCEC;
    sFileStorageUnitHeap.initialize(8, (s32)data_007047C0, 0x100, 4, 0);
    ((nn::os::CriticalSection*)&data_0079CE40)->initialize();
    sServerDirectoryUnitHeap.mNode.mPrev = NULL;
    sServerDirectoryUnitHeap.mNode.mNext = NULL;
    sServerDirectoryUnitHeap.mParent = NULL;
    sServerDirectoryUnitHeap.mChildren = NULL;
    sServerDirectoryUnitHeap.mOptions = 0;
    data_0079CE70 = NULL;
    data_0079CE7C = 0;
    data_0079CE80 = 0;
    data_0079CE84 = -1;
    (s32&)sServerDirectoryUnitHeap = (s32)data_006EFCEC;
    sServerDirectoryUnitHeap.initialize(8, (s32)data_007048C0, 128, 4, 0);
    ((nn::os::CriticalSection*)&data_0079CE7C)->initialize();
    __aeabi_atexit();
}

void initTimeouts_005EB718()
{
    sTimeouts_00725690.mInfiniteLow = -1;
    sTimeouts_00725690.mInfiniteHigh = -1;
    sTimeouts_00725690.mZeroLow = 0;
    sTimeouts_00725690.mZeroHigh = 0;
}

void initTypeInfo_005EB744()
{
    sTypeInfo_00716144 = 0;
}

void initTypeInfo_005EB758()
{
    sTypeInfo_0071614C = 0;
}

// An empty string of up to 512 characters that nothing uses.
void func_005EB76C()
{
    sTimeouts_00714F60.mInfiniteLow = -1;
    sTimeouts_00714F60.mInfiniteHigh = -1;
    sTimeouts_00714F60.mZeroLow = 0;
    sTimeouts_00714F60.mZeroHigh = 0;
    data_0079DD5C = (S_0079DD5C*)data_0079DD64;
    data_0079DD60 = 0x200;
    data_0079DD5C->unk1FF = 0;
    data_0079DD5C->unk0 = 0;
    data_0079DD58 = (s32)data_006F5C84;
    __aeabi_atexit();
}

void initAudio3DMgrStatics()
{
    sAudio3DMgrTimeouts.mInfiniteLow = -1;
    sAudio3DMgrTimeouts.mInfiniteHigh = -1;
    sAudio3DMgrTimeouts.mZeroLow = 0;
    sAudio3DMgrTimeouts.mZeroHigh = 0;
    new ((void*)&sAudio3DMgrName) sead::SafeString("Audio3DMgr");
    __aeabi_atexit();
}

void initAudioFxObjectStatics()
{
    sAudioFxObjectTimeouts.mInfiniteLow = -1;
    sAudioFxObjectTimeouts.mInfiniteHigh = -1;
    sAudioFxObjectTimeouts.mZeroLow = 0;
    sAudioFxObjectTimeouts.mZeroHigh = 0;
    new ((void*)&sAudioFxObjectName) sead::SafeString("AudioFxObject");
    __aeabi_atexit();
}

void initAudioFxSocketStatics()
{
    sAudioFxSocketTimeouts.mInfiniteLow = -1;
    sAudioFxSocketTimeouts.mInfiniteHigh = -1;
    sAudioFxSocketTimeouts.mZeroLow = 0;
    sAudioFxSocketTimeouts.mZeroHigh = 0;
    new ((void*)&sAudioFxSocketName) sead::SafeString("AudioFxSocket");
    new ((void*)sAuxBusNames) sead::SafeString("AuxBus_A");
    new ((void*)data_0079D788) sead::SafeString("AuxBus_B");
    __aeabi_atexit();
}

void initTimeouts_005EB970()
{
    sTimeouts_007258C8.mInfiniteLow = -1;
    sTimeouts_007258C8.mInfiniteHigh = -1;
    sTimeouts_007258C8.mZeroLow = 0;
    sTimeouts_007258C8.mZeroHigh = 0;
}

void initTimeouts_005EB99C()
{
    sTimeouts_00714FE8.mInfiniteLow = -1;
    sTimeouts_00714FE8.mInfiniteHigh = -1;
    sTimeouts_00714FE8.mZeroLow = 0;
    sTimeouts_00714FE8.mZeroHigh = 0;
}

void initControllerMgrStatics()
{
    sControllerMgrTimeouts.mInfiniteLow = -1;
    sControllerMgrTimeouts.mInfiniteHigh = -1;
    sControllerMgrTimeouts.mZeroLow = 0;
    sControllerMgrTimeouts.mZeroHigh = 0;
}

void initFileDeviceMgrStatics()
{
    sFileDeviceMgrTimeouts.mInfiniteLow = -1;
    sFileDeviceMgrTimeouts.mInfiniteHigh = -1;
    sFileDeviceMgrTimeouts.mZeroLow = 0;
    sFileDeviceMgrTimeouts.mZeroHigh = 0;
}

void initTimeouts_005EBA20()
{
    sTimeouts_00715038.mInfiniteLow = -1;
    sTimeouts_00715038.mInfiniteHigh = -1;
    sTimeouts_00715038.mZeroLow = 0;
    sTimeouts_00715038.mZeroHigh = 0;
}

void initTimeouts_005EBA4C()
{
    sTimeouts_00715290.mInfiniteLow = -1;
    sTimeouts_00715290.mInfiniteHigh = -1;
    sTimeouts_00715290.mZeroLow = 0;
    sTimeouts_00715290.mZeroHigh = 0;
}

void initTimeouts_005EBA78()
{
    sTimeouts_00716628.mInfiniteLow = -1;
    sTimeouts_00716628.mInfiniteHigh = -1;
    sTimeouts_00716628.mZeroLow = 0;
    sTimeouts_00716628.mZeroHigh = 0;
}

void initTimeouts_005EBAA4()
{
    sTimeouts_00716678.mInfiniteLow = -1;
    sTimeouts_00716678.mInfiniteHigh = -1;
    sTimeouts_00716678.mZeroLow = 0;
    sTimeouts_00716678.mZeroHigh = 0;
}

void initTimeouts_005EBAD0()
{
    sTimeouts_007152B0.mInfiniteLow = -1;
    sTimeouts_007152B0.mInfiniteHigh = -1;
    sTimeouts_007152B0.mZeroLow = 0;
    sTimeouts_007152B0.mZeroHigh = 0;
}

void initUserInstanceSLinkStatics()
{
    sUserInstanceSLinkTimeouts.mInfiniteLow = -1;
    sUserInstanceSLinkTimeouts.mInfiniteHigh = -1;
    sUserInstanceSLinkTimeouts.mZeroLow = 0;
    sUserInstanceSLinkTimeouts.mZeroHigh = 0;
}

void initUserResourceSLinkStatics()
{
    sUserResourceSLinkTimeouts.mInfiniteLow = -1;
    sUserResourceSLinkTimeouts.mInfiniteHigh = -1;
    sUserResourceSLinkTimeouts.mZeroLow = 0;
    sUserResourceSLinkTimeouts.mZeroHigh = 0;
}

void initMasterSettingsStatics()
{
    sMasterSettings.mIsInitialized = false;
    sMasterSettings.mLock.mLock = 0;
    sMasterSettings.mLock.mOwner = 0;
    sMasterSettings.mLock.mLockCount = -1;
    __aeabi_atexit();
}

void initSequenceSoundStatics()
{
    sSequenceSoundTypeInfo = (void*)&sBasicSoundTypeInfo;
}

void initSoundThreadStatics()
{
    sSoundThreadTimeouts.mInfiniteLow = -1;
    sSoundThreadTimeouts.mInfiniteHigh = -1;
    sSoundThreadTimeouts.mZeroLow = 0;
    sSoundThreadTimeouts.mZeroHigh = 0;
}

void initAdshrCurveStatics()
{
    sDefaultAdshrCurve.mAttack = 0x7F;
    sDefaultAdshrCurve.mDecay = 0x7F;
    sDefaultAdshrCurve.mSustain = 0x7F;
    sDefaultAdshrCurve.mHold = 0x7F;
    sDefaultAdshrCurve.mRelease = 0x7F;
}

void initPlayerCameraStatics()
{
    sPlayerCameraTimeouts.mInfiniteLow = -1;
    sPlayerCameraTimeouts.mInfiniteHigh = -1;
    sPlayerCameraTimeouts.mZeroLow = 0;
    sPlayerCameraTimeouts.mZeroHigh = 0;
    data_007089E0 = 0x38E38E38;
    sModeCutAngle = 0;
    sAtHeightRate = 0.02532059f;
    sMaxWallStartAngle = 0x55555555;
    sMaxWallAngleX = 0x271C71C7;
    sMaxFieldWallAngleX = 0x2E38E38E;
    sWallAngleXStep = 0xAAAAAAA;
    sWallAngleXSpeed = degToAngle(2.5f);
    sFissureAngleX = 0xE38E38E;
    data_007306CC = 0.0f;
    data_007306D0 = 0.0f;
    data_007306D4 = 1.0f;
    data_007306D8 = 1.0f;
    sVsGanonViews[0].mAngleX = degToAngle(-20.0f);
    sVsGanonViews[0].mTurnSpeed = degToAngle(0.9f);
    sVsGanonViews[0].mMaxAngle = degToAngle(75.0f);
}
