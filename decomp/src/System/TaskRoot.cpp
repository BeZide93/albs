#include "System/TaskRoot.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/PrimitiveRendererDestructor.hpp"
#include "Gfx/PrimitiveRendererDisposer.hpp"
#include "Gfx/TaskRender.hpp"
#include "Heap/AllocateAligned.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/HeapMgrInitialize.hpp"
#include "Input/Controller.hpp"
#include "Input/ControllerBase.hpp"
#include "Input/ControllerMgr.hpp"
#include "Input/ControllerMgrInstance.hpp"
#include "Input/Pad.hpp"
#include "Input/PadMgrDisposer.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Library/Applet.hpp"
#include "Library/ApplicationIcon.hpp"
#include "Library/AssertEventSlot.hpp"
#include "Library/AudioDataHeap.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/ProfanityFilter.hpp"
#include "Library/SndSoftwareDelay.hpp"
#include "Library/SndSoftwareReverbConstructor.hpp"
#include "Library/Sound/FxDelayParam.hpp"
#include "Library/Sound/FxReverbParam.hpp"
#include "Library/VramArea.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Message/DefaultPlayerName.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "Resource/BackgroundLoadThread.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveMgrDisposer.hpp"
#include "Save/SaveState.hpp"
#include "Save/SaveThread.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/SceneMgrDisposer.hpp"
#include "Scene/TaskCreators.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/Audio3DActorCtr.hpp"
#include "Sound/AudioFxDspDelay.hpp"
#include "Sound/AudioFxDspReverb.hpp"
#include "Sound/AudioFxKind.hpp"
#include "Sound/AudioFxMgr.hpp"
#include "Sound/AudioFxNwDelay.hpp"
#include "Sound/AudioFxObjectCtr.hpp"
#include "Sound/AudioFxParam.hpp"
#include "Sound/AudioFxSoftwareReverb.hpp"
#include "Sound/AudioPlayer.hpp"
#include "Sound/AudioPlayerParts.hpp"
#include "Sound/AudioTask.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/DelayParamDsp.hpp"
#include "Sound/DelayParamNw.hpp"
#include "Sound/DelayParamSoftware.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/FxDelay.hpp"
#include "Sound/FxReverb.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/ReverbParamDsp.hpp"
#include "Sound/ReverbParamNw.hpp"
#include "Sound/ReverbParamSoftware.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "System/AppFramework.hpp"
#include "System/BitFlag32.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/FramebufferState.hpp"
#include "System/FrameworkArg.hpp"
#include "System/GameCoinThread.hpp"
#include "System/Heap.hpp"
#include "System/Language.hpp"
#include "System/Random.hpp"
#include "System/S_0079DB9C.hpp"
#include "System/SafeString.hpp"
#include "System/SleepState.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "System/SystemMgrTaskArg.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

extern u8 data_006B4780;
extern s32 data_006B4784;
extern u8 data_006EF5D8[];
extern u8 data_006EF62C[];
extern u8 data_006F5A30[];
extern u8 data_006F5A58[];
extern u8 data_006F5A80[];
extern u8 data_006F5AA8[];
extern u8 data_006F5AD0[];
extern u8 data_006F5AF8[];
extern u8 data_006F6A00[];
extern u8 data_006F6A10[];
extern u8 data_006F8040[];
extern u8 data_00701000[];
extern u8 data_0070302C;
extern u8 data_0070302D;
extern u8 data_00727694[];
extern u8 data_0072769C[];
extern u8 data_007276A4[];
extern u8 data_007276AC[];
extern u8 data_007276B4[];
extern u8 data_007276CC[];

void SceneMgr::initialize(TaskRoot* rootTask, sead::TaskMgr* taskMgr, AppFramework* framework)
{
    mRootTask = rootTask;
    mTaskMgr = taskMgr;
    mFramework = framework;
    mSettings.load();
    PadMgr::createInstance(NULL);
    sPadMgr->setUpKeyboard((u32)sRootHeapNum > 1 ? rootTask->mHeapArray.mHeaps[1] : rootTask->mHeapArray.mHeaps[0]);
    createThreads(rootTask);
    SaveMgr::createInstance(NULL);
}

void SceneMgr::setVSyncsPerFrame(u8 num)
{
    if (mVSyncsPerFrame != num) {
        mVSyncsPerFrame = num;
        mFramework->mVSyncsPerFrame = num;
    }
}

void SceneMgr::createThreads(TaskRoot* rootTask)
{
    sead::Heap* heap;
    sead::Heap* heaps = rootTask->mHeapArray.mHeaps[0];
    if (!heaps) {
        heap = (sead::Heap*)1;
    } else {
        heap = sHeapMgr->setCurrentHeap(heaps);
    }
    BackgroundLoadThread* p = new (heaps, 4) BackgroundLoadThread(heaps);
    mLoadThread = p;
    vcall<void>(p, 0x14);
    mLoadThread->mIsSleepRequested = true;
    SaveThread* p2 = new (heaps, 4) SaveThread(heaps);
    mSaveThread = p2;
    vcall<void>(p2, 0x14);
    mSaveThread->mIsSleepRequested = true;
    GameCoinThread* p3 = new (heaps, 4) GameCoinThread(heaps);
    mGameCoinThread = p3;
    vcall<void>(p3, 0x14);
    mGameCoinThread->mIsSleepRequested = true;
    sead::Heap* heap2 = heap;
    if ((u32)(s32)heap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap2);
}

void SceneMgr::setStereoDisplay(bool isOn)
{
    if (mIsStereoDisplay == isOn) return;
    mIsStereoDisplay = isOn;
    mFramework->setStereoDisplay(isOn);
}

void SceneMgr::onAssert()
{

}

void SceneMgr::createInstance(sead::Heap* heap)
{
    if (!sSceneMgr) {
        void* p = operator new[](0x1144, heap, 4);
        void* p2 = p;
        if (!p2) {
            sSceneMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) SceneMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sSceneMgrDisposer = (sead::IDisposer*)p;
            new (p2) SceneMgr();
            p = p2;
        }
        sSceneMgr = (SceneMgr*)p;
    }
}

