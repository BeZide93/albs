#include "Scene/TaskStage.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorStageWork.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyMgr.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrCameraInfo.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraLimitAreaMgrCreateArea.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/CameraShake.hpp"
#include "Camera/CameraShakeWave.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/CameraStackPush.hpp"
#include "Camera/CameraStackView.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/SceneCameraParam.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/SweepQuery.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoActor_34.hpp"
#include "Cutscene/DemoAnimList.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrDisposer.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Cutscene/DemoModel.hpp"
#include "Cutscene/DemoPainting.hpp"
#include "Effect/ErrorMgrClear.hpp"
#include "Effect/SystemELink.hpp"
#include "Effect/UserResourceELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapEntrance.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/StageInfo.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShadowMgr.hpp"
#include "Gfx/TaskRender.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/DeleteArray.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/CompareText.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Library/StringParse.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Minigame/ShadowLinkBattle.hpp"
#include "Minigame/ShadowLinkMedals.hpp"
#include "Minigame/ShadowLinkMedalsStore.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Resource/BackgroundLoadRequest.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/FileHandle.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/SZSDecompressor.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/ActorCircle.hpp"
#include "Scene/DemoCommandReader.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskCreators.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/BgmMgrTalkRestore.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/GameSound3DEngine.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/Sound3DListener.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "Sound/StageSoundKind.hpp"
#include "System/AppFramework.hpp"
#include "System/BackgroundThread.hpp"
#include "System/CalculateTaskTypes.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskMgr.hpp"
#include "System/TaskMgrDestruction.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void func_0019D280();
void func_0019D3A4();
extern u8 data_006F5968[];
extern u8 data_006F5C48[];
extern u8 data_006F6B54[];
extern u8 data_006F8030[];
extern s32 data_00709E00[];
extern DemoCommandReader sDemoCommandReaders[54];
extern const char* data_0071222C;
extern const char* sStageSoundKindNames[37];
extern s32 data_00712548[];

void CameraBase::start(PlayerCameraInfo* player, s32 a2)
{
    new (&mTargetView) CameraView();
    mShake->stop();
    mStack->start(&mTargetView, a2, player);
    skipBlend();
    mShakenPosition = mPosition;
    mShakenAt = mAt;
    mLookAtCamera.mPosition = mShakenPosition;
    mLookAtCamera.mAt = mShakenAt;
    mBlendFrames = -1;
    mBlendDuration = 0;
    mBlendsAfterFade = true;
}

void MainCamera::start(PlayerCameraInfo* player, s32 a2, SceneCameraParam* sceneParam)
{
    CameraBase::start(player, a2);
    mSceneParam = sceneParam;
    f32 levelDistance = sceneParam->mLevelDistance;
    mTargetStereoParam.mLevelDistance = levelDistance;
    mTargetStereoParam.mFactor = sceneParam->mStereoFactor;
    s8 isRealStereo = sceneParam->mIsRealStereo;
    mTargetLevelDistance = levelDistance;
    field<s32>(this, 0x1D4) = isRealStereo;
    mProjection.mNear = 0.2f;
    mProjection.mIsDirty = true;
    mProjection.mFar = 40.0f;
    sWorldRenderer->setProjection(&mProjection);
    sWorldRenderer->setLookAtCamera(&mLookAtCamera);
    skipBlend();
}

void DemoMgr::finish()
{
    sead::Heap* heap = mHeap;
    if (heap) heap->destroy();
    sead::Heap* waitHeap = mWaitHeap;
    if (waitHeap) waitHeap->destroy();
    mCameraAnim.stop();
}

void GameAudio3DMgr::reset()
{
    mEngine->reset();
    unk98 = 25.0f;
    mCameraDistance = 25.0f;
    mEngine->startScreenBased();
    setListenerParam(mDefaultParam);
    mIsScreenBased = true;
    unkA1 = 1;
    mIsCameraKnown = false;
}

void SceneMgr::onStageEnter()
{
    mIsStageChanging = false;
}

// Whether all buffers of the screens are cleared before drawing.
void SceneMgr::setClearing(bool isOn)
{
    AppFramework* framework = mFramework;
    s32 clearMask = framework->mClearMask;
    framework->mClearMask = isOn ? clearMask | 7 : clearMask & ~7;
}

void SceneMgr::onSceneCreated(sead::TaskBase* scene)
{
    mScene = scene;
    ((sead::CalculateTask*)sTaskRender)->reattachCalc();
}

void SceneMgr::saveAndRequestFileSelect()
{
    sead::TaskClassId taskClassId;
    MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
    if (sMiniGameMgr2 && sMiniGameMgr2->mKind != cMiniGameKind_None) sMiniGameMgr2->endByFileSelect();
    taskClassId.mType = 2;
    taskClassId.mFactory = (s32)&createTaskFileSelect;
    requestScene(taskClassId, cFaderKind_Loading);
}

// Refused while a stage or course is being loaded or the fade is still running.
bool SceneMgr::requestScene(const sead::TaskClassId& scene, FaderKind fader)
{
    s32 arg[32];
    sead::TaskClassId id;
    sead::TaskClassId playRecord;
    FaderKind kind = fader;
    StageMgr* sStageMgr2 = sStageMgr;
    if ((!sStageMgr2 || (!sStageMgr2->mIsCourseLoading && !sStageMgr2->mIsStageLoading)) && mScene) {
        id.mType = 2;
        id.mFactory = (s32)&createTaskMainGame;
        if (!mTaskMgr->findTask(id)) {
            ((sead::TaskCreateArg*)arg)->mClassId.mType = 2;
            ((sead::TaskCreateArg*)arg)->mClassId.mFactory = (s32)&createTaskFileSelect;
            if (((sead::TaskClassId&)scene).isEqual(*(sead::TaskClassId*)((sead::TaskCreateArg*)arg))) kind = cFaderKind_BootLoad;
        }
        id.mType = 2;
        id.mFactory = (s32)&createTaskStaffroll;
        if (!((sead::TaskClassId&)scene).isEqual(id)) {
            playRecord.mType = 2;
            playRecord.mFactory = (s32)&createTaskPlayRecord;
            if (!((sead::TaskClassId&)scene).isEqual(playRecord)) goto L36;
        }
        kind = cFaderKind_SimpleBlack;
    L36:;
        sead::FaderTaskBase* faderTaskBase = sFaderMgr->startFader(kind);
        if (faderTaskBase) {
            mRootTask->unk10C = 0;
            if (mIsPaused) {
                sead::TaskBase* scene2 = mScene;
                if (scene2) scene2->pauseCalcRec(false);
                sPadMgr->pausePad(2, 1);
                mIsJustUnpaused = true;
                mIsPaused = false;
            }
            sead::TaskCreateArg::make(((sead::TaskCreateArg*)arg), mScene, scene, faderTaskBase);
            ((sead::TaskCreateArg*)arg)->mSlot = &mSceneCreatedSlot;
            ((sead::TaskCreateArg*)arg)->mFader = faderTaskBase;
            if (mTaskMgr->requestChange((*(sead::TaskCreateArg*)arg))) {
                mScene = NULL;
                sSoundMgr->onSceneChange();
                return true;
            }
        }
    }
    return false;
}

bool SceneMgr::requestFileSelect()
{
    sead::TaskClassId taskClassId;
    taskClassId.mFactory = (s32)&createTaskFileSelect;
    taskClassId.mType = 2;
    return requestScene(taskClassId, cFaderKind_Loading);
}

void SceneMgr::onStageExit()
{
    mIsStageChanging = true;
}

void SceneMgr::setBottomClearing(bool isOn)
{
    AppFramework* framework = mFramework;
    s32 clearMask = framework->mClearMask;
    framework->mClearMask = isOn ? clearMask | 4 : clearMask & ~4;
}

void ShadowMgr::clear()
{
    mModels[5] = NULL;
    mModels[6] = NULL;
    mModels[7] = NULL;
}

void PlayerObjectMgr::enterStage(StageEntrance* entrance)
{
    mPlayer->enterStage(entrance);
}

