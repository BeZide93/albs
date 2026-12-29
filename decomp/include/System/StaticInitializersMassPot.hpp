#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;
class NpcAnimEntry;
class NpcParam;
namespace nn { namespace applet { class SleepAcceptedCallback; } }
namespace nn { namespace fnd { class IntrusiveLinkedListNode; } }
namespace nn { namespace os { class CriticalSection; } }
namespace nn { namespace os { class Thread; } }

void initTimeouts_00598E08(); // 00598E08
void initTimeouts_00598E34(); // 00598E34
void initMassPotStatics(); // 00598E60
void initMojRaftStatics(); // 00599018
void initMojTombStatics(); // 005991C0
void initMojWindStatics(); // 005993FC
void initNpcBardStatics(); // 005995EC
void initNpcStandardStatics(); // 00599968
void initNpcInpaStatics(); // 00599B04
void initObjRockStatics(); // 00599D44
void initSaveMgrStatics(); // 0059A0CC
void initCecHeapStatics(); // 0059A17C
void initCecSessionStatics(); // 0059A200
void initCfgEulaLockStatics(); // 0059A214
void initTimeouts_0059A24C(); // 0059A24C
void initDspStatics(); // 0059A278
void initErrStatics(); // 0059A2D4
void initTimeouts_0059A33C(); // 0059A33C
void initHidStatics(); // 0059A368
void initTimeouts_0059A3E8(); // 0059A3E8
void initSndWakeUpEventStatics(); // 0059A414
void initSrvStatics(); // 0059A43C
void initActorMgrStatics(); // 0059A4F0
void initTimeouts_0059A51C(); // 0059A51C
void initShadowLinkMgrStatics(); // 0059A548
void initEffectMgrStatics(); // 0059A5F8
void initEnemyBeeStatics(); // 0059A734
void initEnemyMgrStatics(); // 0059AC40
void initEnemyPoeStatics(); // 0059AC6C
void initEventMgrStatics(); // 0059B17C
void initTimeouts_0059B1A8(); // 0059B1A8
void initMapBlockStatics(); // 0059B1D4
void initMapFieldStatics(); // 0059B2A8
void initMapFixedStatics(); // 0059B37C
void initMapFloatStatics(); // 0059B44C
void initMassFireStatics(); // 0059B66C
void initMassRockStatics(); // 0059B738
void initMassTreeStatics(); // 0059B9F8
void initMojCloudStatics(); // 0059BF70
void initMojDiaryStatics(); // 0059C094
void initNpcHildaStatics(); // 0059C230
void initNpcHinoxStatics(); // 0059C528
void initNpcMapleStatics(); // 0059C840
void initNpcThiefStatics(); // 0059CB8C
void initNpcZeldaStatics(); // 0059CE54
void initObjAppleStatics(); // 0059D488