// Three buttons held together (L, R and one more) go back to the file select, unless something is being saved.
void SceneMgr::update()
{
    sead::TaskClassId classId;
    s32 isHomeIconShown;
    mFrame++;
    sead::ControllerBase* pad = &sPadMgr->mPads[3].mBase;
    sSaveMgr->update();
    SleepState sleepState = sSleepMgr->mState;
    if (sleepState == cSleepState_None && (s32)(0x6800 & ~pad->mPadHold) == 0 && (s32)(pad->mPadTrig & 0x6800) != 0) {
        LayoutMgr* sLayoutMgr2 = sLayoutMgr;
        if (sLayoutMgr2 && sLayoutMgr2->isHomeButtonIconShown()) {
            isHomeIconShown = 1;
        } else {
            isHomeIconShown = 0;
        }
        s32 isSaving = (s32)mSaveThread;
        s32 v6 = isSaving;
        s32 v7 = 0;
        if (v6 != v7) {
            isSaving = field<s32>(isSaving, 0xB0);
            v6 = isSaving;
            v7 = 0;
            if (v6 != v7) isSaving = 1;
        }
        if ((isHomeIconShown | isSaving) == 0 && mSceneKind != cSceneKind_FileFormatCheck) {
            sSoundMgr->mIsGoingToFileSelect = true;
            MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
            if (sMiniGameMgr2 && sMiniGameMgr2->mKind != cMiniGameKind_None) sMiniGameMgr2->endByFileSelect();
            classId.mType = 2;
            classId.mFactory = (s32)&createTaskFileSelect;
            requestScene(classId, cFaderKind_Loading);
        }
    }
    mIsJustUnpaused = false;
}

void SceneMgr::startFirstScene()
{
    sead::TaskClassId classId;
    sead::FaderTaskBase* faderTask = sFaderMgr->startFader(cFaderKind_Loading);
    classId.mFactory = (s32)&createTaskFileFormatCheck;
    classId.mType = 2;
    sead::TaskCreateArg arg(&classId);
    arg.mSlot = &mSceneCreatedSlot;
    arg.mFader = faderTask;
    mTaskMgr->requestCreate(arg);
}

void SceneMgr::setPaused(bool isPaused)
{
    if (mIsPaused != isPaused) {
        sead::TaskBase* scene = mScene;
        if (scene) scene->pauseCalcRec(isPaused);
        if (!isPaused) {
            sPadMgr->pausePad(2, 1);
            mIsJustUnpaused = true;
        }
        mIsPaused = isPaused;
    }
}

SceneMgr::SceneMgr()
    : mFrame(0),
      mRootTask(NULL),
      mTaskMgr(NULL),
      mFramework(NULL),
      mVSyncsPerFrame(1),
      mIsStereoDisplay(false),
      mIsPaused(false),
      mIsJustUnpaused(false),
      mIsStageChanging(true),
      mSceneKind((SceneKind)-2),
      mScene(NULL),
      mLoadThread(NULL),
      mSaveThread(NULL),
      mGameCoinThread(NULL),
      mProfanityFilterWork(new u8[0x10000])
{
    mSceneCreatedSlot.mSelf = &mSceneCreatedSlot;
    mSceneCreatedSlot.mList = NULL;
    mSceneCreatedSlot.mIsConnected = false;
    mSceneCreatedSlot.mDefaultDelegate.mOwner = this;
    (void (SceneMgr::*&)(sead::TaskBase*))mSceneCreatedSlot.mDefaultDelegate.mFunction = &SceneMgr::onSceneCreated;
    mSceneCreatedSlot.mDelegate = &mSceneCreatedSlot.mDefaultDelegate;

    mAssertSlot.mSelf = &mAssertSlot;
    mAssertSlot.mList = NULL;
    mAssertSlot.mIsConnected = false;
    mAssertSlot.mDefaultDelegate.mOwner = this;
    (void (SceneMgr::*&)())mAssertSlot.mDefaultDelegate.mFunction = &SceneMgr::onAssert;
    mAssertSlot.mDelegate = &mAssertSlot.mDefaultDelegate;
    sead::AssertConfig::registerCallback(&mAssertSlot);
}

void SoundSource::initialize()
{
    sSoundMgr->initialize3DActor(mSoundActor);
}

void PadMgr::createInstance(sead::Heap* heap)
{
    if (!sPadMgr) {
        void* p = operator new[](0xA80, heap, 4);
        void* p2 = p;
        if (!p2) {
            sPadMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) PadMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sPadMgrDisposer = (sead::IDisposer*)p;
            new (p2) PadMgr();
            p = p2;
        }
        sPadMgr = (PadMgr*)p;
    }
}

void PadMgr::setUpKeyboard(sead::Heap* heap)
{
    if (mKeyboardBuffer == 0) {
        nn::swkbd::initializeConfig(&mKeyboardConfig);
        mKeyboardConfig.mValidInput = 2;
        mKeyboardConfig.mMaxDigits = 5;
        mKeyboardConfig.mFilterFlags = 0x1F;
        mKeyboardConfig.mMaxTextLength = 0xA;
        mKeyboardConfig.mIsFixedWidth = true;
        mKeyboardConfig.mIsResetAllowed = true;
        mKeyboardConfig.mIsHomeAllowed = false;
        s32 v3 = nn::swkbd::getBufferSize(&mKeyboardConfig, false, false);
        mKeyboardBufferSize = v3;
        mKeyboardBuffer = (s32)operator new[](v3, heap, 0x1000);
    }
}

