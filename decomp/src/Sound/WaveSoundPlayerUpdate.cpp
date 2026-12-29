#include "Sound/WaveSoundPlayerUpdate.hpp"

#include "Library/Sound/WaveSoundPlayer_44.hpp"
#include "Library/Sound/WaveSoundPlayer_50.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/PlayerHeap.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundDataManager.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "Sound/TaskManager.hpp"
#include "Sound/TaskState.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "Sound/WaveSoundLoader.hpp"
#include "Sound/WaveSoundLoaderManager.hpp"
#include "Sound/WaveSoundPlayer.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::WaveSoundPlayer::update()
{
    nw::snd::internal::driver::WaveSoundLoader* loader;
    TaskState state;
    bool isSucceeded;
    void** loadedFiles;
    f32 waveSoundFile;
    f32 waveFile;
    u8 prepareState = mPrepareState;
    if (prepareState == 1) {
        nw::snd::internal::driver::WaveSoundLoaderManager* loaderManager = mLoaderManager;
        if (!loaderManager || (s32)loaderManager->mFreeList.mCount == 0) return;
        nw::ut::internal::LinkListNode* loaderLink = loaderManager->mFreeList.mNode.mNext;
        loaderManager->mFreeList.eraseNode(loaderLink);
        if ((s32)((u8*)loaderLink + -0x44) == 0) return;
        mLoader = (nw::snd::internal::driver::WaveSoundLoader*)((u8*)loaderLink + -0x44);
        mPrepareState = 2;
        field<u8>(loaderLink, -0x30) = 0;
        field<s32>(loaderLink, -0xC) = 0;
        field<s32>(loaderLink, -0x10) = 0;
        field<u8>(loaderLink, -0x4) = 0;
        nw::snd::SoundArchive* soundArchive = mLoadInfo.mSoundArchive;
        nw::snd::SoundDataManager* soundDataManager = mLoadInfo.mSoundDataManager;
        nw::snd::SoundPlayer* soundPlayer = mLoadInfo.mSoundPlayer;
        u32 itemId = mLoadInfo.mWaveSoundFile.mItemId;
        void* address = mLoadInfo.mWaveSoundFile.mAddress;
        s32 index = mLoadInfo.mIndex;
        field<s32>(loaderLink, -0x8) = 0;
        field<s32>(loaderLink, -0x28) = (s32)soundArchive;
        field<s32>(loaderLink, -0x24) = (s32)soundDataManager;
        field<s32>(loaderLink, -0x20) = (s32)soundPlayer;
        field<s32>(loaderLink, -0x1C) = itemId;
        field<s32>(loaderLink, -0x18) = (s32)address;
        field<s32>(loaderLink, -0x14) = index;
    } else if (prepareState != 2) {
        goto L57;
    }
    loader = mLoader;
    if (!loader->mPlayerHeap) {
        nw::snd::internal::PlayerHeap* playerHeap = loader->mSoundPlayer->allocPlayerHeap();
        loader->mPlayerHeap = playerHeap;
        if (!playerHeap) return;
        playerHeap->clear();
    }
    state = loader->mState;
    if (state == cTaskState_Free) {
        nw::snd::internal::TaskManager::getInstance()->appendTask(loader, 1);
        return;
    }
    if (state != cTaskState_Done && state != cTaskState_Canceled) return;
    isSucceeded = mLoader->mIsSucceeded;
    if (!isSucceeded) {
        bool isCallbackRegistered = mIsCallbackRegistered;
        mIsFinished = true;
        if (isCallbackRegistered) {
            nw::snd::internal::driver::SoundThread::getInstance()->unregisterUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::WaveSoundPlayer_50&)*this));
            mIsCallbackRegistered = false;
        }
        if (!mIsStarted) return;
        goto L9C;
    }
    loadedFiles = &mLoader->mLoadedWaveSoundFile;
    waveSoundFile = flt((s32)*loadedFiles);
    waveFile = flt((s32)loadedFiles[1]);
    if (mIsActive) {
        bool isCallbackRegistered2 = mIsCallbackRegistered;
        mIsFinished = true;
        if (isCallbackRegistered2) {
            nw::snd::internal::driver::SoundThread::getInstance()->unregisterUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::WaveSoundPlayer_50&)*this));
            mIsCallbackRegistered = false;
        }
        if (mIsStarted) mIsStarted = false;
    }
    mPrepareState = 3;
    mWaveType = isSucceeded & ~0xFF | 0;
    mIsActive = true;
    (f32&)mWaveSoundFile = waveSoundFile;
    (f32&)mWaveFile = waveFile;
    nw::snd::internal::driver::DisposeCallbackManager::getInstance()->registerDisposeCallback((nw::snd::internal::driver::DisposeCallback*)&((nw::snd::internal::driver::WaveSoundPlayer_44&)*this));
L57:;
    if (!mIsActive || !mIsStarted) return;
    if (!mIsPaused) {
        if (!mIsChannelStarted) {
            if (!startChannel()) {
                bool isCallbackRegistered3 = mIsCallbackRegistered;
                mIsFinished = true;
                if (isCallbackRegistered3) {
                    nw::snd::internal::driver::SoundThread::getInstance()->unregisterUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::WaveSoundPlayer_50&)*this));
                    mIsCallbackRegistered = false;
                }
                if (!mIsStarted) return;
                goto L9C;
            }
        } else if (!mChannel) {
            bool isCallbackRegistered4 = mIsCallbackRegistered;
            mIsFinished = true;
            if (!isCallbackRegistered4) goto L9C;
            nw::snd::internal::driver::SoundThread::getInstance()->unregisterUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::WaveSoundPlayer_50&)*this));
            mIsCallbackRegistered = false;
            if (!mIsStarted) return;
            goto L9C;
        }
    }
    updateChannel();
    return;
L9C:;
    mIsStarted = false;
}

void nw::snd::internal::driver::WaveSoundPlayer::prepare(nw::snd::internal::driver::WaveSoundStartInfo* startInfo, nw::snd::internal::driver::WaveSoundFileSet* fileSet)
{
    if (mIsActive) {
        bool isCallbackRegistered = mIsCallbackRegistered;
        mIsFinished = true;
        if (isCallbackRegistered) {
            nw::snd::internal::driver::SoundThread::getInstance()->unregisterUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::WaveSoundPlayer_50&)*this));
            mIsCallbackRegistered = false;
        }
        if (mIsStarted) mIsStarted = false;
    }
    mStartInfo.mIndex = startInfo->mIndex;
    mStartInfo.mStartOffsetType = startInfo->mStartOffsetType;
    mStartInfo.mStartOffset = startInfo->mStartOffset;
    mWaveSoundFile = fileSet->mWaveSoundFile;
    mWaveFile = fileSet->mWaveFile;
    mWaveType = (u8)fileSet->mWaveType;
    mPrepareState = 3;
    mIsActive = true;
    nw::snd::internal::driver::DisposeCallbackManager::getInstance()->registerDisposeCallback((nw::snd::internal::driver::DisposeCallback*)&((nw::snd::internal::driver::WaveSoundPlayer_44&)*this));
    nw::snd::internal::driver::SoundThread::getInstance()->registerUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::WaveSoundPlayer_50&)*this));
    mIsCallbackRegistered = true;
}
