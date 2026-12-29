#include "Scene/TaskMainGame.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks2.hpp"
#include "Actor/ActorCircleMgrDisposer.hpp"
#include "Actor/ActorMgrDisposerTypes.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorModelNum.hpp"
#include "Actor/ActorParam.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorShapeTableGet.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaChangeClip.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/EnemyMgr.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcCrossOldMan.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrCameraInfo.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerObjectMgrDisposer.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/ReactionGroupNames.hpp"
#include "Actor/ReactionNames.hpp"
#include "Actor/ShadowLinkRoom.hpp"
#include "Camera/CameraLimitAreaMgrCreateArea.hpp"
#include "Camera/CameraLimitAreaMgrDisposer.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraMgrDisposer.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/SceneCameraParam.hpp"
#include "Camera/SceneCameraParamMgrDisposer.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/CollisionMgrDisposer.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionModelTransform.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/SweepQuery.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Collision/WallTracerWork.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoLightFade.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoModel.hpp"
#include "Cutscene/DemoPainting.hpp"
#include "Cutscene/DemoStartFadeCommand.hpp"
#include "Effect/SystemELink.hpp"
#include "Event/Event.hpp"
#include "Event/EventMgrDisposerTypes.hpp"
#include "Event/EventReceiver.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Field/Course.hpp"
#include "Field/FieldAreaInfo2.hpp"
#include "Field/MapMgrDisposer.hpp"
#include "Field/MapRooms.hpp"
#include "Field/StageInfo.hpp"
#include "Field/StrTreeMap.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/MaterialAnim.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/MosaicCaptureFrames.hpp"
#include "Gfx/PerspectiveProjectionParts.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/RenderLightSet.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Gfx/TaskRender.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/FrameHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/UnitHeap.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Hud/MainGameScene.hpp"
#include "Hud/MiniGameText.hpp"
#include "Hud/RupeeCounter.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/SharedWindowSlot.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Layout/Wipe.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/CmdlistParameter.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/CompareText.hpp"
#include "Library/Crc32.hpp"
#include "Library/EffectEmitterSetFind.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/NngxMemoryFill.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Crc.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/BottomScreen.hpp"
#include "Menu/CtpkFile.hpp"
#include "Menu/DigitalTimer.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/GameOver.hpp"
#include "Menu/GuideWindow.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/MenuMgrDisposer.hpp"
#include "Menu/MenuMgrPinRecord.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/PauseWindow.hpp"
#include "Menu/RentalShopTutorial.hpp"
#include "Menu/SRCRecordListWindow.hpp"
#include "Menu/SRCSettingBottom.hpp"
#include "Menu/SRCSettingTop.hpp"
#include "Menu/SRCShadowLinkInfo.hpp"
#include "Menu/SRCSignBoard.hpp"
#include "Menu/ScreenB.hpp"
#include "Menu/SelectFrame.hpp"
#include "Menu/SelectPowerUp.hpp"
#include "Menu/SellKimo.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Menu/ShopTutorial.hpp"
#include "Message/MessageFlowMgr.hpp"
#include "Message/MessageWindow.hpp"
#include "Message/SpeakerKind.hpp"
#include "Minigame/GiriGiriEnd.hpp"
#include "Minigame/MiniGameCheckDelegate.hpp"
#include "Minigame/MiniGameEnd.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Minigame/MiniGameMgrDisposer.hpp"
#include "Minigame/ShadowLinkBattle.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Net/CrossIcons.hpp"
#include "Net/CrossMgr.hpp"
#include "Net/CrossOwnState.hpp"
#include "Net/CrossThread.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Net/ShadowLinkMgrDisposer.hpp"
#include "Net/ShadowLinkPacket.hpp"
#include "Net/ShadowLinkPractice.hpp"
#include "Net/ShadowLinkRegisterState.hpp"
#include "Net/ShadowLinkSaveData.hpp"
#include "Raw.hpp"
#include "Resource/ActorGeneralParam.hpp"
#include "Resource/ArchiveResource.hpp"
#include "Resource/BackgroundLoadRequest.hpp"
#include "Resource/BackgroundLoadState.hpp"
#include "Resource/BackgroundLoadThread.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "Resource/KclResourceFactory.hpp"
#include "Resource/ModelResource.hpp"
#include "Resource/ResourceMgr.hpp"
#include "Resource/ResourceMgrFactory.hpp"
#include "Resource/SharcArchiveRes.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Save/SaveState.hpp"
#include "Scene/ActorCircle.hpp"
#include "Scene/AreaSceneEnv.hpp"
#include "Scene/FaderBase.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/LoadingFader.hpp"
#include "Scene/SceneEnv.hpp"
#include "Scene/SceneEnvScope.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/SharedWindowTable.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StageMgrDisposer.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskCourse.hpp"
#include "Scene/TaskCreators.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskScene.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/BgmMgrTalkRestore.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/ResourceBuffer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundMgrDarkWorldIntro.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "Sound/StageSoundKind.hpp"
#include "Sound/SystemSLink.hpp"
#include "System/AppFramework.hpp"
#include "System/BitFlag32.hpp"
#include "System/Byaml.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/GameFrameworkCtr.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/SleepState.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticArrays9.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskMgr.hpp"
#include "System/TreeMapNodeColor.hpp"
#include "Types.hpp"

void func_0010BDF0();
void func_002E2EDC();
void func_0068A694();
void func_0068B430();
void func_0068C510();
extern u16 sBoxCornerIndices[36];
extern f32 data_006947EC;
extern f32 data_006947F0;
extern s32 data_006947F4;
extern s32 data_006947F8;
extern ShadowLinkEntry sMadeUpEntries[20];
extern s32 sDemoStateFunctions[4];
extern s32 data_0069E980;
extern s32 data_0069E984;
extern s32 data_0069E988;
extern s32 data_0069E98C;
extern s32 data_0069E990;
extern s32 data_0069E994;
extern s32 data_0069E998;
extern s32 data_0069E99C;
extern s32 data_0069E9A0;
extern s32 data_0069E9A4;
extern s32 data_0069E9A8;
extern s32 data_0069E9AC;
extern s32 data_0069E9B0;
extern s32 data_0069E9B4;
extern s32 data_0069E9B8;
extern s32 data_0069E9BC;
extern s32 data_0069E9C0;
extern s32 data_0069E9C4;
extern s32 data_0069E9C8;
extern s32 data_0069E9CC;
extern s32 data_0069E9D0;
extern s32 data_0069E9D4;
extern s32 data_0069E9D8;
extern s32 data_0069E9DC;
extern s32 data_0069E9E0;
extern s32 data_0069E9E4;
extern s32 data_0069E9E8;
extern s32 data_0069E9EC;
extern s32 data_0069E9F0;
extern s32 data_0069E9F4;
extern s32 data_0069E9F8;
extern s32 data_0069E9FC;
extern s32 data_0069EA00;
extern s32 data_0069EA04;
extern s32 data_0069EA08;
extern s32 data_0069EA0C;
extern s32 data_0069EA10;
extern s32 data_0069EA14;
extern s32 data_0069EA18;
extern s32 data_0069EA1C;
extern s32 data_0069EA20;
extern s32 data_0069EA24;
extern s32 data_0069EA28;
extern s32 data_0069EA2C;
extern s32 data_0069EA30;
extern s32 data_0069EA34;
extern s32 data_0069EA38;
extern s32 data_0069EA3C;
extern f32 data_006A6978;
extern f32 data_006A697C;
extern f32 data_006A6980;
extern f32 data_006A6984;
extern s32 data_006A6988;
extern s32 data_006A698C;
extern s32 data_006A6990;
extern f32 data_006A6994;
extern f32 data_006A6998;
extern f32 data_006A699C;
extern s32 data_006A69A0;
extern s32 data_006A69A4;
extern s32 data_006A69A8;
extern s32 data_006A69AC;
extern u8 data_006A69B0[];
extern s32 data_006A69B4;
extern u8 data_006E9130[];
extern u8 data_006EBEE0[];
extern u8 data_006EF61C[];
extern u8 data_006EF68C[];
extern u8 data_006EF7CC[];
extern u8 data_006EF828[];
extern u8 data_006F4F70[];
extern u8 data_006F54BC[];
extern u8 data_006F7B90[];
extern u8 data_006F7B9C[];
extern u8 data_006F7FF0[];
extern u8 data_006F8010[];
extern u8 data_006F8050[];
extern u8 data_006F8060[];
extern u8 data_006F8080[];
extern u8 data_006F80B8[];
extern u8 data_006F80C8[];
extern u8 data_006F80E8[];
extern u8 data_006F80F8[];
extern u8 data_006F8174[];
extern u8 data_006F8184[];
extern SceneCameraParam sDefaultCameraParam;
extern s32 data_00709DC8;
extern const char* sGiriGiriBgmName;
extern const char* sRaceBgmName;
extern const char* sBgmCrossBattleName;
extern const char* sBgmBossClearName;
extern f32 sPlaneCorners[18];
extern FieldAreaInfo* sFieldAreaGrid[64];

void ShadowLinkMenu::exitStage()
{
    SRCSettingTop* settingTop = mSettingTop;
    unk13 = 0;
    if (settingTop) settingTop->leave();
    SRCSettingBottom* settingBottom = mSettingBottom;
    if (settingBottom) settingBottom->leave();
    SRCSignBoard* signBoard = mSignBoard;
    if (signBoard) signBoard->leave();
    SRCRecordListWindow* recordList = mRecordList;
    if (recordList) recordList->leave();
    SRCShadowLinkInfo* shadowLinkInfo = mShadowLinkInfo;
    if (shadowLinkInfo) shadowLinkInfo->leave();
    sLayoutMgr->skipCaptureOut(false);
    mSettingTop = NULL;
    mSettingBottom = NULL;
    mSignBoard = NULL;
    mShadowLinkInfo = NULL;
    mRecordList = NULL;
    mNeedsSetting = false;
    mNeedsSignBoard = false;
    mNeedsShadowLinkInfo = false;
}

void CrossMgr::requestLoad()
{
    CrossThread* thread = mThread;
    if (thread) {
        s32 state = thread->mState;
        if (state != 3 && state != 4 && state != 0) return;
    }
    if (mOwnPacket.mState != cCrossOwnState_Registered) {
        mOwnPacket.mState = cCrossOwnState_None;
        mOwnPacket.mPacket.mBits = 0;
        field<s32>(this, 0x8E8) = 0;
        field<s32>(this, 0x8EC) = 0;
        field<s32>(this, 0x8F0) = 0;
        field<s32>(this, 0x8F4) = 0;
        field<s32>(this, 0x8F8) = 0;
        field<s32>(this, 0x8FC) = 0;
        field<s32>(this, 0x900) = 0;
        field<s32>(this, 0x904) = 0;
        field<s32>(this, 0x908) = 0;
        field<s32>(this, 0x90C) = 0;
        field<s32>(this, 0x910) = 0;
        field<s32>(this, 0x914) = 0;
        mOwnPacket.mPacket.mVersionFlags = 0;
        mOwnPacket.mPacket.mCrc = 0;
        if (thread) {
            sead::Heap* heap = mHeap;
            heap->freeAll();
        }
        CrossThread* p = new (mHeap, 4) CrossThread(mHeap, this);
        mThread = p;
        field<u8>(p, 0x90) = 0;
        CrossThread* thread2 = mThread;
        thread2->start();
    }
}

void LightMgr::loadCommon()
{
    const char* sceneName;
    mIsDisabled = true;
    mIsStopped = true;
    const char* name = "gt_common.bch";
    SceneKind sceneKind = sSceneMgr->mSceneKind;
    if (sceneKind == cSceneKind_FileSelect) {
        sceneName = "title_triforce.bch";
    } else {
        if (sceneKind != cSceneKind_Staffroll) goto L15;
        sceneName = "staffroll_picture.bch";
    }
    name = sceneName;
L15:;
    ModelResource* modelResource = loadResource(name);
    LightSet* p3 = new LightSet();
    mCommonLightSet = p3;
    (p3)->load(modelResource, NULL, 0);
    ModelResource* crossResource = loadResource("cross_info_f.bch");
    LightSet* p4 = new LightSet();
    mCrossLightSet = p4;
    (p4)->load(crossResource, NULL, 0);
    mCommonTransition.mIndex = 8;
    mCommonTransition.mEnvIndex = -2;
    mCommonTransition.setSlot(0, mCommonLightSet, &sBlack);
    mCommonTransition.setSlot(2, mCrossLightSet, &sBlack);
    s32 ptrNum = mLightSets.mPtrNum;
    if (ptrNum != 0) {
        s32 i = 0;
        if (ptrNum > 0) {
            do {
                void* ptrs = mLightSets.mPtrs[i];
                i++;
                field<s32>(ptrs, 0x0) = (s32)mFreeLightSets;
                mFreeLightSets = ptrs;
            } while (ptrNum > i);
        }
        mLightSets.erase(0, ptrNum);
    }
    mIsDisabled = false;
}

void LightMgr::prepareStage()
{
    f32 x;
    mLitNum = 0;
    nn::gr::FragmentLight light;
    s32 i = 0;
    do {
        memcpy(&mEnvironment.mLightSets[(u16)i].mLight, &light, 0x1B0);
        LightSlot* lightSlot = &mSlots[safeIndex(i, 0x33)];
        i++;
        lightSlot->mLightSet = NULL;
        lightSlot->mHasColor = false;
        lightSlot->mIsDirty = true;
        lightSlot->mIsForced = true;
        lightSlot->mUsesEffectLights = true;
        lightSlot->mPosition.x = 0.0f;
        lightSlot->mPosition.y = 0.0f;
        lightSlot->mPosition.z = 0.0f;
    } while (i < 0x30);
    mIsStopped = true;
    mTransition = NULL;
    s32 j = 0;
    if (mTransitions.mPtrNum > 0) {
        do {
            void* ptrs = mTransitions.mPtrs[j];
            vcall<void>(ptrs, 0x0);
            j++;
            field<s32>(ptrs, 0x0) = (s32)mFreeTransitions;
            mFreeTransitions = (LightTransition*)ptrs;
        } while (mTransitions.mPtrNum > j);
    }
    mTransitions.mPtrNum = 0;
    s32 heapIndex = (u8)(1 - mHeapIndex);
    mHeapIndex = heapIndex;
    sead::Heap* heaps = mHeaps[heapIndex];
    heaps->freeAll();
    mIsStopped = false;
    mIsJumpingToPlayer = false;
    mIsBlendingToPlayer = false;
    mMainLightFacing = 0.85f;
}

void LightMgr::startStageTransition()
{
    LightSlot* slots[6];
    f32 x;
    for (s32 i = 0; i < 6; i++) {
        slots[i] = &mPreviousSlots[safeIndex(i, 6)];
    }
    mTransition->start(0x3C, (LightSlot**)slots);
    s32 j = 0;
    s32 zero_ = j;
    do {
        mPreviousSlots[safeIndex(j, 6)].mHasColor = zero_;
        LightSlot* lightSlot = &mPreviousSlots[safeIndex(j, 6)];
        if (lightSlot->mLightSet) {
            s32 ptrNum = mLightSets.mPtrNum;
            LightSet* lightSet = mPreviousSlots[safeIndex(j, 6)].mLightSet;
            s32 k = 0;
            if (ptrNum > 0) {
                void** ptrs = mLightSets.mPtrs;
                while ((s32)ptrs[k] != (s32)lightSet) {
                    k++;
                    if (mLightSets.mPtrNum <= k) goto L50;
                }
                if (k >= 0) {
                    LightSlot* lightSlot2 = &mPreviousSlots[safeIndex(j, 6)];
                    s32 end = k + 1;
                    lightSlot2->mLightSet = (LightSet*)zero_;
                    lightSlot2->mHasColor = zero_;
                    lightSlot2->mIsDirty = true;
                    lightSlot2->mIsForced = true;
                    lightSlot2->mUsesEffectLights = true;
                    lightSlot2->mPosition.x = 0.0f;
                    lightSlot2->mPosition.y = 0.0f;
                    lightSlot2->mPosition.z = 0.0f;
                    if (mLightSets.mPtrNum >= end) {
                        s32 index = k;
                        do {
                            void* ptrs2 = mLightSets.mPtrs[index];
                            index++;
                            field<f32>(ptrs2, 0x0) = flt((s32)mFreeLightSets);
                            mFreeLightSets = ptrs2;
                        } while (end > index);
                    }
                    mLightSets.erase(k, 1);
                }
            }
        }
    L50:;
        j++;
    } while (j < 6);
    sWorldRenderer->resetActorLightSets();
    applyPlayerLights();
}

void LightMgr::disable()
{
    mIsDisabled = true;
}

void LightMgr::exitStage(bool keepsLights)
{
    s32 ptrNum;
    s32 slot;
    LightSlot* lightSlot3;
    f32 x;
    mIsStopped = true;
    if (keepsLights) {
        LightTransition* transition = mTransition;
        if (transition) {
            s32 index = (u16)transition->mIndex;
            s32 i = 0;
            do {
                s32 slotIndex = (s16)(index * 6) + i;
                LightSlot* lightSlot = &mPreviousSlots[safeIndex(i, 6)];
                LightSlot* lightSlot2 = &mSlots[safeIndex(slotIndex, 0x33)];
                i++;
                (f32&)lightSlot->mLightSet = flt((s32)lightSlot2->mLightSet);
                lightSlot->mIndex = lightSlot2->mIndex;
                lightSlot->mPosition = lightSlot2->mPosition;
                lightSlot->mHasColor = lightSlot2->mHasColor;
                lightSlot->mIsDirty = lightSlot2->mIsDirty;
                lightSlot->mIsForced = lightSlot2->mIsForced;
                lightSlot->mUsesEffectLights = lightSlot2->mUsesEffectLights;
                f32 g = lightSlot2->mColor.g;
                f32 b = lightSlot2->mColor.b;
                f32 a = lightSlot2->mColor.a;
                lightSlot->mColor.r = lightSlot2->mColor.r;
                lightSlot->mColor.g = g;
                lightSlot->mColor.b = b;
                lightSlot->mColor.a = a;
                f32 g2 = lightSlot2->mSecondColor.g;
                f32 b2 = lightSlot2->mSecondColor.b;
                f32 a2 = lightSlot2->mSecondColor.a;
                lightSlot->mSecondColor.r = lightSlot2->mSecondColor.r;
                lightSlot->mSecondColor.g = g2;
                lightSlot->mSecondColor.b = b2;
                lightSlot->mSecondColor.a = a2;
            } while (i < 6);
            s32 j = 0;
            if (mLightSets.mPtrNum <= 0) goto L77;
        L39:;
            for (;;) {
                void* lightSet = (u32)mLightSets.mPtrNum > (u32)j ? mLightSets.mPtrs[j] : NULL;
                s32 k = 0;
                field<u8>(lightSet, 0x50) &= ~1;
                while (lightSet) {
                    slot = k;
                    if (slot >= 6) break;
                    lightSlot3 = &mPreviousSlots[((u32)slot < 6 ? k : 0)];
                    if ((s32)lightSlot3->mLightSet != (s32)lightSet) {
                        k++;
                        continue;
                    }
                    j++;
                L62:;
                    if (mLightSets.mPtrNum > j) goto L39;
                    goto L77;
                }
                s32 end = j + 1;
                s32 start = j;
                if (mLightSets.mPtrNum >= end) {
                    s32 index_ = j;
                    do {
                        void* ptrs = mLightSets.mPtrs[index_];
                        index_++;
                        field<s32>(ptrs, 0x0) = (s32)mFreeLightSets;
                        mFreeLightSets = ptrs;
                    } while (end > index_);
                }
                mLightSets.erase(start, 1);
                goto L62;
            }
        }
    }
    ptrNum = mLightSets.mPtrNum;
    if (ptrNum != 0) {
        s32 index2 = 0;
        if (ptrNum > 0) {
            do {
                void* ptrs2 = mLightSets.mPtrs[index2];
                index2++;
                field<s32>(ptrs2, 0x0) = (s32)mFreeLightSets;
                mFreeLightSets = ptrs2;
            } while (ptrNum > index2);
        }
        mLightSets.erase(0, ptrNum);
    }
L77:;
    s32 m = 0;
    s32 zero_ = m;
    do {
        LightSlot* lightSlot4 = &mSlots[safeIndex(m, 0x33)];
        m++;
        lightSlot4->mLightSet = (LightSet*)zero_;
        lightSlot4->mHasColor = zero_;
        lightSlot4->mIsDirty = true;
        lightSlot4->mIsForced = true;
        lightSlot4->mUsesEffectLights = true;
        lightSlot4->mPosition.x = 0.0f;
        lightSlot4->mPosition.y = 0.0f;
        lightSlot4->mPosition.z = 0.0f;
    } while (m < 0x30);
    for (s32 n = 0; n < 2; n++) {
        ((EffectLight*)field<s32>(this, safeIndex(n, 2) * 4 + 0xF9C))->stop();
    }
    s32 transitionIndex = 0;
    if (mTransitions.mPtrNum > 0) {
        do {
            void* ptrs3 = mTransitions.mPtrs[transitionIndex];
            vcall<void>(ptrs3, 0x0);
            transitionIndex++;
            field<s32>(ptrs3, 0x0) = (s32)mFreeTransitions;
            mFreeTransitions = (LightTransition*)ptrs3;
        } while (mTransitions.mPtrNum > transitionIndex);
    }
    mTransitions.mPtrNum = zero_;
}

bool MiniGameMgr::updateKokko()
{
    if (mKokkoLevel == 3) {
        s32 time = mTime;
        s32 seconds = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)time)) >> 32) >> 5;
        s32 minutes = (s16)toInt((f32)(u32)time * 0.016666668f);
        f32 hundredths = (f32)(u32)((time + (seconds - (seconds << 4) << 2)) * 0x64) * 0.016666668f;
        s32 roundedHundredths = toInt(hundredths);
        if ((f32)roundedHundredths != hundredths && 0.0f <= hundredths) roundedHundredths++;
        s32 shownHundredths = (s16)roundedHundredths;
        if (minutes >= 0x3E8 || (minutes >= 0x3E7 && shownHundredths >= 0x63)) {
            end(cMiniGameEnd_TimeUp);
            return false;
        }
    }
    return true;
}

bool MiniGameMgr::updateTower()
{
    return true;
}

void MiniGameMgr::onKokkoStart()
{
    sMenuMgr->showMiniGameText(0);
    sMenuMgr->startDigitalTimer(mKokkoLevel == 3 ? 1 : 0);
    sSoundMgr->stopBgm(0xF);
    SoundHandle soundHandle;
    sSoundMgr->playSE(sead::SafeString("SE_S_START"), &soundHandle);
    soundHandle.setStartDelay(0xF);
    sSoundMgr->playBgm(sRaceBgmName, 0x3C);
}

void MiniGameMgr::onTowerStart()
{
    sMenuMgr->showMiniGameText(0);
}

