#include "Sound/SoundMgrParts.hpp"

#include "Field/Course.hpp"
#include "Library/CameraActivate.hpp"
#include "Raw.hpp"
#include "Sound/AudioFxObjectCtr.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/DelayParamDsp.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/EnvSoundState.hpp"
#include "Sound/Fader.hpp"
#include "Sound/FaderCallback.hpp"
#include "Sound/ReverbParamDsp.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "Sound/StageSoundKind.hpp"
#include "Sound/VolumeNode.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006A3880[];
extern s32 data_006A3888;
extern s32 data_006A388C;

ResourceLevel::ResourceLevel()
{
    mHeap = NULL;
    mSubHeap = NULL;
    mArchiveHeap = NULL;
    mResources.mPtrNum = 0;
    mResources.mPtrNumMax = 0;
    mResources.mPtrs = NULL;
    mResources.setBuffer(0xC4, (void*)mResourceBuffer);
}

EnvSoundMgr::EnvSoundMgr()
    : mKind(cStageSoundKind_None),
      mPrevKind(cStageSoundKind_None),
      mRoomKind(-1),
      mPrevRoomKind(-1),
      mFloor(-1),
      mPrevFloor(-1),
      mIsForestSoundPlaying(0),
      mFxHeap(NULL),
      mReverb(new sead::AudioFxObjectCtr),
      mReverbParam(new sead::ReverbParamDsp),
      mDelay(new sead::AudioFxObjectCtr),
      mDelayParam(new sead::DelayParamDsp),
      mIsInitialized(false),
      mIsOutdoors(false),
      mIsOutdoorsChanged(false),
      mIsFrontBypassed(true)
{
    mLocation.mCourse = cCourse_FieldLight;
    mLocation.mStage = 0;
    mLocation.mEntrance = 0;
    mLocation.mHasEntrance = false;
    mPrevLocation.mCourse = cCourse_FieldLight;
    mPrevLocation.mStage = 0;
    mPrevLocation.mEntrance = 0;
    mPrevLocation.mHasEntrance = false;

    mStateMachine.initialize(this, 19);
    mStateMachine.registerState(cEnvSoundState_Exit, "cState_Exit", NULL, &EnvSoundMgr::executeExit, NULL);
    mStateMachine.registerState(cEnvSoundState_Normal, "cState_Normal", NULL, &EnvSoundMgr::executeNormal, NULL);
    mStateMachine.registerState(cEnvSoundState_Demo, "cState_Demo", NULL, &EnvSoundMgr::executeDemo, NULL);
    mStateMachine.registerState(cEnvSoundState_DungeonEast, "cState_DungeonEast", NULL, &EnvSoundMgr::executeDungeonEast, NULL);
    mStateMachine.registerState(cEnvSoundState_DungeonWind, "cState_DungeonWind", NULL, &EnvSoundMgr::executeDungeonWind, NULL);
    mStateMachine.registerState(cEnvSoundState_DungeonHera, "cState_DungeonHera", NULL, &EnvSoundMgr::executeDungeonHera, NULL);
    mStateMachine.registerState(cEnvSoundState_DungeonCastle, "cState_DungeonCastle", NULL, &EnvSoundMgr::executeDungeonCastle, NULL);
    mStateMachine.registerState(cEnvSoundState_CastleHyrule, "cState_CastleHyrule", NULL, &EnvSoundMgr::executeCastleHyrule, NULL);
    mStateMachine.registerState(cEnvSoundState_WalkwayHyrule, "cState_WalkwayHyrule", NULL, &EnvSoundMgr::executeWalkwayHyrule, NULL);
    mStateMachine.registerState(cEnvSoundState_WalkwayLowrule, "cState_WalkwayLowrule", NULL, &EnvSoundMgr::executeWalkwayLowrule, NULL);
    mStateMachine.registerState(cEnvSoundState_ForestSword, "cState_ForestSword", NULL, &EnvSoundMgr::executeForestSword, NULL);
    mStateMachine.registerState(cEnvSoundState_ForestSwordEpilogue, "cState_ForestSwordEpilogue", &EnvSoundMgr::enterForestSwordEpilogue, &EnvSoundMgr::executeForestSwordEpilogue, &EnvSoundMgr::exitForestSwordEpilogue);
    mStateMachine.registerState(cEnvSoundState_HolyPlace, "cState_HolyPlace", NULL, &EnvSoundMgr::executeHolyPlace, NULL);
    mStateMachine.registerState(cEnvSoundState_ZoraSpring, "cState_ZoraSpring", NULL, &EnvSoundMgr::executeZoraSpring, NULL);
    mStateMachine.registerState(cEnvSoundState_WaterFallPre, "cState_WaterFallPre", NULL, &EnvSoundMgr::executeWaterFallPre, NULL);
    mStateMachine.registerState(cEnvSoundState_WaterFall, "cState_WaterFall", NULL, &EnvSoundMgr::executeWaterFall, NULL);
    mStateMachine.registerState(cEnvSoundState_Mountain, "cState_Mountain", NULL, &EnvSoundMgr::executeMountain, NULL);
    mStateMachine.registerState(cEnvSoundState_Volcano, "cState_Volcano", NULL, &EnvSoundMgr::executeVolcano, NULL);
    mStateMachine.registerState(cEnvSoundState_UnderBridge, "cState_UnderBridge", NULL, &EnvSoundMgr::executeUnderBridge, NULL);
    mStateMachine.change(cEnvSoundState_Exit);

    mKeptCourses[0].mBits = 0;
    mKeptCourses[1].mBits = 0;
    mKeptCourses[2].mBits = 0;
}

