#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CameraFollowParam;
class NpcParam;
namespace nn { namespace fnd { class UnitHeap; } }
namespace nn { namespace fs { class ServerArchive; } }
namespace nn { namespace fs { class ServerDirectory; } }
namespace nn { namespace fs { class ServerFile; } }
namespace nw { namespace snd { namespace internal { class AdshrCurve; } } }

void initNpcTreasureHunterStatics(); // 005E9E04
void initObjDropRentalItemStatics(); // 005EA2B8
void initObjFlatLightArrowStatics(); // 005EA3FC
void initObjMoriblinShieldStatics(); // 005EA4D8
void initObjSalamanderFireStatics(); // 005EA5F0
void initObjStopGoroNeedleStatics(); // 005EA6D0
void initFollowParamStatics(); // 005EA7DC
void func_005EA838(); // 005EA838
void initArrowPaneNames28(); // 005EA89C
void initTimeouts_005EA94C(); // 005EA94C
void initPlayerStateHammerStatics(); // 005EA978
void initPlayerStateIceRodStatics(); // 005EA9A4
void initPlayerStateMoveStatics(); // 005EA9D0
void initPlayerStateShieldStatics(); // 005EAAA0
void initGameCoinThreadStatics(); // 005EAACC
void initTagCameraAdjusterStatics(); // 005EAAF8
void initBootLoadFaderStatics(); // 005EABD8
void initTimeouts_005EAC04(); // 005EAC04
void initTimeouts_005EAC30(); // 005EAC30
void initTimeouts_005EAC5C(); // 005EAC5C
void initDungeonMapIconStatics(); // 005EAC88
void initWarpBalloonStatics(); // 005EACEC
void initScreenBStatics(); // 005EAD8C
void initDungeonNameStatics(); // 005EADB8
void initLoadingWindowStatics(); // 005EAE58
void initMainSystemBaseStatics(); // 005EAEBC
void initArrowPaneNames8(); // 005EAF6C
void initPauseWindowStatics(); // 005EB01C
void initSRCResultStatics(); // 005EB218
void initGuideWindowStatics(); // 005EB42C
void initTimeouts_005EB458(); // 005EB458
void initTimeouts_005EB484(); // 005EB484
void initEmitterVolumeStatics(); // 005EB4B0
void initEmitterTablesStatics(); // 005EB4DC
void initUserInstanceELinkStatics(); // 005EB508
void initUserResourceELinkStatics(); // 005EB534
void initFsArchiveStatics(); // 005EB560
void initTimeouts_005EB718(); // 005EB718
void initTypeInfo_005EB744(); // 005EB744
void initTypeInfo_005EB758(); // 005EB758
void func_005EB76C(); // 005EB76C
void initAudio3DMgrStatics(); // 005EB7F4
void initAudioFxObjectStatics(); // 005EB854
void initAudioFxSocketStatics(); // 005EB8B8
void initTimeouts_005EB970(); // 005EB970
void initTimeouts_005EB99C(); // 005EB99C
void initControllerMgrStatics(); // 005EB9C8
void initFileDeviceMgrStatics(); // 005EB9F4
void initTimeouts_005EBA20(); // 005EBA20
void initTimeouts_005EBA4C(); // 005EBA4C
void initTimeouts_005EBA78(); // 005EBA78
void initTimeouts_005EBAA4(); // 005EBAA4
void initTimeouts_005EBAD0(); // 005EBAD0
void initUserInstanceSLinkStatics(); // 005EBAFC
void initUserResourceSLinkStatics(); // 005EBB28
void initMasterSettingsStatics(); // 005EBB54
void initSequenceSoundStatics(); // 005EBB8C
void initSoundThreadStatics(); // 005EBBA4
void initAdshrCurveStatics(); // 005EBBD0
void initPlayerCameraStatics(); // 005EBBFC

extern s32 cActorId_ObjStopGoroNeedle;
extern s32 cActorId_ObjMoriblinShield;
extern s32 cActorId_TagCameraAdjuster;
extern s32 sModeCutAngle;
extern f32 sAtHeightRate;
extern s32 sMaxWallStartAngle;
extern s32 sWallAngleXSpeed;
extern s32 sObjDropRentalItemTiltAngle;
extern s32 sObjDropRentalItemSecondAngleX;
extern s32 sObjDropRentalItemSecondAngleY;
extern s32 sObjDropRentalItemSecondAngleZ;
extern s32 sMoriblinShieldDropAngle;
extern s32 sMoriblinShieldHookDropAngle;
extern CameraFollowParam sFollowParams[9];
extern sead::SafeString sDungeonNameLayoutName;
extern sead::SafeString sDungeonNamePaneName;
extern sead::SafeString sLoadingWindowLayoutName;
extern sead::SafeString sPauseWindowCautionPaneName;
extern sead::SafeString sSRCResultTName;
extern sead::SafeString sSRCResultTRewardPartName;
extern sead::SafeString sSRCResultTRupeePartName;
extern nw::snd::internal::AdshrCurve sDefaultAdshrCurve;
extern NpcParam sNpcTreasureHunterLightParam;
extern NpcParam sNpcTreasureHunterDarkParam;
extern NpcParam sNpcTreasureHunterGraveParam;
extern sead::Vector3f sObjDropRentalItemSecondOffset;
extern sead::SafeString sArrowPaneNames28[4];
extern sead::SafeString sArrowPaneNames16[4];
extern sead::SafeString sArrowPaneNames15[4];
extern sead::SafeString sArrowPaneNames8[4];
extern sead::SafeString sSRCResultTLevelAnimNames[4];
extern nn::fnd::UnitHeap sServerArchiveUnitHeap;
extern nn::fs::ServerArchive* data_0079CDF8;
extern s32 data_0079CE04;
extern nn::fs::ServerFile* data_0079CE34;
extern s32 data_0079CE40;
extern nn::fnd::UnitHeap sServerDirectoryUnitHeap;
extern nn::fs::ServerDirectory* data_0079CE70;
extern s32 data_0079CE7C;
extern sead::SafeString sAuxBusNames[2];