void MiniGameMgr::onRaceEnd(MiniGameEnd end)
{
    s32 time;
    s32 record;
    s32 time2;
    if (end == cMiniGameEnd_Finish) {
        MiniGameKind kind = mKind;
        if ((u32)kind <= 7) {
            if ((mRecordFlags & lsl(1, kind)) == 0) goto L22;
        } else if ((mRecordFlagsHigh & lsl(1, kind - 8)) == 0) {
            goto L22;
        }
        time = mTime;
        record = (u32)kind < 9 ? mRecords[kind] : 0;
        if ((u32)record <= (u32)time) goto L32;
    L22:;
        time2 = mTime;
        if ((u32)kind < 9) {
            mRecords[kind] = time2;
            if ((u32)kind <= 7) {
                mRecordFlags |= lsl(1, kind);
            } else {
                mRecordFlagsHigh = mRecordFlagsHigh | lsl(1, kind - 8);
            }
        }
        mIsNewRecord = true;
    L32:;
        bool isRaceBgm = sSoundMgr->isBgmPlaying(sead::SafeString(sRaceBgmName));
        if (isRaceBgm) {
            sSoundMgr->stopBgm(0xF);
            sSoundMgr->playLocationBgm(0x1E, true);
        }
    } else if (end == cMiniGameEnd_TimeUp) {
        sMenuMgr->showAnalogTimerTimeUp();
        bool isGoalSound = sSoundMgr->isSoundPlaying((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SE_S_RACE_GOAL"));
        if ((isGoalSound ^ 1) != 0) {
            sSoundMgr->playSE(sead::SafeString("SE_S_TIME_UP"), NULL);
            bool isRaceBgm2 = sSoundMgr->isBgmPlayingOrPrepared(sRaceBgmName);
            if (isRaceBgm2) {
                sSoundMgr->stopBgm(sead::SafeString(sRaceBgmName), 0xF);
                sSoundMgr->playLocationBgm(0x1E, false);
            }
        }
        sMenuMgr->showMiniGameText(1);
    } else if (end == cMiniGameEnd_Cancel) {
        bool isRaceBgm3 = sSoundMgr->isBgmPlaying(sead::SafeString(sRaceBgmName));
        if (isRaceBgm3) {
            sSoundMgr->stopBgm(0xF);
            sSoundMgr->playLocationBgm(0x1E, true);
        }
        mIsRaceOver = true;
    }
    sMenuMgr->closeAnalogTimer();
    bool isGoalShown = sMenuMgr->isRaceGoalShown();
    if (isGoalShown) sMenuMgr->hideRaceGoal();
    mHasRungBell = false;
}

bool MiniGameMgr::updateRS()
{
    if (sMenuMgr->isStadiumClosed()) sMenuMgr->openStadium();
    return true;
}

void MiniGameMgr::onRSStart()
{
    sMenuMgr->showMiniGameText(3);
    SoundHandle soundHandle;
    sSoundMgr->playSE(sead::SafeString("SE_S_START"), &soundHandle);
    soundHandle.setStartDelay(0xF);
    if (sSoundMgr->isBgmPlaying()) sSoundMgr->stopBgm(0xF);
    sSoundMgr->playBgm("BGM_STUDIUM", 0x3C);
}

bool MiniGameMgr::isRaceRunning()
{
    return true;
}

void MiniGameMgr::onKokkoEnd(MiniGameEnd end)
{
    s32 time;
    s32 v5;
    sMenuMgr->updateDigitalTimer();
    if (end == cMiniGameEnd_TimeUp) {
        sMenuMgr->showMiniGameText(2);
    } else if (end == cMiniGameEnd_Finish) {
        sMenuMgr->showMiniGameText(4);
    }
    if (mKokkoLevel == 3) {
        MiniGameKind kind = mKind;
        if ((u32)kind <= 7) {
            if ((mRecordFlags & lsl(1, kind)) == 0) goto L2B;
        } else if ((mRecordFlagsHigh & lsl(1, kind - 8)) == 0) {
            goto L2B;
        }
        time = mTime;
        v5 = (u32)kind < 9 ? mRecords[kind] : 0;
        if ((u32)v5 >= (u32)time) goto L3A;
    L2B:;
        s32 time2 = mTime;
        if ((u32)kind < 9) {
            mRecords[kind] = time2;
            if ((u32)kind <= 7) {
                mRecordFlags |= lsl(1, kind);
            } else {
                mRecordFlagsHigh = mRecordFlagsHigh | lsl(1, kind - 8);
            }
        }
    }
L3A:;
    sSoundMgr->playSE(sead::SafeString("SE_S_FINISH"), NULL);
    sSoundMgr->stopBgm(0xF);
    sSoundMgr->playLocationBgm(0x1E, true);
}

void MiniGameMgr::onTowerEnd(MiniGameEnd end)
{
    if (end != cMiniGameEnd_Finish) return;
    sMenuMgr->showMiniGameText(2);
}

bool MiniGameMgr::updateGiriGiri()
{
    return true;
}

bool MiniGameMgr::updateTreasure()
{
    return true;
}

void MiniGameMgr::onGiriGiriStart()
{
    mGiriGiriResult = cGiriGiriEnd_Running;
    sMenuMgr->showMiniGameText(0);
    sSoundMgr->stopBgm(0xF);
    SoundHandle soundHandle;
    sSoundMgr->playSE(sead::SafeString("SE_S_START"), &soundHandle);
    soundHandle.setStartDelay(0xF);
    sSoundMgr->playBgm(sGiriGiriBgmName, 0x3C);
}

void MiniGameMgr::onTreasureStart()
{

}

bool MiniGameMgr::isKokkoRunning()
{
    return true;
}

bool MiniGameMgr::isTowerRunning()
{
    return sEventMgr->mCurrent ? 0 : 1;
}

void MiniGameMgr::createInstance(sead::Heap* heap)
{
    if (!sMiniGameMgr) {
        void* p = operator new[](0x2F8, heap, 4);
        void* p2 = p;
        if (!p2) {
            sMiniGameMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) MiniGameMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sMiniGameMgrDisposer = (sead::IDisposer*)p;
            ((MiniGameMgr*)p2)->construct();
            p = p2;
        }
        sMiniGameMgr = (MiniGameMgr*)p;
    }
}

void MiniGameMgr::onRSEnd(MiniGameEnd end)
{
    if (end == cMiniGameEnd_Finish) {
        sMenuMgr->showMiniGameText(2);
        sSoundMgr->playSE(sead::SafeString("SE_S_FINISH"), NULL);
        sSoundMgr->stopBgm(0x1E);
        sSoundMgr->playBgm("BGM_STUDIUM_RESULT", 0x3C);
    }
    s32 score = mScore;
    if ((mRecordFlags & 8) == 0) {
        mRecords[3] = score;
        mRecordFlags |= 8;
    } else if ((u32)score > (u32)mRecords[3]) {
        mRecords[3] = score;
        mRecordFlags |= 8;
        mIsNewRecord = true;
    }
    sMenuMgr->showStadiumResult();
    sPlayerMgr->addRupees(mScore);
}

bool MiniGameMgr::isRSRunning()
{
    return true;
}

void MiniGameMgr::onGiriGiriEnd(MiniGameEnd end)
{
    MenuMgr* sMenuMgr2 = sMenuMgr;
    if (end == cMiniGameEnd_Finish) {
        if ((u32)mTime > (u32)mGiriGiriTime) {
            mGiriGiriResult = cGiriGiriEnd_Late;
        } else {
            mGiriGiriResult = cGiriGiriEnd_InTime;
        }
        sMenuMgr2->showMiniGameText(2);
        sSoundMgr->playSE(sead::SafeString("SE_S_FINISH"), NULL);
    } else if (end == cMiniGameEnd_TimeUp) {
        mGiriGiriResult = cGiriGiriEnd_TimeUp;
        sMenuMgr2->showMiniGameText(1);
        sSoundMgr->playSE(sead::SafeString("SE_S_TIME_UP"), NULL);
    }
    if (sSoundMgr->isBgmPlaying(sead::SafeString(sGiriGiriBgmName))) {
        sSoundMgr->stopBgm(0xF);
        sSoundMgr->playLocationBgm(0x1E, true);
    }
}

void MiniGameMgr::onTreasureEnd(MiniGameEnd end)
{
    mTreasureBoxNum = -1;
    mTreasureNumMax = -1;
    mTreasureNum = 0;
    mTreasureItems = NULL;
}

bool MiniGameMgr::isGiriGiriRunning()
{
    return true;
}

bool MiniGameMgr::isTreasureRunning()
{
    return true;
}

void MiniGameMgr::update()
{
    if (mKind != cMiniGameKind_None) {
        s32 flags = mFlags;
        if ((flags & 2) == 0) {
            if ((flags & 4) == 0) {
                bool v = sMenuMgr->isMiniGameTextClosed();
                if (!v) return;
                mFlags |= 4;
            }
            MiniGameKind kind = mKind;
            MiniGameCheckDelegate* isRunning = &mRunningDelegates[safeIndex(kind, 9)];
            bool v3 = isRunning->invoke();
            if (v3) {
                s32 time = mTime;
                s32 nextTime = time + 1;
                if ((u32)nextTime > (u32)time) time = nextTime;
                mTime = nextTime;
                mTime = time;
            }
            MiniGameKind kind2 = mKind;
            MiniGameCheckDelegate* calc = &mUpdateDelegates[safeIndex(kind2, 9)];
            bool v6 = calc->invoke();
            if (v6) {
                MiniGameKind kind3 = mKind;
                if (kind3 != cMiniGameKind_None) {
                    s32 timeLimit = mTimeLimit;
                    s32 timeLimitHigh = mTimeLimitHigh;
                    if (((-1) ^ timeLimit | (-1) ^ timeLimitHigh) != 0) {
                        s32 v8 = mTime;
                        if (-timeLimitHigh - (((u32)v8 >= (u32)timeLimit) ^ 1) >= 0) {
                            if (kind3 != cMiniGameKind_Tower0 && kind3 != cMiniGameKind_Tower1 && kind3 != cMiniGameKind_Tower2) {
                                end(cMiniGameEnd_TimeUp);
                                return;
                            }
                            mTime = mTimeLimit;
                        }
                    }
                }
            }
        }
    }
}

void MiniGameMgr::loadSaveData(void* data)
{
    memcpy((void*)mRecords, data, 0x60);
    mFlags |= 1;
}

bool MiniGameMgr::updateRace()
{
    if (!mHasRungBell && sPlayerMgr->isPlayerState(0xA1)) {
        StageMgr* sStageMgr2 = sStageMgr;
        if (sStageMgr2 && sStageMgr2->mLocation.mCourse == cCourse_FieldLight) mHasRungBell = true;
    }
    return !sEventMgr->mCurrent ? 1 : 0;
}

void MiniGameMgr::onRaceStart()
{
    sMenuMgr->showMiniGameText(0);
    sMenuMgr->openAnalogTimer();
    sSoundMgr->stopBgm(0xF);
    SoundHandle soundHandle;
    sSoundMgr->playSE(sead::SafeString("SE_S_START"), &soundHandle);
    soundHandle.setStartDelay(0xF);
    sSoundMgr->playBgm(sRaceBgmName, 0x5A);
}

MiniGameMgr* MiniGameMgr::construct()
{
    mKind = cMiniGameKind_None;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mStartDelegates, (void*)&func_0068A694, 16, 9);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mRunningDelegates, (void*)&func_0068C510, 16, 9);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mUpdateDelegates, (void*)&func_0068C510, 16, 9);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mEndDelegates, (void*)&func_0068B430, 16, 9);
    mFlags = 4;
    mTreasureItems = NULL;
    mTimeLimit = -1;
    mTime = 0;
    mTimeLimitHigh = -1;
    mScore = 0;
    mBallNum = 0;
    mLastEnd = 5;
    mLastTime = 0;
    mIsNewRecord = false;
    mTreasureBoxNum = -1;
    mTreasureNumMax = -1;
    mTreasureNum = 0;
    mRaceLevel = 3;
    mRaceSeconds = 0x4B;
    mHardRaceSeconds = 0x41;
    mHasRungBell = false;
    mIsRaceOver = false;
    mHasStartedRace = false;
    mGiriGiriResult = cGiriGiriEnd_Running;
    mGiriGiriTime = 0;
    mKokkoLevel = 4;
    mKokkoTalk = -1;
    MiniGameMgr::clearSaveData((void*)mRecords);
    s32 v7 = data_0069E980;
    s32 v8 = data_0069E984;
    mStartDelegates[0].mOwner = this;
    mStartDelegates[0].mFunction[0] = v7;
    mStartDelegates[0].mFunction[1] = v8;
    s32 v9 = data_0069E988;
    s32 v10 = data_0069E98C;
    mStartDelegates[1].mOwner = this;
    mStartDelegates[1].mFunction[0] = v9;
    mStartDelegates[1].mFunction[1] = v10;
    s32 v11 = data_0069E988;
    s32 v12 = data_0069E98C;
    mStartDelegates[2].mOwner = this;
    mStartDelegates[2].mFunction[0] = v11;
    mStartDelegates[2].mFunction[1] = v12;
    s32 v13 = data_0069E990;
    s32 v14 = data_0069E994;
    mStartDelegates[3].mOwner = this;
    mStartDelegates[3].mFunction[0] = v13;
    mStartDelegates[3].mFunction[1] = v14;
    s32 v15 = data_0069E998;
    s32 v16 = data_0069E99C;
    mStartDelegates[4].mOwner = this;
    mStartDelegates[4].mFunction[0] = v15;
    mStartDelegates[4].mFunction[1] = v16;
    s32 v17 = data_0069E9A0;
    s32 v18 = data_0069E9A4;
    mStartDelegates[5].mOwner = this;
    mStartDelegates[5].mFunction[0] = v17;
    mStartDelegates[5].mFunction[1] = v18;
    s32 v19 = data_0069E9A8;
    s32 v20 = data_0069E9AC;
    mStartDelegates[6].mOwner = this;
    mStartDelegates[6].mFunction[0] = v19;
    mStartDelegates[6].mFunction[1] = v20;
    s32 v21 = data_0069E9A8;
    s32 v22 = data_0069E9AC;
    mStartDelegates[7].mOwner = this;
    mStartDelegates[7].mFunction[0] = v21;
    mStartDelegates[7].mFunction[1] = v22;
    s32 v23 = data_0069E9A8;
    s32 v24 = data_0069E9AC;
    mStartDelegates[8].mOwner = this;
    mStartDelegates[8].mFunction[0] = v23;
    mStartDelegates[8].mFunction[1] = v24;
    s32 v25 = data_0069E9B0;
    s32 v26 = data_0069E9B4;
    mRunningDelegates[0].mOwner = this;
    mRunningDelegates[0].mFunction[0] = v25;
    mRunningDelegates[0].mFunction[1] = v26;
    s32 v27 = data_0069E9B8;
    s32 v28 = data_0069E9BC;
    mRunningDelegates[1].mOwner = this;
    mRunningDelegates[1].mFunction[0] = v27;
    mRunningDelegates[1].mFunction[1] = v28;
    s32 v29 = data_0069E9B8;
    s32 v30 = data_0069E9BC;
    mRunningDelegates[2].mOwner = this;
    mRunningDelegates[2].mFunction[0] = v29;
    mRunningDelegates[2].mFunction[1] = v30;
    s32 v31 = data_0069E9C0;
    s32 v32 = data_0069E9C4;
    mRunningDelegates[3].mOwner = this;
    mRunningDelegates[3].mFunction[0] = v31;
    mRunningDelegates[3].mFunction[1] = v32;
    s32 v33 = data_0069E9C8;
    s32 v34 = data_0069E9CC;
    mRunningDelegates[4].mOwner = this;
    mRunningDelegates[4].mFunction[0] = v33;
    mRunningDelegates[4].mFunction[1] = v34;
    s32 v35 = data_0069E9D0;
    s32 v36 = data_0069E9D4;
    mRunningDelegates[5].mOwner = this;
    mRunningDelegates[5].mFunction[0] = v35;
    mRunningDelegates[5].mFunction[1] = v36;
    s32 v37 = data_0069E9D8;
    s32 v38 = data_0069E9DC;
    mRunningDelegates[6].mOwner = this;
    mRunningDelegates[6].mFunction[0] = v37;
    mRunningDelegates[6].mFunction[1] = v38;
    s32 v39 = data_0069E9D8;
    s32 v40 = data_0069E9DC;
    mRunningDelegates[7].mOwner = this;
    mRunningDelegates[7].mFunction[0] = v39;
    mRunningDelegates[7].mFunction[1] = v40;
    s32 v41 = data_0069E9D8;
    s32 v42 = data_0069E9DC;
    mRunningDelegates[8].mOwner = this;
    mRunningDelegates[8].mFunction[0] = v41;
    mRunningDelegates[8].mFunction[1] = v42;
    s32 v43 = data_0069E9E0;
    s32 v44 = data_0069E9E4;
    mUpdateDelegates[0].mOwner = this;
    mUpdateDelegates[0].mFunction[0] = v43;
    mUpdateDelegates[0].mFunction[1] = v44;
    s32 v45 = data_0069E9E8;
    s32 v46 = data_0069E9EC;
    mUpdateDelegates[1].mOwner = this;
    mUpdateDelegates[1].mFunction[0] = v45;
    mUpdateDelegates[1].mFunction[1] = v46;
    s32 v47 = data_0069E9E8;
    s32 v48 = data_0069E9EC;
    mUpdateDelegates[2].mOwner = this;
    mUpdateDelegates[2].mFunction[0] = v47;
    mUpdateDelegates[2].mFunction[1] = v48;
    s32 v49 = data_0069E9F0;
    s32 v50 = data_0069E9F4;
    mUpdateDelegates[3].mOwner = this;
    mUpdateDelegates[3].mFunction[0] = v49;
    mUpdateDelegates[3].mFunction[1] = v50;
    s32 v51 = data_0069E9F8;
    s32 v52 = data_0069E9FC;
    mUpdateDelegates[4].mOwner = this;
    mUpdateDelegates[4].mFunction[0] = v51;
    mUpdateDelegates[4].mFunction[1] = v52;
    s32 v53 = data_0069EA00;
    s32 v54 = data_0069EA04;
    mUpdateDelegates[5].mOwner = this;
    mUpdateDelegates[5].mFunction[0] = v53;
    mUpdateDelegates[5].mFunction[1] = v54;
    s32 v55 = data_0069EA08;
    s32 v56 = data_0069EA0C;
    mUpdateDelegates[6].mOwner = this;
    mUpdateDelegates[6].mFunction[0] = v55;
    mUpdateDelegates[6].mFunction[1] = v56;
    s32 v57 = data_0069EA08;
    s32 v58 = data_0069EA0C;
    mUpdateDelegates[7].mOwner = this;
    mUpdateDelegates[7].mFunction[0] = v57;
    mUpdateDelegates[7].mFunction[1] = v58;
    s32 v59 = data_0069EA08;
    s32 v60 = data_0069EA0C;
    mUpdateDelegates[8].mOwner = this;
    mUpdateDelegates[8].mFunction[0] = v59;
    mUpdateDelegates[8].mFunction[1] = v60;
    s32 v61 = data_0069EA10;
    s32 v62 = data_0069EA14;
    mEndDelegates[0].mOwner = this;
    mEndDelegates[0].mFunction[0] = v61;
    mEndDelegates[0].mFunction[1] = v62;
    s32 v63 = data_0069EA18;
    s32 v64 = data_0069EA1C;
    mEndDelegates[1].mOwner = this;
    mEndDelegates[1].mFunction[0] = v63;
    mEndDelegates[1].mFunction[1] = v64;
    s32 v65 = data_0069EA18;
    s32 v66 = data_0069EA1C;
    mEndDelegates[2].mOwner = this;
    mEndDelegates[2].mFunction[0] = v65;
    mEndDelegates[2].mFunction[1] = v66;
    s32 v67 = data_0069EA20;
    s32 v68 = data_0069EA24;
    mEndDelegates[3].mOwner = this;
    mEndDelegates[3].mFunction[0] = v67;
    mEndDelegates[3].mFunction[1] = v68;
    s32 v69 = data_0069EA28;
    s32 v70 = data_0069EA2C;
    mEndDelegates[4].mOwner = this;
    mEndDelegates[4].mFunction[0] = v69;
    mEndDelegates[4].mFunction[1] = v70;
    s32 v71 = data_0069EA30;
    s32 v72 = data_0069EA34;
    mEndDelegates[5].mOwner = this;
    mEndDelegates[5].mFunction[0] = v71;
    mEndDelegates[5].mFunction[1] = v72;
    s32 v73 = data_0069EA38;
    s32 v74 = data_0069EA3C;
    mEndDelegates[6].mOwner = this;
    mEndDelegates[6].mFunction[0] = v73;
    mEndDelegates[6].mFunction[1] = v74;
    s32 v75 = data_0069EA38;
    s32 v76 = data_0069EA3C;
    mEndDelegates[7].mOwner = this;
    mEndDelegates[7].mFunction[0] = v75;
    mEndDelegates[7].mFunction[1] = v76;
    s32 v77 = data_0069EA38;
    s32 v78 = data_0069EA3C;
    mEndDelegates[8].mOwner = this;
    mEndDelegates[8].mFunction[1] = v78;
    mEndDelegates[8].mFunction[0] = v77;
    return this;
}

void LightTransition::start(s32 frameNum, LightSlot** previousSlots)
{
    s32 frames = frameNum;
    mIsActive = false;
    for (s32 slotIndex = 0; slotIndex < 6; slotIndex++) {
        LightSlot* slot = mSlots[safeIndex(slotIndex, 6)];
        if (slot && slot->mHasColor) {
            LightSet* lightSet = slot->mLightSet;
            if (lightSet) {
                LightSlot* previousSlots2 = previousSlots[slotIndex];
                if (previousSlots2 && previousSlots2->mHasColor) {
                    LightSet* lightSet2 = previousSlots2->mLightSet;
                    if (lightSet2) {
                        for (s32 i = 0; lightSet->mLights.mPtrNum > i; i++) {
                            ((u32)lightSet->mLights.mPtrNum > (u16)i ? (Light*)lightSet->mLights.unsafeAt((u16)i) : NULL)->lerp((u32)lightSet2->mLights.mPtrNum > (u32)i ? (Light*)lightSet2->mLights.unsafeAt(i) : NULL, false, 1.0f);
                        }
                        slot->mColor.setLerp(slot->mColor, previousSlots2->mColor, 1.0f);
                        mIsActive = true;
                    }
                }
            }
        }
    }
    if (mIsActive) {
        if (frames < 1) frames = 1;
        mFrameNum = frames;
        if (frames == 0) {
            mRate = 0.0f;
        } else {
            mRate = 1.0f / (f32)(u32)frames;
        }
        mFrame = 0;
    }
}

void initFieldAreaInfos()
{
    if (!sFieldAreaInfos) {
        s32 sFieldAreaInfoNum2 = 0x28;
        sFieldAreaInfoNum = sFieldAreaInfoNum2;
        sFieldAreaInfos = &sFieldAreaInfoTable[0];
        s32 i = 0;
        do {
            FieldAreaInfo* sFieldAreaInfos2 = sFieldAreaInfos;
            if ((u32)sFieldAreaInfoNum2 > (u32)i) sFieldAreaInfos2 = &sFieldAreaInfos2[i];
            if (sFieldAreaInfos2->unkF == 0) {
                if (!sFieldAreaInfos2->mIsLarge) {
                    sFieldAreaGrid[sFieldAreaInfos2->mRow * 8 + sFieldAreaInfos2->mColumn] = sFieldAreaInfos2;
                } else {
                    sFieldAreaGrid[sFieldAreaInfos2->mRow * 8 + sFieldAreaInfos2->mColumn] = sFieldAreaInfos2;
                    sFieldAreaGrid[sFieldAreaInfos2->mRow * 8 + sFieldAreaInfos2->mColumn + 1] = sFieldAreaInfos2;
                    sFieldAreaGrid[sFieldAreaInfos2->mRow * 8 + sFieldAreaInfos2->mColumn + 8] = sFieldAreaInfos2;
                    sFieldAreaGrid[sFieldAreaInfos2->mRow * 8 + sFieldAreaInfos2->mColumn + 9] = sFieldAreaInfos2;
                }
            }
            sFieldAreaInfoNum2 = sFieldAreaInfoNum;
            i++;
        } while (sFieldAreaInfoNum2 > i);
    }
}

void PlayerObjectMgr::onStageSwitch()
{
    mPlayer->onStageSwitch();
}

void GameResourceMgr::freeOtherStageHeap()
{
    s32 otherSide = 5 - mStageSide;
    ResourceLevel* side = &mLevels[safeIndex(otherSide, 7)];
    s32 resourceNum = side->mResources.mPtrNum;
    for (s32 i = 0; resourceNum > i; i++) {
        void* resource = (u32)resourceNum > (u32)i ? side->mResources.mPtrs[i] : NULL;
        vcall<void>(resource, 0x20);
        resourceNum = side->mResources.mPtrNum;
    }
    side->mResources.mPtrNum = 0;
    sead::Heap* heap = mLevels[safeIndex(otherSide, 7)].mSubHeap;
    heap->freeAll();
}

void TaskMainGame::calcScene()
{
    sStageMgr->update();
}

void TaskMainGame::exitScene()
{
    StageMgr::exitScene();
    sWorldRenderer->mDrawables.mPtrNum = 0;
    sEffectSystem->unloadResources();
    sEffectMgr->unloadLinks();
}

void TaskMainGame::enterScene()
{
    sSceneMgr->setVSyncsPerFrame(1);
    sSceneMgr->setCanSkipBottom(true);
    sSceneMgr->setStereoDisplay(true);
}

void TaskMainGame::prepareGame()
{

}

void TaskMainGame::prepare()
{
    sSleepMgr->startScenePreparation();
    sGameResourceMgr->resetSceneHeap();
    TaskRender::prepareScene();
    sEffectSystem->loadResource();
    sEffectMgr->loadLinks();
    StageMgr::createInstance(NULL);
    sStageMgr->initialize(mTaskMgr, this);
}

TaskMainGame::TaskMainGame(sead::TaskConstructArg* a1)
    : TaskScene(a1, "TaskMainGame")
{
    sSceneMgr->mSceneKind = cSceneKind_MainGame;
}

TaskMainGame::TaskMainGame(sead::TaskConstructArg* a1, const char* a2)
    : TaskScene(a1, a2)
{
    sSceneMgr->mSceneKind = cSceneKind_MainGame;
    sSleepMgr->startScenePreparation();
}

void CounterDisplay::update()
{
    s32 flags;
    s32 newFlags;
    RupeeCounter* counter;
    if ((mFlags & 1) == 0) {
        mStateMachine.execute();
        s32 shownNum2 = mShownCounters.mPtrNum;
        if (shownNum2 != 0) {
            RupeeCounter* first = mShownCounters.at(0);
            if ((u8)first->mState == 0 && (u8)first->mNextState == 0) {
                if (shownNum2 <= 0) {
                    counter = NULL;
                } else {
                    RupeeCounter** p = mShownCounters.ptrs();
                    counter = *p;
                    memmove(p, &p[1], (shownNum2 << 2) - 4);
                    mShownCounters.mPtrNum--;
                }
                s32 ptrNum2 = mIdleCounters.mPtrNum;
                if (ptrNum2 < mIdleCounters.mPtrNumMax) {
                    mIdleCounters.mPtrs[ptrNum2] = counter;
                    mIdleCounters.mPtrNum++;
                }
                s32 shownNum = mShownCounters.mPtrNum;
                if (shownNum != 0) (mShownCounters.at(0))->mNextState = 1;
            }
        }
        s32 idleNum = mIdleCounters.mPtrNum;
        s32 i = 0;
        if (idleNum > 0) {
            do {
                void* idleCounter = mIdleCounters.mPtrs[i];
                s32 wantsToShow = vcall<s32>(idleCounter, 0x44);
                if (wantsToShow == 0) {
                    i++;
                } else {
                    if (mShownCounters.mPtrNum == 0) field<u8>(idleCounter, 0xE) = 1;
                    mShownCounters.pushBack((RupeeCounter*)idleCounter);
                    mIdleCounters.erase(i, 1);
                    idleNum--;
                }
            } while (i < idleNum);
        }
        LayoutWindow* window = mWindow;
        if ((mFlags & 2) == 0) {
            s32 ptrNum5 = mShownCounters.mPtrNum;
            if (ptrNum5 != 0) {
                flags = window->mFlags;
                if ((1 ^ 1) == 0) goto L70_1;
            } else {
                flags = window->mFlags;
                if ((ptrNum5 ^ 1) == 0) goto L70_1;
            }
        } else {
            flags = window->mFlags;
            if ((1 ^ 1) == 0) goto L70_1;
        }
        newFlags = flags | 4;
        goto L71;
    L70_1:;
        newFlags = flags & ~4;
    L71:;
        window->mFlags = newFlags;
    }
}

void func_001E38D0()
{

}

CounterDisplay::CounterDisplay()
{
    s32 layoutName[3];
    mItemAnim.mMode = 0;
    mItemAnim.mIndex = -1;
    mItemAnim.mFrame = 0.0f;
    mItemAnim.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    mWindow = NULL;
    mIdleCounters.mPtrNum = 0;
    mIdleCounters.mPtrNumMax = 0;
    mIdleCounters.mPtrs = NULL;
    mIdleCounters.setBuffer(4, (void*)mIdleCounterBuffer);
    mShownCounters.mPtrNum = 0;
    mShownCounters.mPtrNumMax = 0;
    mShownCounters.ptrs() = NULL;
    ((sead::PtrArrayImpl*)&mShownCounters)->setBuffer(4, (void*)mShownCounterBuffer);
    mRupeeCounter = NULL;
    mLiverCounter = NULL;
    mFlags = 0;
    LayoutWindow* window = new LayoutWindow(0);
    mWindow = window;
    new (((sead::SafeString*)layoutName)) sead::SafeString(sRupeeLayoutName.cstr());
    vcall<void>(window, 0x38, (s32)((sead::SafeString*)layoutName), 0);
    AnimLayout* animLayout = (AnimLayout*)field<s32>(window, 0x1C);
    animLayout->createTracks(4);
    animLayout->addTrack(0, "In", NULL);
    animLayout->addTrack(1, "Out", NULL);
    animLayout->addTrack(2, "InItemSelect", NULL);
    animLayout->addTrack(3, "OutItemSelect", NULL);
    mWindow->addToDrawList(2);
    mStateMachine.mStateNum = 3;
    mStateMachine.mOwner = this;
    void* enterFunctions = operator new[](0x30);
    mStateMachine.mEnter = (StateMachine<CounterDisplay>::Enter*)enterFunctions;
    s32 statesLeft = 3;
    s32 v19 = (s32)((u8*)enterFunctions + -0x8);
    mStateMachine.mExecute = (StateMachine<CounterDisplay>::Execute*)((u8*)enterFunctions + mStateMachine.mStateNum * 8);
    do {
        statesLeft--;
        copy<2>((void*)(v19 + 8), (void*)data_006A69B0);
        s32 v20 = data_006A69B4;
        field<s32>(v19, 0x10) = (s32&)data_006A69B0;
        v19 += 16;
        field<s32>(v19, 0x4) = v20;
    } while (statesLeft != 0);
    u8 stateNum = mStateMachine.mStateNum;
    void* exitFunctions = operator new[](stateNum << 3);
    mStateMachine.mExit = (StateMachine<CounterDisplay>::Exit*)exitFunctions;
    if (stateNum > 0) {
        s32 v22 = (s32)((u8*)exitFunctions + -0x8);
        if ((stateNum & 1) != 0) {
            s32 v23 = data_006A698C;
            field<s32>(v22, 0x8) = data_006A6988;
            v22 += 8;
            field<s32>(v22, 0x4) = v23;
        }
        s32 v24 = stateNum >> 1;
        if (v24 != 0) {
            do {
                s32 v25 = v22 + 8;
                v22 += 16;
                v24--;
                copy<2>((void*)v25, (void*)&data_006A6988);
                copy<2>((void*)v22, (void*)&data_006A6988);
            } while (v24 != 0);
        }
    }
    if (3 > 0) {
        void* stateNames = operator new[](0x74, NULL, 4);
        if (stateNames) {
            field<s32>(stateNames, 0x0) = 0x24;
            field<s32>(stateNames, 0x4) = 3;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)stateNames + 0x8, (void*)&func_0010BDF0, 0x24, 3);
            stateNames = (u8*)stateNames + 0x8;
        }
        if (stateNames) {
            field<s32>(this, 0x18) = (s32)stateNames;
            field<s32>(this, 0x14) = 3;
        }
    }
    s32 stateName = field<s32>(this, 0x18);
    void* nameBuffer = (void*)field<s32>(stateName, 0x4);
    s32 length = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("cState_Idle"))->calcLength();
    s32 bufferSize = field<s32>(stateName, 0x8);
    if (bufferSize <= length) length = bufferSize - 1;
    memcpy(nameBuffer, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("cState_Idle"))->cstr(), length);
    field<u8>(nameBuffer, length) = 0;
    StateMachine<CounterDisplay>::Enter* enter = mStateMachine.mEnter;
    f32 x53 = (f32&)data_006A698C;
    f32 x54 = data_006A697C;
    f32 x55 = data_006A6980;
    f32 x56 = data_006A6984;
    f32 x57 = (f32&)data_006A6988;
    field<f32>(enter, 0x0) = data_006A6978;
    field<f32>(enter, 0x4) = x54;
    StateMachine<CounterDisplay>::Execute* execute = mStateMachine.mExecute;
    field<f32>(execute, 0x0) = x55;
    field<f32>(execute, 0x4) = x56;
    StateMachine<CounterDisplay>::Exit* exit = mStateMachine.mExit;
    field<f32>(exit, 0x0) = x57;
    field<f32>(exit, 0x4) = x53;
    ((u32)field<s32>(this, 0x14) > 1 ? (sead::BufferedSafeString*)(field<s32>(this, 0x18) + 0x24) : (sead::BufferedSafeString*)field<s32>(this, 0x18))->copy("cState_ItemIn");
    StateMachine<CounterDisplay>::Enter* enter2 = mStateMachine.mEnter;
    s32 v33 = data_006A6988;
    f32 x58 = data_006A6998;
    f32 x59 = data_006A6994;
    f32 x60 = data_006A699C;
    f32 x61 = (f32&)data_006A698C;
    field<s32>(enter2, 0x8) = data_006A6990;
    field<f32>(enter2, 0xC) = x59;
    StateMachine<CounterDisplay>::Execute* execute2 = mStateMachine.mExecute;
    field<f32>(execute2, 0x8) = x58;
    field<f32>(execute2, 0xC) = x60;
    StateMachine<CounterDisplay>::Exit* exit2 = mStateMachine.mExit;
    field<s32>(exit2, 0x8) = v33;
    field<f32>(exit2, 0xC) = x61;
    ((u32)field<s32>(this, 0x14) > 2 ? (sead::BufferedSafeString*)(field<s32>(this, 0x18) + 0x48) : (sead::BufferedSafeString*)field<s32>(this, 0x18))->copy("cState_ItemOut");
    StateMachine<CounterDisplay>::Enter* enter3 = mStateMachine.mEnter;
    s32 v34 = data_006A69A4;
    s32 v35 = data_006A69A8;
    s32 v36 = data_006A69AC;
    s32 v37 = data_006A698C;
    s32 v38 = data_006A6988;
    field<s32>(enter3, 0x10) = data_006A69A0;
    field<s32>(enter3, 0x14) = v34;
    StateMachine<CounterDisplay>::Execute* execute3 = mStateMachine.mExecute;
    field<s32>(execute3, 0x10) = v35;
    field<s32>(execute3, 0x14) = v36;
    StateMachine<CounterDisplay>::Exit* exit3 = mStateMachine.mExit;
    field<s32>(exit3, 0x10) = v38;
    field<s32>(exit3, 0x14) = v37;
    mStateMachine.change(0);
    for (s32 j = 0; j < 4; j++) {
        nw::lyt::Pane* pane = animLayout->findPane(sRupeeTPaneNames[j]);
        if (pane) {
            u8 flags = pane->mFlags;
            if ((flags & 1) != 0) pane->mFlags = flags & 0xFE;
        }
    }
}