// With isDouble the stage and its neighbor get half of the memory each; otherwise both are the current heap.
void GameResourceMgr::prepareStageHeaps(bool isDouble)
{
    popHeaps(3);
    pushHeaps(3);
    if (isDouble) {
        mLevels[6].mHeap = sead::ExpHeap::tryCreate(0x50000, sead::SafeString("Res:Temp"), mCurrentHeap, 1, false);
        mLevels[6].mResources.mPtrNum = 0;
        sead::Heap* currentHeap = mCurrentHeap;
        s32 heapSize = (s32)(currentHeap->getMaxAllocatableSize(128) >> 1) - 128;
        s32 i = 0;
        do {
            ResourceLevel* level_ = &mLevels[safeIndex(i + 4, 7)];
            sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(heapSize, sead::SafeString((const char*)data_00712548[i]), mCurrentHeap, 1, false);
            level_->mHeap = expHeap;
            level_->mSubHeap = expHeap;
            level_->mArchiveHeap = NULL;
            i++;
            level_->mResources.mPtrNum = 0;
        } while (i < 2);
    } else {
        s32 j = 0;
        do {
            ResourceLevel* level3 = &mLevels[safeIndex(j + 4, 7)];
            s32 level = mLevel;
            sead::Heap* heap = mLevels[safeIndex(level, 7)].mHeap;
            j++;
            level3->mHeap = heap;
            level3->mSubHeap = heap;
            level3->mArchiveHeap = NULL;
            level3->mResources.mPtrNum = 0;
        } while (j < 2);
    }
    s32 v8 = 1 - mStageSide;
    mStageSide = v8;
    mLevel = v8 + 4;
    mCurrentHeap = mLevels[safeIndex(v8 + 4, 7)].mHeap;
    s32 level2 = mLevel;
    sead::PtrArrayImpl* ptrArrayImpl = &mLevels[safeIndex(level2, 7)].mResources;
    mCurrentResources = ptrArrayImpl;
    ptrArrayImpl->mPtrNum = 0;
}

void BackgroundThreadMgr::quitAll()
{
    for (;;) {
        sead::ListNode* listNode = unk20.popFront();
        if (!listNode) break;
        s32 threadsOffset = mThreadsOffset;
        sead::ListNode* listNode2 = listNode;
        listNode = (sead::ListNode*)((u8*)listNode + -threadsOffset);
        if ((u32)(s32)listNode2 == (u32)threadsOffset) break;
        ((BackgroundThread*)listNode)->requestQuit();
    }
}

void GameSound3DEngine::reset()
{
    mFxSend.set(0, 0.0f);
    mDefaultFxSend = 0.0f;
    mBaseFxSend = 0.0f;
    mCenterHeight = 0.0f;
}

void EnvSoundMgr::updateLocation()
{
    mPrevLocation = mLocation;
    StageMgr* sStageMgr2 = sStageMgr;
    mLocation = sStageMgr2->mLocation;
    mPrevKind = mKind;
    StageInfo* stageInfo = sMapMgr->getStageInfo(sStageMgr2->mLocation.mCourse, sStageMgr2->mLocation.mStage);
    mKind = stageInfo->mSoundKind;
}

void EnvSoundMgr::loadGroups(StageLocation* location)
{
    loadGroupsImpl(location);
}

void EnvSoundMgr::loadGroupsImpl(StageLocation* location)
{
    s32 name[3];
    SceneKind sceneKind = sSceneMgr->mSceneKind;
    if (sceneKind != cSceneKind_Staffroll) {
        if (sceneKind == cSceneKind_FileSelect) {
            loadGroup("GROUP_Title", 2);
        } else {
            Course course = location->mCourse;
            if (course != (Course)-1) {
                StageInfo* stageInfo = sMapMgr->getStageInfo(course, location->mStage);
                StageSoundKind soundKind = stageInfo->mSoundKind;
                if (!DemoMgr::isDemoStage() && soundKind != cStageSoundKind_ForestSwordEpilogue) {
                    const char* gameSceneGroup = data_0071222C;
                    new (((sead::SafeString*)name)) sead::SafeString(gameSceneGroup);
                    loadGroup(gameSceneGroup, 1);
                }
                sead::FixedSafeString<64> groupName;
                Course course2 = location->mCourse;
                if (course2 != (Course)-1) {
                    if (course2 == cCourse_Demo) {
                        groupName.format("GROUP_Demo%d", location->mStage + 1);
                    } else {
                        getEnvironmentName(((sead::SafeString*)name), course2);
                        groupName.format("GROUP_%s", ((sead::SafeString*)name)->cstr());
                    }
                    if (sSoundMgr->hasSound(groupName)) {
                        if (soundKind == cStageSoundKind_ForestSwordEpilogue || soundKind == cStageSoundKind_Mountain) goto L7F;
                        if (course == cCourse_FieldDark) {
                            if (location->mStage == 0x1E && (u16)location->mEntrance == 2) groupName.format("GROUP_FieldDarkSandBoss");
                        } else if (course == cCourse_DungeonBoss) {
                            EventMgr* sEventMgr2 = sEventMgr;
                            if (!sEventMgr2 || !sEventMgr2->isFlagOn(0x2D2)) {
                                groupName.format("GROUP_DungeonBoss");
                            } else {
                                groupName.format("GROUP_DungeonBoss2nd");
                            }
                        }
                        loadGroup(groupName, 2);
                    }
                }
                if (soundKind <= cStageSoundKind_None) return;
            L7F:;
                groupName.format("GROUP_%s", sStageSoundKindNames[soundKind]);
                loadGroup(groupName, 3);
            }
        }
    }
}

void EnvSoundMgr::executeHolyPlace()
{
    sSoundMgr->holdEnvSound("SE_ENV_HOLY_PLACE", NULL);
}

// Gets louder toward the waterfall.
void EnvSoundMgr::executeWaterFall()
{
    sSoundMgr->holdEnvSound("SE_ENV_WATER_FALL", &mSound);
    bool v3 = mSound.isAttached();
    if (v3) {
        mSound.extendHold(5);
        f32 x5 = 1.0f;
        f32 z = sPlayerMgr->mPlayerPosition->z;
        if (z >= -80.0f) x5 = (u32)(s32)(s32)0xC28C0000 >= (u32)bits(z) ? 0.45f : x5 - (z - -80.0f) * 0.55f * 0.1f;
        mSound.setVolume(0, x5);
    }
}

void EnvSoundMgr::startStage()
{
    f32 filterValue3 = getFilterValue();
    sSoundMgr->setFilter(0x1E, filterValue3);
    f32 fxSend3 = getFxSend();
    sSoundMgr->set3DFxSend(0x1E, fxSend3);
    if (mKind == cStageSoundKind_SagePlace) {
        sSoundMgr->setSourceFader(0x1E, 0.8f);
        return;
    }
    sSoundMgr->setSourceFader(0x1E, 0.0f);
}

void EnvSoundMgr::endStage()
{
    StageMgr* sStageMgr3;
    Course course;
    SceneKind sceneKind = sSceneMgr->mSceneKind;
    if (sceneKind != cSceneKind_FileSelect && sceneKind != cSceneKind_Staffroll) {
        if ((u8)mStateMachine.mState != 0) {
            mRoomKind = -1;
            mPrevRoomKind = -1;
            mFloor = -1;
            mPrevFloor = -1;
            mIsOutdoors = false;
            mIsOutdoorsChanged = false;
            StageMgr* sStageMgr2 = sStageMgr;
            if (!sStageMgr2) goto L52;
            EventMgr* sEventMgr2 = sEventMgr;
            if (sStageMgr2->mNextLocation.mCourse != cCourse_DungeonBoss) goto L36;
            if (!sEventMgr2 || !sEventMgr2->isFlagOn(0x2D2)) {
                sSoundMgr->prepareBgm(sLocationBgmBossMediumGanon);
            } else {
                sSoundMgr->prepareBgm(sLocationBgmBossMediumGanon2nd);
            }
        }
        if (!sStageMgr) goto L52;
    L36:;
        sStageMgr3 = sStageMgr;
        course = sStageMgr3->mNextLocation.mCourse;
        if (course != cCourse_Demo && course != cCourse_TestDemo) {
            Course course2 = sStageMgr3->mLocation.mCourse;
            if (course2 != cCourse_Demo && course2 != cCourse_TestDemo) {
                StageInfo* stageInfo = sMapMgr->getStageInfo(course, sStageMgr3->mNextLocation.mStage);
                StageSoundKind soundKind = stageInfo->mSoundKind;
                if (soundKind != cStageSoundKind_Mountain) {
                    if (mKind == cStageSoundKind_ForestSwordEpilogue) {
                        SoundMgr* sSoundMgr2 = sSoundMgr;
                        if (!sSoundMgr2->mIsGoingToFileSelect) goto L6C;
                        sSoundMgr2->unloadGroups();
                        goto L6C;
                    }
                    if (mKind != soundKind) {
                        sSoundMgr->unloadGroupsFrom(2);
                        goto L6C;
                    }
                    StageMgr* sStageMgr4 = sStageMgr;
                    if (sStageMgr4->mLocation.mCourse != cCourse_FieldDark || sStageMgr4->mLocation.mStage != 0x1E || (u16)sStageMgr4->mLocation.mEntrance != 2) goto L6C;
                }
                sSoundMgr->unloadGroupsFrom(1);
                goto L6C;
            }
        }
    L52:;
        sSoundMgr->unloadGroups();
    }
L6C:;
    ((StateMachine<EnvSoundMgr>*)this)->change(0);
}