SEPlayer::SEPlayer()
{
    mSounds.mStartEnd.mNext = &mSounds.mStartEnd;
    mSounds.mCount = 0;
    mSounds.mStartEnd.mPrev = &mSounds.mStartEnd;
    mHeartTimer = 0;
    unk6C = 0;
    mHeartCount = 0;
    unk74 = 0;
    mHeldSoundId = -1;
    mTimerSoundId = -1;
    mTimerFrames = 0xFFFFFF;
    mIsEnabled = true;
    unk85 = 1;
    mIsTalkEnabled = true;
    mSoundsOffset = 0;
}

// Pointers to objects, and the memory that these come from.
template <class T>
struct ObjectArray : public sead::PtrArray<T> {
    void* mFreePlaces; // C  each says where the next one is
    void* mMemory;     // 10

    void clear()
    {
        this->mPtrNum = 0;
        this->mPtrNumMax = 0;
        this->mPtrs = NULL;
        mFreePlaces = NULL;
        mMemory = NULL;
    }

    void allocBuffer(s32 max)
    {
        T* memory = (T*)operator new[](max * (sizeof(T) + sizeof(T*)), NULL, 4);
        if (memory == NULL) return;
        mFreePlaces = memory;
        for (s32 i = 0; i < max - 1; ++i) *(void**)&memory[i] = &memory[i + 1];
        *(void**)&memory[max - 1] = NULL;
        mMemory = memory;
        this->setBuffer(max, &memory[max]);
    }

    // Whether there is room for so many at the front; those that are there move back.
    bool makeRoom(s32 num)
    {
        if (!sead::isRoomInPtrArray(this, 0, num)) return false;
        if (this->mPtrNum > 0) memmove(&this->mPtrs[num], this->mPtrs, this->mPtrNum * sizeof(T*));
        return true;
    }

    void* takePlace()
    {
        void* place = mFreePlaces;
        if (place != NULL) mFreePlaces = *(void**)place;
        return place;
    }
};