void ActorTable::add(ActorBase* actor)
{
    s32 isSameSerial[2];
    ActorBase** end3;
    ActorBase** actors = mActors;
    s32 freeIndex = mFreeIndex;
    if ((u32)mCapacity > (u32)freeIndex) actors = &actors[freeIndex];
    *actors = actor;
    ActorBase** freeIndex2 = (ActorBase**)mFreeIndex;
    s32 capacity = mCapacity;
    ActorBase** index = freeIndex2;
    if ((u32)capacity > (u32)(s32)index) freeIndex2 = &mActors[(s32)freeIndex2];
    ActorBase** actors2 = mActors;
    if ((u32)capacity <= (u32)(s32)index) freeIndex2 = mActors;
    s32 remainingSize = (s32)((u8*)actors2 + capacity * 4 - (s32)freeIndex2);
    s32 count = 1;
    if ((remainingSize >> 2) + 1 > 1) {
        while (*freeIndex2) {
            count++;
            freeIndex2 = &freeIndex2[1];
            mFreeIndex++;
            if ((remainingSize >> 2) + 1 <= count) break;
        }
    }
    ActorBase** end = mEnd;
    if (end > freeIndex2) freeIndex2 = end;
    s32 serial = mSerial;
    mEnd = freeIndex2;
    if (serial == 0x3FFFFF) {
        mSerial = 1;
        mIsSerialReused = true;
    } else {
        mSerial = serial + 1;
    }
    if (mIsSerialReused) {
        s32 serial2 = mSerial;
        field<s32>(isSameSerial, 0x0) = (s32)data_006E9130;
        field<s32>(isSameSerial, 0x4) = serial2;
        ActorBase** actors3 = mActors;
        ActorBase** end2 = mEnd;
        ActorBase** p2 = end2;
        if (p2 >= actors3) {
            end2 = actors3;
            if (p2 > actors3) {
                do {
                    ActorBase* end22 = *end2;
                    if (end22 && !end22->mIsDead && vcall<s32>(isSameSerial, 0x0, (s32)end22) != 0) break;
                    end2 = &end2[1];
                } while (mEnd != end2);
            }
        }
        if (end2 != mEnd) {
            do {
                s32 nextSerial = mSerial + 1;
                mSerial = nextSerial;
                if (nextSerial == 0x3FFFFF) {
                    mSerial = 1;
                    break;
                }
                field<s32>(isSameSerial, 0x4) = nextSerial;
                end3 = mEnd;
                ActorBase** actors4 = mActors;
                ActorBase** p3 = end3;
                ActorBase** p4 = actors4;
                if (p3 >= p4) {
                    if (p3 != p4) {
                        do {
                            ActorBase* actors42 = *actors4;
                            if (actors42 && !actors42->mIsDead && vcall<s32>(isSameSerial, 0x0, (s32)actors42) != 0) break;
                            actors4 = &actors4[1];
                        } while (mEnd != actors4);
                    }
                    end3 = actors4;
                }
            } while (end3 != mEnd);
        }
    }
}

ActorTable::ActorTable(sead::Heap* heap, s32 capacity)
{
    mCapacity = 0;
    mActors = NULL;
    mFreeIndex = 0;
    mEnd = NULL;
    mSerial = 1;
    mIsSerialReused = false;
    if (capacity > 0) {
        void* actors = operator new[](capacity << 2, heap, 4);
        if (actors) {
            mActors = (ActorBase**)actors;
            mCapacity = capacity;
        }
    }
    s32 capacity2 = mCapacity;
    if (capacity2 > 0) {
        s32 count = capacity2 & 1;
        s32 index = 0;
        if (count == 1) {
            index = 1;
            *mActors = NULL;
        }
        while (count < capacity2) {
            count += 2;
            mActors[index] = NULL;
            mActors[index + 1] = NULL;
            index += 2;
        }
    }
    mEnd = mActors;
}

void createWallTracerWork()
{
    sead::PtrArrayImpl* ptrArrayImpl;
    void* work = operator new(0x14858);
    if (!work) {
        ptrArrayImpl = NULL;
    } else {
        __aeabi_memclr(work, 0x14858);
        field<s32>(work, 0x0) = 0;
        field<s32>(work, 0x4) = 0;
        field<s32>(work, 0x8) = 0;
        field<s32>(work, 0xC) = 0;
        field<s32>(work, 0x10) = 0;
        field<s32>(work, 0x14) = 0;
        field<s32>(work, 0x18) = 0;
        field<s32>(work, 0x1C) = 0;
        field<s32>(work, 0x20) = 0;
        field<s32>(work, 0x24) = 0;
        field<s32>(work, 0x28) = 0;
        field<s32>(work, 0x2C) = 0x100;
        field<s32>(work, 0x30) = 0;
        if ((s32)((u8*)work + 0x34) != 0) field<s32>(work, 0x30) = (s32)((u8*)work + 0x34);
        __aeabi_vec_ctor_nocookie_nodtor((u8*)work + 0x34, (void*)&func_00436444, 0x148, 0x100);
        field<s32>(work, 0x14834) = 0;
        field<s32>(work, 0x14838) = 0;
        field<s32>(work, 0x1483C) = 0;
        field<s32>(work, 0x14840) = 0;
        field<s32>(work, 0x14844) = 0;
        field<s32>(work, 0x14848) = 0;
        field<s32>(work, 0x1484C) = 0;
        field<s32>(work, 0x14850) = 0;
        field<s32>(work, 0x14854) = 0;
        ptrArrayImpl = (sead::PtrArrayImpl*)work;
    }
    sWallTracerWork = (WallTracerWork*)ptrArrayImpl;
    void* nodes = operator new[](0x8400, NULL, 4);
    if (nodes) {
        s32 offset = 0;
        s32 i = 0xFF;
        field<s32>(ptrArrayImpl, 0xC) = (s32)nodes;
        do {
            i--;
            field<s32>(nodes, offset * 4) = (s32)((u8*)nodes + offset * 4 + 0x80);
            offset += 32;
        } while (i != 0);
        field<s32>(nodes, 0x7F80) = 0;
        field<s32>(ptrArrayImpl, 0x10) = (s32)nodes;
        ptrArrayImpl->setBuffer(0x100, (u8*)nodes + 0x8000);
    }
    sead::PtrArray<WallPolygon>* ptrArray = &sWallTracerWork->mBodyPolygons;
    void* bodyNodes = operator new[](0x8400, NULL, 4);
    if (!bodyNodes) return;
    s32 bodyOffset = 0;
    s32 j = 0xFF;
    field<s32>(ptrArray, 0xC) = (s32)bodyNodes;
    do {
        j--;
        field<s32>(bodyNodes, bodyOffset * 4) = (s32)((u8*)bodyNodes + bodyOffset * 4 + 0x80);
        bodyOffset += 32;
    } while (j != 0);
    field<s32>(bodyNodes, 0x7F80) = 0;
    field<s32>(ptrArray, 0x10) = (s32)bodyNodes;
    ptrArray->setBuffer(0x100, (u8*)bodyNodes + 0x8000);
}

void ActorCircleMgr::createInstance(sead::Heap* heap)
{
    if (!sActorCircleMgr) {
        void* memory = operator new[](0x5B0, heap, 4);
        void* mgr = memory;
        if (!mgr) {
            sActorCircleMgrDisposer = (sead::IDisposer*)mgr;
        } else {
            new (memory) ActorCircleMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sActorCircleMgrDisposer = (sead::IDisposer*)memory;
            field<s32>(mgr, 0x10) = 0;
            field<s32>(mgr, 0x14) = 0;
            field<s32>(mgr, 0x18) = 0;
            field<s32>(mgr, 0x1C) = 0;
            field<s32>(mgr, 0x20) = 0;
            if ((s32)((u8*)mgr + 0x24) != 0) {
                s32 offset = 0;
                s32 i = 0x1F;
                field<s32>(mgr, 0x1C) = (s32)((u8*)mgr + 0x24);
                do {
                    i--;
                    field<s32>(mgr, offset * 4 + 0x24) = (s32)((u8*)mgr + offset * 4 + 0x48);
                    offset += 9;
                } while (i != 0);
                field<s32>(mgr, 0x480) = 0;
                field<s32>(mgr, 0x20) = (s32)((u8*)mgr + 0x24);
                ((sead::PtrArrayImpl*)((u8*)mgr + 0x10))->setBuffer(32, (u8*)mgr + 0x4A4);
            }
            field<s32>(mgr, 0x524) = 0;
            field<s32>(mgr, 0x528) = 0;
            field<s32>(mgr, 0x52C) = 0;
            ((sead::PtrArrayImpl*)((u8*)mgr + 0x524))->setBuffer(32, (u8*)mgr + 0x530);
            memory = mgr;
        }
        sActorCircleMgr = (ActorCircleMgr*)memory;
    }
}

void ActorCircleMgr::update()
{
    s32 i = 0;
    if (mActiveCircles.mPtrNum > 0) {
        do {
            void* circle = (u32)mActiveCircles.mPtrNum > (u32)i ? mActiveCircles.mPtrs[i] : NULL;
            void** ptrs = (void**)(field<s32>(circle, 0x1C) - 1);
            field<s32>(circle, 0x1C) = (s32)ptrs;
            if ((s32)ptrs > 0) {
                i++;
            } else {
                s32 ptrNum = mCircles.mPtrNum;
                s32 activeNum = mActiveCircles.mPtrNum;
                s32 index = i;
                if ((u32)activeNum > (u32)index) ptrs = mActiveCircles.mPtrs;
                void* endedCircle = (u32)activeNum > (u32)index ? ptrs[i] : NULL;
                s32 j = 0;
                if (ptrNum > 0) {
                    void** ptrs2 = mCircles.mPtrs;
                    do {
                        if (ptrs2[j] == endedCircle) goto L25;
                        j++;
                    } while (ptrNum > j);
                }
                j = -1;
            L25:;
                s32 end = j + 1;
                if (ptrNum >= end) {
                    s32 freedIndex = j;
                    do {
                        void* ptrs3 = mCircles.mPtrs[freedIndex];
                        freedIndex++;
                        field<f32>(ptrs3, 0x0) = flt((s32)mFreeCircles);
                        mFreeCircles = (ActorCircle*)ptrs3;
                    } while (end > freedIndex);
                }
                mCircles.erase(j, 1);
                mActiveCircles.erase(i, 1);
            }
        } while (mActiveCircles.mPtrNum > i);
    }
    for (s32 k = 0; mCircles.mPtrNum > k; k++) {
        void* waitingCircle = (u32)mCircles.mPtrNum > (u32)k ? mCircles.mPtrs[k] : NULL;
        s32 framesLeft = field<s32>(waitingCircle, 0x20) - 1;
        field<s32>(waitingCircle, 0x20) = framesLeft;
        if (framesLeft == 0) {
            void* startedCircle = (u32)mCircles.mPtrNum > (u32)k ? mCircles.mPtrs[k] : NULL;
            s32 ptrNum2 = mActiveCircles.mPtrNum;
            if (ptrNum2 < mActiveCircles.mPtrNumMax) {
                mActiveCircles.mPtrs[ptrNum2] = startedCircle;
                mActiveCircles.mPtrNum++;
            }
        }
    }
}

void SceneEnvMgr::loadCommonLights()
{
    sLightMgr->loadCommon();
}

void SceneEnvMgr::loadAreaEnvs(const sead::SafeString& name)
{
    s32 value[2];
    ByamlIter root(mByaml->mRawData);
    ByamlIter entries;
    if (root.tryGetIterByKey(&entries, name.cstr())) {
        ByamlIter entry;
        s32 i = 0;
        while (entries.tryGetIterByIndex(&entry, i)) {
            if (entry.tryGetIntByKey((s32*)value, sSceneEnvScopeKeys[3].cstr())) {
                AreaSceneEnv* areaSceneEnv = findOrAddEnv(name, NULL);
                areaSceneEnv->load(&entry);
            }
            i++;
        }
    }
    addSwitchedEnvs();
    LightMgr* sLightMgr2 = sLightMgr;
    sLightMgr2->addTransition(-1);
    loadLightSets(-1);
    for (s32 j = 0; mAreaEnvNum > j; j++) {
        sLightMgr2->addTransition(j);
        loadLightSets(j);
    }
}

void SceneEnvMgr::loadScopeEnv(SceneEnvScope scope, const sead::SafeString& name)
{
    s32 value[2];
    SceneEnv* env = mScopeEnvs[safeIndex(scope, 3)];
    env->mScope = scope;
    env->reset();
    copyText_00689894(&env->mName, name, -1);
    ByamlIter root(mByaml->mRawData);
    ByamlIter entries;
    bool v5 = root.tryGetIterByKey(&entries, name.cstr());
    if (v5) {
        ByamlIter entry;
        s32 i = 0;
        for (;;) {
            bool v7 = entries.tryGetIterByIndex(&entry, i);
            if (!v7) return;
            bool v9 = entry.tryGetIntByKey((s32*)value, sSceneEnvScopeKeys[env->mScope].cstr());
            if (v9) break;
            i++;
        }
        env->load(&entry);
    }
}

void SceneEnvMgr::prepareStage(StageLocation* location)
{
    s32 switchName[19];
    mChangeFrameNum = 1;
    s32 i = 0;
    s32 switchedEnvNum = mSwitchedEnvNum;
    s32 zero_ = i;
    s32 index = i;
    if (switchedEnvNum > 0) {
        do {
            ((u32)switchedEnvNum <= (u32)index ? mSwitchedEnvs : &mSwitchedEnvs[index])->mIsSwitchedOn = zero_;
            switchedEnvNum = mSwitchedEnvNum;
            AreaSceneEnv* areaSceneEnv = (u32)switchedEnvNum <= (u32)index ? mSwitchedEnvs : &mSwitchedEnvs[index];
            if (areaSceneEnv->mScope >= cSceneEnvScope_Stage) break;
            index++;
            i++;
        } while (index < switchedEnvNum);
    }
    if ((u32)mSwitchedEnvNumMax >= (u32)i) mSwitchedEnvNum = i;
    StageInfo* stageInfo = sMapMgr->getStageInfo(location->mCourse, location->mStage);
    field<s32>(switchName, 0x4) = (s32)switchName + 0xC;
    field<s32>(switchName, 0x8) = 64;
    field<u8>(switchName, 0x4B) = zero_;
    field<s32>(switchName, 0x0) = (s32)data_006F6C44;
    copyText_00689894((sead::BufferedSafeString*)switchName, stageInfo->mName, -1);
    field<s32>(switchName, 0x0) = (s32)data_006F5C98;
    ((sead::BufferedSafeString*)switchName)->append("_SW", -1);
    loadScopeEnv(cSceneEnvScope_Stage, stageInfo->mName);
    loadEnvs(cSceneEnvScope_Stage, *(sead::SafeString*)switchName);
    loadEnvs(cSceneEnvScope_Object, *(sead::SafeString*)switchName);
    sLightMgr->prepareStage();
    mOrderNum = zero_;
    s32 j = 0;
    mAreaEnvNum = zero_;
    do {
        SceneEnv* scopeEnvs = mScopeEnvs[safeIndex(j, 3)];
        SceneEnv** p = &mActiveEnvs[safeIndex(j, 3)];
        j++;
        *p = scopeEnvs;
    } while (j < 3);
    loadAreaEnvs(stageInfo->mName);
    sFogMgr->clear();
    for (s32 k = 0; k < 2; k++) {
        s32 m = 2;
        s32 fogOffset = k * 0x13;
        do {
            sead::FixedSafeString<64>* fixedSafeString = &mActiveEnvs[safeIndex(m, 3)]->mFogs[0];
            if ((u32)k < 2) fixedSafeString = (sead::FixedSafeString<64>*)((u8*)fixedSafeString + fogOffset * 4);
            if (*fixedSafeString->mStringTop != 0) {
                s32 v19 = (u8)k;
                sead::FixedSafeString<64>* fixedSafeString2 = &mActiveEnvs[safeIndex(m, 3)]->mFogs[0];
                FogMgr* sFogMgr2 = sFogMgr;
                if ((u32)k < 2) fixedSafeString2 = (sead::FixedSafeString<64>*)((u8*)fixedSafeString2 + fogOffset * 4);
                bool isLoaded = sFogMgr2->load(v19, *fixedSafeString2);
                if (isLoaded) break;
            }
            m--;
        } while (m >= 0);
    }
}

void SceneEnvMgr::disableLights()
{
    sLightMgr->disable();
}

void SceneEnvMgr::exitStage(bool keepsLights)
{
    sLightMgr->exitStage(keepsLights);
    sFogMgr->clear();
    mAreaEnvNum = 0;
}

bool PlayerMgr::walkToExit(RoomExit* exit, sead::Vector3f* direction, f32 distance)
{
    return mStateMgr->walkToExit(exit, direction, distance);
}

void PlayerObject::resetState()
{
    mStateMgr->changeState(0);
    mStateMgr->update(mColliders, true);
}

void BgmMgr::calc()
{
    PlayerMgr** playerMgr;
    PlayerMgr* playerMgr2;
    bool v38;
    bool isScaled;
    s32 newFlags;
    bool isReadingRiddle;
    if ((s32)(mFlags & 16) == 0) {
        if ((s32)(mFlags & 4) == 0) {
            playerMgr = &sPlayerMgr;
            playerMgr2 = *playerMgr;
            if ((s32)(mFlags & 1) == 0) goto L79;
            goto L72;
        }
    } else {
        if (mPlaying.mCount != 0) {
            s32 offset = mPlaying.mOffset;
            s32 bgm0 = (s32)((u8*)mPlaying.mStartEnd.mNext + -offset);
            s32 end = (s32)((u8*)this + -offset + 0x14);
            if (bgm0 != end) {
                while (field<u8>(bgm0, 0x6A) == 0) {
                    bgm0 = field<s32>(bgm0, offset + 0x4) - offset;
                    if (bgm0 == end) goto L1D;
                }
                if ((s32)(mFlags & 4) != 0) goto L55;
                playerMgr = &sPlayerMgr;
                playerMgr2 = *playerMgr;
                if ((s32)(mFlags & 1) == 0) goto L79;
                goto L72;
            }
        }
    L1D:;
        s32 isBattleRoom = 0;
        if (mPlaying.mCount != 0) {
            s32 offset2 = mPlaying.mOffset;
            s32 end2 = (s32)((u8*)this + -offset2 + 0x14);
            Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset2);
            if ((u32)(s32)bgm != (u32)end2) {
                do {
                    bgm->resumeAfterInterruption(0x1E);
                    s32 v7 = (s32)((u8*)bgm + offset2);
                    if ((bgm->mFlags & 4) != 0) isBattleRoom = 1;
                    bgm = (Bgm*)(field<s32>(v7, 0x4) - offset2);
                } while ((u32)(s32)bgm != (u32)end2);
                if (isBattleRoom != 0) {
                    s32 offset3 = mPlaying.mOffset;
                    Bgm* bgm2 = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset3);
                    while ((u32)(s32)bgm2 != (u32)end2) {
                        if ((bgm2->mFlags & 4) == 0) bgm2->pause(0);
                        bgm2 = (Bgm*)(field<s32>(bgm2, offset3 + 0x4) - offset3);
                    }
                }
            }
        }
        mFlags &= ~0x18;
        SceneKind sceneKind = sSceneMgr->mSceneKind;
        if (sceneKind == cSceneKind_FileSelect || sceneKind == cSceneKind_Staffroll) {
            sSoundMgr->setStageSoundVolume(0, 0.0f);
            if ((s32)(mFlags & 4) == 0) {
                playerMgr = &sPlayerMgr;
                playerMgr2 = *playerMgr;
                if ((s32)(mFlags & 1) == 0) goto L79;
                goto L72;
            }
        } else {
            sSoundMgr->setStageSoundVolume(0x1E, 1.0f);
            if ((s32)(mFlags & 4) == 0) {
                playerMgr = &sPlayerMgr;
                playerMgr2 = *playerMgr;
                if ((s32)(mFlags & 1) == 0) goto L79;
                goto L72;
            }
        }
    }
L55:;
    isReadingRiddle = sSoundMgr->isReadingRiddle();
    if (!isReadingRiddle) {
        mFlags &= ~4;
        (mVolumeFaders.at(3))->set(0x78, 1.0f);
        playerMgr = &sPlayerMgr;
        playerMgr2 = *playerMgr;
        if ((s32)(mFlags & 1) != 0) goto L72;
    } else {
        playerMgr = &sPlayerMgr;
        playerMgr2 = *playerMgr;
        if ((s32)(mFlags & 1) != 0) goto L72;
    }
L79:;
    isScaled = playerMgr2->isPlayerScaled();
    if (!isScaled) {
        PlayerMgr* p3 = *playerMgr;
        if ((s32)(mFlags & 2) == 0) {
            bool v19 = p3->isUsingHintGlasses();
            if (!v19) goto LE7;
            resetFilters();
            mSoundPlayer->mLowPassFilterFrequency = -0.5f;
            mSoundPlayer->setFxSend(0, 1.0f);
            mSoundPlayer->mMainSend = -0.0f;
            (mVolumeFaders.at(0))->set(0xA, 0.7f);
            newFlags = mFlags | 2;
        } else {
            bool v26 = p3->isUsingHintGlasses();
            if (v26) goto LE7;
            resetFilters();
            newFlags = mFlags & ~2;
        }
        mFlags = newFlags;
        goto LE7;
    }
    mSoundPlayer->setBiquadFilter(2, 0.7f);
    mSoundPlayer->mLowPassFilterFrequency = 0.0f;
    mSoundPlayer->setFxSend(0, 1.0f);
    mSoundPlayer->setFxSend(1, 1.0f);
    mSoundPlayer->mMainSend = -0.1f;
    (mVolumeFaders.at(0))->set(0xA, 0.8f);
    mFlags = mFlags & ~2 | 1;
    if (mPlaying.mCount != 0) {
        s32 offset4 = mPlaying.mOffset;
        s32 end3 = (s32)((u8*)this + -offset4 + 0x14);
        Bgm* bgm3 = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset4);
        while ((u32)(s32)bgm3 != (u32)end3) {
            bgm3->setSurroundPan(0.25f);
            bgm3 = (Bgm*)(field<s32>(bgm3, offset4 + 0x4) - offset4);
        }
    }
    sSoundMgr->setEnvFrontBypass(false);
    goto LE7;
L72:;
    v38 = playerMgr2->isPlayerScaled();
    if (!v38) resetFilters();
LE7:;
    mStateMachine.execute();
    if (mBattleRoomEndTimer > 0) {
        bool isBattleRoomPlaying = isPlayingAnyOf(4);
        if (!isBattleRoomPlaying) {
            resumeAll(0x78);
            cancelPrepared(8);
            mBattleRoomEndTimer = 0;
        } else {
            s32 framesLeft = mBattleRoomEndTimer - 1;
            mBattleRoomEndTimer = framesLeft;
            if (framesLeft == 0 && stop(4, -1, 5, false)) startAfterBattleRoom();
        }
    }
}

void SoundMgr::onStageSwitch()
{
    mSndObjPool->stopForStageChange(0x1E);
    updateStageBgm(true);
    mSourceMgr->blockSE();
}

void MessageMgr::update()
{
    mFlowMgr->update();
}

void SndObjPool::stopForStageChange(s32 fadeFrames)
{
    sead::OffsetListHead* count = (sead::OffsetListHead*)mUsed.mCount;
    if (count) {
        s32 offset = mUsed.mOffset;
        SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 v = field<s32>(sndObj, offset + 0x4);
        count = &mUsed;
        s32 v2 = (s32)((u8*)count + -offset);
        while ((u32)(s32)sndObj != (u32)v2) {
            if (sndObj->isActive()) {
                count = (sead::OffsetListHead*)(sSoundMgr->getPlayerId(sndObj->getSoundId()) + (s32)(s32)0xFBFFFFFE);
                switch ((s32)count) {
                case 0: case 1: case 3: case 4: case 5: case 8:
                    goto L30;
                case 2: case 6: case 7: default:
                    sndObj->stop(fadeFrames);
                    if (fadeFrames != 0) goto L30;
                    break;
                }
            }
            free(sndObj);
        L30:;
            sndObj = (SndObj*)(v - offset);
            v = field<s32>(v, 0x4);
        }
    }
}

bool SceneCameraParam::load(ByamlIter* root, const char* name)
{
    s32 i;
    ByamlIter iter;
    bool isFound = root->tryGetIterByKey(&iter, name);
    if (isFound) {
        for (i = 0; i < 9; i++) {
            if (!iter.tryGetFloatByIndex((f32*)((u8*)this + i * 4), i)) {
                field<s32>(this, i * 4) = ((s32*)&sDefaultCameraParam)[i];
                break;
            }
        }
        s32 index = i + 1;
        s32 hasHeightFixed = iter.tryGetBoolByIndex(&mIsHeightFixed, i);
        if (hasHeightFixed == 0) index--;
        s32 angleIndex = index;
        s32 index2 = index + 1;
        if (hasHeightFixed == 0) mIsHeightFixed = false;
        s32 hasAngleFixed = iter.tryGetBoolByIndex(&mIsAngleFixed, angleIndex);
        if (hasAngleFixed == 0) index2--;
        s32 stereoIndex = index2;
        if (hasAngleFixed == 0) mIsAngleFixed = false;
        if (!iter.tryGetBoolByIndex((bool*)&mIsRealStereo, stereoIndex)) mIsRealStereo = 0;
        isFound = true;
        mIsDefault = false;
    }
    return isFound;
}

void ShadowLinkPacket::set(ShadowLinkEntry* entry)
{
    mBits = 0;
    field<s32>(this, 0x4) = 0;
    field<s32>(this, 0x8) = 0;
    field<s32>(this, 0xC) = 0;
    field<s32>(this, 0x10) = 0;
    field<s32>(this, 0x14) = 0;
    field<s32>(this, 0x18) = 0;
    field<s32>(this, 0x1C) = 0;
    field<s32>(this, 0x20) = 0;
    field<s32>(this, 0x24) = 0;
    field<s32>(this, 0x28) = 0;
    field<s32>(this, 0x2C) = 0;
    field<s32>(this, 0x30) = 0;
    mVersionFlags = 0;
    mCrc = 0;
    ((ShadowLinkSaveData*)this)->setProfile(entry);
    field<u16>(this, 0x34) = 3;
    s32 swordFlags = 0x20000000 & entry->mHasPowerUpSword << 0x1D | mVersionFlags & ~0x20000000;
    mVersionFlags = swordFlags;
    s32 ganbariFlags = swordFlags & ~0x40000000 | 0x40000000 & entry->mHasGanbariPowerUp << 0x1E;
    mVersionFlags = ganbariFlags;
    mVersionFlags = ganbariFlags & 0x7FFFFFFF | entry->mHasBadgeBee << 0x1F;
    mCrc = calcCrc32(this, 0x38, -1);
}

void EffectSystem::unloadResources()
{
    for (s32 i = 0; mResourceNum > i; i++) {
        s32 v = (u32)mResourceNum > (u32)i ? field<s32>(this, 0x30) + (i << 3) : field<s32>(this, 0x30);
        if (field<s32>(v, 0x4) != 0) {
            mSystem->clearResource(NULL, i);
            field<s32>((u32)mResourceNum > (u32)i ? field<s32>(this, 0x30) + (i << 3) : field<s32>(this, 0x30), 0x4) = 0;
        }
    }
}

void PlayerMgr::finishRoomChangeEvent()
{
    mStateMgr->mRoomChangeEvent->finish(true);
}

void MiniGameMgr::reset()
{
    mFlags &= ~1;
    MiniGameMgr::clearSaveData((void*)mRecords);
}