PadMgr::PadMgr()
{
    s32 v8;
    mRandom.init();
    field<u8>(this, 0x670) = 0;
    mIsKeyboardRequested = false;
    mIsKeyboardDone = false;
    mIsKeyboardShown = false;
    mKeyboardBufferSize = 0;
    mKeyboardBuffer = 0;
    mKeyboardInitialText = data_007124F8;
    sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
    void* p2 = sControllerMgr2->mControllers.mPtrNum != 0 ? *sControllerMgr2->mControllers.mPtrs : NULL;
    for (s32 i = 0; (u32)i < 4; i++) {
        Pad* pad = &mPads[i];
        pad->registerWith((sead::Controller*)p2, true);
        pad->mBase.setPadRepeat(0xFF0000, 0x14, 6);
    }
    mPauseFrames[0] = 0;
    mPauseFrames[1] = 0;
    mPauseFrames[2] = 0;
    mPauseFrames[3] = 0;
    sead::TickTime tickTime;
    s32 v7 = svc<0x28, 0x0>(v8);
    field<s32>(&tickTime, 0x0) = v7;
    field<s32>(&tickTime, 0x4) = v8;
    mRandom.init(v7);
}

void Bgm::restorePause()
{
    if (!mIsPaused && !mIsPausedForInterruption && !mIsPausedForSync) return;
    mHandle.pause(0);
}

void EnvSoundMgr::createFx()
{
    sead::Heap* fxHeap = mFxHeap;
    if (fxHeap) {
        fxHeap->freeAll();
        mReverbParam->mParam.mEarlyReflectionTime = 5;
        mReverbParam->mParam.mFusedTime = 0x4B0;
        mReverbParam->mParam.mPreDelayTime = 0xF;
        mReverbParam->mParam.mColoration = 0.5f;
        mReverbParam->mParam.mDamping = 0.75f;
        mReverbParam->mParam.mFilterSize = NULL;
        mReverbParam->mParam.mEarlyGain = 0.8f;
        mReverbParam->mParam.mFusedGain = 0.9f;
        mReverbParam->mParam.mUsesHighPassDamping = false;
        if (((sead::AudioFxObjectCtr*)mReverb)->create(cAudioFxKind_DspReverb, mReverbParam, mFxHeap) && mReverb->getRequiredMemSize() <= 0x34800) sSoundMgr->attachFx(0, mReverb, mFxHeap);
        mDelayParam->mParam.mDelayTime = 0x104;
        mDelayParam->mParam.mFeedbackGain = 0.6f;
        mDelayParam->mParam.mDamping = 0.6f;
        mDelayParam->mParam.mIsSurround = true;
        if (((sead::AudioFxObjectCtr*)mDelay)->create(cAudioFxKind_DspDelay, mDelayParam, mFxHeap)) {
            u32 v7 = mDelay->getRequiredMemSize();
            sead::Heap* fxHeap2 = mFxHeap;
            if (v7 <= fxHeap2->getFreeSize()) sSoundMgr->attachFx(1, mDelay, mFxHeap);
        }
    }
}

void EnvSoundMgr::initialize()
{
    if (!mIsInitialized) {
        sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(0x34800, sead::SafeString("SoundFxHeap"), NULL, 1, false);
        mFxHeap = expHeap;
        if (expHeap) createFx();
        mIsInitialized = true;
    }
}

void SEPlayer::initialize()
{
    sSoundMgr->initializeSoundActor(&mSoundActor);
    mTimerSoundId = sSoundMgr->getSoundId("SE_S_TIMER");
}

SaveData::SaveData()
{
    clearFileFlags(&mFileFlags[0]);
}

void BgmMgr::restorePauses()
{
    if (mPlaying.mCount == 0) return;
    s32 offset = mPlaying.mOffset;
    Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
    s32 v = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
    while ((u32)(s32)bgm != (u32)v) {
        bgm->restorePause();
        bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
    }
}

void SoundMgr::initializePlayers()
{
    mSourceMgr->initialize();
    mSEPlayer->initialize();
    mBgmMgr->initialize();
}

// After all sounds were resumed, pauses those again whose source is paused.
void SoundSourceMgr::restorePauses()
{
    if (mUsed.mCount == 0) return;
    s32 offset = mUsed.mOffset;
    SoundSource* soundSource = (SoundSource*)((u8*)mUsed.mStartEnd.mNext + -offset);
    s32 v = (s32)((u8*)this + -mUsed.mOffset + 0x24);
    while ((u32)(s32)soundSource != (u32)v) {
        soundSource->restorePause();
        soundSource = (SoundSource*)(field<s32>(soundSource, offset + 0x4) - offset);
    }
}

void SoundSourceMgr::initialize()
{
    SoundSource** p = mSources.ptrs();
    SoundSource** p2 = &p[mSources.mPtrNum];
    while (p != p2) {
        (*p)->initialize();
        p = &p[1];
    }
}

void ConsoleSettings::load()
{
    mRegion = ((nn::ngc::ProfanityFilter*)this)->func_003D25A0();
    copyText_00689894(&mRegionName, "US", 2);
    copyText_00689894(&mLanguageFolder, "US_English", -1);
    mLanguage = cLanguage_English;
    s32 language = nn::cfg::getLanguage();
    if (language == 1) {
        mLanguage = cLanguage_English;
        copyText_00689894(&mLanguageFolder, "US_English", -1);
    } else if (language == 2) {
        mLanguage = cLanguage_French;
        copyText_00689894(&mLanguageFolder, "US_French", -1);
    } else if (language == 5) {
        mLanguage = cLanguage_Spanish;
        copyText_00689894(&mLanguageFolder, "US_Spanish", -1);
    }
    mCountry = nn::cfg::getCountry();
    nn::cfg::getSimpleAddress(&mAddress);
    mIsEulaAgreed = nn::cfg::isEulaAgreed();
    mIsStreetPassRestricted = nn::cfg::isStreetPassRestricted();
    nn::cfg::getUserName(&mUserName);
}

ConsoleSettings::ConsoleSettings()
    : mLanguage(cLanguage_Japanese), mIsEulaAgreed(false), mIsStreetPassRestricted(false), mRegionName("JP"), mLanguageFolder("JP_Japanese"), mCountry(0)
{
    unk0[0] = 0;
    *(u16*)unk4 = 0;
    memset(&mAddress, 0, sizeof(mAddress));
    memset(&mUserName, 0, sizeof(mUserName));
}