void BgmMgr::freePrepared()
{
    if (mPreparing.mCount != 0) {
        s32 offset = mPreparing.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPreparing.mStartEnd.mNext + -offset);
        s32 v = (s32)((u8*)this + -offset + 0x24);
        s32 v2 = field<s32>(bgm, offset + 0x4);
        while ((u32)(s32)bgm != (u32)v) {
            bgm->stop(0);
            bgm->reset();
            ((sead::ListNode*)((u8*)bgm + mPreparing.mOffset))->erase();
            mPreparing.mCount--;
            mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm + mFree.mOffset));
            bgm = (Bgm*)(v2 - offset);
            mFree.mCount++;
            v2 = field<s32>(v2, 0x4);
        }
    }
    sead::OffsetListHead* offsetListHead = &mPrepared;
    if (mPrepared.mCount != 0) {
        s32 offset2 = offsetListHead->mOffset;
        Bgm* bgm2 = (Bgm*)((u8*)offsetListHead->mStartEnd.mNext + -offset2);
        s32 v8 = (s32)((u8*)offsetListHead + -offset2);
        s32 v9 = field<s32>(bgm2, offset2 + 0x4);
        while ((u32)(s32)bgm2 != (u32)v8) {
            bgm2->stop(0);
            bgm2->reset();
            ((sead::ListNode*)((u8*)bgm2 + mPrepared.mOffset))->erase();
            mPrepared.mCount--;
            mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm2 + mFree.mOffset));
            bgm2 = (Bgm*)(v9 - offset2);
            offsetListHead = (sead::OffsetListHead*)(mFree.mCount + 1);
            mFree.mCount = (s32)offsetListHead;
            v9 = field<s32>(v9, 0x4);
        }
    }
}

void SndObjPool::stopAll(s32 fadeFrames)
{
    if (mUsed.mCount != 0) {
        s32 offset = mUsed.mOffset;
        SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 v = field<s32>(sndObj, offset + 0x4);
        s32 v2 = (s32)((u8*)this + -offset + 0x24);
        while ((u32)(s32)sndObj != (u32)v2) {
            if (sndObj->isActive()) {
                if (sSoundMgr->getPlayerId(sndObj->getSoundId()) == 0x4000002) goto L26;
                sndObj->stop(fadeFrames);
                if (fadeFrames != 0) goto L26;
            }
            free(sndObj);
        L26:;
            sndObj = (SndObj*)(v - offset);
            v = field<s32>(v, 0x4);
        }
    }
}

nw::snd::Sound3DListener* GameAudio3DMgr::resetListener()
{
    nw::snd::Sound3DListener* listener = mListener;
    listener->reset();
    return listener;
}

u32 sead::FileHandle::getFileSize()
{
    u32 b8;
    sead::FileDevice* device = mDevice;
    if (device) {
        b8 = 0;
        if (device->mIsPermitted) device->doGetFileSize(&b8, this);
        device = (sead::FileDevice*)b8;
    }
    return (s32)device;
}

bool sead::FileHandle::tryRead(u32* outReadSize, u8* buffer, u32 size)
{
    bool v;
    sead::FileDevice* device = mDevice;
    if (!device) {
        v = false;
    } else {
        v = device->tryRead(outReadSize, this, buffer, size);
    }
    return v;
}

void sead::CalculateTask::reattachCalc()
{
    detachCalcImpl();
    attachCalc();
}

void sead::CalculateTask::attachCalc()
{
    attachCalcImpl();
}

void sead::TaskCreateArg::make(sead::TaskCreateArg* out, sead::TaskBase* caller, const sead::TaskClassId& id, sead::FaderTaskBase* fader)
{
    new (out) sead::TaskCreateArg((sead::TaskClassId*)&id);
    out->mFader = fader;
    field<s32>(out, 0x68) = (s32)caller;
}

bool sead::TaskClassId::isEqual(const sead::TaskClassId& other)
{
    s32 v;
    u8 type = mType;
    if (type == other.mType) {
        if (type == 1) {
            if (mFactory != other.mFactory) return false;
        } else {
            if (type != 2) {
                if (type != 3) return false;
                v = 1;
                if (((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)mFactory))->isEqual((const char*)other.mFactory)) return v;
                return false;
            }
            if (mFactory != other.mFactory) return false;
        }
        v = 1;
        return v;
    }
    return false;
}

void DemoMgr::prepareStage()
{
    mState = 2;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        Course course = sStageMgr2->mLocation.mCourse;
        if (course == cCourse_Demo || course == cCourse_TestDemo) {
            if (!mHeap) mHeap = sead::ExpHeap::tryCreate(0x10800, sead::SafeString("DemoCommandHeap"), NULL, 1, false);
            if (!mWaitHeap) mWaitHeap = sead::ExpHeap::tryCreate(0x460, sead::SafeString("DemoWaitCommandHeap"), NULL, 1, false);
            clear();
            StageMgr* sStageMgr3 = sStageMgr;
            copyText_00689894(&mName, sMapMgr->getStageInfo(sStageMgr3->mLocation.mCourse, sStageMgr3->mLocation.mStage)->mName, -1);
            if (sStageMgr3->mLocation.mCourse == cCourse_Demo) mNumber = sStageMgr3->mLocation.mStage;
            loadScript();
            mState = 0;
        }
    }
}

void DemoMgr::createInstance(sead::Heap* heap)
{
    void* p3;
    if (!sDemoMgr) {
        void* p = operator new[](0x2428, heap, 4);
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)p + 0x10);
        if (iDisposer) new (iDisposer) DemoMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sDemoMgrDisposer = iDisposer;
        if (p) {
            new (p) DemoMgr();
            p3 = p;
        } else {
            p3 = NULL;
        }
        sDemoMgr = (DemoMgr*)p3;
    }
}

void DemoMgr::clear()
{
    f32 x;
    sead::Heap* heap = mHeap;
    if (heap) heap->freeAll();
    sead::Heap* waitHeap = mWaitHeap;
    if (waitHeap) waitHeap->freeAll();
    mResource = NULL;
    *((char*)mName.mStringTop) = 0;
    mCommands.mPtrNum = 0;
    mWaitCommands.mPtrNum = 0;
    mCameraAnim.mAnimation = NULL;
    mCameraAnim.mRequest.~CameraRequest();
    mCameraAnim.mParam.mStereoParam.mLevelDistance = 4.0f;
    mCameraAnim.mParam.mStereoParam.mFactor = 0.5f;
    field<s32>(this, 0x2190) = 0;
    mCameraAnim.mBaseView[0] = 0.0f;
    mCameraAnim.mBaseView[1] = 0.0f;
    mCameraAnim.mBaseView[2] = 0.0f;
    mCameraAnim.mBaseView[3] = 0.0f;
    mCameraAnim.mBasePosition.x = 0.0f;
    mCameraAnim.mBasePosition.y = 0.0f;
    mCameraAnim.mBasePosition.z = 0.0f;
    mCameraAnim.mAt.x = 0.0f;
    mCameraAnim.mAt.y = 0.0f;
    mCameraAnim.mAt.z = 0.0f;
    mCameraAnim.mUp.x = 0.0f;
    mCameraAnim.mUp.y = 0.0f;
    mCameraAnim.mUp.z = 0.0f;
    mCameraAnim.mOffset.x = 0.0f;
    mCameraAnim.mOffset.y = 0.0f;
    mCameraAnim.mOffset.z = 0.0f;
    mCameraAnim.mBaseProjection[0] = 0.0f;
    mCameraAnim.mBaseProjection[1] = 0.0f;
    mCameraAnim.mBaseProjection[2] = 0.0f;
    mCameraAnim.mBaseProjection[3] = 0.0f;
    mCameraAnim.mSteepness = 1.0f;
    mCameraAnim.mFrame = 0.0f;
    mCameraAnim.mSpeed = 1.0f;
    mCameraAnim.mIsPaused = true;
    mState = 2;
    mFrame = 0;
    mActorNum = 0;
    mPropNum = 0;
    mPaintingNum = 0;
    mMessageState = 2;
    mIsPaused = false;
    mTotalFrame = 0;
}