void MiniGameMgr::clearSaveData(void* data)
{
    __aeabi_memclr(data, 0x60);
}

void ActorShapeTable::load(ByamlIter* iter)
{
    const char* b204c;
    s32 b2048;
    s32 b1054;
    s32 byamlIter4[2];
    s32 b40;
    s32 damage;
    s32 size11;
    s32 size15;
    s32 size5;
    ByamlIter general;
    bool v = iter->tryGetIterByKey(&general, "General");
    if (v) ((ActorGeneralParam*)&mIsValid)->load(&general);
    ByamlIter byamlIter3;
    bool v5 = iter->tryGetIterByKey(&byamlIter3, "Collision");
    if (v5) {
        s32 size = byamlIter3.getSize();
        if (size <= 4) size = 4;
        s32 shapeNum = size;
        s32 i = 0;
        do {
            ByamlIter byamlIter2;
            bool v8 = byamlIter3.tryGetIterByIndex(&byamlIter2, i);
            if (v8) {
                ActorShapeParam* shape = &mShapes[i];
                shape->unk2 = 1;
                b40 = 0;
                byamlIter2.tryGetIntByKey(&b40, "Type");
                shape->mType = b40;
                new (((ByamlIter*)byamlIter4)) ByamlIter();
                bool v12 = byamlIter2.tryGetIterByKey(((ByamlIter*)byamlIter4), "Scale");
                if (v12) {
                    s32 j = 0;
                    s32 size3 = ((ByamlIter*)byamlIter4)->getSize();
                    if (size3 > 0) {
                        do {
                            ((ByamlIter*)byamlIter4)->tryGetFloatByIndex((f32*)((u8*)shape + j * 4 + 0x4), j);
                            j++;
                            size5 = ((ByamlIter*)byamlIter4)->getSize();
                        } while (size5 > j);
                    }
                }
            }
            i++;
        } while (i < shapeNum);
    }
    ByamlIter byamlIter6;
    bool v16 = iter->tryGetIterByKey(&byamlIter6, "Shadow");
    if (v16) {
        s32 size7 = byamlIter6.getSize();
        s32 shadowNum = size7 <= 4 ? 4 : size7;
        s32 k = 0;
        do {
            ByamlIter byamlIter;
            bool v19 = byamlIter6.tryGetIterByIndex(&byamlIter, k);
            if (v19) {
                ActorShadowParam* shadow = &mShadows[k];
                shadow->mIsValid = true;
                shadow->unk3 = 0;
                byamlIter.tryGetBoolByKey((bool*)&shadow->unk3, "IsXlu");
                b1054 = 0;
                byamlIter.tryGetIntByKey(&b1054, "Type");
                shadow->mKind = b1054;
                ByamlIter byamlIter8;
                bool v25 = byamlIter.tryGetIterByKey(&byamlIter8, "Scale");
                if (v25) {
                    s32 m = 0;
                    s32 size9 = byamlIter8.getSize();
                    if (size9 > 0) {
                        do {
                            byamlIter8.tryGetFloatByIndex((f32*)((u8*)shadow + m * 4 + 0x4), m);
                            m++;
                            size11 = byamlIter8.getSize();
                        } while (size11 > m);
                    }
                }
                ByamlIter byamlIter7;
                bool v29 = byamlIter.tryGetIterByKey(&byamlIter7, "Offset");
                if (v29) {
                    s32 n = 0;
                    s32 size13 = byamlIter7.getSize();
                    if (size13 > 0) {
                        do {
                            byamlIter7.tryGetFloatByIndex((f32*)((u8*)shadow + n * 4 + 0x10), n);
                            n++;
                            size15 = byamlIter7.getSize();
                        } while (size15 > n);
                    }
                }
            }
            k++;
        } while (k < shadowNum);
    }
    ByamlIter byamlIter9;
    bool v33 = iter->tryGetIterByKey(&byamlIter9, "Reaction");
    if (v33) {
        s32 size17 = byamlIter9.getSize();
        if (size17 <= 4) size17 = 4;
        s32 hitAttrNum = size17;
        s32 hitAttrIndex = 0;
        do {
            ByamlIter byamlIter5;
            bool v37 = byamlIter9.tryGetIterByIndex(&byamlIter5, hitAttrIndex);
            if (v37) {
                HitAttr* hitAttr = &mHitAttrs[hitAttrIndex];
                hitAttr->mIsValid = 1;
                b2048 = 0;
                b204c = NULL;
                bool v39 = byamlIter5.tryGetIntByKey(&b2048, "A_Attack");
                if (v39) hitAttr->mAttack = b2048;
                bool v41 = byamlIter5.tryGetStringByKey(&b204c, "A_Damage");
                if (v41) {
                    const char* damageName = b204c;
                    new (((ByamlIter*)byamlIter4)) sead::SafeString(damageName);
                    hitAttr->mDamage = getReactionDamageIndex(damageName);
                }
                bool v43 = byamlIter5.tryGetStringByKey(&b204c, "A_DmgAttr");
                if (v43) {
                    const char* damageAttrName = b204c;
                    new (((ByamlIter*)byamlIter4)) sead::SafeString(damageAttrName);
                    hitAttr->mDamageAttr = getReactionDamageAttrIndex(damageAttrName);
                }
                bool v45 = byamlIter5.tryGetStringByKey(&b204c, "A_Weapon");
                if (v45) {
                    const char* weaponName = b204c;
                    new (((ByamlIter*)byamlIter4)) sead::SafeString(weaponName);
                    hitAttr->mWeapon = getReactionWeaponIndex(weaponName);
                }
                bool v47 = byamlIter5.tryGetStringByKey(&b204c, "A_Group");
                if (v47) {
                    const char* groupName = b204c;
                    new (((ByamlIter*)byamlIter4)) sead::SafeString(groupName);
                    hitAttr->mLayer = getReactionGroupIndex(groupName);
                }
                bool v49 = byamlIter5.tryGetIntByKey(&b2048, "D_Life");
                if (v49) hitAttr->mLife = b2048;
                bool v51 = byamlIter5.tryGetStringByKey(&b204c, "D_Release");
                if (v51) {
                    const char* releaseName = b204c;
                    new (((ByamlIter*)byamlIter4)) sead::SafeString(releaseName);
                    hitAttr->mDropTable = getReactionReleaseIndex(releaseName);
                }
                s32 weapon = 0;
                do {
                    damage = 0;
                    getReactionWeaponName((sead::SafeString*)((ByamlIter*)byamlIter4), weapon);
                    byamlIter5.tryGetIntByKey(&damage, ((sead::SafeString*)((ByamlIter*)byamlIter4))->cstr());
                    s16* damages = &hitAttr->mDamages[safeIndex(weapon, 0x12)];
                    weapon++;
                    *damages = damage;
                } while (weapon < 0x12);
            }
            hitAttrIndex++;
        } while (hitAttrIndex < hitAttrNum);
    }
}

void ActorShapeTable::loadFromArchive(ArchiveResource* archive)
{
    sead::FormatFixedSafeString<64> fileName("%s.byaml", ((sead::SafeString*)this)->cstr());
    s32 fileIndex = ((sead::SharcArchiveRes&)*archive).convertPathToEntryIdImpl(fileName);
    if (fileIndex >= 0) {
        u8* file = ((sead::SharcArchiveRes&)*archive).getFileFastImpl(fileIndex, NULL);
        if (file) {
            ByamlIter iter(file);
            load(&iter);
        }
    }
}

void SceneCameraParamMgr::selectStage()
{
    StageMgr* sStageMgr2 = sStageMgr;
    Course course = sStageMgr2->mLocation.mCourse;
    s32 stage = sStageMgr2->mLocation.mStage;
    s32 courseParams = (s32)((u8*)this + course * 20);
    s32 param = (u32)field<s32>(courseParams, 0x38) > (u32)stage ? field<s32>(field<s32>(courseParams, 0x40), stage * 4) : 0;
    f32 x = field<f32>(param, 0x4);
    f32 x2 = field<f32>(param, 0x8);
    f32 x3 = field<f32>(param, 0xC);
    f32 x4 = field<f32>(param, 0x10);
    f32 x5 = field<f32>(param, 0x14);
    f32 x6 = field<f32>(param, 0x18);
    f32 x7 = field<f32>(param, 0x1C);
    mParam.mAngleX = field<f32>(param, 0x0);
    field<f32>(this, 0x14) = x;
    field<f32>(this, 0x18) = x2;
    field<f32>(this, 0x1C) = x3;
    field<f32>(this, 0x20) = x4;
    mParam.mLevelDistance = x5;
    mParam.mDistance = x6;
    mParam.mStereoFactor = x7;
    s32 v3 = field<s32>(param, 0x24);
    mParam.mFovy = field<s32>(param, 0x20);
    field<s32>(this, 0x34) = v3;
}

void SceneCameraParamMgr::createInstance(sead::Heap* heap)
{
    if (!sSceneCameraParamMgr) {
        void* sceneCameraParamMgr = operator new[](0x5B0, heap, 4);
        void* p = sceneCameraParamMgr;
        if (!p) {
            sSceneCameraParamMgrDisposer = (sead::IDisposer*)p;
        } else {
            new (sceneCameraParamMgr) SceneCameraParamMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sSceneCameraParamMgrDisposer = (sead::IDisposer*)sceneCameraParamMgr;
            sceneCameraParamMgr = (void*)new (p) SceneCameraParamMgr();
        }
        sSceneCameraParamMgr = (SceneCameraParamMgr*)sceneCameraParamMgr;
    }
}

SceneCameraParamMgr::SceneCameraParamMgr()
{
    GameLoadArg path;
    void* param;
    memcpy(&mParam, (void*)&sDefaultCameraParam, 0x24);
    mParam.mIsHeightFixed = true;
    mParam.mIsAngleFixed = true;
    mParam.mIsRealStereo = 0;
    mParam.mIsDefault = true;
    memcpy(&mFlatReal, (void*)&sDefaultCameraParam, 0x24);
    mFlatReal.mIsHeightFixed = true;
    mFlatReal.mIsAngleFixed = true;
    mFlatReal.mIsRealStereo = 0;
    mFlatReal.mIsDefault = true;
    memcpy(&mFlatAppl, (void*)&sDefaultCameraParam, 0x24);
    mFlatAppl.mIsHeightFixed = true;
    mFlatAppl.mIsAngleFixed = true;
    mFlatAppl.mIsRealStereo = 0;
    mFlatAppl.mIsDefault = true;
    memcpy(&mFlatApplField, (void*)&sDefaultCameraParam, 0x24);
    mFlatApplField.mIsHeightFixed = true;
    mFlatApplField.mIsAngleFixed = true;
    mFlatApplField.mIsRealStereo = 0;
    mFlatApplField.mIsDefault = true;
    new (&path) sead::SafeString((const char*)data_006C57E0);
    path.mInstanceHeap = NULL;
    path.mLoadDataHeap = NULL;
    path.mInstanceAlignment = 32;
    path.mLoadDataAlignment = 0;
    path.mLoadDataBuffer = NULL;
    path.mLoadDataBufferSize = 0;
    new (&path.mFolder) sead::SafeString("World");
    path.mFactory = NULL;
    path.mLevel = 7;
    path.mArchive = 4;
    path.mPath.mStringTop = "Byaml/CameraParamStage.byaml";
    path.mCopiesData = false;
    path.unk36 = 0xF;
    path.mDevice = NULL;
    path.mDivSize = 0;
    path.mIsUnlisted = true;
    GameResource* gameResource = sGameResourceMgr->load(&path);
    ByamlIter root(gameResource->mRawData);
    if (!mFlatAppl.load(&root, "FlatAppl")) {
        memcpy(&mFlatAppl, (void*)&sDefaultCameraParam, 0x24);
        mFlatAppl.mIsHeightFixed = true;
        mFlatAppl.mIsAngleFixed = true;
        mFlatAppl.mIsRealStereo = 0;
        mFlatAppl.mIsDefault = true;
    }
    if (!mFlatApplField.load(&root, "FlatApplField")) {
        memcpy(&mFlatApplField, (void*)&sDefaultCameraParam, 0x24);
        mFlatApplField.mIsHeightFixed = true;
        mFlatApplField.mIsAngleFixed = true;
        mFlatApplField.mIsRealStereo = 0;
        mFlatApplField.mIsDefault = true;
    }
    if (!mFlatReal.load(&root, "FlatReal")) {
        memcpy(&mFlatReal, (void*)&sDefaultCameraParam, 0x24);
        mFlatReal.mIsHeightFixed = true;
        mFlatReal.mIsAngleFixed = true;
        mFlatReal.mIsRealStereo = 0;
        mFlatReal.mIsDefault = true;
    }
    for (s32 i = 0; i < 64; i++) {
        s32 stageNum = sMapMgr->mCourseInfos[i].mStageNum;
        if (stageNum > 0) {
            s32 params = (s32)((u8*)this + i * 20);
            void* nodes = operator new[](stageNum * 0x2C, NULL, 4);
            if (nodes) {
                field<s32>(params, 0x44) = (s32)nodes;
                if (stageNum - 1 > 0) {
                    s32 offset = 0;
                    s32 nodesLeft = stageNum - 1;
                    do {
                        nodesLeft--;
                        field<s32>(nodes, offset * 4) = (s32)((u8*)nodes + offset * 4 + 0x28);
                        offset += 0xA;
                    } while (nodesLeft != 0);
                }
                field<s32>(nodes, stageNum * 40 - 0x28) = 0;
                field<s32>(params, 0x48) = (s32)nodes;
                ((sead::PtrArrayImpl*)(params + 0x38))->setBuffer(stageNum, (u8*)nodes + stageNum * 40);
            }
            for (s32 j = 0; j < stageNum; j++) {
                const char* stageName = sMapMgr->getStageInfo(i, j)->mName.cstr();
                if (field<s32>(params, 0x38) >= field<s32>(params, 0x3C)) {
                    param = NULL;
                } else {
                    param = (void*)field<s32>(params, 0x44);
                    if (param) {
                        field<s32>(params, 0x44) = field<s32>(param, 0x0);
                        memcpy(param, (void*)&sDefaultCameraParam, 0x24);
                        field<u8>(param, 0x24) = 1;
                        field<u8>(param, 0x25) = 1;
                        field<u8>(param, 0x26) = 0;
                        field<u8>(param, 0x27) = 1;
                    }
                    s32 paramNum = field<s32>(params, 0x38);
                    if (paramNum < field<s32>(params, 0x3C)) {
                        field<s32>(field<s32>(params, 0x40), paramNum * 4) = (s32)param;
                        field<s32>(params, 0x38)++;
                    }
                }
                if (!((SceneCameraParam*)param)->load(&root, stageName)) {
                    memcpy(param, (void*)&sDefaultCameraParam, 0x24);
                    field<u8>(param, 0x24) = 1;
                    field<u8>(param, 0x25) = 1;
                    field<u8>(param, 0x26) = 0;
                    field<u8>(param, 0x27) = 1;
                }
            }
        }
    }
    memcpy(&mParam, (void*)&sDefaultCameraParam, 0x24);
    mParam.mIsHeightFixed = true;
    mParam.mIsAngleFixed = true;
    mParam.mIsRealStereo = 0;
    mParam.mIsDefault = true;
}

void CameraLimitAreaMgr::clear()
{
    s32 i = 0;
    if (mAreas.mPtrNum > 0) {
        do {
            void* ptrs = mAreas.mPtrs[i];
            i++;
            field<s32>(ptrs, 0x0) = (s32)mFreeAreas;
            mFreeAreas = ptrs;
        } while (mAreas.mPtrNum > i);
    }
    mAreas.mPtrNum = 0;
}

void CameraLimitAreaMgr::createInstance(sead::Heap* heap)
{
    if (!sCameraLimitAreaMgr) {
        void* p = operator new[](0x228, heap, 4);
        void* p2 = p;
        if (!p2) {
            sCameraLimitAreaMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) CameraLimitAreaMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sCameraLimitAreaMgrDisposer = (sead::IDisposer*)p;
            new (p2) CameraLimitAreaMgr();
            p = p2;
        }
        sCameraLimitAreaMgr = (CameraLimitAreaMgr*)p;
    }
}

CameraLimitAreaMgr::CameraLimitAreaMgr()
{
    GameLoadArg gameLoadArg;
    mAreas.mPtrNum = 0;
    mAreas.mPtrNumMax = 0;
    mAreas.mPtrs = NULL;
    mFreeAreas = NULL;
    mAreaWork = NULL;
    if (&unk24) {
        s32 v = 0;
        s32 i = 0x3F;
        mFreeAreas = &unk24;
        do {
            i--;
            field<s32>(this, v * 4 + 0x24) = (s32)((u8*)this + v * 4 + 0x28);
            v++;
        } while (i != 0);
        unk120 = 0;
        mAreaWork = &unk24;
        mAreas.setBuffer(64, (void*)mAreaBuffer);
    }
    gameLoadArg.mInstanceHeap = NULL;
    new (&gameLoadArg) sead::SafeString((const char*)data_006C57E0);
    gameLoadArg.mLoadDataHeap = NULL;
    gameLoadArg.mInstanceAlignment = 32;
    gameLoadArg.mLoadDataAlignment = 0;
    gameLoadArg.mLoadDataBuffer = NULL;
    gameLoadArg.mLoadDataBufferSize = 0;
    gameLoadArg.mFactory = NULL;
    gameLoadArg.mDevice = NULL;
    gameLoadArg.mDivSize = 0;
    new (&gameLoadArg.mFolder) sead::SafeString("World");
    gameLoadArg.mLevel = 7;
    gameLoadArg.mArchive = 4;
    gameLoadArg.mCopiesData = true;
    gameLoadArg.mIsUnlisted = true;
    gameLoadArg.mPath.mStringTop = "Byaml/CameraLimitArea.byaml";
    gameLoadArg.unk36 = 0xF;
    mByaml = sGameResourceMgr->load(&gameLoadArg);
}

void loadMadeUpEntry(ShadowLinkEntry* entry, s32 index)
{
    MessageInfo message;
    const char16* playerName = NULL;
    const char16* userName = playerName;
    if (sMessageMgr) {
        message.mSize = 0;
        message.mIndex = -1;
        message.mText = NULL;
        message.mFile = NULL;
        sead::FixedSafeString<32> label;
        label.format("%s%02d", sMadeUpPlayerNamePrefix.cstr(), index);
        if (sMessageMgr->getMessage(&message, sMadeUpMessageFile, label)) playerName = message.mText;
        if (sMessageMgr->getMessage(&message, sMadeUpMessageFile, sMadeUpUserNameLabel)) userName = message.mText;
    }
    memcpy(entry, &sMadeUpEntries[index], 64);
    if (playerName) entry->setPlayerName(playerName);
    if (!userName) return;
    entry->setUserName(userName);
}

// The one with the highest reward that is not above the given one.
void makeUpPacket(ShadowLinkPacket* packet, s32 maxReward)
{
    s32 entry[16];
    field<s32>(((ShadowLinkEntry*)entry), 0xC) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x20) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x34) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x0) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x4) = 0;
    ((ShadowLinkEntry*)entry)->mItemLevelX = 1;
    field<s32>(((ShadowLinkEntry*)entry), 0x8) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x10) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x14) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x18) = 0;
    ((ShadowLinkEntry*)entry)->mItemLevelY = 1;
    s32 best = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x1C) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x24) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x28) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x2C) = 0;
    ((ShadowLinkEntry*)entry)->mItemX = cShadowLinkItem_None;
    s32 smallestDifference = 0x3E7;
    s32 index = best;
    field<s32>(((ShadowLinkEntry*)entry), 0x30) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x38) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x3C) = 0;
    ((ShadowLinkEntry*)entry)->mRoom = -1;
    ((ShadowLinkEntry*)entry)->mItemY = cShadowLinkItem_None;
    do {
        memcpy(((ShadowLinkEntry*)entry), &sMadeUpEntries[index], 64);
        s32 difference = maxReward - ((ShadowLinkEntry*)entry)->getReward();
        if (difference >= 0 && smallestDifference >= difference) {
            best = index;
            if (difference == 0) break;
            smallestDifference = difference;
        }
        index++;
    } while (0x14 > index);
    loadMadeUpEntry(((ShadowLinkEntry*)entry), best);
    packet->set(((ShadowLinkEntry*)entry));
}

// Number 5 comes only for players whose own reward is 999.
void makeUpRandomPacket(ShadowLinkPacket* packet, bool allowsAll)
{
    s32 entry[17];
    u32 index = sPadMgr->mRandom.getU32(0x14);
    if (!allowsAll && (s32)index == 5) index = sPadMgr->mRandom.getU32(5);
    field<s32>(((ShadowLinkEntry*)entry), 0xC) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x20) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x34) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x0) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x4) = 0;
    ((ShadowLinkEntry*)entry)->mItemLevelX = 1;
    field<s32>(((ShadowLinkEntry*)entry), 0x8) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x10) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x14) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x18) = 0;
    ((ShadowLinkEntry*)entry)->mItemLevelY = 1;
    field<s32>(((ShadowLinkEntry*)entry), 0x1C) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x24) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x28) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x2C) = 0;
    ((ShadowLinkEntry*)entry)->mItemX = cShadowLinkItem_None;
    field<s32>(((ShadowLinkEntry*)entry), 0x30) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x38) = 0;
    field<s32>(((ShadowLinkEntry*)entry), 0x3C) = 0;
    ((ShadowLinkEntry*)entry)->mItemY = cShadowLinkItem_None;
    ((ShadowLinkEntry*)entry)->mRoom = -1;
    loadMadeUpEntry(((ShadowLinkEntry*)entry), index);
    packet->set(((ShadowLinkEntry*)entry));
}

void initIndexTable()
{
    for (s32 i = 0; i < 0x100; i++) {
        sIndexTable[i] = i;
    }
}

// The polygons of a square and of a box, for shapes of the kinds 5 and 7 to 9.
void createShapePolygons()
{
    s32 bc8[25];
    s32 corners[9];
    f32 x;
    s32 shape = 0;
    for (;;) {
        ShapeTriangles* entry = &sShapeTriangles[shape];
        if (!entry->mTriangles) {
            if (shape == 5) {
                if ((data_00709DC8 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00709DC8) != 0) {
                    sPlaneCorners[0] = -1000.0f;
                    sPlaneCorners[1] = -1000.0f;
                    sPlaneCorners[2] = 0.0f;
                    sPlaneCorners[3] = 1000.0f;
                    sPlaneCorners[4] = -1000.0f;
                    sPlaneCorners[5] = 0.0f;
                    sPlaneCorners[6] = -1000.0f;
                    sPlaneCorners[7] = 1000.0f;
                    sPlaneCorners[8] = 0.0f;
                    sPlaneCorners[9] = 1000.0f;
                    sPlaneCorners[10] = 1000.0f;
                    sPlaneCorners[11] = 0.0f;
                    sPlaneCorners[12] = -1000.0f;
                    sPlaneCorners[13] = 1000.0f;
                    sPlaneCorners[14] = 0.0f;
                    sPlaneCorners[15] = 1000.0f;
                    sPlaneCorners[16] = -1000.0f;
                    sPlaneCorners[17] = 0.0f;
                }
                for (s32 triangle = 0; triangle < 2; triangle++) {
                    sPlaneTriangles[triangle].set((sead::Vector3f*)&sPlaneCorners[triangle * 9], &sead::Vector3f::ez);
                }
                shape++;
                entry->mNum = 2;
                entry->mTriangles = &sPlaneTriangles[0];
                continue;
            }
            if (shape == 7 || shape == 8 || shape == 9) {
                __aeabi_vec_ctor_nocookie_nodtor(bc8, (void*)&constructVector3f, 0xC, 8);
                __aeabi_vec_ctor_nocookie_nodtor(corners, (void*)&constructVector3f, 0xC, 3);
                for (s32 boxTriangle = 0; boxTriangle < 0xC; boxTriangle++) {
                    s32 cornerOffset = boxTriangle * 3;
                    u16* p3 = &sBoxCornerIndices[cornerOffset];
                    u16 p32 = *p3;
                    sead::Vector3f* vector3f = &sBoxCorners[p32];
                    field<s32>(corners, 0x0) = bits(vector3f->x);
                    field<s32>(corners, 0x4) = bits(vector3f->y);
                    field<s32>(corners, 0x8) = bits(vector3f->z);
                    u16 p33 = p3[1];
                    sead::Vector3f* vector3f2 = &sBoxCorners[p33];
                    field<s32>(corners, 0xC) = bits(vector3f2->x);
                    field<s32>(corners, 0x10) = bits(vector3f2->y);
                    field<s32>(corners, 0x14) = bits(vector3f2->z);
                    u16 p34 = p3[2];
                    sead::Vector3f* vector3f3 = &sBoxCorners[p34];
                    field<s32>(corners, 0x18) = bits(vector3f3->x);
                    field<s32>(corners, 0x1C) = bits(vector3f3->y);
                    field<s32>(corners, 0x20) = bits(vector3f3->z);
                    sBoxTriangles[boxTriangle].set((sead::Vector3f*)corners, (sead::Vector3f*)((cornerOffset << 2) + (s32)sBoxNormals));
                }
                entry->mNum = 0xC;
                entry->mTriangles = &sBoxTriangles[0];
            }
        }
        shape++;
        if (shape >= 0xD) break;
    }
}

// State 1 is the map of the weather vanes, 2 the same when a new one is added; step 9 closes it.
void MainSystemBase::closeWarpMap()
{
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap && (u8)fieldMap->mState == 3 && (u8)fieldMap->mNextState == 3) fieldMap->skipWarpAnimations();
    mBaseAnim.mLayout = mLayout;
    mBaseAnim.mIndex = 0x12;
    mBaseAnim.mMode = 0;
    mBaseAnim.showFirstFrame();
    s8 state = mStateMachine.mState;
    if (state == 1 || state == 2) mStepMachine.change(9);
}

void xlink::SystemELink::addResource(void* resource)
{
    mResourceBuffer->add(resource);
}

s32 xlink::ResourceBuffer::add(void* resource)
{
    void** p;
    s32 resourceNum = mResourceNum;
    s32 i = 0;
    if (resourceNum > 0) {
        void** resources = mResources;
        for (;;) {
            p = &resources[i];
            if (!*p) break;
            i++;
            if (resourceNum <= i) return -1;
        }
        *p = resource;
        return i;
    }
    return -1;
}

void xlink::SystemELink::removeResource(s32 index)
{
    mResourceBuffer->remove(index);
}

void xlink::SystemSLink::addResource(void* resource)
{
    mResourceBuffer->addForSound(resource);
}

void CollisionMgr::createInstance(sead::Heap* heap)
{
    if (!sCollisionMgr) {
        void* p = operator new[](0xBFA8, heap, 4);
        void* p2 = p;
        if (!p2) {
            sCollisionMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) CollisionMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sCollisionMgrDisposer = (sead::IDisposer*)p;
            new (p2) CollisionMgr();
            p = p2;
        }
        sCollisionMgr = (CollisionMgr*)p;
    }
}

CollisionMgr::CollisionMgr()
{
    mGlobalLists.mRoom = -1;
    mGlobalLists.unk100[0] = 0;
    mIsCheckStopped = false;
    unkBF4D[0] = 0;
    field<KclResourceFactory*>(&mKclResourceFactory, 0x18) = &mKclResourceFactory;
    field<void*>(&mKclResourceFactory, 0x1C) = NULL;
    initIndexTable();
    createWallTracerWork();
    createShapePolygons();
    sResourceMgr->registerFactory(&mKclResourceFactory, "kcl");
    sKclResourceFactory = &mKclResourceFactory;
    mActiveListsOffset = 0x104;
}

void MapMgr::createInstance(sead::Heap* heap)
{
    if (!sMapMgr) {
        void* p = operator new[](0x7AC0, heap, 4);
        void* p2 = p;
        if (!p2) {
            sMapMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) MapMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sMapMgrDisposer = (sead::IDisposer*)p;
            new (p2) MapMgr();
            p = p2;
        }
        sMapMgr = (MapMgr*)p;
    }
}

