#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerActionInfo;
namespace nn { namespace hid { class Direction; } }
namespace nn { namespace os { class Thread; } }
namespace nn { namespace os { class Tick; } }
namespace nw { namespace snd { class Sound3DEngine; } }
namespace nw { namespace snd { namespace internal { class BiquadFilterBpf1024; } } }
namespace nw { namespace snd { namespace internal { class BiquadFilterBpf2048; } } }
namespace nw { namespace snd { namespace internal { class BiquadFilterBpf512; } } }
namespace nw { namespace snd { namespace internal { class BiquadFilterHpf; } } }
namespace nw { namespace snd { namespace internal { class BiquadFilterLpf; } } }

void initMessageProjectStatics(); // 005EDEC4
void initTimeouts_005EDEF0(); // 005EDEF0
void initSound3DManagerStatics(); // 005EDF1C
void initActorHeapStatics(); // 005EDF44
void initRotationTrackerStatics(); // 005EDF70
void initActorTalkerStatics(); // 005EDF9C
void initAreaEventTalkTutorialStatics(); // 005EDFC8
void initPlayerCameraOffsetStatics(); // 005EE298
void initTimeouts_005EE2E8(); // 005EE2E8
void initTimeouts_005EE314(); // 005EE314
void initMassBlockColorWidthStatics(); // 005EE340
void initMojColiseumAudienceStatics(); // 005EE4D4
void initObjBlackShueyesBallStatics(); // 005EE5B4
void initObjEventStoneBeautyStatics(); // 005EE6B8
void initStaffrollPictureStatics(); // 005EE7D4
void initPlayerPathCheckStatics(); // 005EE888
void initPlayerActionInfoStatics(); // 005EE8B4
void initPlayerBellStatics(); // 005EEBB8
void initPlayerStateHookShotStatics(); // 005EEBE4
void initPlayerStatePushPullStatics(); // 005EEC10
void initTimeouts_005EEC3C(); // 005EEC3C
void initTimeouts_005EEC68(); // 005EEC68
void initTagCameraFocusEnemyStatics(); // 005EEC94
void initTagCaveBombEntranceStatics(); // 005EED74
void initTagHolocaustCheckerStatics(); // 005EEE54
void initTagOverwriteRestartStatics(); // 005EEFE8
void initTaskCircleWipeStatics(); // 005EF0C8
void initTaskFileFormatCheckStatics(); // 005EF0F4
void initTimeouts_005EF120(); // 005EF120
void initKinStaCounterStatics(); // 005EF14C
void initArrowPaneNames35(); // 005EF29C
void initPinStickedStatics(); // 005EF34C
void initSRCSignBoardStatics(); // 005EF438
void initFileSelectTStatics(); // 005EF5EC
void initGetWindowStatics(); // 005EF844
void initItemShortCutStatics(); // 005EF8F4
void initWipeStatics(); // 005EF9A4
void initTimeouts_005EFA00(); // 005EFA00
void initTimeouts_005EFA2C(); // 005EFA2C
void initTimeouts_005EFA58(); // 005EFA58
void initAppletNotificationStatics(); // 005EFA84
void initTimeouts_005EFB30(); // 005EFB30
void initTextWriterBaseStatics(); // 005EFB5C
void initTimeouts_005EFC00(); // 005EFC00
void initGyroscopeReaderStatics(); // 005EFC2C
void initTimeouts_005EFD8C(); // 005EFD8C
void initAudio3DActorStatics(); // 005EFDB8
void initAudioFxParamStatics(); // 005EFDE4
void initTimeouts_005EFF48(); // 005EFF48
void initDebugFontMgrStatics(); // 005EFF74
void initTimeouts_005EFFA0(); // 005EFFA0
void initTimeouts_005EFFCC(); // 005EFFCC
void initTimeouts_005EFFF8(); // 005EFFF8
void initTimeouts_005F0024(); // 005F0024
void initTimeouts_005F0050(); // 005F0050
void initTimeouts_005F007C(); // 005F007C
void initHardwareManagerStatics(); // 005F00A8
void initPickupItemStatics(); // 005F01A4
void initReactionReleaseStatics(); // 005F0590
void initAreaFixedAngleCameraStatics(); // 005F05BC

extern s32 cActorId_MassBlockColorWidthRed;
extern s32 cActorId_MassBlockColorWidthBlue;
extern s32 cActorId_ObjEventStoneBeauty;
extern s32 cActorId_TagCameraFocusEnemy;
extern s32 cActorId_TagOverwriteRestart;
extern s32 cActorId_MojColiseumAudience;
extern s32 cActorId_AreaEventTalkTutorial;
extern s32 cActorId_AreaEventTalkMSGetAfter;
extern s32 cActorId_AreaEventTalkCollectSandRod;
extern s32 cActorId_ObjBlackShueyesBall;
extern s32 cActorId_TagHolocaustOnEventChecker;
extern s32 cActorId_TagCaveBombEntrance;
extern f32 sOffsetRate;
extern f32 sWallOffsetRate;
extern f32 sOffsetRateChange;
extern s32 sBlackShueyesBallTurnStep;
extern s32 sBlackShueyesBallTurnStepShot;
extern f32 sStaffrollPictureFovy;
extern PlayerActionInfo sActionInfos[28];
extern sead::SafeString sKinStaCounterPaneName;
extern sead::SafeString sPinStickedLayoutName;
extern sead::SafeString sSRCSignBoardTLayoutName;
extern sead::SafeString sWipeLayoutName;
extern nn::os::Thread sAppletNotificationThread;
extern nw::snd::internal::BiquadFilterLpf sBiquadFilterLpf;
extern nw::snd::internal::BiquadFilterHpf sBiquadFilterHpf;
extern nw::snd::internal::BiquadFilterBpf512 sBiquadFilterBpf512;
extern nw::snd::internal::BiquadFilterBpf1024 sBiquadFilterBpf1024;
extern nw::snd::internal::BiquadFilterBpf2048 sBiquadFilterBpf2048;
extern nn::os::Tick sGyroscopeStartTick;
extern s32 data_00722A6C;
extern sead::SafeString sItemNames17[32];
extern sead::SafeString sArrowPaneNames29[4];
extern sead::Vector3f sItemStopVelocity;
extern sead::SafeString sAreaEventTalkTutorialArrowPaneNames[4];
extern sead::Vector3f sStaffrollPictureLightPosition;
extern sead::Vector3f sStaffrollPictureCameraAt;
extern sead::Vector3f sStaffrollPictureCameraPosition;
extern sead::Vector3f sStaffrollPicturePosition;
extern sead::SafeString* data_0078EF04;
extern f32 data_0078EF08;
extern sead::Vector3f sStaffrollStencilScale;
extern sead::Vector3f* data_0078EF10;
extern sead::Vector3f* data_0078EF14;
extern sead::SafeString sArrowPaneNames52[4];
extern sead::SafeString sArrowPaneNames35[4];
extern sead::SafeString sSRCSignBoardTAnimNames[8];
extern sead::SafeString sSRCSignBoardTLevelAnimNames[4];
extern sead::SafeString sArrowPaneNames23[4];
extern sead::SafeString sArrowPaneNames5[4];
extern nw::snd::Sound3DEngine sDefaultSound3DEngine;
extern s32 sAppletEvents[3];
extern sead::Vector3f sGyroscopeZeroVector;
extern nn::hid::Direction sGyroscopeIdentityDirection;