// Reads World/Demo/(stage).csv line by line, gives every line to the reader of its first word, and hands the commands to the actors.
void DemoMgr::loadScript()
{
    s32 line[3];
    s32 b2b8[64];
    s32 path[3];
    s32 b1ac[32];
    s32 file[15];
    s32 bec[11];
    s32 word[3];
    s32 ba8[32];
    bool v128;
    sead::FileHandle* fileHandle;
    sead::FileDevice* originalDevice;
    sead::FileHandle* fileHandle2;
    s32 n;
    new (((sead::FileHandle*)file)) sead::IDisposer();
    ((sead::FileHandle*)file)->mDevice = NULL;
    ((sead::FileHandle*)file)->mOriginalDevice = NULL;
    field<s32>(bec, 0x24) = (s32)data_006F4EA8;
    field<s32>(((sead::FileHandle*)file), 0x0) = (s32)data_006F4EA8;
    ((sead::FileHandle*)file)->mDivSize = 0;
    new (((sead::SafeString*)path)) sead::BufferedSafeString((char*)b1ac, 128);
    *((char*)((sead::SafeString*)path)->mStringTop) = 0;
    copyText_00689894((sead::BufferedSafeString*)((sead::SafeString*)path), "World/Demo/", -1);
    StageMgr* sStageMgr2 = sStageMgr;
    ((sead::BufferedSafeString*)((sead::SafeString*)path))->append(sMapMgr->getStageInfo(sStageMgr2->mLocation.mCourse, sStageMgr2->mLocation.mStage)->mName, -1);
    ((sead::BufferedSafeString*)((sead::SafeString*)path))->append(".csv", -1);
    sead::FileDevice* fileDevice = sFileDeviceMgr->tryOpen(((sead::FileHandle*)file), (*(sead::SafeString*)path), 0, 0);
    if (fileDevice) {
        u32 fileSize = ((sead::FileHandle*)file)->getFileSize();
        field<s32>(ba8, 0x28) = fileSize;
        void* text = operator new[](fileSize);
        ((sead::FileHandle*)file)->tryRead(NULL, (u8*)text, field<s32>(ba8, 0x28));
        fileDevice->tryClose(((sead::FileHandle*)file));
        new ((void*)((s32)ba8 + 0x30)) sead::SafeString((const char*)data_006C57E0);
        field<s32>(ba8, 0x50) = 0;
        field<s32>(ba8, 0x54) = 0;
        field<s32>(ba8, 0x58) = 0;
        new ((void*)((s32)ba8 + 0x5C)) sead::SafeString("World");
        field<u8>(ba8, 0x64) = 7;
        field<s32>(ba8, 0x70) = 0x4B7D28;
        field<u8>(ba8, 0x66) = 0;
        field<u8>(ba8, 0x68) = 0;
        field<u8>(ba8, 0x67) = 0;
        field<u8>(ba8, 0x7C) = 1;
        field<s32>(ba8, 0x78) = 0;
        field<u8>(ba8, 0x65) = 0xFF;
        field<s32>(ba8, 0x74) = 0;
        copyText_00689894((sead::BufferedSafeString*)((sead::SafeString*)path), "Demo/", -1);
        ((sead::BufferedSafeString*)((sead::SafeString*)path))->append(sMapMgr->getStageInfo(sStageMgr2->mLocation.mCourse, sStageMgr2->mLocation.mStage)->mName, -1);
        ((sead::BufferedSafeString*)((sead::SafeString*)path))->append(".bch", -1);
        const char* p3 = ((sead::SafeString*)path)->cstr();
        new ((void*)((s32)bec + 4)) sead::SafeString(p3);
        field<s32>(ba8, 0x70) = (s32)p3;
        mResource = sModelResourceMgr->load((ModelLoadArg*)((s32)ba8 + 0x30));
        new (line) sead::BufferedSafeString((char*)b2b8, 0x100);
        field<u8>(field<s32>(line, 0x4), 0x0) = 0;
        new (((sead::SafeString*)word)) sead::BufferedSafeString((char*)ba8, 0x28);
        *((char*)((sead::SafeString*)word)->mStringTop) = 0;
        field<s32>(((sead::SafeString*)word), 0x0) = (s32)data_006F5C48;
        void* p4 = operator new(0x19C38);
        field<s32>(ba8, 0x2C) = (s32)data_006F6B54;
        field<s32>(ba8, 0x30) = (s32)data_006F5B94;
        if (p4) {
            __aeabi_vec_ctor_nocookie_nodtor(p4, (void*)&func_00688DDC, 0x1C, 16);
            field<s32>(p4, 0x1C0) = 0;
            void* p6 = p4;
            field<s32>(ba8, 0x44) = 0x4B7D28;
            new (bec) sead::BufferedSafeString((char*)((s32)bec + 0xC), 16);
            field<s32>(bec, 0x0) = field<s32>(ba8, 0x2C);
            copyText_00689894((sead::BufferedSafeString*)bec, "", -1);
            field<s32>(bec, 0x0) = field<s32>(ba8, 0x30);
            for (s32 i = 0; i < 16; i++) {
                ((sead::BufferedSafeString*)((u8*)p4 + i * 28))->copy(*(sead::SafeString*)bec);
            }
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p6 + 0x1C4, (void*)&func_00688DDC, 0x1C, 6);
            field<s32>(p6, 0x26C) = 0;
            new ((void*)((s32)ba8 + 0x38)) sead::BufferedSafeString((char*)((s32)ba8 + 0x44), 16);
            field<s32>(ba8, 0x38) = field<s32>(ba8, 0x2C);
            copyText_00689894((sead::BufferedSafeString*)((s32)ba8 + 0x38), "", -1);
            s32 j = 0;
            field<s32>(ba8, 0x38) = field<s32>(ba8, 0x30);
            do {
                s32 v33 = (s32)((u8*)p6 + j * 28 + 0x1C4);
                void* p8 = (void*)field<s32>(v33, 0x4);
                s32 v34 = ((sead::SafeString*)((s32)ba8 + 0x38))->calcLength();
                s32 v35 = field<s32>(v33, 0x8);
                if (v35 <= v34) v34 = v35 - 1;
                memcpy(p8, (void*)((sead::SafeString*)((s32)ba8 + 0x38))->cstr(), v34);
                j++;
                field<u8>(p8, v34) = 0;
            } while (j < 6);
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p6 + 0x270, (void*)&func_00688DDC, 0x1C, 4);
            field<s32>(p6, 0x2E0) = 0;
            new ((void*)((s32)bec + 8)) sead::BufferedSafeString((char*)((s32)bec + 0x14), 16);
            field<s32>(bec, 0x8) = field<s32>(ba8, 0x2C);
            copyText_00689894((sead::BufferedSafeString*)((s32)bec + 8), "", -1);
            s32 k = 0;
            field<s32>(bec, 0x8) = field<s32>(ba8, 0x30);
            do {
                s32 v42 = (s32)((u8*)p6 + k * 28 + 0x270);
                void* p10 = (void*)field<s32>(v42, 0x4);
                s32 v43 = ((sead::SafeString*)((s32)bec + 8))->calcLength();
                s32 v44 = field<s32>(v42, 0x8);
                if (v44 <= v43) v43 = v44 - 1;
                memcpy(p10, (void*)((sead::SafeString*)((s32)bec + 8))->cstr(), v43);
                k++;
                field<u8>(p10, v43) = 0;
            } while (k < 4);
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p6 + 0x2E4, (void*)&func_0019D280, 0x588, 16);
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p6 + 0x5B64, (void*)&func_0019D280, 0x588, 16);
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p6 + 0xB3E4, (void*)&func_0019D280, 0x588, 16);
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p6 + 0x10C64, (void*)&func_0019D280, 0x588, 6);
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p6 + 0x12D94, (void*)&func_0019D280, 0x588, 6);
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p6 + 0x14EC4, (void*)&func_0019D280, 0x588, 6);
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p6 + 0x16FF4, (void*)&func_0019D280, 0x588, 4);
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p6 + 0x18614, (void*)&func_0019D280, 0x588, 4);
            p4 = p6;
        }
        field<s32>(bec, 0x1C) = (s32)p4;
        field<s32>(ba8, 0x5C) = 1;
        s32 m = 0;
        if (field<s32>(ba8, 0x28) != 0) {
            field<s32>(ba8, 0x60) = field<s32>(bec, 0x1C) + 0x19C34;
            field<s32>(ba8, 0x40) = (s32)data_006F5968;
            for (;;) {
                s8 v55 = field<s8>(text, m);
                s32 v56 = ((sead::SafeString*)line)->calcLength();
                if (field<s32>(line, 0x8) - 1 > v56) {
                    s32 v57 = field<s32>(line, 0x4);
                    field<u8>(v57, v56) = v55;
                    field<u8>(v57, v56 + 0x1) = 0;
                }
                s32 v58 = findText(*(sead::SafeString*)line, "\n");
                s32 v60 = v58 != -1 ? 1 : 0;
                if (v60 != 0) {
                    field<s32>(ba8, 0x50) = ((sead::SafeString*)line)->calcLength() + 1;
                    s32 v61 = field<s32>(ba8, 0x40);
                    field<s32>(ba8, 0x4C) = (s32)line;
                    field<s32>(ba8, 0x48) = v61;
                    new ((void*)((s32)ba8 + 0x54)) sead::SafeString((const char*)data_006C57E0);
                    n = 0;
                    field<s32>(bec, 0x8) = n;
                    field<s32>(bec, 0x10) = 0x4B8418;
                    s32 v62 = field<s32>(ba8, 0x40);
                    field<s32>(bec, 0x4) = (s32)line;
                    field<s32>(bec, 0x0) = v62;
                    field<s32>(bec, 0xC) = (s32)data_006F5988;
                    if (n >= 0 && ((sead::SafeString*)line)->calcLength() >= n) {
                        s32 v63 = 0;
                        const char* p19 = ((sead::SafeString*)word)->cstr();
                        for (;;) {
                            s32 v64 = field<s32>(field<s32>(bec, 0x4), 0x4) + n;
                            if (field<u8>(v64, 0x0) == 0) break;
                            const char* p20 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(","))->cstr();
                            s8 v65 = field<s8>(v64, 0x0);
                            const char* p21 = p20;
                            for (s32 v66 = 0; v66 <= 0x40000; v66++) {
                                s32 p212 = (s8)p21[v66];
                                if (p212 == 0) break;
                                if (p212 == v65) goto L23A;
                            }
                            ((char*)p19)[v63] = v65;
                            n++;
                            v63++;
                        }
                    L23A:;
                        ((char*)p19)[v63] = 0;
                        field<s32>(bec, 0x8) = n + 1;
                    }
                    bool v67 = parseS32((s32*)field<s32>(ba8, 0x60), (*(sead::SafeString*)word), -1);
                    if (!v67) {
                        if (field<s32>(ba8, 0x5C) == 0) break;
                        s32 v69 = field<s32>(line, 0x4);
                        field<s32>(ba8, 0x5C) = 0;
                        field<u8>(v69, 0x0) = 0;
                        field<s32>(bec, 0x0) = field<s32>(ba8, 0x40);
                    } else {
                        s32 v70 = field<s32>(field<s32>(ba8, 0x60), 0x0);
                        field<s32>(ba8, 0x5C) = 0;
                        if (v70 >= 0) {
                            s32 v71 = field<s32>(bec, 0x8);
                            if (v71 >= 0 && ((sead::SafeString*)field<s32>(bec, 0x4))->calcLength() >= v71) {
                                s32 v72 = 0;
                                const char* p22 = ((sead::SafeString*)word)->cstr();
                                for (;;) {
                                    s32 v73 = field<s32>(field<s32>(bec, 0x4), 0x4) + v71;
                                    if (field<u8>(v73, 0x0) == 0) break;
                                    const char* p23 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(","))->cstr();
                                    s8 v74 = field<s8>(v73, 0x0);
                                    const char* p24 = p23;
                                    for (s32 v75 = 0; v75 <= 0x40000; v75++) {
                                        s32 p242 = (s8)p24[v75];
                                        if (p242 == 0) break;
                                        if (p242 == v74) goto L298;
                                    }
                                    ((char*)p22)[v72] = v74;
                                    v71++;
                                    v72++;
                                }
                            L298:;
                                ((char*)p22)[v72] = 0;
                                field<s32>(bec, 0x8) = v71 + 1;
                            }
                            s32 v76 = 0;
                            s32 v77 = v76;
                            for (;;) {
                                bool v78 = isEqual((*(sead::SafeString*)word), sDemoCommandReaders[v76].mWord);
                                if (v78) break;
                                v76++;
                                if (v76 >= 0x36) goto L30B;
                            }
                            DemoCommandReader* demoCommandReader = &sDemoCommandReaders[v76];
                            s32 function = demoCommandReader->mFunction[1];
                            s32 v97 = (s32)((u8*)this + (function >> 1));
                            ((void (*)(s32, s32, s32, s32))((function & 1) == 0 ? demoCommandReader->mFunction[0] : field<s32>(field<s32>(v97, 0x0), demoCommandReader->mFunction[0])))(v97, field<s32>(bec, 0x1C), (s32)bec, (s32)ba8 + 0x48);
                            field<u8>(field<s32>(line, 0x4), 0x0) = v77;
                            field<s32>(bec, 0x0) = field<s32>(ba8, 0x40);
                        } else {
                            field<u8>(field<s32>(line, 0x4), 0x0) = 0;
                            field<s32>(bec, 0x0) = field<s32>(ba8, 0x40);
                        }
                    }
                }
                m++;
                if ((u32)m >= (u32)field<s32>(ba8, 0x28)) goto L2C3;
            }
        L30B:;
            field<s32>(bec, 0x0) = field<s32>(ba8, 0x40);
            deleteArray(text);
            void* p25 = (void*)field<s32>(bec, 0x1C);
            if (p25) {
                __aeabi_vec_dtor((u8*)p25 + 0x18614, (void*)&func_0019D3A4, 0x588, 4);
                __aeabi_vec_dtor((u8*)p25 + 0x16FF4, (void*)&func_0019D3A4, 0x588, 4);
                __aeabi_vec_dtor((u8*)p25 + 0x14EC4, (void*)&func_0019D3A4, 0x588, 6);
                __aeabi_vec_dtor((u8*)p25 + 0x12D94, (void*)&func_0019D3A4, 0x588, 6);
                __aeabi_vec_dtor((u8*)p25 + 0x10C64, (void*)&func_0019D3A4, 0x588, 6);
                __aeabi_vec_dtor((u8*)p25 + 0xB3E4, (void*)&func_0019D3A4, 0x588, 16);
                __aeabi_vec_dtor((u8*)p25 + 0x5B64, (void*)&func_0019D3A4, 0x588, 16);
                __aeabi_vec_dtor((u8*)p25 + 0x2E4, (void*)&func_0019D3A4, 0x588, 16);
                __aeabi_vec_dtor((u8*)p25 + 0x270, (void*)&func_00491180, 0x1C, 4);
                __aeabi_vec_dtor((u8*)p25 + 0x1C4, (void*)&func_00491180, 0x1C, 6);
                __aeabi_vec_dtor(p25, (void*)&func_00491180, 0x1C, 16);
                deleteObject(p25);
            }
            fileHandle = ((sead::FileHandle*)file);
            field<s32>(((sead::FileHandle*)file), 0x0) = field<s32>(bec, 0x24);
            originalDevice = ((sead::FileHandle*)file)->mOriginalDevice;
            if (!originalDevice) goto L4F2;
            fileHandle2 = fileHandle;
            goto LF4;
        }
    L2C3:;
        deleteArray(text);
        s32 v102 = 0;
        while (mWaitCommands.mPtrNum > 0) {
            s32 ptrNum = mWaitCommands.mPtrNum;
            if (ptrNum <= 0) break;
            void** ptrs = mWaitCommands.mPtrs;
            mWaitCommands.mPtrNum = ptrNum - 1;
            void* ptrs2 = ptrs[ptrNum - 1];
            if (ptrs2) {
                s32 ptrNum2 = mCommands.mPtrNum;
                s32 v103 = field<s32>(ptrs2, 0x4);
                s32 v104 = ptrNum2;
                s32 v105 = v102;
                if (v104 > v105) {
                    for (;;) {
                        if ((u32)v104 > (u32)v105) {
                            void* ptrs3 = mCommands.mPtrs[v102];
                            if (ptrs3 && field<s32>(ptrs3, 0x8) != 0x35 && field<s32>(ptrs3, 0x4) <= v103) break;
                        }
                        v102++;
                        v104 = ptrNum2;
                        v105 = v102;
                        if (v104 <= v105) goto L361;
                    }
                    sead::Heap* heap = mHeap;
                    if (!heap) {
                        field<s32>(bec, 0x20) = 1;
                    } else {
                        field<s32>(bec, 0x20) = (s32)sHeapMgr->setCurrentHeap(heap);
                    }
                    void* p37 = operator new(0xC);
                    if (p37) {
                        field<s32>(p37, 0x8) = 0x33;
                        field<s32>(p37, 0x4) = v103;
                        field<s32>(p37, 0x0) = (s32)data_006E5F78;
                    }
                    mCommands.insert(v102, p37);
                    sead::Heap* heap2 = (sead::Heap*)field<s32>(bec, 0x20);
                    if ((u32)(s32)heap2 != (u32)1) sHeapMgr->setCurrentHeap(heap2);
                }
            }
        L361:;
        }
        new (bec) sead::BufferedSafeString((char*)((s32)bec + 0xC), 16);
        field<s32>(bec, 0x0) = field<s32>(ba8, 0x2C);
        field<u8>(field<s32>(bec, 0x4), 0x0) = 0;
        field<s32>(bec, 0x0) = field<s32>(ba8, 0x30);
        s32 v112 = findText(mName, "Demo");
        if (v112 == -1) v112 = mName.calcLength() + 1;
        s32 v114 = v112 + 4;
        s32 v115 = mName.calcLength();
        while (&mName != &mName || v114 != v115 + 1) {
            const char* stringTop = mName.cstr();
            s32 v116 = sead::SafeString::calcLength(stringTop);
            s32 v117 = v114;
            s32 v118 = 0;
            if (v117 >= v118) {
                v117 = v116;
                v118 = v114;
                if (v117 >= v118) stringTop = mName.mStringTop;
            }
            s32 v119 = (s8)*(v117 < v118 ? (const char*)data_006C57E0 : &stringTop[v114]);
            s32 v120 = ((sead::SafeString*)bec)->calcLength();
            if (field<s32>(bec, 0x8) - 1 > v120) {
                s32 v121 = field<s32>(bec, 0x4);
                field<u8>(v121, v120) = v119;
                field<u8>(v121, v120 + 0x1) = 0;
            }
            v114++;
        }
        s32 v123 = field<s32>(bec, 0x1C);
        field<s32>(bec, 0x28) = v123 + 0xB3E4;
        for (s32 v122 = 0; (u32)v122 <= 0xF; v122++) {
            DemoActor* actors = mActors[safeIndex(v122, 16)];
            if (actors) {
                DemoAnimList* demoAnimList = (DemoAnimList*)(field<s32>(bec, 0x1C) + 0x2E4);
                if ((u32)v122 < 16) demoAnimList = &demoAnimList[v122];
                if (demoAnimList->mNum > 0 && actors->createBaseAnimator(demoAnimList)) actors->createTransAnimator(demoAnimList);
                DemoAnimList* demoAnimList2 = (DemoAnimList*)(v123 + safeIndex(v122, 16) * 0x588 + 0x5B64);
                if (demoAnimList2->mNum > 0) actors->createVisibilityAnimator(demoAnimList2);
                DemoAnimList* demoAnimList3 = (DemoAnimList*)field<s32>(bec, 0x28);
                if ((u32)v122 < 16) demoAnimList3 = &demoAnimList3[v122];
                if (demoAnimList3->mNum <= 0) {
                    sead::SafeString* safeString = (sead::SafeString*)field<s32>(bec, 0x1C);
                    if ((u32)v122 < 16) safeString = (sead::SafeString*)((u8*)safeString + v122 * 28);
                    v128 = isEqual(*safeString, "Link");
                    if (!v128) goto L418;
                }
                v128 = true;
            L418:;
                if (v128) actors->createAnimators(demoAnimList3);
                sead::SafeString* safeString2 = (sead::SafeString*)field<s32>(bec, 0x1C);
                if ((u32)v122 < 16) safeString2 = (sead::SafeString*)((u8*)safeString2 + v122 * 28);
                actors->createEventPlayer(*(sead::SafeString*)bec, *safeString2);
            }
        }
        s32 v134 = 0;
        if (mPropNum != 0) {
            s32 v135 = field<s32>(bec, 0x1C);
            do {
                DemoAnimList* demoAnimList4 = (DemoAnimList*)(v135 + safeIndex(v134, 6) * 0x588 + 0x10C64);
                if (demoAnimList4->mNum > 0) ((DemoActor*)&mProps[safeIndex(v134, 6)])->createBaseAnimator(demoAnimList4);
                DemoAnimList* demoAnimList5 = (DemoAnimList*)(v135 + safeIndex(v134, 6) * 0x588 + 0x12D94);
                if (demoAnimList5->mNum > 0) ((DemoActor*)&mProps[safeIndex(v134, 6)])->createVisibilityAnimator(demoAnimList5);
                DemoAnimList* demoAnimList6 = (DemoAnimList*)(v135 + safeIndex(v134, 6) * 0x588 + 0x14EC4);
                if (demoAnimList6->mNum > 0) {
                    DemoModel* demoModel = &mProps[safeIndex(v134, 6)];
                    demoModel->createAnimators(demoAnimList6);
                }
                v134++;
            } while ((u32)mPropNum > (u32)v134);
        }
        s32 v142 = 0;
        if (mPaintingNum != 0) {
            s32 v143 = field<s32>(bec, 0x1C);
            do {
                DemoPainting* paintings = mPaintings[safeIndex(v142, 4)];
                if (paintings) {
                    DemoAnimList* demoAnimList7 = (DemoAnimList*)(v143 + safeIndex(v142, 4) * 0x588 + 0x16FF4);
                    if (demoAnimList7->mNum > 0) ((DemoActor*)paintings)->createBaseAnimator(demoAnimList7);
                    DemoAnimList* demoAnimList8 = (DemoAnimList*)(v143 + safeIndex(v142, 4) * 0x588 + 0x18614);
                    if (demoAnimList8->mNum > 0) paintings->createAnimators(demoAnimList8);
                }
                v142++;
            } while ((u32)mPaintingNum > (u32)v142);
        }
        void* p38 = (void*)field<s32>(bec, 0x1C);
        if (p38) {
            __aeabi_vec_dtor((u8*)p38 + 0x18614, (void*)&func_0019D3A4, 0x588, 4);
            __aeabi_vec_dtor((u8*)p38 + 0x16FF4, (void*)&func_0019D3A4, 0x588, 4);
            __aeabi_vec_dtor((u8*)p38 + 0x14EC4, (void*)&func_0019D3A4, 0x588, 6);
            __aeabi_vec_dtor((u8*)p38 + 0x12D94, (void*)&func_0019D3A4, 0x588, 6);
            __aeabi_vec_dtor((u8*)p38 + 0x10C64, (void*)&func_0019D3A4, 0x588, 6);
            __aeabi_vec_dtor((void*)field<s32>(bec, 0x28), (void*)&func_0019D3A4, 0x588, 16);
            __aeabi_vec_dtor((void*)(v123 + 0x5B64), (void*)&func_0019D3A4, 0x588, 16);
            __aeabi_vec_dtor((u8*)p38 + 0x2E4, (void*)&func_0019D3A4, 0x588, 16);
            __aeabi_vec_dtor((u8*)p38 + 0x270, (void*)&func_00491180, 0x1C, 4);
            __aeabi_vec_dtor((u8*)p38 + 0x1C4, (void*)&func_00491180, 0x1C, 6);
            __aeabi_vec_dtor(p38, (void*)&func_00491180, 0x1C, 16);
            deleteObject(p38);
        }
        fileHandle = ((sead::FileHandle*)file);
        field<s32>(((sead::FileHandle*)file), 0x0) = field<s32>(bec, 0x24);
        sead::FileDevice* originalDevice2 = ((sead::FileHandle*)file)->mOriginalDevice;
        if (!originalDevice2) goto L4F2;
        originalDevice2->tryClose(fileHandle);
        goto L4F2;
    }
    fileHandle = ((sead::FileHandle*)file);
    field<s32>(((sead::FileHandle*)file), 0x0) = field<s32>(bec, 0x24);
    originalDevice = ((sead::FileHandle*)file)->mOriginalDevice;
    if (!originalDevice) goto L4F2;
    fileHandle2 = ((sead::FileHandle*)file);