// MapMgr's copy of the stage's info ends before the flags: what is shown as mStageInfo.mFlags is the root of the tree of icons.
void MapMgr::loadMapIcons()
{
    f32 value[2];
    GameLoadArg path;
    s32 key[11];
    const char* name;
    f32 x;
    s8 v11;
    S_00687F18__18* icon;
    (s32&)value[1] = (s32)data_006F5988;
    new (&path) sead::SafeString((const char*)data_006C57E0);
    path.mInstanceHeap = NULL;
    path.mLoadDataHeap = NULL;
    path.mInstanceAlignment = 32;
    path.mLoadDataAlignment = 0;
    path.mDevice = NULL;
    s32 value2 = bits(value[1]);
    path.mLoadDataBuffer = NULL;
    path.mLoadDataBufferSize = 0;
    path.mFactory = NULL;
    path.mDivSize = 0;
    field<s32>(&path, 0x2C) = value2;
    path.mFolder.mStringTop = "World";
    path.mLevel = 7;
    path.mPath.mStringTop = "Byaml/MapIcon.byaml";
    path.mArchive = 4;
    path.unk36 = 0;
    path.mCopiesData = false;
    path.mIsUnlisted = true;
    GameResource* gameResource = sGameResourceMgr->load(&path);
    ByamlIter iter(gameResource->mRawData);
    s32 size = iter.getSize();
    s32 i = 0;
    if (size > 0) {
        field<s32>(key, 0x28) = (s32)&mStageInfo.mFlags;
        field<s32>(key, 0x18) = (s32)data_006F4F70;
        do {
            ByamlIter entry;
            if (iter.tryGetIterByIndex(&entry, i)) {
                name = NULL;
                if (entry.tryGetStringByKey(&name, "Name")) {
                    f32 frame = 0.0f;
                    f32 iconX = sVector2Zero.x;
                    f32 y = sVector2Zero.y;
                    ByamlIter values;
                    if (entry.tryGetIterByKey(&values, "Param")) {
                        value[0] = frame;
                        if (values.tryGetFloatByIndex((f32*)value, 0)) frame = value[0];
                        if (values.tryGetFloatByIndex((f32*)value, 1)) iconX = value[0];
                        if (values.tryGetFloatByIndex((f32*)value, 2)) y = value[0];
                    }
                    sead::StrTreeMap* strTreeMap = (sead::StrTreeMap*)field<s32>(key, 0x28);
                    f32 name2 = flt((s32)name);
                    field<f32>(key, 0x0) = value[1];
                    field<f32>(key, 0x4) = name2;
                    if (strTreeMap->mCapacity <= strTreeMap->mSize) {
                        sead::StrTreeMapNode* root = strTreeMap->mRoot;
                        if (root) {
                        LAE:;
                            for (;;) {
                                vcall<void>(key, 0x8);
                                const char* name1 = ((sead::SafeString*)key)->cstr();
                                const char* name2_ = root->mKey.cstr();
                                if (name1 == name2_) break;
                                s32 v10 = field<s32>(key, 0x4);
                                s32 j = 0;
                                for (;;) {
                                    v11 = field<s8>(v10, j);
                                    if (v11 == 0 && name2_[j] == 0) goto LD2;
                                    if (v11 != 0) {
                                        s32 p22 = (s8)name2_[j];
                                        if (p22 == 0) break;
                                        if (v11 >= p22) {
                                            if (v11 > p22) break;
                                            j++;
                                            if (0x40000 > j) continue;
                                            goto LD2;
                                        }
                                    }
                                    root = root->mLeft;
                                LE9:;
                                    if (root) goto LAE;
                                    goto LEB;
                                }
                                root = root->mRight;
                                goto LE9;
                            }
                        LD2:;
                            if (!root) goto LEF;
                            icon = &root->unk18;
                            goto LEC;
                        }
                    LEB:;
                        icon = NULL;
                    LEC:;
                        if (icon) {
                            field<f32>(icon, 0x8) = frame;
                            (f32&)icon->unk0 = iconX;
                            field<f32>(icon, 0x4) = y;
                        }
                    } else {
                        sead::StrTreeMapNode* freeNodes = strTreeMap->mFreeNodes;
                        if (freeNodes) {
                            strTreeMap->mFreeNodes = (sead::StrTreeMapNode*)freeNodes->unk0;
                            field<f32>(freeNodes, 0x10) = value[1];
                            freeNodes->mKey.mStringTop = (const char*)data_006C57E0;
                            freeNodes->mLeft = NULL;
                            freeNodes->mRight = NULL;
                            freeNodes->mColor = cTreeMapNodeColor_Red;
                            (f32&)freeNodes->unk0 = field<f32>(key, 0x18);
                            field<f32>(freeNodes, 0x20) = frame;
                            (f32&)freeNodes->unk18.unk0 = iconX;
                            field<f32>(freeNodes, 0x1C) = y;
                            field<s32>(freeNodes, 0x24) = (s32)strTreeMap;
                            freeNodes->unk68 = 0;
                            field<s32>(key, 0x20) = (s32)key;
                            s32 length = ((sead::SafeString*)key)->calcLength();
                            s32 v13 = field<s32>(key, 0x0);
                            if (0x41 <= length) length = 64;
                            ((void (*)(s32))field<s32>(v13, 0x8))(field<s32>(key, 0x20));
                            memcpy(&freeNodes->unk18.unk10, (void*)field<s32>(key, 0x4), length);
                            field<u8>(freeNodes, length + 0x28) = 0;
                            freeNodes->mKey.mStringTop = (const char*)&freeNodes->unk18.unk10;
                        }
                        strTreeMap->mSize++;
                        sead::StrTreeMapNode* strTreeMapNode = strTreeMap->insert(strTreeMap->mRoot, freeNodes);
                        strTreeMap->mRoot = strTreeMapNode;
                        strTreeMapNode->mColor = cTreeMapNodeColor_Black;
                    }
                }
            }
        LEF:;
            i++;
        } while (i < size);
    }
}

void MapMgr::update()
{
    MapRooms* rooms = mRooms;
    if (rooms) rooms->update();
    s32 animNum = mAnimNum;
    for (s32 i = 0; animNum > i; i++) {
        f32* animFrame = &((u32)animNum > (u32)i ? &mAnims[i] : mAnims)->mFrame;
        f32 previousFrame = *animFrame;
        f32 frame = previousFrame + animFrame[2];
        u8 isLooping = field<u8>(animFrame, 0x14);
        *animFrame = frame;
        animFrame[1] = previousFrame;
        f32 frameNum = animFrame[3];
        if (isLooping == 0) {
            if (frame > frameNum) {
                *animFrame = frameNum;
            } else {
                if (!(frame > 0.0f)) frame = 0.0f;
                *animFrame = frame;
            }
        } else if (!(frame > frameNum)) {
            if (frame < 0.0f) {
                s32 loopCount = bits(animFrame[4]) + 1;
                *animFrame = frame + frameNum;
                animFrame[4] = flt(loopCount);
            }
        } else {
            s32 loopCount2 = bits(animFrame[4]) + 1;
            *animFrame = frame - frameNum;
            animFrame[4] = flt(loopCount2);
        }
        animNum = mAnimNum;
    }
    sSoundMgr->calcBgm();
}

void MapMgr::exitStage()
{
    StageLocation* stageLocation = &sStageMgr->mLocation;
    if (field<s32>(this, 0x772C) != 0) {
        mSharedResource = NULL;
        field<s32>(this, 0x772C) = 0;
    }
    if ((u32)(stageLocation->mCourse - 9) <= 0xC) {
        MassRemovedFlags** massFlags = mMassFlags;
        MassRemovedFlags** end = &massFlags[mMassFlagsNum];
        while (massFlags != end) {
            s32 stageNum = (*massFlags)->mStageNum;
            s32 i = 0;
            if (stageNum > 0) {
                do {
                    MassRemovedFlags* massFlags2 = *massFlags;
                    s32 stageNum2 = massFlags2->mStageNum;
                    s32* p2 = &massFlags2->mStageNum;
                    s32 v = stageNum2;
                    s32 v2 = i;
                    if ((u32)v > (u32)v2) {
                        stageNum2 = p2[1];
                        p2 = (s32*)(i * 3);
                    }
                    i++;
                    s32 flags = (u32)v > (u32)v2 ? stageNum2 + ((s32)p2 << 2) : p2[1];
                    field<s32>(flags, 0x0) = 0;
                    field<s32>(flags, 0x4) = 0;
                    field<s32>(flags, 0x8) = 0;
                } while (i < stageNum);
            }
            massFlags = &massFlags[1];
        }
    }
    mRooms = NULL;
}

void MapMgr::setFlag(s32 num, s32 kind, bool isOn)
{
    u32 mapFlags;
    s32 mask;
    s32 wasOn;
    EventMgr* sEventMgr2;
    if (num == 0) return;
    s32 isChanged = 0;
    switch (kind) {
    case 0:
        mapFlags = mMapFlags[((u32)num >> 5)];
        mask = lsl(1, num & 0x1F);
        wasOn = mapFlags & mask;
        if (wasOn != 0) wasOn = 1;
        isChanged = wasOn ^ isOn;
        mMapFlags[((u32)num >> 5)] = isOn ? (s32)(mapFlags | mask) : (s32)(mapFlags & ~mask);
        break;
    case 1:
        isChanged = mCourseInfo->isStageFlagOn(num) ^ isOn;
        mCourseInfo->setStageFlag(num, isOn);
        break;
    case 2:
        isChanged = mCourseInfo->isCourseFlagOn(num) ^ isOn;
        mCourseInfo->setCourseFlag(num, isOn);
        break;
    case 3:
        isChanged = mCourseInfo->isSavedFlagOn(num) ^ isOn;
        mCourseInfo->setSavedFlag(num, isOn);
        break;
    case 4:
        sEventMgr2 = sEventMgr;
        isChanged = sEventMgr2->isFlagOn((u16)num) ^ isOn;
        sEventMgr2->setFlag((u16)num, isOn);
        break;
    default:
        break;
    }
    if (isChanged == 0) return;
    sActorMgr->onFlagChange(num, kind, isOn);
}

MapMgr::MapMgr()
{
    f32 x;
    mEntrance.mPosition.x = 0.0f;
    mEntrance.mPosition.y = 0.0f;
    mEntrance.mPosition.z = 0.0f;
    mEntrance.mStartPosition.x = 0.0f;
    mEntrance.mStartPosition.y = 0.0f;
    mEntrance.mStartPosition.z = 0.0f;
    mEntrance.mAngle = 0;
    mEntrance.mIsRestart = 0;
    mEntrance.mRoom = -1;
    mEntrance.mPlacementId = -1;
    mEntrance.mLinkId = -1;
    mEntrance.mName = NULL;
    mRooms = NULL;
    unk3C = 0;
    mCourseInfo = NULL;
    mStage = 0;
    mStageInfo.mSoundKind = cStageSoundKind_None;
    field<s32>(this, 0x5B58) = (s32)data_006F5988;
    mStageInfo.mName.mStringTop = (const char*)data_006C57E0;
    field<s32>(this, 0x5B64) = (s32)data_006C57E0;
    field<s32>(this, 0x5B60) = (s32)data_006F5988;
    field<s32>(this, 0x5B68) = (s32)data_006F5988;
    mStageInfo.unk14.mStringTop = (const char*)data_006C57E0;
    mStageInfo.mFlags = 0;
    field<s32>(this, 0x5B74) = 0;
    field<s32>(this, 0x5B78) = 0;
    field<s32>(this, 0x5B7C) = 0;
    field<s32>(this, 0x5B80) = 0;
    if ((s32)((u8*)this + 0x5B84) != 0) {
        field<s32>(this, 0x5B74) = (s32)((u8*)this + 0x5B84);
        s32 offset = 0;
        s32 i = 0x3F;
        field<s32>(this, 0x5B80) = 64;
        do {
            i--;
            field<s32>(this, offset * 4 + 0x5B84) = (s32)((u8*)this + offset * 4 + 0x5BF0);
            offset += 0x1B;
        } while (i != 0);
        field<s32>(this, 0x7618) = 0;
        field<s32>(this, 0x5B78) = (s32)((u8*)this + 0x5B84);
    }
    mRecentStages = NULL;
    mRecentStageNumMax = 0;
    mFirstRecentStage = 0;
    mRecentStageNum = 0;
    if ((s32)((u8*)this + 0x7694) != 0) {
        mRecentStages = (s32*)((u8*)this + 0x7694);
        mRecentStageNumMax = 2;
    }
    mRemovedFlagsNum = 0;
    mRemovedFlags = NULL;
    mMapFlags[0] = 0;
    mMapFlags[1] = 0;
    mMassFlagsNum = 0;
    mMassFlagsNumMax = 0;
    mMassFlags = NULL;
    ((sead::PtrArrayImpl*)&mMassFlagsNum)->setBuffer(16, (u8*)this + 0x76B8);
    field<s32>(this, 0x76F8) = 0;
    field<s32>(this, 0x76FC) = 0;
    field<s32>(this, 0x7700) = 0;
    mFieldArea = NULL;
    mPreviousFieldArea = NULL;
    mReturnAngle = 0;
    mReturnRoom = 0;
    mReturnStage = -1;
    mReturnCourse = (Course)-1;
    mSharedResource = NULL;
    field<s32>(this, 0x772C) = 0;
    mAnimNum = 0;
    mAnimNumMax = 32;
    mAnims = NULL;
    if (mAnimBuffer) mAnims = &mAnimBuffer[0];
    mIsCameraLimited = true;
    mHasReturnPosition = false;
    mHasVr = false;
    field<u8>(this, (0x7ABD | 0x7ABD >> 0xA)) = 0;
    initFieldAreaInfos();
    loadStageInfos();
    loadMapIcons();
}

void DemoMgr::calcPlaying()
{
    runCommands();
    mCameraAnim.calc();
    DemoLightFade::updateAll(&mLightFades[0]);
    mFogFade.update();
    for (s32 i = 0; (u32)i <= 0xF; i++) {
        DemoActor* actors = mActors[safeIndex(i, 16)];
        if (actors) actors->update();
    }
    for (s32 j = 0; (u32)mPropNum > (u32)j; j++) {
        mProps[safeIndex(j, 6)].update();
    }
    for (s32 k = 0; (u32)k <= 3; k++) {
        DemoPainting* paintings = mPaintings[safeIndex(k, 4)];
        if (paintings) paintings->update();
    }
    s32 forceCullingFrame = mForceCullingFrame;
    if (forceCullingFrame != 0) {
        mForceCullingFrame = forceCullingFrame - 1;
        sWorldRenderer->mCanUseCullingThread = false;
    }
}

void DemoMgr::start()
{
    mCameraAnim.calc();
    mState = 1;
    sPlayerMgr->finishRoomChangeEvent();
    sEventMgr->addReceiver(&mEventReceiver);
}

void DemoFogFade::update()
{
    s32 color[1];
    s32 start[1];
    s32 end[1];
    if (mIsActive) {
        f32 ratio = 0.0f;
        s32 frame = mFrame + 1;
        mFrame = frame;
        f32 frameNum = (f32)mFrameNum;
        if (ratio != frameNum) ratio = ((f32)frame - ratio) / (frameNum - ratio);
        ((sead::Color4u8*)color)->r = 0xFF;
        ((sead::Color4u8*)color)->g = 0;
        ((sead::Color4u8*)color)->b = 0;
        ((sead::Color4u8*)color)->a = 0;
        field<s32>(((sead::Color4u8*)end), 0x0) = field<s32>(this, 0xC);
        field<s32>(((sead::Color4u8*)start), 0x0) = field<s32>(this, 0x8);
        ((sead::Color4u8*)color)->setLerp((*(sead::Color4u8*)start), (*(sead::Color4u8*)end), ratio);
        Fog* lastLoaded = sFogMgr->mLastLoaded;
        if (lastLoaded) {
            s32 rgba = field<s32>(((sead::Color4u8*)color), 0x0);
            lastLoaded->mIsColorDirty = true;
            field<s32>(lastLoaded->mData, 0x2C) = rgba << 0x18 | (u32)(rgba << 16) >> 0x18 << 16 | (u32)(rgba << 8) >> 0x18 << 8 | (u32)rgba >> 0x18;
            if (mFrameNum > mFrame) return;
        }
        mIsActive = false;
    }
}

void DemoMgr::update()
{
    u8 state = mState;
    if (state >= 2) return;
    s32* function = &sDemoStateFunctions[state * 2];
    s32 adjust = function[1];
    s32 object = (s32)((u8*)this + (adjust >> 1));
    ((void (*)(s32))((adjust & 1) == 0 ? *function : field<s32>(field<s32>(object, 0x0), *function)))(object);
}

void DemoMgr::runCommands()
{
    void* next2;
    s32 ptrNum = mCommands.mPtrNum;
    s32 isPauseChanged = 0;
    if (ptrNum > 0) {
        void* next = (u32)ptrNum > (u32)(ptrNum - 1) ? mCommands.mPtrs[ptrNum - 1] : NULL;
        if (field<s32>(next, 0x4) == mFrame) {
            bool isPaused = mIsPaused;
            do {
                s32 ptrNum2 = mCommands.mPtrNum;
                if (ptrNum2 <= 0) break;
                void** ptrs = mCommands.mPtrs;
                mCommands.mPtrNum = ptrNum2 - 1;
                void* command = ptrs[ptrNum2 - 1];
                if (command) vcall<void>(command, 0x0, (s32)this);
                s32 ptrNum3 = mCommands.mPtrNum;
                if (ptrNum3 <= 0) break;
                next2 = (u32)ptrNum3 > (u32)(ptrNum3 - 1) ? mCommands.mPtrs[ptrNum3 - 1] : NULL;
            } while (field<s32>(next2, 0x4) == mFrame);
            isPauseChanged = mIsPaused != isPaused ? 1 : 0;
        }
    }
    if ((mIsPaused & isPauseChanged - 1) == 0) {
        mFrame++;
        if (mIsScreenFading) mIsScreenFading = mScreenFade.update(&mScreenColor);
    }
    u8 messageState = mMessageState;
    if (messageState == 0) {
        s32 messageFrame = mMessageFrame;
        if (messageFrame > 0) {
            mMessageFrame = messageFrame - 1;
            if (messageFrame == 1) {
                sMenuMgr->closeMessage();
                mMessageState = 2;
            }
        }
        bool isMessageDone = sMenuMgr->isMessageDone();
        if (isMessageDone) {
            sMenuMgr->closeMessage();
            mMessageState = 2;
            mIsPaused = false;
        }
    } else if (messageState == 1 && sMenuMgr->isDemoAButtonHidden()) {
        mMessageState = 2;
        mIsPaused = false;
    }
    mTotalFrame++;
}

// Writes the received Shadow Links to the file if they changed. False means: not now.
bool SaveMgr::saveShadowLinks()
{
    SaveFile* file = mFile;
    if (!file->mIsInactive) {
        if (sSleepMgr->mState != cSleepState_None || !mThread || !mIsMounted || (u32)mState > 1) return false;
        ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
        if (sShadowLinkMgr2) {
            sShadowLinkMgr2->save(&file->mShadowLinkList);
            SaveFile* file2 = mFile;
            s32 checksum = file2->mShadowLinkList.mChecksum;
            file2->mShadowLinkList.mChecksum = calcCrc32(&file2->mShadowLinkList, 0x5FC);
            if (file2->mShadowLinkList.mChecksum != checksum) {
                sead::BitFlag32* bitFlag32 = &mSaveData.mFileFlags[mFileNum];
                bitFlag32->mBits |= 2;
                mState = cSaveState_Save;
                return true;
            }
        }
    }
    return true;
}

void createActorMgr(sead::Heap* heap)
{
    if (!sActorMgr) {
        void* p = operator new[](0x3DBF0, heap, 4);
        void* p2 = p;
        if (!p2) {
            sActorMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) ActorMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sActorMgrDisposer = (sead::IDisposer*)p;
            new (p2) ActorMgr();
            p = p2;
        }
        sActorMgr = (ActorMgr*)p;
    }
}

void removeActor(ActorBase* actor, s32 room)
{
    actor->onRoomLeave(0, room);
}

ActorBase* ActorMgr::createActor(ActorParam* param, bool isImmediate)
{
    sead::Heap* heap;
    s32 id = param->mProfile->mId;
    ActorBase* actor = NULL;
    if (id != cActorId_PlayerObject) {
        bool isMass = param->isMass();
        if (!isMass) {
            bool usesSmallHeap = param->usesSmallHeap(id);
            if (!usesSmallHeap) {
                heap = sead::FrameHeap::tryCreate(0, "ActorHeap", mActorHeap, 1, false);
            } else {
                heap = sead::FrameHeap::tryCreate(0, "SmallHeap", mSmallHeap, 1, false);
            }
        } else {
            sead::Heap* massUnitHeap = mMassUnitHeap;
            sead::Heap* massExpHeap = mMassExpHeap;
            if (!massUnitHeap) {
                if (!massExpHeap) return actor;
                heap = sead::FrameHeap::tryCreate((param->mProfile->mShapeTable.mMassByteSize * param->mLinkCount << 0xA) + 0x1000, "MassHeap", massExpHeap, mMassHeapSide == 0 ? 1 : -1, false);
                if (heap) goto L61;
                massExpHeap->getMaxAllocatableSize(4);
                return actor;
            }
            heap = sead::FrameHeap::tryCreate(0, "MassHeap", massUnitHeap, 1, false);
        }
    } else {
        heap = sead::FrameHeap::tryCreate(0, "PlayerHeap", mPlayerHeap, 1, false);
    }
    if (!heap) return actor;
L61:;
    heap->mFlags |= 2;
    mNewId = mTable.mSerial | mTable.mFreeIndex << 0x16;
    field<u8>(this, 0x3DBD8) = isImmediate;
    sead::Heap* previousHeap = sHeapMgr->setCurrentHeap(heap);
    s32 newId = mNewId;
    mCurrentProfile = param->mProfile;
    mCurrentId = newId;
    ActorBase* newActor = (ActorBase*)vcall<s32>(param, 0x4);
    actor = newActor;
    mTable.add(newActor);
    mCurrentProfile = NULL;
    mCurrentId = 0;
    if ((u32)(s32)previousHeap != (u32)1) sHeapMgr->setCurrentHeap(previousHeap);
    return actor;
}

ActorBase* ActorMgr::spawn(ActorParam* param, s32 list)
{
    s32 previousHeap;
    ActorProfile* profile = param->mProfile;
    s32 actorModelNum = getActorModelNum(profile->mId);
    s32 i = 0;
    if (actorModelNum != 0) {
        while (profile->mModelResources[i]) {
            i++;
            if ((u32)actorModelNum <= (u32)i) goto L11;
        }
        profile->loadModels(false, 0);
    }
L11:;
    ActorBase* actor = createActor(param, true);
    if (actor) {
        if (!actor->mIsReady) {
            sead::Heap* heap = actor->mHeap;
            if (!heap) {
                previousHeap = 1;
            } else {
                previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
            }
            s32 id = actor->mId;
            mCurrentProfile = actor->mParamProfile;
            mCurrentId = id;
            actor->init();
            mCurrentProfile = NULL;
            mCurrentId = 0;
            actor->onReady();
            sead::Heap* previousHeap2 = (sead::Heap*)previousHeap;
            if (previousHeap != 1) sHeapMgr->setCurrentHeap(previousHeap2);
        }
        if (actor->mIsDead) {
            mDeadActors.mStartEnd.insertFront((sead::ListNode*)((u8*)actor + mDeadActorsOffset));
            mDeadActors.mCount++;
            return NULL;
        }
        if (list == 0) {
            mNewActors.mStartEnd.insertFront((sead::ListNode*)((u8*)actor + mNewActorsOffset));
            mNewActors.mCount++;
        } else if (list == 1) {
            insertActor(actor);
        }
    }
    return actor;
}

// Actors are updated in the order of their profiles' numbers.
void ActorMgr::insertActor(ActorBase* actor)
{
    s32 id = ((Actor*)actor)->getActorId();
    s32 actorsOffset = mActorsOffset;
    s32 end = (s32)((u8*)this + -mActorsOffset + 0x3DBAC);
    Actor* next = (Actor*)((u8*)mActors.mStartEnd.mNext + -actorsOffset);
    if ((u32)(s32)next != (u32)end) {
        while (next->getActorId() < id) {
            next = (Actor*)(field<s32>(next, actorsOffset + 0x4) - actorsOffset);
            if ((u32)(s32)next == (u32)end) goto L21;
        }
        s32 actorsOffset2 = mActorsOffset;
        ((sead::ListNode*)((u8*)next + actorsOffset2))->insertFront((sead::ListNode*)((u8*)actor + actorsOffset2));
        mActors.mCount++;
        return;
    }
L21:;
    mActors.mStartEnd.insertFront((sead::ListNode*)((u8*)actor + mActorsOffset));
    mActors.mCount++;
}

void ActorMgr::cancelRequests()
{
    mRequestNum = 0;
    mRequestStart = 0;
    discardNewActors();
}

void ActorMgr::discardNewActors()
{
    s32 newActorsOffset = mNewActorsOffset;
    s32 end = (s32)((u8*)this + -mNewActorsOffset + 0x3DB8C);
    s32 actor = (s32)((u8*)mNewActors.mStartEnd.mNext + -newActorsOffset);
    s32 next = field<s32>(actor, newActorsOffset + 0x4);
    while (actor != end) {
        ((sead::ListNode*)(mNewActorsOffset + actor))->erase();
        mNewActors.mCount--;
        mDeadActors.mStartEnd.insertFront((sead::ListNode*)(mDeadActorsOffset + actor));
        actor = next - newActorsOffset;
        mDeadActors.mCount++;
        next = field<s32>(next, 0x4);
    }
}

void ActorMgr::calc()
{
    s32 nextCount;
    s32 previousHeap;
    deleteDeadActors();
    s32 holdsRequests = 0;
    s32 createsMass = holdsRequests;
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2) {
        Event* current = sEventMgr2->mCurrent;
        if (current) {
            RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
            if (roomChangeEvent) {
                RoomChangeKind actorMode = roomChangeEvent->mKind;
                if (actorMode == cRoomChangeKind_Floor) {
                    holdsRequests = 1;
                } else if (actorMode == cRoomChangeKind_NextStage) {
                    holdsRequests = 1;
                    createsMass = holdsRequests;
                }
            }
        }
    }
    if (sSceneMgr->mSceneKind != cSceneKind_Staffroll && holdsRequests == 0) {
        s32 i = 0;
        if (mRequestNum != 0) {
            do {
                s32 requestCapacity = mRequestCapacity;
                ActorParam* requests = mRequests;
                s32 requestIndex = mRequestStart + i;
                if (requestCapacity <= requestIndex) requestIndex -= requestCapacity;
                ActorBase* actorBase = createActor(&requests[requestIndex], false);
                if (actorBase) {
                    mNewActors.mStartEnd.insertFront((sead::ListNode*)((u8*)actorBase + mNewActorsOffset));
                    mNewActors.mCount++;
                }
                i++;
            } while (&mRequests != &mRequests || i != mRequestNum);
        }
        mRequestNum = 0;
        mRequestStart = 0;
    } else {
        s32 requestNum = mRequestNum;
        s32 requestsLeft = requestNum;
        if (requestNum > 0) {
            s32 createdNum = 0;
            if (createsMass != 0) {
                s32 j = 0;
                s32 count = j;
                do {
                    s32 requestCapacity2 = mRequestCapacity;
                    s32 index = mRequestStart + j;
                    if (requestCapacity2 <= index) index -= requestCapacity2;
                    bool isMass = mRequests[index].isMass();
                    if (!isMass) {
                        j++;
                    } else {
                        s32 requestCapacity3 = mRequestCapacity;
                        s32 massIndex = mRequestStart + j;
                        if (requestCapacity3 <= massIndex) massIndex -= requestCapacity3;
                        ActorBase* actorBase2 = createActor(&mRequests[massIndex], false);
                        if (actorBase2) {
                            mNewActors.mStartEnd.insertFront((sead::ListNode*)((u8*)actorBase2 + mNewActorsOffset));
                            mNewActors.mCount++;
                        }
                        s32 removedIndex = j;
                        s32 requestNum2 = mRequestNum;
                        if (requestNum2 > 0 && removedIndex >= 0 && requestNum2 > removedIndex) {
                            if (requestNum2 - 1 > removedIndex) {
                                do {
                                    s32 requestCapacity4 = mRequestCapacity;
                                    s32 requestStart = mRequestStart;
                                    s32 toIndex = requestStart + removedIndex;
                                    s32 fromIndex = removedIndex + requestStart + 1;
                                    if (requestCapacity4 <= toIndex) toIndex -= requestCapacity4;
                                    if (requestCapacity4 <= fromIndex) fromIndex -= requestCapacity4;
                                    ActorParam* requests2 = mRequests;
                                    ActorParam* actorParam = &requests2[fromIndex];
                                    ActorParam* actorParam2 = &requests2[toIndex];
                                    (f32&)actorParam2->mProfile = flt((s32)actorParam->mProfile);
                                    actorParam2->mPosition = actorParam->mPosition;
                                    actorParam2->mScale = actorParam->mScale;
                                    actorParam2->mAngleX = actorParam->mAngleX;
                                    actorParam2->mAngleY = actorParam->mAngleY;
                                    actorParam2->mAngleZ = actorParam->mAngleZ;
                                    f32 x13 = field<f32>(actorParam, 0x2C);
                                    field<f32>(actorParam2, 0x28) = field<f32>(actorParam, 0x28);
                                    field<f32>(actorParam2, 0x2C) = x13;
                                    field<u16>(actorParam2, 0x30) = field<u16>(actorParam, 0x30);
                                    field<s32>(actorParam2, 0x32) = field<s32>(actorParam, 0x32);
                                    field<u16>(actorParam2, 0x36) = field<u16>(actorParam, 0x36);
                                    field<s32>(actorParam2, 0x38) = field<s32>(actorParam, 0x38);
                                    field<u16>(actorParam2, 0x3C) = field<u16>(actorParam, 0x3C);
                                    copySixBytes(&actorParam2->mRailWaitFrames, &actorParam->mRailWaitFrames);
                                    actorParam2->mFloatArg = actorParam->mFloatArg;
                                    actorParam2->mPlacementType = actorParam->mPlacementType;
                                    actorParam2->mParentId = actorParam->mParentId;
                                    actorParam2->mRoom = (u16)actorParam->mRoom;
                                    actorParam2->mPlacedRoom = (u16)actorParam->mPlacedRoom;
                                    actorParam2->mPlacementId = (u16)actorParam->mPlacementId;
                                    actorParam2->mSerial = (u16)actorParam->mSerial;
                                    actorParam2->mLinkCount = actorParam->mLinkCount;
                                    actorParam2->mRailCount = actorParam->mRailCount;
                                    memcpy((void*)actorParam2->mLinks, (void*)actorParam->mLinks, 0x240);
                                    removedIndex++;
                                    f32 rails = flt(actorParam->mRails[1]);
                                    f32 rails2 = flt(actorParam->mRails[2]);
                                    f32 rails3 = flt(actorParam->mRails[3]);
                                    f32 rails4 = flt(actorParam->mRails[4]);
                                    f32 rails5 = flt(actorParam->mRails[5]);
                                    f32 rails6 = flt(actorParam->mRails[6]);
                                    f32 rails7 = flt(actorParam->mRails[7]);
                                    (f32&)actorParam2->mRails[0] = flt(actorParam->mRails[0]);
                                    (f32&)actorParam2->mRails[1] = rails;
                                    (f32&)actorParam2->mRails[2] = rails2;
                                    (f32&)actorParam2->mRails[3] = rails3;
                                    (f32&)actorParam2->mRails[4] = rails4;
                                    (f32&)actorParam2->mRails[5] = rails5;
                                    (f32&)actorParam2->mRails[6] = rails6;
                                    (f32&)actorParam2->mRails[7] = rails7;
                                    actorParam2->mModelName = actorParam->mModelName;
                                    field<s32>(actorParam2, 0x2C0) = field<s32>(actorParam, 0x2C0);
                                } while (mRequestNum - 1 > removedIndex);
                            }
                            mRequestNum--;
                        }
                        requestsLeft--;
                        createdNum++;
                    }
                    nextCount = count + 1;
                    count++;
                } while (requestNum > nextCount);
                if (createdNum > 0) goto L142;
            }
            s32 k = 0;
            s32 limit = sSceneMgr->mSceneKind == cSceneKind_Staffroll ? 3 - createdNum : 8 - createdNum;
            s32 limitMax = requestsLeft;
            if (limit > limitMax) limit = limitMax;
            if (limit > 0) {
                do {
                    s32 requestStart2 = mRequestStart;
                    s32 requestCapacity5 = mRequestCapacity;
                    ActorParam* requests3 = mRequests;
                    if (requestCapacity5 <= requestStart2) requestStart2 -= requestCapacity5;
                    ActorBase* actorBase3 = createActor(&requests3[requestStart2], false);
                    if (actorBase3) {
                        mNewActors.mStartEnd.insertFront((sead::ListNode*)((u8*)actorBase3 + mNewActorsOffset));
                        mNewActors.mCount++;
                    }
                    s32 requestNum3 = mRequestNum;
                    if (requestNum3 > 0) {
                        s32 nextStart = mRequestStart + 1;
                        s32 v25 = mRequestCapacity;
                        mRequestStart = nextStart;
                        if (nextStart >= v25) mRequestStart = 0;
                        mRequestNum = requestNum3 - 1;
                    }
                    k++;
                } while (limit > k);
            }
        }
    }
