#include "Sound/SequenceSoundPlayerUpdate.hpp"

#include "Library/Sound/SequenceSoundPlayer_44.hpp"
#include "Library/Sound/SequenceSoundPlayer_50.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/PlayerHeap.hpp"
#include "Sound/SequenceSoundLoader.hpp"
#include "Sound/SequenceSoundLoaderManager.hpp"
#include "Sound/SequenceSoundPlayer.hpp"
#include "Sound/SequenceTrack.hpp"
#include "Sound/SoundArchiveFileReader.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "Sound/TaskManager.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SequenceSoundPlayer::update()
{
    s32 fileSet[11];
    s32 sequenceReader[3];
    nw::snd::internal::driver::SequenceSoundLoaderManager* scratch;
    nw::snd::internal::driver::SequenceTrack* firstTrack;
    u8 startOffsetType;
    nw::snd::internal::driver::SequenceSoundLoader* loader;
    nw::snd::internal::driver::SequenceSoundLoader* finishedLoader;
    u8 prepareState = mPrepareState;
    if (prepareState == 1) {
        scratch = mLoaderManager;
        if (!scratch || (s32)scratch->mFreeList.mCount == 0) return;
        nw::ut::internal::LinkListNode* loaderLink = scratch->mFreeList.mNode.mNext;
        scratch->mFreeList.eraseNode(loaderLink);
        if ((s32)((u8*)loaderLink + -0x80) == 0) return;
        mLoader = (nw::snd::internal::driver::SequenceSoundLoader*)((u8*)loaderLink + -0x80);
        mPrepareState = 2;
        field<u8>(loaderLink, -0x6C) = 0;
        field<s32>(loaderLink, -0x30) = 0;
        field<s32>(loaderLink, -0x2C) = 0;
        field<s32>(loaderLink, -0x1C) = 0;
        field<u8>(loaderLink, -0xC) = 0;
        field<s32>(loaderLink, -0x28) = 0;
        field<s32>(loaderLink, -0x18) = 0;
        field<u8>(loaderLink, -0xB) = 0;
        field<s32>(loaderLink, -0x24) = 0;
        field<s32>(loaderLink, -0x14) = 0;
        field<u8>(loaderLink, -0xA) = 0;
        field<s32>(loaderLink, -0x20) = 0;
        field<s32>(loaderLink, -0x10) = 0;
        field<u8>(loaderLink, -0x9) = 0;
        field<u8>(loaderLink, -0x4) = 0;
        f32 soundDataManager = flt((s32)mLoadInfo.mSoundDataManager);
        f32 soundPlayer = flt((s32)mLoadInfo.mSoundPlayer);
        f32 itemId = flt(mLoadInfo.mSequenceFile.mItemId);
        f32 address = flt((s32)mLoadInfo.mSequenceFile.mAddress);
        f32 itemId2 = flt(mLoadInfo.mBankFiles[0].mItemId);
        f32 address2 = flt((s32)mLoadInfo.mBankFiles[0].mAddress);
        f32 itemId3 = flt(mLoadInfo.mBankFiles[1].mItemId);
        field<f32>(loaderLink, -0x64) = flt((s32)mLoadInfo.mSoundArchive);
        field<f32>(loaderLink, -0x60) = soundDataManager;
        field<f32>(loaderLink, -0x5C) = soundPlayer;
        field<f32>(loaderLink, -0x58) = itemId;
        field<f32>(loaderLink, -0x54) = address;
        field<f32>(loaderLink, -0x50) = itemId2;
        field<f32>(loaderLink, -0x4C) = address2;
        field<f32>(loaderLink, -0x48) = itemId3;
        void* address3 = mLoadInfo.mBankFiles[1].mAddress;
        u32 itemId4 = mLoadInfo.mBankFiles[2].mItemId;
        void* address5 = mLoadInfo.mBankFiles[2].mAddress;
        u32 itemId5 = mLoadInfo.mBankFiles[3].mItemId;
        void* address4 = mLoadInfo.mBankFiles[3].mAddress;
        field<s32>(loaderLink, -0x8) = 0;
        field<s32>(loaderLink, -0x44) = (s32)address3;
        field<s32>(loaderLink, -0x40) = itemId4;
        field<s32>(loaderLink, -0x3C) = (s32)address5;
        field<s32>(loaderLink, -0x38) = itemId5;
        field<s32>(loaderLink, -0x34) = (s32)address4;
    } else if (prepareState != 2) {
        scratch = (nw::snd::internal::driver::SequenceSoundLoaderManager*)mIsActive;
        if (!scratch) return;
        goto LD;
    }
    loader = mLoader;
    if (!loader->mPlayerHeap) {
        scratch = (nw::snd::internal::driver::SequenceSoundLoaderManager*)loader->mSoundPlayer->allocPlayerHeap();
        loader->mPlayerHeap = (nw::snd::internal::PlayerHeap*)scratch;
        if (!scratch) return;
        ((nw::snd::internal::PlayerHeap*)scratch)->clear();
    }
    scratch = (nw::snd::internal::driver::SequenceSoundLoaderManager*)loader->mState;
    if (!scratch) {
        nw::snd::internal::TaskManager::getInstance()->appendTask(loader, 1);
        return;
    }
    if ((u32)(s32)scratch != (u32)3 && (u32)(s32)scratch != (u32)4) return;
    finishedLoader = mLoader;
    if (!finishedLoader->mIsSucceeded) {
        mIsFinished = true;
        finishPlayer();
        return;
    }
    field<u8>(fileSet, 0x24) = 0;
    field<u8>(fileSet, 0x25) = 0;
    field<s32>(fileSet, 0x0) = 0;
    field<u8>(fileSet, 0x26) = 0;
    field<s32>(fileSet, 0x28) = 0;
    field<s32>(fileSet, 0x4) = 0;
    field<s32>(fileSet, 0x8) = 0;
    field<s32>(fileSet, 0xC) = 0;
    field<s32>(fileSet, 0x10) = 0;
    field<s32>(fileSet, 0x14) = 0;
    field<s32>(fileSet, 0x18) = 0;
    field<s32>(fileSet, 0x1C) = 0;
    field<s32>(fileSet, 0x20) = 0;
    field<u8>(fileSet, 0x27) = 0;
    field<s32>(fileSet, 0x0) = (s32)finishedLoader->mLoadedSequenceFile;
    field<s32>(fileSet, 0x28) = mStartInfo.mSequenceOffset;
    field<s32>(fileSet, 0x4) = (s32)finishedLoader->mLoadedBankFiles[0];
    field<s32>(fileSet, 0x14) = (s32)finishedLoader->mLoadedWaveArchiveFiles[0];
    field<u8>(fileSet, 0x24) = finishedLoader->mIsLoadIndividual[0];
    field<s32>(fileSet, 0x8) = (s32)finishedLoader->mLoadedBankFiles[1];
    field<s32>(fileSet, 0x18) = (s32)finishedLoader->mLoadedWaveArchiveFiles[1];
    field<u8>(fileSet, 0x25) = finishedLoader->mIsLoadIndividual[1];
    field<s32>(fileSet, 0xC) = (s32)finishedLoader->mLoadedBankFiles[2];
    field<s32>(fileSet, 0x1C) = (s32)finishedLoader->mLoadedWaveArchiveFiles[2];
    field<u8>(fileSet, 0x26) = finishedLoader->mIsLoadIndividual[2];
    field<s32>(fileSet, 0x10) = (s32)finishedLoader->mLoadedBankFiles[3];
    field<s32>(fileSet, 0x20) = (s32)finishedLoader->mLoadedWaveArchiveFiles[3];
    field<u8>(fileSet, 0x27) = finishedLoader->mIsLoadIndividual[3];
    if (mIsActive) finishPlayer();
    firstTrack = mTracks[0];
    if (!firstTrack) {
        finalize();
    } else {
        new (sequenceReader) nw::snd::internal::SequenceSoundFileReader((void*)field<s32>(fileSet, 0x0));
        firstTrack->setSequenceData((void*)field<s32>(sequenceReader, 0x4), field<s32>(fileSet, 0x28));
        firstTrack->open();
        for (s32 i = 0; (u32)i < 4; i++) {
            s32 bankSlot = (s32)fileSet + (i << 2);
            mBankReaders[i].initialize((void*)field<s32>(bankSlot, 0x4));
            mWaveArchiveReaders[i].initialize((void*)field<s32>(bankSlot, 0x14), field<s8>(fileSet, i + 0x24));
        }
        mPrepareState = 3;
        mIsActive = true;
        nw::snd::internal::driver::DisposeCallbackManager::getInstance()->registerDisposeCallback((nw::snd::internal::driver::DisposeCallback*)&((nw::snd::internal::driver::SequenceSoundPlayer_44&)*this));
        mIsCallbackRegistered = true;
    }
    startOffsetType = mStartInfo.mStartOffsetType;
    scratch = (nw::snd::internal::driver::SequenceSoundLoaderManager*)mStartInfo.mStartOffset;
    if (!mIsActive) return;
    if (startOffsetType == 0) {
        mSkipTickCounter = (s32)((u8*)scratch + mSkipTickCounter);
    } else if (startOffsetType == 1) {
        mSkipTimeCounter += (f32)(s32)scratch;
    }
LD:;
    scratch = (nw::snd::internal::driver::SequenceSoundLoaderManager*)mIsStarted;
    if (scratch) {
        if (mSkipTickCounter == 0 && !(mSkipTimeCounter > 0.0f)) {
            scratch = (nw::snd::internal::driver::SequenceSoundLoaderManager*)mIsPaused;
            if (!scratch) updateTick();
        } else {
            skipTick();
        }
        for (s32 j = 0; j < 16; j++) {
            if (j <= 0xF) {
                scratch = (nw::snd::internal::driver::SequenceSoundLoaderManager*)mTracks[j];
                if (scratch) ((nw::snd::internal::driver::SequenceTrack*)scratch)->updateChannelParam();
            }
        }
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::prepare(nw::snd::internal::driver::SequenceSoundFileSet* fileSet)
{
    s32 sequenceReader[3];
    if (mIsActive) finishPlayer();
    nw::snd::internal::driver::SequenceTrack* firstTrack = mTracks[0];
    if (!firstTrack) {
        finalize();
        return;
    }
    new (sequenceReader) nw::snd::internal::SequenceSoundFileReader(fileSet->mSequenceFile);
    firstTrack->setSequenceData((void*)field<s32>(sequenceReader, 0x4), fileSet->mSequenceOffset);
    firstTrack->open();
    for (s32 i = 0; (u32)i < 4; i++) {
        s32 fileSlot = (s32)((u8*)fileSet + i * 4);
        mBankReaders[i].initialize((void*)field<s32>(fileSlot, 0x4));
        mWaveArchiveReaders[i].initialize((void*)field<s32>(fileSlot, 0x14), fileSet->mIsLoadIndividual[i]);
    }
    mPrepareState = 3;
    mIsActive = true;
    nw::snd::internal::driver::DisposeCallbackManager::getInstance()->registerDisposeCallback((nw::snd::internal::driver::DisposeCallback*)&((nw::snd::internal::driver::SequenceSoundPlayer_44&)*this));
    nw::snd::internal::driver::SoundThread::getInstance()->registerUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::SequenceSoundPlayer_50&)*this));
    mIsCallbackRegistered = true;
}