LF4:;
    originalDevice->tryClose(fileHandle2);
L4F2:;
    (((sead::IDisposer*)fileHandle))->sead::IDisposer::~IDisposer();
}

void SaveMgr::savePlayerForEnding()
{
    PlayerObjectMgr* sPlayerObjectMgr2 = sPlayerObjectMgr;
    if (!sPlayerObjectMgr2) return;
    sPlayerObjectMgr2->save(&mEndingPlayer);
}

void ActorMgr::createStageWork()
{
    void* p = operator new(0x18);
    if (p) {
        field<s32>(p, 0x0) = 0;
        field<s32>(p, 0x4) = 0;
        field<s32>(p, 0x8) = 0;
        field<s32>(p, 0xC) = 0;
        field<s32>(p, 0x10) = 0;
        field<u8>(p, 0x14) = 1;
    }
    mStageWork = (ActorStageWork*)p;
}

void ActorMgr::removeDeadActors()
{
    mRequestNum = 0;
    mRequestStart = 0;
    discardNewActors();
    s32 actorsOffset = mActorsOffset;
    s32 v3 = (s32)((u8*)this + -mActorsOffset + 0x3DBAC);
    s32 v4 = (s32)((u8*)mActors.mStartEnd.mNext + -actorsOffset);
    s32 v5 = field<s32>(v4, actorsOffset + 0x4);
    while (v4 != v3) {
        if (field<u8>(v4, 0x2D7) != 0) {
            ((sead::ListNode*)(mActorsOffset + v4))->erase();
            mActors.mCount--;
            mDeadActors.mStartEnd.insertFront((sead::ListNode*)(mDeadActorsOffset + v4));
            mDeadActors.mCount++;
        }
        v4 = v5 - actorsOffset;
        v5 = field<s32>(v5, 0x4);
    }
    deleteDeadActors();
}