L142:;
    s32 newActorsEnd = (s32)((u8*)this + -mNewActorsOffset + 0x3DB8C);
    s32 newActorsOffset = mNewActorsOffset;
    s32 newActor = (s32)((u8*)mNewActors.mStartEnd.mNext + -newActorsOffset);
    s32 nextNewActor = field<s32>(newActor, newActorsOffset + 0x4);
    while (newActor != newActorsEnd) {
        Actor* actor = (Actor*)newActor;
        s32 v29 = newActor + 0x200;
        if (field<u8>(newActor, 0x2D6) == 0) {
            sead::Heap* heap = (sead::Heap*)field<s32>(newActor, 0x2C8);
            if (!heap) {
                previousHeap = 1;
            } else {
                previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
            }
            s32 newActorId = field<s32>(newActor, 0x2CC);
            mCurrentProfile = (ActorProfile*)field<s32>(newActor, 0x4);
            mCurrentId = newActorId;
            vcall<void>(newActor, 0x14);
            mCurrentProfile = NULL;
            mCurrentId = 0;
            vcall<void>(newActor, 0x8);
            sead::Heap* previousHeap2 = (sead::Heap*)previousHeap;
            if (previousHeap != 1) sHeapMgr->setCurrentHeap(previousHeap2);
        }
        ((sead::ListNode*)((u8*)actor + mNewActorsOffset))->erase();
        mNewActors.mCount--;
        if (field<u8>(v29, 0xD7) == 0) {
            s32 id = actor->getActorId();
            s32 actorsOffset = mActorsOffset;
            s32 actorsEnd = (s32)((u8*)this + -mActorsOffset + 0x3DBAC);
            Actor* actor2 = (Actor*)((u8*)mActors.mStartEnd.mNext + -actorsOffset);
            if ((u32)(s32)actor2 != (u32)actorsEnd) {
                for (;;) {
                    s32 actorId = actor2->getActorId();
                    if (actorId >= id) break;
                    actor2 = (Actor*)(field<s32>(actor2, actorsOffset + 0x4) - actorsOffset);
                    if ((u32)(s32)actor2 == (u32)actorsEnd) goto L1AC;
                }
                s32 actorsOffset2 = mActorsOffset;
                ((sead::ListNode*)((u8*)actor2 + actorsOffset2))->insertFront((sead::ListNode*)((u8*)actor + actorsOffset2));
                mActors.mCount++;
                goto L1B5;
            }
        L1AC:;
            mActors.mStartEnd.insertFront((sead::ListNode*)((u8*)actor + mActorsOffset));
            mActors.mCount++;
        } else {
            mDeadActors.mStartEnd.insertFront((sead::ListNode*)((u8*)actor + mDeadActorsOffset));
            mDeadActors.mCount++;
        }
    L1B5:;
        newActor = nextNewActor - newActorsOffset;
        nextNewActor = field<s32>(nextNewActor, 0x4);
    }
    s32 actorsOffset3 = mActorsOffset;
    s32 end = (s32)((u8*)this + -mActorsOffset + 0x3DBAC);
    s32 activeActor = (s32)((u8*)mActors.mStartEnd.mNext + -actorsOffset3);
    s32 nextActor = field<s32>(activeActor, actorsOffset3 + 0x4);
    while (activeActor != end) {
        if (field<u8>(activeActor, 0x2D7) == 0) {
            s32 result = 0;
            s32 isCalculated = vcall<s32>(activeActor, 0x18);
            if (isCalculated != 0) {
                vcall<void>(activeActor, 0x1C);
                result = field<u8>(activeActor, 0x2D7) != 0 ? 1 : 2;
            }
            vcall<void>(activeActor, 0x20, result);
        }
        if (field<u8>(activeActor, 0x2D7) != 0) {
            ((sead::ListNode*)(mActorsOffset + activeActor))->erase();
            mActors.mCount--;
            mDeadActors.mStartEnd.insertFront((sead::ListNode*)(mDeadActorsOffset + activeActor));
            mDeadActors.mCount++;
        }
        activeActor = nextActor - actorsOffset3;
        nextActor = field<s32>(nextActor, 0x4);
    }
}

void ActorMgr::init(sead::Heap* heap)
{
    GameLoadArg gameLoadArg;
    mPlayerHeap = sead::UnitHeap::tryCreate(0x24000, 1, "PlayerUnitHeap", 4, heap, false);
    mSmallHeap = sead::UnitHeap::tryCreate(0x1800, 0x78, "SmallUnitHeap", 4, heap, false);
    mActorHeap = sead::UnitHeap::tryCreate(0x8000, 0xD8, "ActorUnitHeap", 4, heap, false);
    sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(0, sead::SafeString("\203\166\203\215\203\164\203\102\201\133\203\213\203\160\203\211\203\201\201\133\203\136" /* プロフィールパラメータ */), heap, 1, false);
    new (&gameLoadArg) sead::SafeString((const char*)data_006C57E0);
    gameLoadArg.mInstanceAlignment = 32;
    gameLoadArg.mLoadDataAlignment = 0;
    gameLoadArg.mLoadDataBufferSize = 0;
    gameLoadArg.mFolder.mStringTop = "World";
    gameLoadArg.mFactory = NULL;
    gameLoadArg.mLevel = 7;
    gameLoadArg.mArchive = 4;
    gameLoadArg.unk36 = 0;
    gameLoadArg.mDevice = NULL;
    gameLoadArg.mCopiesData = true;
    gameLoadArg.mLoadDataBuffer = NULL;
    gameLoadArg.mIsUnlisted = true;
    field<s32>(&gameLoadArg, 0x2C) = (s32)data_006F5988;
    gameLoadArg.mDivSize = 0;
    gameLoadArg.mLoadDataHeap = expHeap;
    gameLoadArg.mPath.mStringTop = "Archive/ActorProfile.szs";
    gameLoadArg.mInstanceHeap = expHeap;
    ArchiveResource* archiveResource = sGameResourceMgr->loadArchive(&gameLoadArg, NULL);
    for (s32 i = 0; i < 0x280; i++) {
        ActorProfile* actorProfile = ActorProfile::get(i);
        if (actorProfile) actorProfile->mShapeTable.loadFromArchive(archiveResource);
    }
    expHeap->destroy();
}

ActorMgr::ActorMgr()
    : mTable(sead::Heap::getCurrent(), 0x165)
{
    mPlayerHeap = NULL;
    mMassUnitHeap = NULL;
    mMassExpHeap = NULL;
    mSmallHeap = NULL;
    mActorHeap = NULL;
    mRequests = NULL;
    mRequestCapacity = 0;
    mRequestStart = 0;
    mRequestNum = 0;
    if (unk38) {
        mRequestNum = 0;
        mRequestStart = 0;
        mRequests = &unk38[0];
        mRequestCapacity = 0x165;
    }
    mNewActors.mStartEnd.mNext = &mNewActors.mStartEnd;
    mNewActors.mCount = 0;
    mNewActorsOffset = -1;
    mNewActors.mStartEnd.mPrev = &mNewActors.mStartEnd;
    mDeadActors.mStartEnd.mNext = &mDeadActors.mStartEnd;
    mDeadActors.mCount = 0;
    mDeadActorsOffset = -1;
    mDeadActors.mStartEnd.mPrev = &mDeadActors.mStartEnd;
    mActors.mStartEnd.mNext = &mActors.mStartEnd;
    mActors.mCount = 0;
    mActorsOffset = -1;
    mActors.mStartEnd.mPrev = &mActors.mStartEnd;
    mNewId = 0;
    field<u8>(this, 0x3DBD8) = 0;
    mCurrentId = 0;
    mCurrentProfile = NULL;
    mCourseWork = NULL;
    mStageWork = NULL;
    mMassHeapSide = 0;
    mNewActorsOffset = 0x2D8;
    mDeadActorsOffset = 0x2D8;
    mActorsOffset = 0x2D8;
}

void ShadowLinkMgr::createInstance(sead::Heap* heap)
{
    ShadowLinkMgr* shadowLinkMgr;
    if (!sShadowLinkMgr) {
        void* p = operator new[](0x5B4, heap, 4);
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)p + 0x504);
        if (iDisposer) new (iDisposer) ShadowLinkMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sShadowLinkMgrDisposer = iDisposer;
        if (p) {
            shadowLinkMgr = new (p) ShadowLinkMgr();
        } else {
            shadowLinkMgr = NULL;
        }
        sShadowLinkMgr = shadowLinkMgr;
    }
}

void ShadowLinkMgr::update()
{
    s32 freeRooms[476];
    s32 room;
    u32 roomIndex;
    s32 v24;
    bool isIdle;
    s32 newState;
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame && mCrossMgr->isRegistered()) {
        s32 playTime = mPlayTime;
        if (playTime != -1) mPlayTime = playTime + 1;
    }
    field<s32>(freeRooms, 0x704) = (s32)&mEntries[19].mUserName[10];
    if (mNeedsSave && sSaveMgr->saveShadowLinks()) mNeedsSave = false;
    if (field<u8>(field<s32>(freeRooms, 0x704), 0x9C) != 0 && mCrossMgr->isIdle()) mIsLoading = false;
    if (field<u8>(field<s32>(freeRooms, 0x704), 0x9D) != 0 && mCrossMgr->isIdle() && sSleepMgr->mState == cSleepState_None) {
        mCrossMgr->requestLoad();
        mIsLoading = true;
        mNeedsLoad = false;
    } else if (field<u8>(field<s32>(freeRooms, 0x704), 0x9C) == 0 && field<u8>(field<s32>(freeRooms, 0x704), 0x9D) == 0) {
        if (field<u8>(field<s32>(freeRooms, 0x704), 0x9E) != 0 && mCrossMgr->isIdle() && sSleepMgr->mState == cSleepState_None) {
            CrossMgr* crossMgr = mCrossMgr;
            field<s32>(freeRooms, 0x74C) = 0;
            ShadowLinkPacket** packets = &crossMgr->mReceived;
            field<s32>(freeRooms, 0x210) = 0;
            field<s32>(freeRooms, 0x214) = 0;
            field<s32>(freeRooms, 0x218) = 0;
            field<s32>(freeRooms, 0x21C) = 0;
            __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)freeRooms + 0x220), (void*)&func_002E2EDC, 0x3C, 0x14);
            if ((s32)freeRooms + 0x220 != 0) {
                field<s32>(freeRooms, 0x210) = (s32)freeRooms + 0x220;
                field<s32>(freeRooms, 0x21C) = 0;
                field<s32>(freeRooms, 0x214) = 0x14;
                field<s32>(freeRooms, 0x218) = 0;
            }
            ShadowLinkPacket* shadowLinkPacket = packets[3];
            field<s32>(freeRooms, 0x750) = 0;
            if (!shadowLinkPacket) {
                if ((u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xF88D2527 * (u32)mPlayTime)) >> 32) >> 0x14 <= (u32)mMadeUpNum) goto L19B;
                s32 maxReward = 0x32;
                bool v5 = mCrossMgr->isRegistered();
                if (v5) maxReward = mCrossMgr->mOwnPacket.mPacket.getReward();
                field<s32>(freeRooms, 0x4) = 0;
                field<s32>(freeRooms, 0x8) = 0;
                field<s32>(freeRooms, 0xC) = 0;
                field<s32>(freeRooms, 0x10) = 0;
                field<s32>(freeRooms, 0x14) = 0;
                field<s32>(freeRooms, 0x18) = 0;
                field<s32>(freeRooms, 0x1C) = 0;
                field<s32>(freeRooms, 0x20) = 0;
                field<s32>(freeRooms, 0x24) = 0;
                field<s32>(freeRooms, 0x28) = 0;
                field<s32>(freeRooms, 0x2C) = 0;
                field<s32>(freeRooms, 0x30) = 0;
                field<s32>(freeRooms, 0x34) = 0;
                field<s32>(freeRooms, 0x38) = 0;
                field<s32>(freeRooms, 0x3C) = 0;
                if (mMadeUpNum == 0) {
                    makeUpPacket((ShadowLinkPacket*)((s32)freeRooms + 4), maxReward);
                } else {
                    makeUpRandomPacket((ShadowLinkPacket*)((s32)freeRooms + 4), maxReward - 0x300 == 0xE7 ? 1 : 0);
                }
                s32 madeUpIndex = field<s32>(freeRooms, 0x21C);
                if (madeUpIndex < field<s32>(freeRooms, 0x214)) {
                    field<s32>(freeRooms, 0x21C) = madeUpIndex + 1;
                    s32 v12 = field<s32>(freeRooms, 0x214);
                    s32 v13 = madeUpIndex + field<s32>(freeRooms, 0x218);
                    if (v13 >= v12) v13 -= v12;
                    s32 madeUpPacket = field<s32>(freeRooms, 0x210) + (v13 * 0xF << 2);
                    copy<8>((void*)madeUpPacket, (void*)((s32)freeRooms + 4));
                    copy<7>((void*)(madeUpPacket + 32), (void*)((s32)freeRooms + 0x24));
                }
                packets = (ShadowLinkPacket**)((s32)freeRooms + 0x210);
                field<s32>(freeRooms, 0x750) = 1;
            }
            if ((s32)packets[3] > 0) {
                field<s32>(freeRooms, 0x8) = 0;
                field<s32>(freeRooms, 0xC) = 0;
                field<s32>(freeRooms, 0x0) = (s32)freeRooms + 16;
                field<s32>(freeRooms, 0x4) = 128;
                getFreeRooms((RoomRingBuffer*)freeRooms);
                s32 freeEntryNum = 0;
                s32 entryIndex = freeEntryNum;
                do {
                    ShadowLinkEntry* entry = &mEntries[entryIndex];
                    entryIndex++;
                    if (entry->mRoom < 0) freeEntryNum++;
                } while (entryIndex != 0x14);
                s32 v16 = field<s32>(freeRooms, 0xC);
                field<s32>(freeRooms, 0x758) = (s32)&mReceivedNum;
                s32 receivedNum = mReceivedNum;
                field<s32>(freeRooms, 0x75C) = (s32)&mMadeUpNum;
                s32 madeUpNum = mMadeUpNum;
                if (freeEntryNum >= v16) freeEntryNum = v16;
                field<s32>(freeRooms, 0x6E4) = freeEntryNum;
                field<s32>(freeRooms, 0x754) = receivedNum + madeUpNum;
                ShadowLinkPacket* p3 = packets[3];
                s32 j = 0;
                s32 packetNum = j;
                field<s32>(freeRooms, 0x6E8) = (s32)p3;
                if (p3) {
                    while (j < field<s32>(freeRooms, 0x6E4)) {
                        s32 linkNum = field<s32>(freeRooms, 0x754);
                        if (linkNum >= 5) {
                            ShadowLinkPacket* p4 = packets[1];
                            s32 v19 = (s32)((u8*)packets[2] + packetNum);
                            if ((s32)p4 <= v19) v19 -= (s32)p4;
                            u32 bits = (*packets)[v19].mBits;
                            if (5 == (s32)(bits << 0xC >> 0x1B) || 5 == (s32)(bits << 7 >> 0x1B)) {
                                s32 v20 = field<s32>(freeRooms, 0xC);
                                s32 k = 0;
                                roomIndex = k;
                                if (v20 != 0) {
                                    s32 v21 = field<s32>(freeRooms, 0x8);
                                    do {
                                        s32 v22 = field<s32>(freeRooms, 0x4);
                                        s32 v23 = v21 + k;
                                        if (v22 <= v23) v23 -= v22;
                                        if (field<s32>(field<s32>(freeRooms, 0x0), v23 * 4) == 0x39) goto L12B;
                                        k++;
                                        roomIndex = (s32)roomIndex + 1;
                                    } while ((s32)freeRooms != (s32)freeRooms || k != v20);
                                }
                            }
                            roomIndex = sPadMgr->mRandom.getU32(field<s32>(freeRooms, 0xC));
                        L12B:;
                            if ((u32)field<s32>(freeRooms, 0xC) <= roomIndex) {
                                v24 = field<s32>(freeRooms, 0x0);
                            } else {
                                s32 v25 = field<s32>(freeRooms, 0x4);
                                s32 v26 = field<s32>(freeRooms, 0x8) + roomIndex;
                                s32 v27 = field<s32>(freeRooms, 0x0);
                                if (v25 <= v26) v26 -= v25;
                                v24 = v27 + (v26 << 2);
                            }
                            room = field<s32>(v24, 0x0);
                        } else {
                            s32 v28 = field<s32>(freeRooms, 0xC);
                            s32 n = 0;
                            room = sShadowLinkRooms[linkNum].mRoom;
                            roomIndex = n;
                            s32 v29 = room;
                            if (v28 != 0) {
                                s32 v30 = field<s32>(freeRooms, 0x8);
                                do {
                                    s32 v31 = field<s32>(freeRooms, 0x4);
                                    s32 v32 = v30 + n;
                                    if (v31 <= v32) v32 -= v31;
                                    if (field<s32>(field<s32>(freeRooms, 0x0), v32 * 4) == v29) goto L137;
                                    n++;
                                    roomIndex = (s32)roomIndex + 1;
                                } while ((s32)freeRooms != (s32)freeRooms || n != v28);
                            }
                            roomIndex = -1;
                        }
                    L137:;
                        if ((s32)roomIndex >= 0) {
                            s32 v33 = field<s32>(freeRooms, 0xC);
                            if (v33 > 0 && v33 > (s32)roomIndex) {
                                if (v33 - 1 > (s32)roomIndex) {
                                    do {
                                        s32 v34 = (s32)roomIndex + 1;
                                        s32 v35 = field<s32>(freeRooms, 0x4);
                                        s32 v36 = field<s32>(freeRooms, 0x8);
                                        s32 v37 = v36 + roomIndex;
                                        if (v35 <= v37) v37 -= v35;
                                        s32 v38 = v36 + v34;
                                        if (v35 <= v38) v38 -= v35;
                                        s32 v39 = field<s32>(freeRooms, 0x0);
                                        roomIndex = (s32)roomIndex + 1;
                                        field<s32>(v39, v37 * 4) = field<s32>(v39, v38 * 4);
                                    } while (field<s32>(freeRooms, 0xC) - 1 > (s32)roomIndex);
                                }
                                field<s32>(freeRooms, 0xC)--;
                            }
                            ShadowLinkPacket* p5 = packets[1];
                            s32 freeEntry = 0;
                            s32 packetIndex = (s32)((u8*)packets[2] + packetNum);
                            if ((s32)p5 <= packetIndex) packetIndex -= (s32)p5;
                            ShadowLinkPacket* shadowLinkPacket2 = &(*packets)[packetIndex];
                            s32 v42 = room;
                            while (mEntries[freeEntry].mRoom >= 0) {
                                freeEntry++;
                                if (freeEntry == 0x14) goto L185;
                            }
                            new ((void*)((s32)freeRooms + 0x708)) ShadowLinkEntry(shadowLinkPacket2);
                            field<u8>(freeRooms, 0x70E) = v42;
                            field<u8>(freeRooms, 0x70D) = 1;
                            memcpy(&mEntries[freeEntry], (void*)((s32)freeRooms + 0x708), 64);
                            s32 v45 = field<s32>(freeRooms, 0x750);
                            field<s32>(freeRooms, 0x74C)++;
                            field<s32>(freeRooms, 0x754)++;
                            if (v45 == 0) {
                                field<s32>(field<s32>(freeRooms, 0x758), 0x0) = mReceivedNum + 1;
                            } else {
                                field<s32>(field<s32>(freeRooms, 0x75C), 0x0) = mMadeUpNum + 1;
                            }
                        }
                    L185:;
                        packetNum++;
                        j++;
                        if (packets == packets && packetNum == field<s32>(freeRooms, 0x6E8)) break;
                    }
                }
                if (field<s32>(freeRooms, 0x74C) > 0) {
                    s32 newNum = field<s32>(freeRooms, 0x74C) + mNewNum;
                    mNewNum = newNum;
                    if (newNum > 0x14) newNum = 0x14;
                    mNewNum = newNum;
                    bool isSaved = sSaveMgr->saveShadowLinks();
                    if (!isSaved) mNeedsSave = true;
                }
            }
        L19B:;
            mIsReceiving = false;
        }
        if (field<u8>(field<s32>(freeRooms, 0x704), 0x9F) != 0 && mCrossMgr->isIdle() && sSleepMgr->mState == cSleepState_None) {
            s32 receivableNum = getReceivableNum();
            mCrossMgr->requestReceive(receivableNum);
            mIsReceiving = true;
            mNeedsReceive = false;
        }
    }
    ShadowLinkRegisterState registerState = mRegisterState;
    if (registerState == cShadowLinkRegisterState_Sending) {
        isIdle = mCrossMgr->isIdle();
        if (!isIdle || sSleepMgr->mState != cSleepState_None) goto L1E8;
        u8 registerResult = mCrossMgr->mRegisterResult;
        if (registerResult != 0 && registerResult == 2) {
            newState = 3;
            goto L1D8;
        }
        mRegisterState = cShadowLinkRegisterState_Save;
        bool isSaveStarted = sSaveMgr->save(mSaveEntrance);
        if (!isSaveStarted) goto L1E8;
    } else {
        if (registerState != cShadowLinkRegisterState_Save) {
            if (registerState != cShadowLinkRegisterState_Saving || (u32)sSaveMgr->mState > 1) goto L1E8;
            newState = 0;
            goto L1D8;
        }
        bool isSaveStarted2 = sSaveMgr->save(mSaveEntrance);
        if (!isSaveStarted2) goto L1E8;
    }
    newState = 5;
L1D8:;
    mRegisterState = (ShadowLinkRegisterState)newState;
L1E8:;
    ShadowLinkBattle* battle = mBattle;
    if (battle) battle->update();
    u16 v59 = field<u16>(field<s32>(freeRooms, 0x704), 0xA2);
    if (v59 != 0) {
        s32 v60 = (v59 - 1) * 0x10000;
        field<u16>(field<s32>(freeRooms, 0x704), 0xA2) = (u32)v60 >> 16;
        if ((s32)((u32)v60 >> 16) == 0) {
            ActorMgr* sActorMgr2 = sActorMgr;
            if (sActorMgr2) {
                ActorBase** p6 = sActorMgr2->findNextActor(cActorId_NpcCrossOldMan, sActorMgr2->mTable.mActors);
                if (p6 != sActorMgr->mTable.mEnd) {
                    s32 v62 = field<s32>(freeRooms, 0x704);
                    if (field<u8>(v62, 0xA0) == 0) {
                        SaveMgr* sSaveMgr2 = sSaveMgr;
                        if ((!sSaveMgr2 || (u32)sSaveMgr2->mState <= 1) && field<u8>(v62, 0x9E) == 0) {
                            if (field<u8>(v62, 0x9C) != 0) {
                                bool v63 = mCrossMgr->isIdle();
                                if (!v63) goto L21C;
                                mIsLoading = false;
                            }
                            if (field<u8>(v62, 0x9D) == 0) {
                                if (field<u8>(v62, 0x9F) != 0) return;
                                bool v64 = mCrossMgr->isIdle();
                                if (v64 && sSleepMgr->mState == cSleepState_None) {
                                    s32 receivableNum3 = getReceivableNum();
                                    mCrossMgr->requestReceive(receivableNum3);
                                    mIsReceiving = true;
                                    return;
                                }
                            }
                        L21C:;
                            mNeedsReceive = true;
                        }
                    }
                }
            }
        }
    }
}

ShadowLinkMgr::ShadowLinkMgr()
    : mIcons(new CrossIcons()),
      mCrossMgr(new CrossMgr(this, mIcons, false)),
      mOpponent(NULL),
      mWinNum(0),
      mWinStreak(0),
      mReceivedNum(0),
      mMadeUpNum(0),
      mNewNum(0),
      mPlayTime(0),
      mIsLoading(false),
      mNeedsLoad(true),
      mIsReceiving(false),
      mNeedsReceive(false),
      mNeedsSave(false),
      mReceiveTimer(0),
      mRegisterState(cShadowLinkRegisterState_Ready),
      mSaveEntrance(0),
      mPractice(cShadowLinkPractice_None),
      mBattle(NULL)
{
    for (s32 i = 0; i < 2; i++) mMedals[i] = 0;
    for (s32 i = 0; i < 4; i++) mVisitedRooms[i] = 0;
}

void DemoModel::update()
{
    f32 x;
    ActorModel* model = mModel;
    if (!model) return;
    if (!mIsAttached) {
        if (mIsMoved) {
            model->mFlags |= 0x40000000;
            makeIdentity(&model->mMatrix);
            ActorModel* model2 = mModel;
            model2->mFlags |= 0x40000000;
            f32 y = mPosition.y;
            f32 z = mPosition.z;
            model2->mMatrix.m[0][3] += mPosition.x;
            model2->mMatrix.m[1][3] += y;
            model2->mMatrix.m[2][3] += z;
        }
    } else {
        model->mFlags |= 0x40000000;
        copyMatrix(&model->mMatrix, sDemoMgr->getActorNodeMatrix(mActorIndex, mActorNode));
        ActorModel* model3 = mModel;
        f32 actorFade2 = sDemoMgr->getActorFade(mActorIndex);
        model3->setDrawAlpha(0, actorFade2);
    }
    updateBaseAnim();
    if (mIsVisibilityPlaying) {
        Animator* visibilityAnimator = mVisibilityAnimator;
        if (visibilityAnimator) {
            visibilityAnimator->update();
            mVisibilityAnimator->apply(mModel, 0);
        }
    }
    updateMaterialAnim();
    mModel->updateMatrix();
}