extern s32 cActorId_MojCloud;
extern s32 cActorId_MojDiary;
extern s32 cActorId_MassFire;
extern s32 cActorId_MassTree;
extern s32 cActorId_MassTreeD;
extern s32 cActorId_MassTreeSmall;
extern s32 cActorId_MassTreeStump;
extern s32 cActorId_MassTreeStumpD;
extern s32 cActorId_MassTreeLightYellow;
extern s32 cActorId_MassTreeDarkYellow;
extern s32 cActorId_MassTreeDarkRed;
extern s32 cActorId_NpcZeldaDemo;
extern s32 cActorId_NpcThief;
extern s32 cActorId_NpcInpa;
extern s32 cActorId_NpcMaple;
extern s32 cActorId_NpcHinox;
extern s32 cActorId_EnemyGraveyardPoe;
extern s32 cActorId_EnemyHyu;
extern s32 data_006A6D0C;
extern s32 sEnemyBeeCircleTurnMin;
extern s32 sEnemyBeeCircleTurnMax;
extern s32 sEnemyBeeSwarmTurnSpeed;
extern s32 sEnemyBeeCircleStartAngle;
extern s32 sEnemyBeeTurnSpeed;
extern s32 sEnemyBeeFirePillarTurnSpeed;
extern sead::SafeString sEnemyBeeMaterialAnimNames[1];
extern s32 sEnemyPoeTurnSpeed;
extern s32 sEnemyPoeEyeAngleMax;
extern s32 sEnemyPoeEyeTurnSpeed;
extern sead::SafeString sMojCloudMaterialAnimNames[1];
extern sead::SafeString sMojCloudAnimNames[1];
extern s32 sMassPotShakeAngle;
extern s32 sMassPotShakeDirectionSpeed;
extern s32 sMassPotShakeSpeed;
extern s32 sMassRockShakeAngle;
extern s32 sMassRockShakeDirectionSpeed;
extern s32 sMassRockShakeSpeed;
extern sead::SafeString sNpcHildaSubModelJointName;
extern NpcAnimEntry sNpcHildaAnimTable[6];
extern NpcAnimEntry sNpcHildaSubModelAnimTable[6];
extern sead::SafeString sNpcHinoxMaterialAnimNames[1];
extern NpcAnimEntry sNpcHinoxAnimTable[11];
extern s32 sNpcZeldaSlowLookTurnMax;
extern s32 sNpcZeldaSlowLookTurnMin;
extern s32 sNpcZeldaDemoCameraStartAngleX;
extern s32 sNpcZeldaDemoCameraStartAngleY;
extern s32 sNpcZeldaDemoCameraEndAngleX;
extern s32 sNpcZeldaDemoCameraEndAngleY;
extern s32 sNpcZeldaTriForceCameraAngleX;
extern s32 sNpcZeldaTriForceCameraAngleY;
extern s32 sNpcZeldaFlashCameraAngleX;
extern s32 sNpcZeldaFlashCameraAngleY;
extern s32 sNpcZeldaBowCameraAngleX;
extern s32 sNpcZeldaBowCameraAngleY;
extern s32 sNpcZeldaPictureCameraAngleX;
extern s32 sNpcZeldaPictureCameraAngleY;
extern NpcAnimEntry sNpcZeldaAnimTable[14];
extern NpcAnimEntry sNpcZeldaDemoAnimTable[7];
extern s32 sErrSession;
extern s32 sDspServiceHandle;
extern s32 sNotificationSemaphore;
extern nn::fnd::IntrusiveLinkedListNode* sNotificationHandlers;
extern nn::os::Thread sNotificationThread;
extern sead::SafeString sArrowPaneNames2[4];
extern sead::SafeString sEffectOptionNames[10];
extern EnemyParam sEnemyBeeParam;
extern sead::SafeString sEnemyPoeArrowPaneNames[4];
extern sead::SafeString sEnemyPoeAnimNames[5];
extern EnemyParam sEnemyPoeParam;
extern sead::SafeString sMojDiaryArrowPaneNames[4];
extern sead::SafeString sMojDiaryAnimNames[2];
extern sead::SafeString sNpcHildaArrowPaneNames[4];
extern NpcParam sNpcHildaParam;
extern sead::SafeString sNpcHinoxArrowPaneNames[4];
extern NpcParam sNpcHinoxParam;
extern sead::SafeString sNpcMapleArrowPaneNames[4];
extern sead::SafeString sNpcThiefArrowPaneNames[4];
extern sead::SafeString sNpcZeldaArrowPaneNames[4];
extern NpcParam sNpcZeldaParam;
extern NpcParam sNpcZeldaDemoParam;
extern sead::Vector3f sNpcZeldaDemoCameraStartOffset;
extern sead::Vector3f sNpcZeldaDemoCameraEndOffset;
extern sead::Vector3f sNpcZeldaTriForceCameraOffset;
extern sead::Vector3f sNpcZeldaBowStartOffset;
extern sead::Vector3f sNpcZeldaBowEndOffset;
extern sead::Vector3f sNpcZeldaFlashCameraOffset;
extern sead::Vector3f sNpcZeldaBowCameraOffset;
extern sead::Vector3f sNpcZeldaPictureCameraOffset;
extern sead::SafeString sObjAppleItemNames[32];
extern nn::os::CriticalSection sCfgEulaLock;
extern nn::os::CriticalSection sErrLock;
extern nn::applet::SleepAcceptedCallback sDspSleepAcceptedCallback;
extern nn::os::CriticalSection sSrvLock;
extern nn::os::CriticalSection sSrvHandlerLock;