BgmMgr::BgmMgr()
    : mSoundPlayer(NULL),
      unkC0(0),
      mFlags(0),
      mVolume(0, 1.0f),
      mLastBardSong(-1),
      mBardSong(-1),
      mBardFanfareL(-1),
      mBardFanfareD(-1),
      mBardSongIndex(0),
      mBardSongCount(0),
      mPlayedBardSongs(0),
      mCanStart(true),
      mIsPlayerDownEnding(false),
      mHasPlayedBardSong(false),
      mBattleRoomEndTimer(0)
{
    ObjectArray<Bgm>& bgms = (ObjectArray<Bgm>&)mBgms;
    ObjectArray<Fader>& faders = (ObjectArray<Fader>&)mVolumeFaders;
    ObjectArray<VolumeNode>& nodes = (ObjectArray<VolumeNode>&)mVolumeNodes;
    bgms.clear();
    nodes.clear();
    faders.clear();

    bgms.allocBuffer(8);
    if (bgms.makeRoom(8)) {
        for (s32 i = 0; i < 8; ++i) bgms.mPtrs[i] = new (bgms.takePlace()) Bgm(this);
        bgms.mPtrNum += 8;
    }
    mPlaying.mOffset = 0;
    mPreparing.mOffset = 0;
    mPrepared.mOffset = 0;
    mStopping.mOffset = 0;
    mFree.mOffset = 0;
    for (Bgm** bgm = mBgms.ptrs(); bgm != &mBgms.ptrs()[mBgms.mPtrNum]; ++bgm) {
        (*bgm)->reset();
        mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)*bgm + mFree.mOffset));
        mFree.mCount++;
    }

    faders.allocBuffer(4);
    if (faders.makeRoom(4)) {
        for (s32 i = 0; i < 4; ++i) faders.mPtrs[i] = new (faders.takePlace()) Fader(1.0f);
        faders.mPtrNum += 4;
    }

    nodes.allocBuffer(3);
    if (nodes.makeRoom(3)) {
        for (s32 i = 0; i < 3; ++i) nodes.mPtrs[i] = new (nodes.takePlace()) VolumeNode(2, 1.0f);
        nodes.mPtrNum += 3;
    }
    for (VolumeNode** node = mVolumeNodes.ptrs(); node != &mVolumeNodes.ptrs()[mVolumeNodes.mPtrNum]; ++node) mVolume.addChild(*node);

    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(0, "cState_Normal", NULL, &BgmMgr::executeNormal, NULL);
    mStateMachine.registerState(1, "cState_PlayerDown", NULL, &BgmMgr::executePlayerDown, NULL);
    mStateMachine.registerState(2, "cState_PlayerDownResurge", NULL, &BgmMgr::executePlayerDownResurge, NULL);
    mStateMachine.change(0);

    static void (BgmMgr::*const cEventFunctions[])() = {
        &BgmMgr::startKinStaAbsorb,
        &BgmMgr::startMediumGanon2ndNextStep,
        &BgmMgr::changeMediumGanon2ndEventTrack,
        &BgmMgr::startMediumGanon2ndEventNextStep,
    };
    for (s32 i = 0; i < 4; ++i) {
        mEventDelegates[i].mObject = this;
        (void (BgmMgr::*&)())mEventDelegates[i].mFunction = cEventFunctions[i];
    }
}

SoundSourceMgr::SoundSourceMgr()
    : mFilterFader(1.0f), mFxSendFader(1.0f)
{
    mSources.mPtrNum = 0;
    mSources.mPtrNumMax = 0;
    mSources.ptrs() = NULL;
    field<s32>(this, 0xC) = 0;
    field<s32>(this, 0x10) = 0;
    mFree.mStartEnd.mNext = &mFree.mStartEnd;
    mFree.mCount = 0;
    mFree.mStartEnd.mPrev = &mFree.mStartEnd;
    mFree.mOffset = -1;
    mUsed.mStartEnd.mNext = &mUsed.mStartEnd;
    mUsed.mCount = 0;
    mUsed.mStartEnd.mPrev = &mUsed.mStartEnd;
    mUsed.mOffset = -1;
    mMainSendSetter.mMgr = this;
    copy<2>((void*)mMainSendDelegate.mFunction, (void*)data_006A3880);
    mMainSendDelegate.mOwner = &mMainSendSetter;
    mFxSendSetter.mMgr = this;
    s32 v = data_006A3888;
    mFxSendDelegate.mFunction[1] = data_006A388C;
    mFxSendDelegate.mOwner = &mFxSendSetter;
    mFxSendDelegate.mFunction[0] = v;
    mFilter = 0.0f;
    (f32&)unk90 = 0.0f;
    void* buffer = operator new[](0x1F80, NULL, 4);
    if (buffer) {
        s32 offset = 0;
        s32 i = 0x5F;
        field<s32>(this, 0xC) = (s32)buffer;
        do {
            i--;
            field<s32>(buffer, offset * 4) = (s32)((u8*)buffer + offset * 4 + 0x50);
            offset += 0x14;
        } while (i != 0);
        field<s32>(buffer, 0x1DB0) = 0;
        field<s32>(this, 0x10) = (s32)buffer;
        ((sead::PtrArrayImpl*)this)->setBuffer(0x60, (u8*)buffer + 0x1E00);
    }
    if (sead::isRoomInPtrArray((sead::PtrArrayImpl*)this, 0, 0x60)) {
        s32 ptrNum = mSources.mPtrNum;
        if (ptrNum > 0) {
            SoundSource** p2 = mSources.ptrs();
            memmove(&p2[96], p2, ptrNum << 2);
        }
        s32 j = 0;
        do {
            SoundSource* soundSource = (SoundSource*)field<s32>(this, 0xC);
            if (soundSource) {
                field<s32>(this, 0xC) = field<s32>(soundSource, 0x0);
                new (soundSource) SoundSource();
            }
            s32 v7 = j;
            j++;
            mSources.ptrs()[v7] = soundSource;
        } while (j < 0x60);
        mSources.mPtrNum += 0x60;
    }
    mFree.mOffset = 0x18;
    mUsed.mOffset = 0x18;
    SoundSource** p3 = mSources.ptrs();
    SoundSource** end = &p3[mSources.mPtrNum];
    while (p3 != end) {
        mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)*p3 + mFree.mOffset));
        p3 = &p3[1];
        mFree.mCount++;
    }
    mFxSendFader.mCallback = (FaderCallback*)&mFxSendDelegate;
}