void EffectMgr::loadLinks()
{
    s32 path2[9];
    GameLoadArg path;
    EventPlayerHost* eventPlayerHost;
    path.mInstanceHeap = NULL;
    path.mLoadDataHeap = NULL;
    path.mInstanceAlignment = 32;
    path.mLoadDataAlignment = 0;
    path.mLoadDataBuffer = NULL;
    path.mLoadDataBufferSize = 0;
    path.mFactory = NULL;
    path.mDevice = NULL;
    path.mDivSize = 0;
    new (&path) sead::SafeString((const char*)data_006C57E0);
    new (&path.mFolder) sead::SafeString("World");
    path.mLevel = 7;
    path.mArchive = 4;
    path.mPath.mStringTop = "Elink/Jack.bin";
    path.mCopiesData = false;
    path.mIsUnlisted = false;
    path.unk36 = 0xB;
    GameResource* gameResource = sGameResourceMgr->load(&path);
    mEffectLink->addResource(gameResource->mRawData);
    path.mInstanceHeap = NULL;
    path.mLoadDataHeap = NULL;
    path.mInstanceAlignment = 32;
    path.mLoadDataAlignment = 0;
    path.mLoadDataBuffer = NULL;
    path.mLoadDataBufferSize = 0;
    path.mFactory = NULL;
    path.mDevice = NULL;
    path.mDivSize = 0;
    new (&path) sead::SafeString((const char*)data_006C57E0);
    field<s32>(&path, 0x2C) = (s32)data_006F5988;
    path.mLevel = 7;
    path.mFolder.mStringTop = "World";
    path.mArchive = 4;
    path.mPath.mStringTop = "Sound/Slink.bin";
    path.mCopiesData = false;
    path.mIsUnlisted = false;
    path.unk36 = 0xD;
    GameResource* gameResource2 = sGameResourceMgr->load(&path);
    mSoundLink->addResource(gameResource2->mRawData);
    void* p = operator new(0x5C);
    if (!p) {
        eventPlayerHost = NULL;
    } else {
        field<s32>(p, 0x0) = (s32)data_006F8080;
        new ((u8*)p + 0x4) EventPlayer();
        eventPlayerHost = (EventPlayerHost*)p;
        new (path2) EventPlayerArg("CommonUser", eventPlayerHost);
        field<s32>(path2, 0x8) = 0;
        field<s32>(path2, 0xC) = (s32)((u8*)eventPlayerHost + 0x44);
        field<s32>(path2, 0x10) = (s32)((u8*)eventPlayerHost + 0x50);
        ((EventPlayer*)((u8*)eventPlayerHost + 0x4))->initialize((EventPlayerArg*)path2, NULL);
    }
    mCommonPlayer = eventPlayerHost;
}

void EffectMgr::unloadLinks()
{
    mEffectLink->removeResource(-1);
}

void EnemyMgr::createInstance(sead::Heap* heap)
{
    s32 disposer;
    void* mgr;
    if (!sEnemyMgr) {
        void* memory = operator new[](0x24, heap, 4);
        if ((s32)((u8*)memory + 0x10) == 0) {
            disposer = 0;
        } else {
            new ((u8*)memory + 0x10) sead::IDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            disposer = (s32)((u8*)memory + 0x10);
            field<s32>(disposer, 0x0) = (s32)data_006F80B8;
        }
        sEnemyMgrDisposer = (sead::IDisposer*)disposer;
        if (!memory) {
            mgr = NULL;
        } else {
            new (memory) sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap);
            mgr = memory;
            field<f32>(mgr, 0x20) = 0.0f;
            field<s32>(mgr, 0x0) = (s32)data_006EBEE0;
        }
        sEnemyMgr = (EnemyMgr*)mgr;
    }
}

// From 0 at a camera angle of 40 degrees to 1 at 80 degrees.
void EnemyMgr::update()
{
    f32 x;
    CameraMgr* sCameraMgr2 = sCameraMgr;
    if (sCameraMgr2) {
        MainCamera* camera = sCameraMgr2->mCamera;
        if (camera) {
            s32 angleX = camera->mAngleX;
            if (angleX > 0x38E38E38) angleX = 0x38E38E38;
            if (angleX < 0x1C71C71C) angleX = 0x1C71C71C;
            x = (f32)(angleX + (s32)(s32)0xE38E38E4) * 2.0954758e-9f;
            goto L14;
        }
    }
    x = 1.0f;
L14:;
    mCameraTilt = x;
}

EventMgr* createEventMgr(sead::Heap* heap)
{
    if (!sEventMgr) {
        void* p = operator new[](0xCC, heap, 4);
        void* p2 = p;
        if (!p2) {
            sEventMgrDisposer = (sead::IDisposer*)p2;
            p2 = NULL;
        } else {
            new (p) EventMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sEventMgrDisposer = (sead::IDisposer*)p;
            field<u8>(p2, 0x10) = 0;
            field<s32>(p2, 0x18) = (s32)((u8*)p2 + 0x14);
            field<s32>(p2, 0x1C) = 0;
            field<s32>(p2, 0x14) = (s32)((u8*)p2 + 0x14);
            field<s32>(p2, 0x20) = -1;
            field<s32>(p2, 0x28) = (s32)((u8*)p2 + 0x24);
            field<s32>(p2, 0x2C) = 0;
            field<s32>(p2, 0x30) = -1;
            field<s32>(p2, 0x24) = (s32)((u8*)p2 + 0x24);
            field<s32>(p2, 0x34) = (s32)data_006F54CC;
            field<s32>(p2, 0x3C) = (s32)((u8*)p2 + 0x38);
            field<s32>(p2, 0x40) = 0;
            field<s32>(p2, 0x38) = (s32)((u8*)p2 + 0x38);
            field<s32>(p2, 0x44) = 0;
            __aeabi_memclr((u8*)p2 + 0x48, 128);
            field<s32>(p2, 0xC8) = (s32)&sPadMgr->mPads[3].mBase;
            field<s32>(p2, 0x20) = 32;
            field<s32>(p2, 0x30) = 0x28;
        }
        sEventMgr = (EventMgr*)p2;
    }
    return sEventMgr;
}

void EventMgr::addReceiver(EventReceiver* receiver)
{
    if (sSceneMgr->mSceneKind == cSceneKind_FileSelect) return;
    if (receiver->mIsRegistered) {
        sead::ListImpl* list = receiver->mList;
        if (list) {
            receiver->mList = NULL;
            receiver->mListNode.erase();
            list->mCount--;
        }
        receiver->mIsRegistered = false;
    }
    sead::ListImpl* list2 = receiver->mList;
    if (list2) {
        receiver->mList = NULL;
        receiver->mListNode.erase();
        list2->mCount--;
    }
    receiver->mList = &mReceivers;
    mReceivers.mStartEnd.insertFront(&receiver->mListNode);
    mReceivers.mCount++;
    receiver->mIsRegistered = true;
}

void EventMgr::calc()
{
    Event* current = mCurrent;
    if (current) {
        mIsCalculating = true;
        s32 isDone = current->calc();
        mIsCalculating = false;
        if (isDone == 1) {
            Event* current2 = mCurrent;
            current2->end();
            mCurrent = NULL;
        }
    }
    mIsCalculating = true;
    sead::ListNode* next = mReceivers.mStartEnd.mNext;
    Event* current3 = mCurrent;
    for (;;) {
        sead::ListNode* next2 = next->mNext;
        if ((s32)next == (s32)&mReceivers) break;
        s32 receiver = field<s32>(field<s32>(next, 0x8), 0x20);
        if (receiver != 0) vcall<void>(receiver, 0x0, (s32)current3);
        next = next2;
    }
    mIsCalculating = false;
    startNext();
    s32 hasEvent = mCurrent ? 1 : 0;
    EffectSystem* sEffectSystem2 = sEffectSystem;
    sEffectSystem2->setGroupVisible(hasEvent ^ 1, 0);
    sEffectSystem2->setGroupVisible(hasEvent ^ 1, 2);
    if (hasEvent != 0) {
        s32 playerId = sPlayerMgr->getPlayerId();
        Actor* actor = sActorMgr->mTable.findById(playerId);
        if (actor) {
            Event* current4 = mCurrent;
            s32 hasEvent2 = current4 ? 1 : 0;
            if ((-hasEvent2 & (s32)actor) != 0 && !actor->mIsDead) {
                if ((s32)(actor->mFlags & 2) != 0) goto L60;
                PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                if ((sPlayerMgr2 && *sPlayerMgr2->mCarriedId == actor->mId) || current4->isActorActive(actor)) goto L60;
            }
        }
        sEffectSystem2->setGroupVisible(false, 9);
        sEffectSystem2->setGroupVisible(false, 0xA);
        goto L73;
    }
L60:;
    sEffectSystem2->setGroupVisible(true, 9);
    sEffectSystem2->setGroupVisible(true, 0xA);
L73:;
    if (mCurrent) sWorldRenderer->mCanUseCullingThread = false;
}

void SoundMgr::calcBgm()
{
    if (!mPlayerActor) return;
    mBgmMgr->calc();
}

void SoundMgr::updateStageBgm(bool isStageSwitch)
{
    s32 stopsForStage;
    BgmMgr* bgmMgr2;
    s32 stopFrames;
    s32 stopsForStage2;
    bool playsIntro;
    s32 playsBossClear;
    SceneKind sceneKind = sSceneMgr->mSceneKind;
    if (sceneKind == cSceneKind_FileSelect || sceneKind == cSceneKind_Staffroll) {
        mIsDemoSkipped = false;
        mOnlyPreparesStageBgm = false;
        mBgmMgr->reset(0);
        return;
    }
    sead::FixedSafeString<64> bgmName;
    s32 mayChange = 1;
    s32 wasStopped = 0;
    s32 fadeOutFrames = 0x3C;
    s32 resetsMusic = mayChange;
    s32 onlyPrepares = wasStopped;
    s32 v9 = 0x1E;
    if (mOnlyPreparesStageBgm || DemoMgr::isDemoStage()) onlyPrepares = 1;
    bool keepsBgm = mEnvSoundMgr->keepsBgm();
    if (keepsBgm && mBgmMgr->isPlaying()) {
        mayChange = 0;
        resetsMusic = mayChange;
        bool wasIndoors = mEnvSoundMgr->wasIndoors();
        if (wasIndoors) mBgmMgr->endIndoorVolume(0x2D);
    }
    mEnvSoundMgr->clearKeptCourses();
    if (!isStageSwitch) {
        if (!mHasLeftStage) goto L57;
        if ((u32)(sStageMgr->mLocation.mCourse - 9) <= 0xC && mBgmMgr->isPlaying(sead::SafeString(sBgmBossClearName))) {
            playsBossClear = 1;
        } else {
            playsBossClear = 0;
        }
        if (playsBossClear != 0) goto L159;
    }
    fadeOutFrames = 0x1E;
L57:;
    if (mayChange != 0) {
        bool locationBgmName = mEnvSoundMgr->getLocationBgmName(&bgmName, true);
        BgmMgr* bgmMgr = mBgmMgr;
        if (!locationBgmName) {
            bool v18 = bgmMgr->isAnyPlaying();
            if (!v18) {
                bool v19 = mBgmMgr->isAnyPlayingOrStarting();
                if (!v19) goto L8F;
                bgmMgr2 = mBgmMgr;
                stopFrames = 0;
            } else {
                if (mIsDemoSkipped || (!mBgmMgr->isPlaying(sead::SafeString(sBgmStaffCreditName)) && !mEnvSoundMgr->wasInDemoStage())) {
                    stopsForStage = 0;
                } else {
                    stopsForStage = 1;
                }
                bgmMgr2 = mBgmMgr;
                stopFrames = fadeOutFrames;
                if (stopsForStage != 0) {
                    bgmMgr2->stopForStage(stopFrames);
                    goto L8F;
                }
            }
            bgmMgr2->stopAll(stopFrames);
        L8F:;
            bool v27 = DemoMgr::isDemoStage();
            if (!v27 && sSceneMgr->mSceneKind != cSceneKind_Staffroll) mBgmMgr->freeWaiting();
        } else {
            bool v30 = bgmMgr->isPlaying(bgmName);
            if (!v30) {
                bool v32 = mBgmMgr->isAnyPlaying();
                if (!v32) {
                    bool v33 = mBgmMgr->isAnyPlayingOrStarting();
                    if (v33) mBgmMgr->stopAll(0);
                } else {
                    if (mIsDemoSkipped || (!mBgmMgr->isPlaying(sead::SafeString(sBgmStaffCreditName)) && !mEnvSoundMgr->wasInDemoStage())) {
                        stopsForStage2 = 0;
                    } else {
                        stopsForStage2 = 1;
                    }
                    BgmMgr* bgmMgr3 = mBgmMgr;
                    s32 v38 = fadeOutFrames;
                    if (stopsForStage2 == 0) {
                        bgmMgr3->stopAll(v38);
                    } else {
                        bgmMgr3->stopForStage(v38);
                    }
                    wasStopped = 1;
                }
                mBgmMgr->freeWaiting();
                const char* p = bgmName.cstr();
                s32 itemId = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(p);
                if (itemId != -1) {
                    if (wasStopped != 0 && (isStageSwitch || mHasLeftStage)) v9 = fadeOutFrames + 0xA;
                    bool isPlayerReturning = sPlayerMgr->isPlayerState(0x61);
                    if (!isPlayerReturning) {
                        bool v46 = bgmName.isEqual(sBgmCrossBattleName);
                        s32 v47 = v46 ? 1 : 0;
                        if (v47 == 0 && onlyPrepares == 0) {
                            bool isDarkIntro = bgmName.isEqual(sBgmFieldDarkIntroName);
                            if (!isDarkIntro) {
                                playsIntro = sSoundMgr->playsDarkWorldIntro(&sStageMgr->mLocation);
                                if (!playsIntro) goto L143;
                            }
                            playsIntro = true;
                        L143:;
                            if (!playsIntro) {
                                mBgmMgr->play(bgmName, v9, false, false);
                                goto L156;
                            }
                            mBgmMgr->play(bgmName, 0x3C, true, true);
                            goto L156;
                        }
                    }
                    mBgmMgr->prepare(bgmName);
                L156:;
                }
            }
        }
    }
L159:;
    if (resetsMusic != 0) mBgmMgr->reset(0x1E);
    s32 fadeInFrames = isStageSwitch ? 0xF : 0;
    mPlayer->setPlayerVolume(0x4000004, fadeInFrames, 1.0f);
    mPlayer->setPlayerVolume(0x4000008, fadeInFrames, 1.0f);
    mPlayer->setPlayerVolume(0x4000009, fadeInFrames, 1.0f);
    mPlayer->setPlayerVolume(0x400000A, fadeInFrames, 1.0f);
    s32 fadeInFrames2 = isStageSwitch ? 0xF : 0;
    mPlayer->setPlayerVolume(0x4000005, fadeInFrames2, 1.0f);
    mPlayer->setPlayerVolume(0x4000007, fadeInFrames2, 1.0f);
    mPlayer->setPlayerVolume(0x4000006, fadeInFrames2, 1.0f);
    mEnvSoundMgr->onStageStart(isStageSwitch);
    mHasLeftStage = false;
    mHasStageBgm = true;
    mIsDemoSkipped = false;
    mOnlyPreparesStageBgm = false;
}

void CameraMgr::createInstance(sead::Heap* heap)
{
    if (!sCameraMgr) {
        void* p = operator new[](0x100, heap, 4);
        void* p2 = p;
        if (!p2) {
            sCameraMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) CameraMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sCameraMgrDisposer = (sead::IDisposer*)p;
            new (p2) CameraMgr();
            p = p2;
        }
        sCameraMgr = (CameraMgr*)p;
    }
}

void CameraMgr::onStageSwitch()
{
    mSceneParam = &sSceneCameraParamMgr->mParam;
    field<u8>(this, 0xE2) = 0;
    mIsNextFocusWaiting = false;
}

void CameraMgr::update()
{
    PlayerCameraInfo playerCameraInfo;
    playerCameraInfo.mPosition = NULL;
    playerCameraInfo.mAngle = 0;
    playerCameraInfo.mFlags = 0;
    playerCameraInfo.mKind = 0;
    playerCameraInfo.mRoom = 0;
    playerCameraInfo.mWallInfo = NULL;
    playerCameraInfo.mWallAngle = 0;
    playerCameraInfo.mIsPreWallIn = false;
    sPlayerMgr->getCameraInfo(&playerCameraInfo);
    mCamera->calc(&playerCameraInfo);
    invertMatrix(&mInverseView, &mCamera->mLookAtCamera.mMatrix);
    sWorldRenderer->updateTilt(&mCamera->mLookAtCamera);
    sSoundMgr->setCamera(mCamera);
    f32 addDistance = mAddDistance;
    bool lastIgnoresFixedHeight = true;
    if (addDistance != 0.0f) {
        mIsAddDistanceChanged = lastIgnoresFixedHeight;
    } else {
        mIsAddDistanceChanged = mLastAddDistance != addDistance ? 1 : 0;
    }
    s32 addAngleX = mAddAngleX;
    if (addAngleX != 0) {
        mIsAddAngleXChanged = lastIgnoresFixedHeight;
    } else {
        s32 lastAddAngleX = mLastAddAngleX;
        if (lastAddAngleX != 0) lastAddAngleX = 1;
        mIsAddAngleXChanged = lastAddAngleX;
    }
    bool ignoresFixedHeight = mIgnoresFixedHeight;
    if (!ignoresFixedHeight) {
        lastIgnoresFixedHeight = mLastIgnoresFixedHeight;
        if (lastIgnoresFixedHeight) lastIgnoresFixedHeight = true;
    }
    mIsFixedHeightChanged = lastIgnoresFixedHeight;
    mLastAddDistance = addDistance;
    mLastAddAngleX = addAngleX;
    mAddDistance = 0.0f;
    mAddAngleX = 0;
    mLastIgnoresFixedHeight = ignoresFixedHeight;
    mIgnoresFixedHeight = false;
}

CameraMgr::CameraMgr()
    : mSceneParam(NULL),
      mCamera(new MainCamera(this)),
      mTrailId(0),
      mAddDistance(0.0f),
      mLastAddDistance(0.0f),
      mIsAddDistanceChanged(false),
      mAddAngleX(0),
      mLastAddAngleX(0),
      mIsAddAngleXChanged(false),
      mIgnoresFixedHeight(false),
      mLastIgnoresFixedHeight(false),
      mIsFixedHeightChanged(false),
      mIsZoomResetRequested(false),
      mHasResumeAngleY(false),
      mResumeAngleY(0),
      mIsNextFocusWaiting(false)
{
    unkE2[0] = 0;
    nn::math::MTX34Copy(&mInverseView, &sIdentityMatrix);
    nn::math::MTX34Copy((sead::Matrix34f*)unk4C, &sIdentityMatrix);
    for (s32 i = 0; i < 8; ++i) {
        mFissureIds[i] = 0;
        mOffsetAreaIds[i] = 0;
    }
}

void StageMgr::initialize(sead::TaskMgr* taskMgr, TaskMainGame* scene)
{
    sead::TaskClassId classId;
    sSleepMgr->startScenePreparation();
    mScene = scene;
    SceneEnvMgr::loadCommonLights();
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame) ShadowLinkMgr::createInstance(NULL);
    CollisionMgr::createInstance(NULL);
    createEventMgr(NULL);
    sEventMgr->addReceiver(&mEventReceiver);
    MapMgr::createInstance(NULL);
    ActorCircleMgr::createInstance(NULL);
    createActorMgr(NULL);
    sActorMgr->init(NULL);
    data_0070BB68 = 1;
    PlayerObjectMgr::createInstance(NULL);
    sPlayerObjectMgr->createPlayer();
    data_0070BB68 = -1;
    SceneCameraParamMgr::createInstance(NULL);
    CameraLimitAreaMgr::createInstance(NULL);
    CameraMgr::createInstance(NULL);
    MenuMgr::createInstance(NULL);
    sMenuMgr->initialize();
    EnemyMgr::createInstance(NULL);
    MiniGameMgr::createInstance(NULL);
    SaveMgr* sSaveMgr2 = sSaveMgr;
    if (!sSaveMgr2->mFile->mIsInactive) sSaveMgr2->load();
    sead::TaskBase* scene2 = mScene;
    vcall<void>(scene2, 0x6C);
    classId.mFactory = (s32)&createTaskCourse;
    classId.mType = 2;
    sead::TaskCreateArg arg(&classId);
    arg.mParent = scene;
    mCourseTask = (TaskCourse*)taskMgr->createTaskSync(&arg);
}

void StageMgr::createInstance(sead::Heap* heap)
{
    if (!sStageMgr) {
        void* p = operator new[](0x200, heap, 4);
        void* p2 = p;
        if (!p2) {
            sStageMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) StageMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sStageMgrDisposer = (sead::IDisposer*)p;
            ((StageMgr*)p2)->construct();
            p = p2;
        }
        sStageMgr = (StageMgr*)p;
    }
}

void StageMgr::onEventCalc(Event* event)
{
    s32 work[18];
    f32 x;
    if (!mIsPlayerArriving) {
        if (mIsChangeRequested && requestChange(&mRequestedLocation, cFaderKind_SimpleBlack, false)) {
            mIsChangeRequested = false;
            sMapMgr->mHasVr = false;
        }
    } else {
        MapMgr* sMapMgr2 = sMapMgr;
        f32 y = sMapMgr2->mEntrance.mPosition.y;
        f32 z = sMapMgr2->mEntrance.mPosition.z;
        f32 x5 = sMapMgr2->mEntrance.mStartPosition.x;
        f32 y2 = sMapMgr2->mEntrance.mStartPosition.y;
        f32 z2 = sMapMgr2->mEntrance.mStartPosition.z;
        f32 angle = flt(sMapMgr2->mEntrance.mAngle);
        f32 x6 = field<f32>(sMapMgr2, 0x2C);
        field<f32>(work, 0x10) = sMapMgr2->mEntrance.mPosition.x;
        field<f32>(work, 0x14) = y;
        field<f32>(work, 0x18) = z;
        field<f32>(work, 0x1C) = x5;
        field<f32>(work, 0x20) = y2;
        field<f32>(work, 0x24) = z2;
        field<f32>(work, 0x28) = angle;
        field<f32>(work, 0x2C) = x6;
        copy<2>((void*)((s32)work + 0x30), &sMapMgr2->mEntrance.mPlacementId);
        sinCos((f32*)work, (f32*)((s32)work + 8), bits(angle));
        field<f32>(work, 0x4) = 0.0f;
        ((sead::Vector3f*)work)->normalize();
        ((sead::Vector3f*)((s32)work + 0x38))->setSub(*(sead::Vector3f*)((s32)work + 16), *sPlayerMgr->mPlayerPosition);
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        f32 distance = field<f32>(work, 0x0) * field<f32>(work, 0x38) + field<f32>(work, 0x4) * field<f32>(work, 0x3C) + field<f32>(work, 0x8) * field<f32>(work, 0x40);
        if (!(distance > 0.0f)) distance = -distance;
        if (sPlayerMgr2->walkToExit((RoomExit*)((s32)work + 16), (sead::Vector3f*)work, distance)) mIsPlayerArriving = false;
    }
}

bool StageMgr::requestChange(StageLocation* location, FaderKind fader, bool isWholeCourse)
{
    FaderKind faderKind = fader;
    if (sSceneMgr->mScene) {
        if (mNextLocation.mCourse == (Course)-1 && sPlayerMgr->canLeave()) {
            if (faderKind == cFaderKind_Loading) {
                Course course = location->mCourse;
                if (course == mLocation.mCourse && (course == cCourse_FieldLight || course == cCourse_FieldDark)) {
                    faderKind = cFaderKind_SimpleBlack;
                } else {
                    sead::FaderTaskBase* faderTaskBase = sFaderMgr->startFader(cFaderKind_Loading);
                    if (faderTaskBase) {
                        FaderBase* faderBase = sead::DynamicCast<FaderBase>(faderTaskBase);
                        if (faderBase) ((LoadingFader*)faderBase)->setCourse(location->mCourse);
                    }
                }
            }
            if (!isWholeCourse && location->mCourse == mLocation.mCourse) {
                s32 isScrollingNow = StageMgr::isScrolling(location);
                if (isScrollingNow == StageMgr::isScrolling(&mLocation)) {
                    if (!mCourseTask->requestStage(faderKind)) return false;
                    mNextLocation = *location;
                    sPlayerMgr->requestRoomChangeEvent();
                    sSoundMgr->onStageChange(location);
                    sMapMgr->mHasVr = false;
                    return true;
                }
            }
            Course course2 = location->mCourse;
            if ((course2 == cCourse_Demo || course2 == cCourse_TestDemo) && faderKind == cFaderKind_Loading) faderKind = cFaderKind_SimpleBlack;
            if (mCourseTask->requestCourse(&mCourseTask, faderKind)) {
                mNextLocation = *location;
                sPlayerMgr->requestRoomChangeEvent();
                sSoundMgr->onCourseChange(&mNextLocation);
                return true;
            }
        }
        return false;
    }
    return true;
}

void StageMgr::loadArchive(GameLoadArg* arg)
{
    mPreloadedArchive = sGameResourceMgr->loadStageArchive(arg, false);
}

void StageMgr::switchToPreloaded()
{
    s32 isRunning;
    sead::Heap* prevHeap;
    if (mPreloadNum != 0) {
        AppFramework* framework = sSceneMgr->mFramework;
        nngxBindCmdlist(framework->mCmdlists[framework->mCmdlistIndex * -1 + 1]);
        nngxGetCmdlistParameteri(cCmdlistParameter_IsRunning, &isRunning);
        if (isRunning != 0) nngxWaitCmdlistDone();
        nngxStopCmdlist();
        nngxClearCmdlist();
        nngxBindCmdlist(framework->mCmdlists[framework->mCmdlistIndex]);
        s32 otherIndex = (u16)(1 - mStageHeapIndex);
        mStageHeapIndex = otherIndex;
        sead::Heap* heap0 = mStageHeaps[safeIndex(otherIndex, 2)];
        heap0->freeAll();
        u16 stageHeapIndex = mStageHeapIndex;
        sead::Heap* stageHeap = mStageHeaps[safeIndex(stageHeapIndex, 2)];
        if (!stageHeap) {
            prevHeap = (sead::Heap*)1;
        } else {
            prevHeap = sHeapMgr->setCurrentHeap(stageHeap);
        }
        sSceneEnvMgr->exitStage(true);
        s32 i = 0;
        ActorCircleMgr* sActorCircleMgr2 = sActorCircleMgr;
        if (sActorCircleMgr2->mCircles.mPtrNum > 0) {
            do {
                void* ptrs = sActorCircleMgr2->mCircles.mPtrs[i];
                i++;
                field<s32>(ptrs, 0x0) = (s32)sActorCircleMgr2->mFreeCircles;
                sActorCircleMgr2->mFreeCircles = (ActorCircle*)ptrs;
            } while (sActorCircleMgr2->mCircles.mPtrNum > i);
        }
        sActorCircleMgr2->mCircles.mPtrNum = 0;
        sActorCircleMgr2->mActiveCircles.mPtrNum = 0;
        sMapMgr->exitStage();
        sMenuMgr->exitStage();
        Course course = mLocation.mCourse;
        bool isSlitOn = true;
        if (course != cCourse_CaveLight) {
            if (course > cCourse_CaveLight) {
                if (course != cCourse_Demo && course != cCourse_TestDemo) goto L5C;
            } else if (course != cCourse_FieldLight && course != cCourse_IndoorLight) {
                goto L5C;
            }
        }
        isSlitOn = sEventMgr->isFlagOn(0x1FE);
    L5C:;
        if (sSceneMgr->mSceneKind == cSceneKind_Staffroll) isSlitOn = false;
        sIsSlitOn = isSlitOn;
        ActorProfile::unloadModels(1);
        sActorMgr->cancelRequests();
        sSceneEnvMgr->prepareStage(&mLocation);
        sCameraLimitAreaMgr->clear();
        sSceneCameraParamMgr->selectStage();
        sMapMgr->load();
        sLightMgr->startStageTransition();
        sPlayerObjectMgr->onStageSwitch();
        sCameraMgr->onStageSwitch();
        sead::Heap* captureHeap = sTaskRender->mCaptureHeap;
        captureHeap->freeAll();
        sMenuMgr->prepareStage();
        mIsPlayerArriving = true;
        sSoundMgr->onStageSwitch();
        sead::Heap* prevHeap2 = prevHeap;
        mPreloadNum = 0;
        if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(prevHeap2);
    }
}