void ActorMgr::exitStage()
{
    mTable.forEach((void*)&removeActor, NULL);
    removeDeadActors();
    mStageWork = NULL;
}

void ShadowLinkMgr::prepareStage()
{
    Course course = sStageMgr->mLocation.mCourse;
    if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle) {
        mOpponent = NULL;
    } else {
        ShadowLinkEntry* opponent = mOpponent;
        if (!opponent) {
            opponent = &mEntries[17];
            mOpponent = opponent;
        }
        ShadowLinkEntry* shadowLinkEntry = opponent;
        void* p = operator new(0x84);
        void* p2 = p;
        if (p2) {
            s32 reward = shadowLinkEntry->getReward();
            new (p2) ShadowLinkBattle(this, &mMedals[0], mWinNum, mWinStreak, reward);
            p = p2;
        }
        mBattle = (ShadowLinkBattle*)p;
    }
}

void ShadowLinkMgr::startStage()
{
    ShadowLinkBattle* battle = mBattle;
    if (!battle) return;
    battle->startStage();
}

void ShadowLinkMgr::exitStage()
{
    Course course = sStageMgr->mLocation.mCourse;
    if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle) return;
    mBattle->storeState(&mMedals[0], &mWinNum, &mWinStreak);
    mBattle = NULL;
    ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
    if (sShadowLinkMgr2->mOpponent) {
        ActorMgr* sActorMgr2 = sActorMgr;
        if (sActorMgr2) {
            ActorBase** p = sActorMgr2->findNextActor(cActorId_NpcShadowLink, sActorMgr2->mTable.mActors);
            while (sActorMgr->mTable.mEnd != p) {
                ActorBase* p2 = *p;
                if (p2->mArgs[3] == sShadowLinkMgr2->mOpponent->mRoom) p2->mIsDead = true;
                p = sActorMgr->findNextActor(cActorId_NpcShadowLink, &p[1]);
            }
        }
        sShadowLinkMgr2->mOpponent->mRoom = 0xFF;
        sShadowLinkMgr2->mOpponent->mIsNew = false;
        sShadowLinkMgr2->mOpponent = NULL;
    }
}