SoundStartQueue::SoundStartQueue()
{
    mSounds.mStartEnd.mNext = &mSounds.mStartEnd;
    mSounds.mCount = 0;
    mSoundsOffset = 0x18;
    mSounds.mStartEnd.mPrev = &mSounds.mStartEnd;
}

SndObjPool::SndObjPool()
{
    mObjects.mPtrNum = 0;
    mObjects.mPtrNumMax = 0;
    mObjects.ptrs() = NULL;
    field<s32>(this, 0xC) = 0;
    field<s32>(this, 0x10) = 0;
    mFree.mStartEnd.mNext = &mFree.mStartEnd;
    mFree.mCount = 0;
    mFree.mStartEnd.mPrev = &mFree.mStartEnd;
    mFree.mOffset = -1;
    mUsed.mStartEnd.mNext = &mUsed.mStartEnd;
    mUsed.mCount = 0;
    mUsed.mStartEnd.mPrev = &mUsed.mStartEnd;
    mUsed.mOffset = -1;
    mIsPaused = false;
    void* buffer = operator new[](0x9E00, NULL, 4);
    if (buffer) {
        s32 offset = 0;
        s32 i = 0x7F;
        field<s32>(this, 0xC) = (s32)buffer;
        do {
            i--;
            field<s32>(buffer, offset * 4) = (s32)((u8*)buffer + offset * 4 + 0x138);
            offset += 0x4E;
        } while (i != 0);
        field<s32>(buffer, 0x9AC8) = 0;
        field<s32>(this, 0x10) = (s32)buffer;
        ((sead::PtrArrayImpl*)this)->setBuffer(128, (u8*)buffer + 0x9C00);
    }
    if (sead::isRoomInPtrArray((sead::PtrArrayImpl*)this, 0, 128)) {
        s32 ptrNum = mObjects.mPtrNum;
        if (ptrNum > 0) {
            SndObj** p2 = mObjects.ptrs();
            memmove(&p2[128], p2, ptrNum << 2);
        }
        s32 j = 0;
        do {
            SndObj* sndObj = (SndObj*)field<s32>(this, 0xC);
            if (sndObj) {
                field<s32>(this, 0xC) = (s32)sndObj->mListNode.mPrev;
                new (sndObj) SndObj();
            }
            s32 v6 = j;
            j++;
            mObjects.ptrs()[v6] = sndObj;
        } while (j < 128);
        mObjects.mPtrNum += 128;
    }
    mFree.mOffset = 8;
    mUsed.mOffset = 8;
    SndObj** p3 = mObjects.ptrs();
    SndObj** end = &p3[mObjects.mPtrNum];
    while (p3 != end) {
        mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)*p3 + mFree.mOffset));
        p3 = &p3[1];
        mFree.mCount++;
    }
}