void StageMgr::update()
{
    if (!mIsStageLoading && field<u8>(this, 0x66) == 0) {
        mFrame++;
        mCourseFrame++;
        mStageFrame++;
        mLongPlayTimer++;
        if (sSceneMgr->mLoadThread->mLoadState != cBackgroundLoadState_Idle) sWorldRenderer->mCanUseCullingThread = false;
        if (mFreesOtherHeap) {
            sGameResourceMgr->freeOtherStageHeap();
            mFreesOtherHeap = false;
        }
        sEventMgr->calc();
        sMessageMgr->update();
        DemoMgr* sDemoMgr2 = sDemoMgr;
        if (sDemoMgr2) sDemoMgr2->update();
        if (mUpdatesActors && sSceneMgr->mScene) {
            sCameraMgr->update();
            sMapMgr->update();
            sEnemyMgr->update();
            sActorMgr->calc();
            sActorCircleMgr->update();
        }
        ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
        if (sShadowLinkMgr2) sShadowLinkMgr2->update();
        sMenuMgr->update();
        sMiniGameMgr->update();
        if (mPreloadNum != 0) switchToPreloaded();
    }
}

void StageMgr::exitScene()
{
    sPlayerObjectMgr->exitScene();
    SceneEnvMgr::disableLights();
    MenuMgr::unloadLayouts();
    sMiniGameMgr->reset();
}

StageMgr* StageMgr::construct()
{
    mCourseTask = NULL;
    mScene = NULL;
    mLocation.mCourse = cCourse_FieldLight;
    mLocation.mStage = 0;
    mLocation.mEntrance = 0;
    mLocation.mHasEntrance = false;
    mLastEntrance.mCourse = cCourse_FieldLight;
    mLastEntrance.mStage = 0;
    mLastEntrance.mEntrance = 0;
    mLastEntrance.mHasEntrance = false;
    mEscapeLocation.mCourse = cCourse_FieldLight;
    mEscapeLocation.mStage = 0;
    mEscapeLocation.mEntrance = 0;
    mEscapeLocation.mHasEntrance = false;
    mCourseStart.mCourse = cCourse_FieldLight;
    mCourseStart.mStage = 0;
    mCourseStart.mEntrance = 0;
    mCourseStart.mHasEntrance = false;
    mNextLocation.mCourse = cCourse_FieldLight;
    mNextLocation.mStage = 0;
    mNextLocation.mEntrance = 0;
    mNextLocation.mHasEntrance = false;
    mRequestedLocation.mCourse = cCourse_FieldLight;
    mRequestedLocation.mStage = 0;
    mRequestedLocation.mEntrance = 0;
    mRequestedLocation.mHasEntrance = false;
    mIsStageLoading = true;
    mIsCourseLoading = true;
    mUsesStartLocation = true;
    mIsPlayerArriving = false;
    mIsChangeRequested = false;
    mUpdatesActors = true;
    field<u8>(this, 0x66) = 0;
    mFreesOtherHeap = false;
    mPreloadNum = 0;
    mStageHeapIndex = 0;
    mCaptureHeap = NULL;
    mFrame = 0;
    mCourseFrame = 0;
    mStageFrame = 0;
    mLongPlayTimer = 0;
    field<s32>(this, 0x88) = 0;
    f32 x = data_006947EC;
    f32 x2 = data_006947F0;
    new (&mEventReceiver) sead::IDisposer();
    field<s32>(this, 0x98) = (s32)data_006F54BC;
    mEventReceiver.mListNode.mPrev = NULL;
    mEventReceiver.mListNode.mNext = NULL;
    mEventReceiver.mSelf = &mEventReceiver;
    mEventReceiver.mList = NULL;
    mEventReceiver.mDelegate = NULL;
    mEventReceiver.mIsRegistered = false;
    if (&mEventReceiver.mDefaultDelegate) {
        mEventReceiver.mDefaultDelegate.mObject = (ActorBase*)this;
        (f32&)mEventReceiver.mDefaultDelegate.mFunction = x;
        (f32&)mEventReceiver.mDefaultDelegate.mAdjust = x2;
        field<s32>(this, 0xBC) = (s32)data_006F7B90;
    }
    mEventReceiver.mDelegate = &mEventReceiver.mDefaultDelegate;
    mPreloadedArchive = NULL;
    mPreloadedLocation.mCourse = cCourse_FieldLight;
    mPreloadedLocation.mStage = 0;
    mPreloadedLocation.mEntrance = 0;
    mPreloadedLocation.mHasEntrance = false;
    mArchivePath.mStringTop = &mArchivePath.mBuffer[0];
    mArchivePath.mBufferSize = 0x100;
    ((char*)mArchivePath.mStringTop)[255] = 0;
    *((char*)mArchivePath.mStringTop) = 0;
    field<s32>(this, 0xE4) = (s32)data_006F5BD0;
    s32 v2 = data_006947F4;
    s32 v3 = data_006947F8;
    mLoadDelegate.mOwner = this;
    mLoadDelegate.mFunction[0] = v2;
    mLoadDelegate.mFunction[1] = v3;
    field<s32>(this, 0x1F0) = (s32)data_006F7B9C;
    mStageHeaps[0] = NULL;
    mStageHeaps[1] = NULL;
    return this;
}

void DemoActor::update()
{
    sead::Vector3f matrix2;
    sead::Matrix34f matrix;
    sead::Vector3f axis;
    sead::Vector3f direction;
    s32 directionAngle;
    sead::Matrix33f rotation;
    sead::Quatf quat;
    s32 angle;
    f32 y;
    f32 m;
    sead::Matrix34f* transMatrix;
    f32 z;
    f32 x;
    if (mModel) {
        updateFade();
        if (mIsTransPlaying && mTransModel) {
            Animator* transAnimator = mTransAnimator;
            if (transAnimator) {
                transAnimator->update();
                mTransAnimator->apply(mTransModel, 0);
                mTransModel->updateMatrix();
            }
        }
        s32 transNode = mTransNode;
        if (mIsTransPlaying) {
            ActorModel* transModel = mTransModel;
            if (transModel) {
                transMatrix = &transModel->mSkeletonState->mMatrices[transNode];
                goto L23;
            }
        }
        transMatrix = NULL;
    L23:;
        f32 scale = mScale;
        matrix.m[0][0] = scale;
        matrix.m[0][1] = 0.0f;
        matrix.m[0][2] = 0.0f;
        matrix.m[1][0] = 0.0f;
        matrix.m[1][1] = scale;
        matrix.m[1][2] = 0.0f;
        matrix.m[2][0] = 0.0f;
        matrix.m[2][1] = 0.0f;
        matrix.m[2][2] = scale;
        matrix.m[0][3] = 0.0f;
        matrix.m[1][3] = 0.0f;
        matrix.m[2][3] = 0.0f;
        if (transMatrix && mFollowsTransNode) {
            copyMatrix(&matrix, transMatrix);
            f32 steepness = sDemoMgr->mCameraAnim.mSteepness;
            if (steepness > 0.0f) {
                direction.x = 0.0f;
                direction.y = 0.0f;
                direction.z = 1.0f;
                rotateVector(&direction, &matrix, &direction);
                z = direction.z;
                f32 directionX = direction.x;
                if (z == 0.0f && directionX == 0.0f) {
                    angle = 0;
                } else if (!(z >= 0.0f)) {
                    if (!(directionX >= 0.0f)) {
                        if (!(z <= directionX)) {
                            angle = (s32)(s32)0xC0000000 - atanTable(z / directionX);
                        } else {
                            angle = atanTable(directionX / z) + (s32)(s32)0x80000000;
                        }
                    } else if (!(-z >= directionX)) {
                        angle = atanTable(-z / directionX) + 0x40000000;
                    } else {
                        angle = (s32)(s32)0x80000000 - atanTable(directionX / -z);
                    }
                } else if (!(directionX >= 0.0f)) {
                    if (!(z >= -directionX)) {
                        angle = atanTable(z / -directionX) + (s32)(s32)0xC0000000;
                    } else {
                        angle = -atanTable(-directionX / z);
                    }
                } else if (!(z >= directionX)) {
                    angle = 0x40000000 - atanTable(z / directionX);
                } else {
                    angle = atanTable(directionX / z);
                }
                directionAngle = angle;
                s32 wavePhase = degToAngle(-90.0f + 180.0f * ((1.0f - (f32)(u32)absAngle(&directionAngle) * 8.381903e-8f * 0.0055555557f) * steepness));
                f32* p = &sSinCosTable[((u32)wavePhase >> 0x18) * 4];
                f32 x50 = (f32)mBackTilt;
                s32 tilt = toInt(x50 + ((f32)mFrontTilt - x50) * ((*p + p[1] * ((f32)(u32)(wavePhase & 0xFFFFFF) * 5.9604645e-8f) + 1.0f) * 0.5f));
                axis.x = -1.0f;
                axis.y = 0.0f;
                axis.z = 0.0f;
                rotateY(&axis, -directionAngle);
                makeQuat(&quat, &axis, tilt);
                makeMatrix(&rotation, &quat);
                multiplyRotation(&matrix, &matrix, &rotation);
                f32 scale2 = mScale;
                scaleMatrix(&matrix, scale2, scale2, scale2);
            }
        }
        f32 x71 = matrix.m[0][3] + mPosition.x;
        y = mPosition.y;
        f32 z2 = mPosition.z;
        matrix.m[0][3] = x71;
        f32 x72 = matrix.m[1][3] + y;
        matrix.m[1][3] = x72;
        f32 x73 = matrix.m[2][3] + z2;
        matrix.m[2][3] = x73;
        DemoMgr* sDemoMgr2 = sDemoMgr;
        sead::Vector3f* vector3f = sDemoMgr2 ? &sDemoMgr2->mOffset : (sead::Vector3f*)&sead::Vector3f::zero;
        matrix.m[0][3] = x71 + vector3f->x;
        matrix.m[1][3] = x72 + vector3f->y;
        matrix.m[2][3] = x73 + vector3f->z;
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        copyMatrix(&model->mMatrix, &matrix);
        ((DemoModel*)this)->updateBaseAnim();
        if (mIsVisibilityPlaying) {
            Animator* visibilityAnimator = mVisibilityAnimator;
            if (visibilityAnimator) {
                visibilityAnimator->update();
                mVisibilityAnimator->apply(mModel, 0);
            }
        }
        ((DemoModel*)this)->updateMaterialAnim();
        mModel->updateMatrix();
        ShadowVolume* follower = mShadowVolume;
        if (follower) {
            s32 centerNode = mCenterNode;
            sead::Matrix34f* nodeMatrix = &mModel->mSkeletonState->mMatrices[centerNode];
            m = nodeMatrix->m[1][3];
            f32 m2 = nodeMatrix->m[2][3];
            follower->mPosition.x = nodeMatrix->m[0][3];
            follower->mPosition.y = m;
            follower->mPosition.z = m2;
            follower->mIsScaleChanged = true;
            mShadowVolume->mIsScaleChanged = true;
        }
    }
    SoundSource* soundSource = mSoundSource;
    if (soundSource) {
        bool hasSounds = soundSource->hasSounds();
        if (!hasSounds) {
            mSoundSource = NULL;
        } else {
            s32 centerNode2 = mCenterNode;
            sead::Matrix34f* soundMatrix = &mModel->mSkeletonState->mMatrices[centerNode2];
            matrix2.x = soundMatrix->m[0][3];
            matrix2.y = soundMatrix->m[1][3];
            matrix2.z = soundMatrix->m[2][3];
            mSoundSource->setPosition(matrix2);
        }
    }
}

// Six lights and, behind them, one color for the lights of the actors.
void DemoLightFade::updateAll(DemoLightFade* fades)
{
    s32 color[4];
    f32 ratio;
    for (s32 i = 0; i < 6; i++) {
        fades[safeIndex(i, 6)].update(i);
    }
    if (field<u8>(fades, 0x1A8) == 0) return;
    s32 frameNum = field<s32>(fades, 0x1A0);
    s32 frame = field<s32>(fades, 0x1A4) + 1;
    field<s32>(fades, 0x1A4) = frame;
    if (frameNum > frame) {
        ratio = (f32)frame / (f32)frameNum;
    } else {
        ratio = 1.0f;
        field<u8>(fades, 0x1A8) = 0;
    }
    copy<4>(((sead::Color4f*)color), (u8*)fades + 0x180);
    ((sead::Color4f*)color)->setLerp((*(sead::Color4f*)color), *(sead::Color4f*)((u8*)fades + 0x190), ratio);
    LightMgr* sLightMgr2 = sLightMgr;
    for (s32 j = 0; sLightMgr2->mTransitions.mPtrNum > j; j++) {
        void** ptrNum = (void**)sLightMgr2->mTransitions.mPtrNum;
        void* p = (u32)(s32)ptrNum > (u32)j ? sLightMgr2->mTransitions.mPtrs[j] : NULL;
        if (field<s16>(p, 0x6) == -1) {
            void** p2 = ptrNum;
            s32 v5 = j;
            if ((u32)(s32)p2 > (u32)v5) ptrNum = sLightMgr2->mTransitions.mPtrs;
            void* transition = (u32)(s32)p2 > (u32)v5 ? ptrNum[j] : NULL;
            for (s32 k = 0; k < 6; k++) {
                s32 v6 = (s32)((u8*)transition + safeIndex(k, 6) * 4 + 0x8);
                if (field<s32>(v6, 0x0) != 0) {
                    f32 r = ((sead::Color4f*)color)->r;
                    s32 lightSet = field<s32>(transition, safeIndex(k, 6) * 4 + 0x8);
                    f32 g = ((sead::Color4f*)color)->g;
                    f32 b = ((sead::Color4f*)color)->b;
                    f32 a = ((sead::Color4f*)color)->a;
                    field<f32>(lightSet, 0x28) = r;
                    field<f32>(lightSet, 0x2C) = g;
                    field<f32>(lightSet, 0x30) = b;
                    field<f32>(lightSet, 0x34) = a;
                    f32 x8 = field<f32>(lightSet, 0x2C);
                    f32 x9 = field<f32>(lightSet, 0x30);
                    f32 x10 = field<f32>(lightSet, 0x34);
                    field<f32>(lightSet, 0x18) = r;
                    field<f32>(lightSet, 0x1C) = x8;
                    field<f32>(lightSet, 0x20) = x9;
                    field<f32>(lightSet, 0x24) = x10;
                }
            }
            sLightMgr2->mIsAllForced = true;
        }
    }
}

void PlayerObjectMgr::createPlayer()
{
    s32 actorParam[177];
    ((ActorParam*)actorParam)->mAngleY = 0;
    ((ActorParam*)actorParam)->mAngleZ = 0;
    ((ActorParam*)actorParam)->mAngleX = 0;
    ((ActorParam*)actorParam)->mPlacementType = 0;
    ((ActorParam*)actorParam)->mParentId = 0;
    field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
    ((ActorParam*)actorParam)->reset();
    ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_PlayerObject);
    ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)actorParam), 0);
    PlayerObject* playerObject = sead::DynamicCast<PlayerObject>(actorBase);
    mPlayer = playerObject;
}

void PlayerObjectMgr::createInstance(sead::Heap* heap)
{
    if (!sPlayerObjectMgr) {
        void* memory = operator new[](0x18, heap, 4);
        void* mgr = memory;
        if (!mgr) {
            sPlayerObjectMgrDisposer = (sead::IDisposer*)mgr;
            mgr = NULL;
        } else {
            new (memory) PlayerObjectMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sPlayerObjectMgrDisposer = (sead::IDisposer*)memory;
            field<s32>(mgr, 0x10) = (s32)new PlayerModelResources();
            field<s32>(mgr, 0x14) = 0;
        }
        sPlayerObjectMgr = (PlayerObjectMgr*)mgr;
    }
}

void PlayerObjectMgr::exitScene()
{
    mPlayer->resetState();
}

void MenuMgr::initialize()
{
    s32 v5;
    mShadowLinkMenu = new ShadowLinkMenu();
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame) {
        sLayoutArchiveMgr->load(8, NULL);
        sead::Heap* heap = sead::FrameHeap::tryCreate(0, "UIMgrGame", sead::Heap::getCurrent(), 1, false);
        if (!heap) {
            v5 = 1;
        } else {
            v5 = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        mMessageSlot.mHeap = sead::ExpHeap::tryCreate(0x11800, sead::SafeString("UIMgrGameMsgShare"), NULL, 1, false);
        mMessageSlot.mTable = (SharedWindowTable*)&mMessageSlot.mEntryNum;
        MainSystemBase* p2 = new MainSystemBase(&mSaveData);
        mMainSystemBase = p2;
        ((LayoutWindow*)p2)->addToDrawList(4);
        ScreenB* p3 = new ScreenB();
        mScreenB = p3;
        ((LayoutWindow*)p3)->addToDrawList(4);
        BottomScreen* p4 = new BottomScreen();
        mBottomScreen = p4;
        ((LayoutWindow*)p4)->addToDrawList(16);
        MainGameScene* p5 = new MainGameScene();
        mMainGameScene = p5;
        ((LayoutWindow*)p5)->addToDrawList(2);
        PauseWindow* p6 = new PauseWindow();
        mPauseWindow = p6;
        ((LayoutWindow*)p6)->addToDrawList(8);
        GameOver* p7 = new GameOver();
        mGameOver = p7;
        ((LayoutWindow*)p7)->addToDrawList(2);
        Wipe* p8 = new Wipe();
        mWipe = p8;
        ((LayoutWindow*)p8)->addToDrawList(8);
        CounterDisplay* p9 = new CounterDisplay();
        mCounterDisplay = p9;
        (p9)->createCounters();
        mMiniGameText = new MiniGameText();
        heap->adjust();
        sead::Heap* heap2 = (sead::Heap*)v5;
        if (v5 != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

void MenuMgr::createInstance(sead::Heap* heap)
{
    void* p3;
    if (!sMenuMgr) {
        void* p = operator new[](0x344, heap, 4);
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)p + 0x4);
        if (iDisposer) new (iDisposer) MenuMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sMenuMgrDisposer = iDisposer;
        if (p) {
            new (p) MenuMgr();
            p3 = p;
        } else {
            p3 = NULL;
        }
        sMenuMgr = (MenuMgr*)p3;
    }
}

void MenuMgr::closeSharedWindows()
{
    if ((u16)mBottomSlot.mIndex == 3) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window) {
            if ((u8)window->mState != 0 || (u8)window->mNextState != 0) {
                window->requestClose();
                mBottomSlot.mWindow->skipOut();
                if (!mBottomSlot.mWindow) goto L1D;
            }
            sead::Heap* heap = mBottomSlot.mHeap;
            if (heap) heap->freeAll();
            mBottomSlot.mWindow = NULL;
            mBottomSlot.mIndex = -1;
        }
    }
L1D:;
    if ((u16)mTopSlot.mIndex == 2) {
        LayoutWindow* window2 = mTopSlot.mWindow;
        if (window2 && ((u8)window2->mState != 0 || (u8)window2->mNextState != 0)) {
            window2->requestClose();
            mTopSlot.mWindow->skipOut();
        }
    }
    GuideWindow* guideWindow = mGuideWindow;
    if (guideWindow) {
        guideWindow->onHidden();
        guideWindow->mNextState = 0;
        guideWindow->mState = 0;
    }
}

void MenuMgr::update()
{
    if (sSceneMgr->mSceneKind != cSceneKind_MainGame) return;
    mCounterDisplay->update();
    MainGameScene* mainGameScene = mMainGameScene;
    s8 state = mainGameScene->mState;
    if ((state != 1 && (state != 3 || (u8)mainGameScene->mNextState != 3)) || !hidesMainGameScene()) {
        MainGameScene* mainGameScene2 = mMainGameScene;
        if ((u8)mainGameScene2->mState == 0 && (u8)mainGameScene2->mNextState == 0 && !hidesMainGameScene()) mMainGameScene->mNextState = 1;
    } else {
        mMainGameScene->requestOut();
    }
    ScreenB* screenB = mScreenB;
    s8 state2 = screenB->mState;
    if (state2 == 0 && (u8)screenB->mNextState == 0 && !mStadiumBottom && (mFlags & 0x238) != 0) {
        screenB->mNextState = 1;
    } else if ((state2 == 1 || (state2 == 3 && (u8)screenB->mNextState == 3)) && (mStadiumBottom || (mFlags & 0x238) == 0)) {
        screenB->requestOut();
    }
    mFlags &= ~0x24;
    LayoutWindow* window = mBottomSlot.mWindow;
    sSceneMgr->setCanSkipBottom(window && ((u8)window->mState != 0 || (u8)window->mNextState != 0) ? 0 : 1);
}

void MenuMgr::leavePause()
{
    mPauseWindow->requestClose();
    mBottomScreen->requestClose();
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase) {
        if ((u16)mBottomSlot.mIndex == 3) {
            LayoutWindow* window = mBottomSlot.mWindow;
            if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) goto L19;
        }
        if (!mainSystemBase->isItemMenuOpen()) goto L1D;
    L19:;
        MainSystemBase* mainSystemBase2 = mMainSystemBase;
        mainSystemBase2->mFlags |= 64;
    }
L1D:;
    MainGameScene* mainGameScene = mMainGameScene;
    if (mainGameScene) mainGameScene->mFlags |= 64;
    GuideWindow* guideWindow = mGuideWindow;
    if (guideWindow) guideWindow->mFlags |= 64;
    SelectFrame* selectFrame = mSelectFrame;
    if (selectFrame) selectFrame->mFlags |= 64;
}

void MenuMgr::unloadLayouts()
{
    if (sSceneMgr->mSceneKind != cSceneKind_MainGame) return;
    sLayoutArchiveMgr->unload(8);
}

void MenuMgr::openItemTutorial(s32 kind)
{
    CounterDisplay* counterDisplay;
    s32 heldKind;
    LayoutWindow* window = mBottomSlot.mWindow;
    if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
        window->requestClose();
        mBottomSlot.mWindow->skipOut();
    }
    s32 index = (u16)mBottomSlot.mIndex;
    if ((u32)kind >= 9) {
        if (index != 0) mBottomSlot.SharedWindowSlot::create(0);
    } else if (index != 1) {
        mBottomSlot.SharedWindowSlot::create(1);
    }
    LayoutWindow* window2 = mBottomSlot.mWindow;
    if (!window2 || ((u8)window2->mState == 0 && (u8)window2->mNextState == 0)) {
        ShopTutorial* shopTutorial = sead::DynamicCast<ShopTutorial>(window2);
        if (!shopTutorial) {
            RentalShopTutorial* rentalShopTutorial = sead::DynamicCast<RentalShopTutorial>(mBottomSlot.mWindow);
            if (rentalShopTutorial) {
                bool hasItem = rentalShopTutorial->setItem(kind);
                if (!hasItem) return;
                rentalShopTutorial->mNextState = 1;
            }
        } else {
            bool hasItem2 = shopTutorial->setItem(kind);
            if (!hasItem2) return;
            mBottomSlot.mWindow->mNextState = 1;
        }
    }
    if (kind == 0xC) {
        counterDisplay = mCounterDisplay;
        heldKind = 0;
    } else if (kind == 0xD) {
        counterDisplay = mCounterDisplay;
        heldKind = 2;
    } else {
        counterDisplay = mCounterDisplay;
        heldKind = kind == 0xE ? 1 : 3;
    }
    counterDisplay->holdLivers(heldKind);
    mFlags &= ~0x218;
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase) mainSystemBase->closeForGetItem();
}

void MenuMgr::loadSaveData(void* data)
{
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame) {
        memcpy(&mSaveData, data, 0x200);
        s32 item = 0;
    LD:;
        for (;;) {
            for (s32 place = 0; place < 0x14; place++) {
                if (mSaveData.mItemOrder[place] == item) {
                    item++;
                    if (item < 0x14) goto LD;
                    goto L1B;
                }
            }
            mSaveData.resetItemOrder();
            break;
        }
    L1B:;
        if (mSaveData.mSliderIndex >= 5) mSaveData.mSliderIndex = 4;
    }
}

void MenuMgr::closeItemTutorial()
{
    CounterDisplay* counterDisplay = mCounterDisplay;
    if (counterDisplay) {
        counterDisplay->endHold();
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window) window->requestClose();
    }
}

void MenuMgr::exitStage()
{
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame) {
        sLayoutMgr->skipCaptureOut(true);
        if (mSelectPowerUp) sLayoutArchiveMgr->unload(0xD);
        MessageWindow* window = mMessageSlot.mWindow;
        if (window) {
            window->requestClose();
            window->skipOut();
        }
        mSpeakerKind = (SpeakerKind)255;
        mFlags &= ~0x31B;
        GameOver* gameOver = mGameOver;
        if ((u8)gameOver->mState != 0 || (u8)gameOver->mNextState != 0) {
            gameOver->requestClose();
            mGameOver->skipOut();
        }
        Course course = sStageMgr->mLocation.mCourse;
        if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle) {
            MenuMgr* sMenuMgr2 = sMenuMgr;
            Wipe* wipe = sMenuMgr2->mWipe;
            s32 isWipeClosed = (u8)wipe->mState == 0 && (u8)wipe->mNextState == 0 ? 1 : 0;
            if ((isWipeClosed ^ 1) != 0) {
                wipe->requestClose();
                sMenuMgr2->mWipe->skipOut();
            }
            if ((u16)mBottomSlot.mIndex == 2) {
                mBottomSlot.mWindow->requestClose();
                mBottomSlot.mWindow->skipOut();
                MainSystemBase* mainSystemBase = mMainSystemBase;
                if (mainSystemBase && (u8)mainSystemBase->mState == 3 && (u8)mainSystemBase->mNextState == 3) mainSystemBase->closeWarpMap();
                LayoutWindow* window2 = mTopSlot.mWindow;
                if (window2 && ((u8)window2->mState != 0 || (u8)window2->mNextState != 0)) {
                    window2->requestClose();
                    mTopSlot.mWindow->skipOut();
                }
            }
        }
        closeSharedWindows();
        if (mDemoSkipButton && !DemoMgr::isDemoStage()) {
            sLayoutArchiveMgr->unload(4);
            mDemoSkipButton = NULL;
        }
        SelectPowerUp* selectPowerUp = mSelectPowerUp;
        if (selectPowerUp) selectPowerUp->leave();
        if (mSellKimo) {
            sLayoutArchiveMgr->unload(0xC);
            SellKimo* sellKimo = mSellKimo;
            sellKimo->leave();
        }
        if (mStadium || mStadiumBottom) sLayoutArchiveMgr->unload(0xF);
        DigitalTimer* digitalTimer = mDigitalTimer;
        if (digitalTimer) digitalTimer->leave();
        if (mEpilogue) sLayoutArchiveMgr->unload(6);
        MainSystemBase* mainSystemBase2 = mMainSystemBase;
        if (mainSystemBase2) {
            s32 newFlags = mainSystemBase2->mFlags | 1;
            mainSystemBase2->mFlags = newFlags;
            mMainSystemBase->mFlags = newFlags | 2;
            mMainSystemBase->exitStage();
        }
        if ((mFlags & 64) != 0) {
            MainSystemBase* mainSystemBase3 = mMainSystemBase;
            if (mainSystemBase3 && (u8)mainSystemBase3->mState == 3 && (u8)mainSystemBase3->mNextState == 3) addFocusWindow(sWindowFocusMgr, mainSystemBase3);
            mFlags &= ~64;
        }
        mShadowLinkMenu->exitStage();
        mSelectPowerUp = NULL;
        mStadium = NULL;
        mStadiumBottom = NULL;
        mGiriGiriResult = NULL;
        mDigitalTimer = NULL;
        mSellKimo = NULL;
        mEpilogue = NULL;
        mMaskKinstaButton = NULL;
    }
}

bool CrossMgr::isIdle()
{
    s32 v;
    CrossThread* thread = mThread;
    if (thread) {
        s32 state = thread->mState;
        if (state != 3 && state != 4 && state != 0) {
            v = 0;
            return v;
        }
    }
    v = 1;
    return v;
}

bool CrossMgr::isRegistered()
{
    s32 v2;
    if (mOwnPacket.mState == cCrossOwnState_Registered) {
        EventMgr* sEventMgr2 = sEventMgr;
        if (sEventMgr2 && sEventMgr2->isFlagOn(0x386)) {
            v2 = 1;
            return v2;
        }
    }
    v2 = 0;
    return v2;
}

bool ActorParam::usesSmallHeap(s32 actorId)
{
    if (actorId != cActorId_AreaGroundColor && actorId != cActorId_NpcAttention1 && actorId != cActorId_NpcAttention2 && actorId != cActorId_NpcAttention3) {
        if (actorId != cActorId_AreaNoCalcWallNrm && mSerial >= 0) {
            s32 placementType = mPlacementType;
            if (placementType == 5 || placementType == 6) return true;
        }
        return false;
    }
    return true;
}