void SndObjPool::resumeAll(s32 fadeFrames)
{
    if (mUsed.mCount != 0) {
        s32 offset = mUsed.mOffset;
        SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 v = (s32)((u8*)this + -offset + 0x24);
        while ((u32)(s32)sndObj != (u32)v) {
            sndObj->resume(fadeFrames);
            sndObj = (SndObj*)(field<s32>(sndObj, offset + 0x4) - offset);
        }
    }
    mIsPaused = false;
}

void SndObjPool::pauseAll(s32 fadeFrames)
{
    if (mUsed.mCount != 0) {
        s32 offset = mUsed.mOffset;
        SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 v = (s32)((u8*)this + -offset + 0x24);
        while ((u32)(s32)sndObj != (u32)v) {
            if (sndObj->isActive()) {
                u32 soundId = sndObj->getSoundId();
                s32 playerId = sSoundMgr->getPlayerId(soundId);
                if (playerId != 0x4000002 && playerId != 0x4000003) sndObj->pause(fadeFrames);
            }
            sndObj = (SndObj*)(field<s32>(sndObj, offset + 0x4) - offset);
        }
    }
    mIsPaused = true;
}

u8 nn::cfg::getCountry()
{
    s32 address[1];
    field<s32>(address, 0x0) = data_006B4784;
    s32 result = nn::cfg::getConfig(address, 4, 0xB0000);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErr(result, 0x3D2388);
    return (u32)field<s32>(address, 0x0) >> 0x18;
}

u8 nn::cfg::getLanguage()
{
    s32 language[1];
    field<u8>(language, 0x0) = data_006B4780;
    s32 result = nn::cfg::getConfig(language, 1, 0xA0002);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErr(result, 0x3D23C4);
    return field<u8>(language, 0x0);
}

void nn::cfg::getUserName(nn::cfg::UserName* out)
{
    s32 userName[7];
    s32 result = nn::cfg::getConfig(userName, 0x1C, 0xA0000);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErr(result, 0x3D23FC);
    copy<6>(out, userName);
}

bool nn::cfg::isEulaAgreed()
{
    s32 agreedVersion[1];
    s32 result = nn::cfg::getConfig(agreedVersion, 4, 0xD0000);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErr(result, 0x3D242C);
    sCfgEulaLock.enter();
    s32 readResult = nn::cfg::readApplicationIcon((nn::cfg::ApplicationIcon*)data_00701000);
    if ((readResult & (s32)0x80000000) < 0) {
        sCfgEulaLock.leave();
        return false;
    }
    u8 versionLow = data_0070302C;
    u8 versionHigh = data_0070302D;
    sCfgEulaLock.leave();
    return field<u16>(agreedVersion, 0x0) >= (u32)(versionLow | versionHigh << 8) ? 1 : 0;
}

void nn::cfg::getSimpleAddress(nn::cfg::SimpleAddress* out)
{
    s32 coordinates[1];
    s32 result = nn::cfg::getConfig(out, 4, 0xB0000);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErr(result, 0x3D24AC);
    s32 result2 = nn::cfg::getConfig((void*)out->mCountryNames, 0x800, 0xB0001);
    if ((s32)((u32)result2 >> 0x1F) != 0) nn::err::throwFatalErr(result2, 0x3D24C8);
    s32 result3 = nn::cfg::getConfig((void*)out->mAreaNames, 0x800, 0xB0002);
    if ((s32)((u32)result3 >> 0x1F) != 0) nn::err::throwFatalErr(result3, 0x3D24E8);
    s32 result4 = nn::cfg::getConfig(coordinates, 4, 0xB0003);
    if ((s32)((u32)result4 >> 0x1F) != 0) nn::err::throwFatalErr(result4, 0x3D2504);
    out->mLatitude = field<u16>(coordinates, 0x0);
    out->mLongitude = field<u16>(coordinates, 0x2);
}

bool nn::cfg::isStreetPassRestricted()
{
    s32 parentalControls[49];
    s32 result = nn::cfg::getConfig(parentalControls, 0xC0, 0xC0000);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErr(result, 0x3D254C);
    return (u32)(field<s32>(parentalControls, 0x0) & 32) >> 5;
}

void nn::swkbd::initializeConfig(nn::swkbd::Config* config)
{
    config->mType = 0;
    config->mLastButton = 1;
    config->mValidInput = 0;
    config->mPasswordMode = 0;
    config->mIsParentalScreen = 0;
    config->mIsTopScreenDarkened = 0;
    config->mFilterFlags = 0;
    config->mSaveStateFlags = 0;
    config->mMaxTextLength = 0xFDE8;
    config->mNumDictionaryWords = 0;
    config->mMaxDigits = 0;
    __aeabi_memclr((void*)config->mButtonTexts, 0x66);
    field<s32>(config, 0x8C) = 0;
    __aeabi_memclr((void*)config->mHintText, 0x82);
    config->mHasPrediction = false;
    config->mIsMultiline = true;
    config->mIsFixedWidth = false;
    config->mIsHomeAllowed = true;
    config->mIsResetAllowed = false;
    config->mIsPowerAllowed = true;
    field<u8>(config, 0x118) = 0;
    config->mIsQwertyFirst = false;
    config->mButtonSubmitsText[0] = false;
    config->mButtonSubmitsText[1] = false;
    config->mButtonSubmitsText[2] = true;
    config->mButtonSubmitsText[3] = false;
    field<u8>(config, 0x354) = 0;
    config->mInitialTextOffset = -1;
    config->mDictionaryOffset = -1;
    config->mInitialStatusOffset = -1;
    config->mInitialLearningDataOffset = -1;
    config->mBufferSize = 0;
    config->mVersion = 0;
    config->mResult = -1;
    field<s32>(config, 0x13C) = -1;
    field<s32>(config, 0x140) = -1;
    config->mTextOffset = -1;
    config->mTextLength = 0;
    config->mCheckResult = 0;
    __aeabi_memclr((void*)config->mCheckMessage, 0x202);
}