void EffectMgr::enable(bool isReporting)
{
    mIsEnabled = true;
    if (isReporting) {
        xlink::ErrorMgr* errorMgr = mEffectLink->mErrorMgr;
        if (errorMgr) errorMgr->mCallback = (s32)&mErrorCallback;
    }
}

void EffectMgr::disable()
{
    mIsEnabled = false;
    xlink::ErrorMgr* errorMgr = mEffectLink->mErrorMgr;
    if (errorMgr) errorMgr->mCallback = 0;
}

void EnemyMgr::reset()
{
    mCameraTilt = 0.0f;
}

void EventMgr::exitStage()
{
    clear();
}

void SoundMgr::onStageStart()
{
    s32 flags;
    mIsPaused = false;
    mEnvSoundMgr->updateLocation();
    mIsGoingToFileSelect = false;
    if (mHasLeftStage) unk83 = 1;
    SceneKind sceneKind = sSceneMgr->mSceneKind;
    if (sceneKind == cSceneKind_FileSelect || sceneKind == cSceneKind_Staffroll) {
        mPlayer->setPlayerVolume(0x4000004, 0, 0.0f);
        mPlayer->setPlayerVolume(0x4000008, 0, 0.0f);
        mPlayer->setPlayerVolume(0x4000009, 0, 0.0f);
        mPlayer->setPlayerVolume(0x400000A, 0, 0.0f);
        mPlayer->setPlayerVolume(0x4000005, 0, 0.0f);
        mPlayer->setPlayerVolume(0x4000007, 0, 0.0f);
        mPlayer->setPlayerVolume(0x4000006, 0, 0.0f);
    } else {
        mPlayer->resetPlayerVolumes();
    }
    m3DMgr->reset();
    m3DMgr->resetListener();
    mScreenBasedFlags &= ~4;
    if (!DemoMgr::isDemoStage()) {
        bool isPlayerScaled = sPlayerMgr->isPlayerScaled();
        GameAudio3DMgr* m3DMgr2 = m3DMgr;
        if (!isPlayerScaled) {
            m3DMgr2->startScreenBased();
            flags = mScreenBasedFlags | 1;
        } else {
            m3DMgr2->stopScreenBased();
            flags = mScreenBasedFlags & ~1;
        }
        mScreenBasedFlags = flags;
    } else {
        m3DMgr->stopScreenBased();
        mScreenBasedFlags = mScreenBasedFlags & ~1 | 6;
        if (sStageMgr->mLocation.mStage == 8) mSEPlayer->mIsTalkEnabled = false;
    }
    SEPlayer* sEPlayer = mSEPlayer;
    sEPlayer->mIsEnabled = true;
    sEPlayer->unk85 = 1;
    sEPlayer->mIsTalkEnabled = true;
    mSourceMgr->enableAll();
    mBgmMgr->mCanStart = true;
    unk64 = 0;
    mWaitsForEventBgm = false;
    mEnvSoundMgr->startStage();
}

void SoundMgr::loadStage(StageLocation* location)
{
    mEnvSoundMgr->loadGroups(location);
    mPlaysSwordPutInSound = false;
}

void SoundMgr::onSceneChange()
{
    s32 isBgmKept;
    mIsPaused = false;
    if (mBgmMgr->isPlaying(sead::SafeString(sBgmStaffCreditName)) && !mIsGoingToFileSelect) {
        isBgmKept = 1;
    } else {
        isBgmKept = 0;
    }
    if (isBgmKept == 0) mBgmMgr->stopAll(0x3C);
    mBgmMgr->freeWaiting();
    mSndObjPool->stopAll(0x1E);
    mEnvSoundMgr->endStage();
    mSEPlayer->mIsEnabled = false;
    mSEPlayer->unk85 = 0;
    mSourceMgr->disableAll();
    mIsGoingToFileSelect = false;
}

void SoundMgr::onStageExit()
{
    if (sSceneMgr->mSceneKind != cSceneKind_FileSelect) {
        mBgmMgr->freePrepared();
        if (sStageMgr->mNextLocation.mCourse == (Course)-1) {
            if (!mBgmMgr->isPlaying(sead::SafeString(sBgmStaffCreditName))) mBgmMgr->stopAll(0x3C);
            mBgmMgr->freeWaiting();
        }
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && sPlayerMgr2->getLife() == 0) {
            if (!mBgmMgr->isPlaying(sead::SafeString(sBgmStaffCreditName))) mBgmMgr->stopAll(0x3C);
            mBgmMgr->freeWaiting();
        }
        mSndObjPool->stopForStage(0x1E);
        mHasStageBgm = false;
    }
    mEnvSoundMgr->endStage();
    mSEPlayer->mIsEnabled = false;
    mSEPlayer->unk85 = 0;
    mSourceMgr->disableAll();
    mHasLeftStage = true;
    if (sStageMgr->mNextLocation.mCourse == cCourse_Demo) {
        sead::FixedSafeString<64> string;
        mEnvSoundMgr->getBgmName(&string, &sStageMgr->mNextLocation, true);
        mBgmMgr->prepare(string);
    }
}

void CameraMgr::onStageStart()
{
    PlayerCameraInfo info;
    f32 lastAddDistance = mLastAddDistance;
    mAddDistance = 0.0f;
    mIsAddDistanceChanged = lastAddDistance != 0.0f ? 1 : 0;
    mSceneParam = &sSceneCameraParamMgr->mParam;
    info.mPosition = NULL;
    info.mAngle = 0;
    info.mFlags = 0;
    info.mKind = 0;
    info.mRoom = 0;
    info.mWallInfo = NULL;
    info.mWallAngle = 0;
    info.mIsPreWallIn = false;
    sPlayerMgr->getCameraInfo(&info);
    mCamera->start(&info, 0, mSceneParam);
    field<u8>(this, 0xE2) = 0;
    mIsNextFocusWaiting = false;
}