s32 nn::swkbd::getBufferSize(nn::swkbd::Config* config, bool hasInitialStatus, bool hasInitialLearningData)
{
    s32 isParentalScreen = config->mIsParentalScreen;
    if (isParentalScreen != 0) return (u32)isParentalScreen >= 3 ? -1 : 0;
    s32 textSize = (config->mMaxTextLength << 1) + 5 & ~3;
    s32 neededSize = ((config->mNumDictionaryWords * 0x53 << 1) + 3 & ~3) + textSize;
    if (hasInitialStatus) neededSize += 0x44;
    s32 saveStateFlags = config->mSaveStateFlags;
    if (hasInitialLearningData) neededSize += 0xA46C;
    s32 savedSize = (saveStateFlags & 1) != 0 ? textSize + 0x44 : textSize;
    if ((saveStateFlags & 2) != 0) savedSize += 0xA46C;
    if ((u32)neededSize >= (u32)savedSize) savedSize = neededSize;
    return (u32)(savedSize + 0xFFF) >> 0xC << 0xC;
}

void sead::AssertConfig::registerCallback(sead::AssertEventSlot* slot)
{
    if (slot->mIsConnected) {
        sead::ListImpl* list = slot->mList;
        if (list) {
            slot->mList = NULL;
            slot->mListNode.erase();
            list->mCount--;
        }
        slot->mIsConnected = false;
    }
    sead::ListImpl* list2 = slot->mList;
    if (list2) {
        slot->mList = NULL;
        slot->mListNode.erase();
        list2->mCount--;
    }
    slot->mList = (sead::ListImpl*)&data_0079DB94;
    ((sead::ListNode*)&data_0079DB94)->insertFront(&slot->mListNode);
    data_0079DB9C = (S_0079DB9C*)((u8*)data_0079DB9C + 0x1);
    slot->mIsConnected = true;
}

void sead::AudioPlayer::resumeAll(s32 fadeFrames)
{
    u32 v = nw::snd::SoundArchivePlayer::mSoundPlayerCount;
    if ((s32)v != 0) {
        for (s32 i = 0; v > (u32)i; i++) {
            (((nw::snd::SoundArchivePlayer&)*this).getSoundPlayer(i + 0x4000000))->pauseAllSound(false, fadeFrames);
        }
        mIsPaused = false;
    }
}

bool sead::AudioFxObjectCtr::create(AudioFxKind kind, sead::AudioFxParam* param, sead::Heap* heap)
{
    s32 r11;
    s32 r8;
    void* p2;
    sead::AudioFxParam* audioFxParam5;
    sead::AudioFxParam* audioFxParam6;
    void* fx3;
    void* p6;
    sead::AudioFxParam* audioFxParam7;
    sead::AudioFxParam* audioFxParam8;
    void* fx4;
    void* p8;
    sead::AudioFxParam* audioFxParam9;
    sead::AudioFxParam* audioFxParam10;
    void* fx5;
    void* p10;
    void* p11;
    sead::AudioFxParam* audioFxParam;
    sead::AudioFxParam* audioFxParam11;
    sead::AudioFxParam* audioFxParam12;
    void* fx6;
    void* p12;
    sead::AudioFxParam* audioFxParam2;
    void* fx;
    void* p;
    s32 v;
    s32 v2;
    sead::AudioFxParam* audioFxParam3;
    sead::AudioFxParam* audioFxParam4;
    void* fx2;
    void* p4;
    switch (kind) {
    case 1:
        audioFxParam = (sead::AudioFxParam*)param->checkDerivedRuntimeTypeInfo(sead::ReverbParamNw::getRuntimeTypeInfoStatic());
        if (audioFxParam) audioFxParam = param;
        audioFxParam2 = audioFxParam;
        if (audioFxParam2) r11 = (s32)((u8*)audioFxParam + 0x4);
        fx = mFx;
        if (!audioFxParam2) r11 = 0;
        if (fx) return false;
        p = operator new(0xC, heap, 4);
        if (p) {
            field<s32>(p, 0x8) = r11;
            p2 = p;
            field<s32>(p, 0x0) = (s32)data_006F5AA8;
            field<s32>(p, 0x4) = 0;
            nw::snd::FxReverbParam* fxReverbParam = (nw::snd::FxReverbParam*)r11;
            nw::snd::FxReverb* p3 = new (heap, 4) nw::snd::FxReverb();
            field<s32>(p2, 0x4) = (s32)p3;
            field<s32>(p2, 0x8) = (s32)fxReverbParam;
            (p3)->setParam(fxReverbParam, v, v2);
            goto L11A;
        }
        break;
    case 2:
        audioFxParam3 = (sead::AudioFxParam*)param->checkDerivedRuntimeTypeInfo(sead::DelayParamNw::getRuntimeTypeInfoStatic());
        if (audioFxParam3) audioFxParam3 = param;
        audioFxParam4 = audioFxParam3;
        if (audioFxParam4) r11 = (s32)((u8*)audioFxParam3 + 0x4);
        fx2 = mFx;
        if (!audioFxParam4) r11 = 0;
        if (fx2) return false;
        p4 = operator new(0xC, heap, 4);
        if (p4) {
            field<s32>(p4, 0x8) = r11;
            p2 = p4;
            field<s32>(p4, 0x0) = (s32)data_006F5A80;
            field<s32>(p4, 0x4) = 0;
            nw::snd::FxDelayParam* fxDelayParam = (nw::snd::FxDelayParam*)r11;
            nw::snd::FxDelay* p5 = new (heap, 4) nw::snd::FxDelay();
            field<s32>(p2, 0x4) = (s32)p5;
            field<s32>(p2, 0x8) = (s32)fxDelayParam;
            (p5)->setParam(fxDelayParam);
            goto L11A;
        }
        break;
    case cAudioFxKind_SoftwareReverb:
        audioFxParam5 = (sead::AudioFxParam*)param->checkDerivedRuntimeTypeInfo(sead::ReverbParamSoftware::getRuntimeTypeInfoStatic());
        if (audioFxParam5) audioFxParam5 = param;
        audioFxParam6 = audioFxParam5;
        if (audioFxParam6) r11 = (s32)((u8*)audioFxParam5 + 0x4);
        fx3 = mFx;
        if (!audioFxParam6) r11 = 0;
        if (fx3) return false;
        p6 = operator new(0xC, heap, 4);
        if (p6) {
            field<s32>(p6, 0x8) = r11;
            p2 = p6;
            field<s32>(p6, 0x0) = (s32)data_006F5A58;
            field<s32>(p6, 0x4) = 0;
            nn::snd::ReverbParam* reverbParam = (nn::snd::ReverbParam*)r11;
            nn::snd::SoftwareReverb* p7 = new (heap, 4) nn::snd::SoftwareReverb();
            field<s32>(p2, 0x4) = (s32)p7;
            field<s32>(p2, 0x8) = (s32)reverbParam;
            (p7)->setParam(reverbParam);
            goto L11A;
        }
        break;
    case cAudioFxKind_SoftwareDelay:
        audioFxParam7 = (sead::AudioFxParam*)param->checkDerivedRuntimeTypeInfo(sead::DelayParamSoftware::getRuntimeTypeInfoStatic());
        if (audioFxParam7) audioFxParam7 = param;
        audioFxParam8 = audioFxParam7;
        if (audioFxParam8) r11 = (s32)((u8*)audioFxParam7 + 0x4);
        fx4 = mFx;
        if (!audioFxParam8) r11 = 0;
        if (fx4) return false;
        p8 = operator new(0xC, heap, 4);
        if (p8) {
            field<s32>(p8, 0x8) = r11;
            p2 = p8;
            field<s32>(p8, 0x0) = (s32)data_006F5A30;
            field<s32>(p8, 0x4) = 0;
            nn::snd::DelayParam* delayParam = (nn::snd::DelayParam*)r11;
            nn::snd::SoftwareDelay* p9 = new (heap, 4) nn::snd::SoftwareDelay();
            field<s32>(p2, 0x4) = (s32)p9;
            field<s32>(p2, 0x8) = (s32)delayParam;
            (p9)->setParam(delayParam);
            goto L11A;
        }
        break;
    case cAudioFxKind_DspReverb:
        audioFxParam9 = (sead::AudioFxParam*)param->checkDerivedRuntimeTypeInfo(sead::ReverbParamDsp::getRuntimeTypeInfoStatic());
        if (audioFxParam9) audioFxParam9 = param;
        audioFxParam10 = audioFxParam9;
        if (audioFxParam10) r8 = (s32)((u8*)audioFxParam9 + 0x4);
        fx5 = mFx;
        if (!audioFxParam10) r8 = 0;
        if (fx5) return false;
        p10 = operator new(0xC, heap, 4);
        if (p10) {
            field<s32>(p10, 0x8) = r8;
            p2 = p10;
            field<s32>(p10, 0x0) = (s32)data_006F5AF8;
            field<s32>(p10, 0x4) = 0;
            p11 = operator new(0x14, heap, 4);
            if (!p11) goto L117;
            new (p11) nn::snd::FxReverb();
            goto L14E;
        }
        break;
    case cAudioFxKind_DspDelay:
        audioFxParam11 = (sead::AudioFxParam*)param->checkDerivedRuntimeTypeInfo(sead::DelayParamDsp::getRuntimeTypeInfoStatic());
        if (audioFxParam11) audioFxParam11 = param;
        audioFxParam12 = audioFxParam11;
        if (audioFxParam12) r8 = (s32)((u8*)audioFxParam11 + 0x4);
        fx6 = mFx;
        if (!audioFxParam12) r8 = 0;
        if (fx6) return false;
        p12 = operator new(0xC, heap, 4);
        if (p12) {
            field<s32>(p12, 0x8) = r8;
            p2 = p12;
            field<s32>(p12, 0x0) = (s32)data_006F5AD0;
            field<s32>(p12, 0x4) = 0;
            p11 = operator new(0x14, heap, 4);
            if (!p11) goto L117;
            new (p11) nn::snd::FxDelay();
            goto L14E;
        }
        break;
    case 0: default:
        goto L11B;
    }
    p2 = NULL;
    goto L11A;
L14E:;
    field<s32>(p11, 0x10) = 0;
L117:;
    field<s32>(p2, 0x4) = (s32)p11;
    field<s32>(p2, 0x8) = r8;
    field<s32>(p11, 0x10) = r8;
L11A:;
    mFx = p2;
L11B:;
    mKind = kind;
    unk1C = (s32)param;
    return true;
}

void sead::PrimitiveRenderer::createInstance(sead::Heap* heap)
{
    void* p3;
    if (!sPrimitiveRenderer) {
        void* p = operator new[](0x54, heap, 4);
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)p + 0x10);
        if (iDisposer) new (iDisposer) sead::PrimitiveRendererDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sPrimitiveRendererDisposer = iDisposer;
        if (!p) {
            p3 = NULL;
        } else {
            new (p) sead::PrimitiveRenderer();
            nn::math::MTX34Copy((sead::Matrix34f*)((u8*)p + 0x24), &sIdentityMatrix);
            p3 = p;
        }
        sPrimitiveRenderer = (sead::PrimitiveRenderer*)p3;
    }
}

void sead::PrimitiveRenderer::prepare(sead::Heap* heap, const sead::SafeString& shaderPath)
{
    sead::PrimitiveRendererCtr* p = new (heap, 4) sead::PrimitiveRendererCtr();
    mRenderer = p;
    vcall<void>(p, 0x4, (s32)heap, (s32)&shaderPath);
}

TaskRoot::~TaskRoot()
{

}