// The parts of Hyrule and Lorule that scroll into their neighbors; the next part is loaded into the second of two heaps.
bool StageMgr::isScrolling(StageLocation* location)
{
    Course course = location->mCourse;
    if ((u32)course <= 5 || (u32)(course - 0x16) <= 4) {
        if (course == cCourse_FieldLight) {
            s32 stage = location->mStage;
            if (stage == 0 || stage == 0x25 || stage == 0x2C) return false;
        } else if (course == cCourse_FieldDark) {
            s32 stage2 = location->mStage;
            if (stage2 == 0 || stage2 == 0x26) return false;
        } else if (course != cCourse_E3Field) {
            return false;
        }
        return true;
    }
    return false;
}

void StageMgr::prepareStage()
{
    s32 prevHeap;
    Course course = mNextLocation.mCourse;
    mIsStageLoading = true;
    mStageFrame = 0;
    if (course != (Course)-1) {
        s32 stage = mNextLocation.mStage;
        s32 v = field<s32>(this, 0x50);
        field<s32>(this, 0x18) = field<s32>(this, 0x48);
        mLocation.mStage = stage;
        field<s32>(this, 0x20) = v;
        mNextLocation.mCourse = (Course)255;
        sMapMgr->getStageInfo(mLocation.mCourse, stage);
    }
    bool v2 = StageMgr::isScrolling(&mLocation);
    if (!v2) {
        sead::Heap* current = sead::Heap::getCurrent();
        sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate((s32)current->getMaxAllocatableSize(128) - 64, sead::SafeString("TaskStage01"), current, 1, false);
        mStageHeaps[0] = expHeap;
        mStageHeaps[1] = expHeap;
    } else {
        sead::Heap* current3 = sead::Heap::getCurrent();
        s32 heapSize = (s32)(current3->getMaxAllocatableSize(128) >> 1) - 64;
        s32 i = 0;
        do {
            sead::ExpHeap* expHeap2 = sead::ExpHeap::tryCreate(heapSize, sead::SafeString((const char*)data_00709E00[i]), current3, 1, false);
            sead::Heap** p = &mStageHeaps[safeIndex(i, 2)];
            i++;
            *p = expHeap2;
        } while (i < 2);
    }
    Course course2 = mLocation.mCourse;
    bool isSlitOn = true;
    if (course2 != cCourse_CaveLight) {
        if (course2 > cCourse_CaveLight) {
            if (course2 != cCourse_Demo && course2 != cCourse_TestDemo) goto L5C;
        } else if (course2 != cCourse_FieldLight && course2 != cCourse_IndoorLight) {
            goto L5C;
        }
    }
    isSlitOn = sEventMgr->isFlagOn(0x1FE);
L5C:;
    if (sSceneMgr->mSceneKind == cSceneKind_Staffroll) isSlitOn = false;
    sIsSlitOn = isSlitOn;
    mStageHeapIndex = 0;
    sead::Heap* stageHeaps = mStageHeaps[0];
    if (!stageHeaps) {
        prevHeap = 1;
    } else {
        prevHeap = (s32)sHeapMgr->setCurrentHeap(stageHeaps);
    }
    sPlayerObjectMgr->prepareStage();
    sead::FormatFixedSafeString<256> archiveName("%s.szs", sMapMgr->getStageInfo(mLocation.mCourse, mLocation.mStage)->mName.cstr());
    sGameResourceMgr->loadArchive(4, archiveName);
    sSceneEnvMgr->prepareStage(&mLocation);
    ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
    if (sShadowLinkMgr2) sShadowLinkMgr2->prepareStage();
    sActorMgr->createStageWork();
    sCameraLimitAreaMgr->clear();
    sSceneCameraParamMgr->selectStage();
    sMapMgr->load();
    sPlayerObjectMgr->enterStage(&sMapMgr->mEntrance);
    sCameraMgr->onStageStart();
    ShadowLinkMgr* sShadowLinkMgr3 = sShadowLinkMgr;
    if (sShadowLinkMgr3) sShadowLinkMgr3->startStage();
    bool v32 = DemoMgr::isDemoStage();
    if (v32) {
        DemoMgr::createInstance(NULL);
        sDemoMgr->prepareStage();
    }
    sEnemyMgr->reset();
    sMenuMgr->prepareStage();
    if (mLocation.mCourse == cCourse_Demo && mLocation.mStage == 8) sSaveMgr->savePlayerForEnding();
    sEffectMgr->enable(false);
    sSoundMgr->loadStage(&mLocation);
    if (mLocation.mCourse == cCourse_FieldLight && mLocation.mStage == 0x2A) {
        sTaskRender->mIsBottomLayoutHidden = true;
        sSceneMgr->setBottomClearing(true);
    }
    if (mLocation.mCourse == cCourse_CaveDark && mLocation.mStage == 9) sShadowMgr->mIsHidden = true;
    mIsStageLoading = false;
    mUpdatesActors = true;
    if (prevHeap != 1) sHeapMgr->setCurrentHeap((sead::Heap*)prevHeap);
}

void StageMgr::exitStage()
{
    mIsStageLoading = true;
    field<u8>(this, 0x66) = 0;
    sShadowMgr->clear();
    sEffectMgr->disable();
    sSceneEnvMgr->exitStage(false);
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
    sActorMgr->exitStage();
    sMapMgr->exitStage();
    ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
    if (sShadowLinkMgr2) sShadowLinkMgr2->exitStage();
    sEventMgr->exitStage();
    sSoundMgr->onStageExit();
    sMenuMgr->exitStage();
    DemoMgr* sDemoMgr2 = sDemoMgr;
    if (sDemoMgr2) sDemoMgr2->finish();
    ActorProfile::unloadModels(1);
    mStageHeaps[0] = NULL;
    mStageHeaps[1] = NULL;
    mPreloadedArchive = NULL;
    mPreloadedLocation.mCourse = (Course)255;
    sEffectSystem->exitStage();
    sTaskRender->mIsBottomLayoutHidden = false;
    sSceneMgr->setBottomClearing(false);
    sShadowMgr->mIsHidden = false;
}

void DemoActor::createEventPlayer(const sead::SafeString& demoName, const sead::SafeString& actorName)
{
    s32 arg[9];
    if (!mEventPlayer.mEffects) {
        mEventPlayerName.append(demoName, -1);
        mEventPlayerName.append(actorName, -1);
        const char* p = actorName.cstr();
        mSoundPrefix.format("SE_%s_%s_", sDemoMgr->mName.cstr(), p);
        new (arg) EventPlayerArg(mEventPlayerName.cstr(), (EventPlayerHost*)&((DemoActor_34&)*this));
        field<s32>(arg, 0x20) = 0x100;
        field<s32>(arg, 0x8) = (s32)getEventMatrix();
        field<s32>(arg, 0x10) = (s32)getEventScale();
        mEventPlayer.initialize((EventPlayerArg*)arg, &mSoundSourceFactory);
    }
}

void TaskStage::calc()
{
    sSleepMgr->endScenePreparation();
}

void TaskStage::exit()
{
    sWorldRenderer->mDrawables.mPtrNum = 0;
    sStageMgr->exitStage();
    sBackgroundThreadMgr->quitAll();
    sSceneMgr->onStageExit();
    sSceneMgr->setClearing(true);
}

void TaskStage::enter()
{
    sSceneMgr->onStageEnter();
    sSoundMgr->onStageStart();
}

void TaskStage::prepare()
{
    sSleepMgr->startScenePreparation();
    StageMgr* sStageMgr2 = sStageMgr;
    StageLocation* stageLocation = &sStageMgr2->mNextLocation;
    if (stageLocation->mCourse == (Course)-1) stageLocation = &sStageMgr2->mLocation;
    bool v2 = StageMgr::isScrolling(stageLocation);
    sGameResourceMgr->prepareStageHeaps(v2);
    if ((u32)sRootHeapNum > 1) {
    }
    sStageMgr->prepareStage();
}

TaskStage::TaskStage(sead::TaskConstructArg* a1)
    : sead::CalculateTask(a1, "TaskStage")
{
    sSleepMgr->startScenePreparation();
}

TaskStage::~TaskStage()
{

}

void ShadowLinkBattle::storeState(u32* medals, s32* winNum, s32* winStreak)
{
    mMedals->store(medals, winNum, winStreak);
}