void sead::Random::init(u32 x, u32 y, u32 z, u32 w)
{
    if ((s32)(x | y | z | w) != 0) {
        mX = x;
        mY = y;
        mZ = z;
        mW = w;
    } else {
        mX = 1;
        mY = 0x6C078967;
        mZ = 0x714ACB41;
        mW = 0x48077044;
    }
}

bool sead::TaskMgr::requestCreate(const sead::TaskCreateArg& arg)
{
    mCriticalSection.lock();
    sead::FaderTaskBase* fader = arg.mFader;
    if (!fader) {
        s32 isRequested = pushCreateRequest((sead::TaskCreateArg*)&arg, NULL);
        mCriticalSection.unlock();
        return isRequested;
    }
    s32 isRequestedByFader = fader->createTask((sead::TaskCreateArg*)&arg);
    mCriticalSection.unlock();
    return isRequestedByFader;
}

void sead::TaskBase::adjustHeapAll()
{
    sead::CriticalSection* criticalSection = &mTaskMgr->mCriticalSection;
    criticalSection->lock();
    s32 sRootHeapNum2 = sRootHeapNum;
    for (s32 i = 0; sRootHeapNum2 > i; i++) {
        sead::Heap* heap = (u32)sRootHeapNum2 > (u32)i ? mHeapArray.mHeaps[i] : mHeapArray.mHeaps[0];
        if (heap) {
            s32 v3 = (s32)((u8*)this + i);
            if (field<u8>(v3, 0x54) != 1) {
                field<u8>(v3, 0x54) = 1;
                heap->adjust();
            }
        }
        sRootHeapNum2 = sRootHeapNum;
    }
    criticalSection->unlock();
}

bool sead::TaskBase::requestChange(sead::TaskCreateArg* arg)
{
    s32 taskCreateArg[32];
    memcpy(((sead::TaskCreateArg*)taskCreateArg), arg, 128);
    field<s32>(((sead::TaskCreateArg*)taskCreateArg), 0x68) = (s32)this;
    return mTaskMgr->requestChange((*(sead::TaskCreateArg*)taskCreateArg));
}

sead::SystemMgrTaskArg::SystemMgrTaskArg(sead::TaskClassId* classId)
    : sead::TaskCreateArg(classId)
{
    s32 sRootHeapNum2 = sRootHeapNum;
    if (sRootHeapNum2 > 0) {
        s32 i = 0;
        do {
            sRootHeapNum2--;
            sead::HeapPolicy* heapPolicy = &mHeapPolicies[i];
            i++;
            heapPolicy->mIsAdjusted = true;
        } while (sRootHeapNum2 != 0);
    }
    s32 primaryHeapIndex = mPrimaryHeapIndex;
    s32 sRootHeapNum3 = sRootHeapNum;
    if ((u32)primaryHeapIndex < (u32)sRootHeapNum3) {
        if (sRootHeapNum3 > 0) {
            s32 j = 0;
            do {
                s32 v2 = primaryHeapIndex != j ? 1 : 0;
                sead::HeapPolicy* heapPolicy2 = &mHeapPolicies[j];
                sRootHeapNum3--;
                j++;
                heapPolicy2->mIsOmitted = v2;
            } while (sRootHeapNum3 != 0);
        }
        mPrimaryHeapIndex = primaryHeapIndex;
    }
    mTag = 0;
}

void initializeCrc32Table()
{
    for (s32 i = 0; (u32)i < 0x100; i++) {
        s32 crc = i;
        for (s32 j = 4; j != 0; j--) {
            s32 v2 = (crc & 1) != 0 ? (s32)((s32)0xEDB88320 ^ (u32)crc >> 1) : (s32)((u32)crc >> 1);
            crc = (v2 & 1) != 0 ? (s32)((s32)0xEDB88320 ^ (u32)v2 >> 1) : (s32)((u32)v2 >> 1);
        }
        sGeneratedCrc32Table[i] = crc;
    }
    sIsCrc32TableReady = true;
}

void SaveMgr::createInstance(sead::Heap* heap)
{
    if (!sSaveMgr) {
        void* p = operator new[](0x4DEC, heap, 4);
        void* p2 = p;
        if (!p2) {
            sSaveMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) SaveMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sSaveMgrDisposer = (sead::IDisposer*)p;
            new (p2) SaveMgr();
            p = p2;
        }
        sSaveMgr = (SaveMgr*)p;
    }
}

bool SaveMgr::update()
{
    sead::BitFlag32* bitFlag32;
    bool v = true;
    switch (mState - 2) {
    case 0:
        v = mThread->requestFormat();
        if (!v) return v;
        break;
    case 1:
        v = mThread->requestMount();
        if (!v) return v;
        break;
    case 2:
        v = mThread->requestLoad();
        if (!v) return v;
        break;
    case 4:
        mIsMounted = v;
        mNeedsLoad = false;
        mState = (SaveState)v;
        return v;
    case 5:
        v = mThread->requestSave();
        if (!v) return v;
        goto L30;
    case 6:
        v = mThread->requestSaveCommon();
        if (!v) return v;
        goto L30;
    case 8:
        bitFlag32 = &mSaveData.mFileFlags[mFileNum];
        bitFlag32->mBits &= ~7;
        mState = (SaveState)v;
        mKeepsLastFile = false;
        return v;
    case 3: case 7: default:
        return v;
    }
    mState = cSaveState_Loading;
    return v;
L30:;
    mState = cSaveState_Saving;
    return v;
}

bool SaveMgr::requestFormat()
{
    s32 thread = (s32)mThread;
    if (thread != 0) {
        if ((u32)mState > 1) {
            thread = 0;
        } else {
            if (mIsMounted) nn::fs::unmount(sSaveArchiveName);
            mState = cSaveState_Format;
            thread = 1;
        }
    }
    return thread;
}

SaveMgr::SaveMgr()
    : mThread(NULL), mFile(NULL), mWasCreated(false), mIsMounted(false), mNeedsLoad(false), mSavedLifeMax(0), mFileNum(0),
      mState(cSaveState_None), mKeepsLastFile(false), mLastSaveFrame(0)
{
    initializeCrc32Table();
    sead::TickTime now;
    s32 high;
    s32 low = svc<0x28, 0>(high);
    now.mTick = join(low, high);
    sGlobalRandom->init((u32)now.mTick, 0x67, (u32)(now.mTick >> 32), 0x11);
    mFile = &mSaveData.mFiles[mFileNum];
}

void SoundMgr::update_004E9A68()
{
    s32 newFlags;
    GameAudioPlayer* player = mPlayer;
    bool isPaused = player->mIsPaused;
    if (!mIsPaused) {
        if (!isPaused) {
            SndObjPool* sndObjPool = mSndObjPool;
            bool isPaused2 = sndObjPool->mIsPaused;
            if (!mAreSndObjsPaused) {
                if (isPaused2) {
                    sndObjPool->resumeAll(0x1E);
                    mSourceMgr->restorePauses();
                }
            } else if (!isPaused2) {
                sndObjPool->pauseAll(0);
            }
        } else {
            player->resumeAll(0x1E);
            if (mAreSndObjsPaused) {
                SndObjPool* sndObjPool2 = mSndObjPool;
                if (sndObjPool2->mIsPaused) sndObjPool2->pauseAll(0);
            }
            mSourceMgr->restorePauses();
            mBgmMgr->restorePauses();
            mFxMgr->resume();
        }
    } else if (!isPaused) {
        player->pauseAll(0);
        (((nw::snd::SoundArchivePlayer&)*mPlayer).getSoundPlayer(0x4000002))->pauseAllSound(false, 0);
        mFxMgr->suspend(0);
    }
    s32 flags = mScreenBasedFlags;
    if (flags << 0x1D >= 0 && mPlayerActor) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if ((flags & 1) == 0) {
            if (sPlayerMgr2->isPlayerScaled()) return;
            m3DMgr->startScreenBased();
            newFlags = mScreenBasedFlags | 1;
        } else {
            if (!sPlayerMgr2->isPlayerScaled()) return;
            m3DMgr->stopScreenBased();
            newFlags = mScreenBasedFlags & ~1;
        }
        mScreenBasedFlags = newFlags;
    }
}

void SoundMgr::initialize()
{
    if (!mIsInitialized) {
        mPlayer->createPlayerVolumes();
        mEnvSoundMgr->initialize();
        const char* p = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("GROUP_STATIC"))->cstr();
        s32 itemId = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(p);
        if (itemId != -1) mPlayer->mDataMgr->loadData(itemId, -1, 0, NULL);
        mHeapLevels[0] = mPlayer->mDataHeap->getCurrentLevel();
        mHeapLevels[1] = -1;
        mHeapLevels[2] = -1;
        mHeapLevels[3] = -1;
        mIsInitialized = true;
    }
}

void TaskRoot::calc()
{
    sSceneMgr->update();
    sSoundMgr->update_004E9A68();
}

void TaskRoot::enter()
{
    sSceneMgr->startFirstScene();
    sSoundMgr->initializePlayers();
}

// Sound first, then the scenes with their threads, the two archives that everything needs, and drawing.
// Makes the only task of its class.
template <class T>
static T* createSingletonTaskSync(sead::TaskMgr* taskMgr, const sead::TaskCreateArg& arg)
{
    sead::TaskCreateArg singletonArg(arg);
    void (T::*setInstance)() = &T::setInstance;
    singletonArg.mConstructCallback = *(s32*)&setInstance;
    return sead::DynamicCast<T>(taskMgr->createTaskSync(&singletonArg));
}

void TaskRoot::prepare()
{
    sead::TaskMgr* taskMgr = mTaskMgr;
    AppFramework* framework = sead::DynamicCast<AppFramework>(taskMgr->mFramework);
    sead::Heap* heap = sead::Heap::getCurrent();
    s32 systemTaskArg[3] = { 0, 0, 0 };
    framework->createSystemTasks(this, systemTaskArg);

    sead::TaskClassId classId;
    classId.mType = 2;
    classId.mFactory = (s32)&createTaskAudio;
    sead::SystemMgrTaskArg audioArg(&classId);
    audioArg.mParent = this;
    sSoundMgr->setUpTaskArg(&audioArg);
    createSingletonTaskSync<sead::AudioTask>(mTaskMgr, audioArg);
    sSoundMgr->initialize();

    SceneMgr::createInstance(NULL);
    sSceneMgr->initialize(this, taskMgr, framework);
    sGameResourceMgr->loadArchive(0, "RegionBoot.szs");
    sGameResourceMgr->loadArchive(1, "LanguageBoot.szs");

    classId.mType = 2;
    classId.mFactory = (s32)&createTaskRender;
    sead::TaskCreateArg renderArg(&classId);
    for (s32 i = 0; i < sRootHeapNum; i++) renderArg.mHeapPolicies[i].mIsAdjusted = true;
    renderArg.mHeapPolicies[0].mParent = mHeapArray.mHeaps[0];
    s32 heapIndex = safeIndex(1, sRootHeapNum);
    renderArg.mHeapPolicies[heapIndex].mParent = mHeapArray.mHeaps[heapIndex];
    createSingletonTaskSync<TaskRender>(mTaskMgr, renderArg);

    sead::PrimitiveRenderer::createInstance(NULL);
    sPrimitiveRenderer->prepare(heap, "World/Shader/primitive_renderer_ctr.bsm");
    adjustHeapAll();
    unk10C = 0;
}

void SoundMgr::setUpTaskArg(sead::TaskCreateArg* arg)
{
    s32 primaryHeapIndex = arg->mPrimaryHeapIndex;
    arg->mHeapPolicies[primaryHeapIndex].mSize = 0x600000;
    arg->mParameter = (s32)mSystemArg;
}

void SoundMgr::initialize3DActor(sead::Audio3DActorCtr* actor)
{
    actor->initialize(m3DMgr);
}
