#include "Sound/AudioPlayerParts.hpp"

#include "Heap/DeleteArray.hpp"
#include "Heap/Heap.hpp"
#include "Library/Applet.hpp"
#include "Library/AudioDataHeap.hpp"
#include "Library/DeviceMemory.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/AudioArchive.hpp"
#include "Sound/AudioPlayer.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/BasicSoundPlayer.hpp"
#include "Sound/DriverCommandId.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MmlSequenceTrackAllocator.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundActor.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundArchiveSoundInfo.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundTask.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "Sound/StreamBufferPool.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006F5720[];

sead::AudioPlayer::AudioPlayer()
{
    unk11C = (s32)data_006F5720;
    mSetupBuffer = NULL;
    mRequiredBufferSize = 0;
    mStreamBuffer = NULL;
    mStreamBufferSize = 0;
    mRequiredStreamBufferSize = 0;
    unk134 = 0;
    mStreamCacheBuffer = NULL;
    mStreamCacheSize = 0;
    mDataMgr = NULL;
    mDataHeap = NULL;
    mIsPaused = false;
    mUsesLock = false;
    mDataMgr = new sead::AudioDataMgr();
}

void nw::snd::SoundPlayer::update()
{
    nw::ut::internal::LinkListNode* next = mBusyHeapList.mNode.mNext;
    while (next != &mBusyHeapList.mNode) {
        nw::ut::internal::LinkListNode* linkListNode = next;
        nw::ut::internal::LinkListNode* linkListNode2 = next;
        next = next->mNext;
        if (field<u8>(linkListNode, -0x4) == 2) {
            mBusyHeapList.erase(linkListNode);
            mFreeHeapList.insert(&mFreeHeapList.mNode, linkListNode2);
        }
    }
    nw::ut::internal::LinkListNode* next2 = mSoundList.mNode.mNext;
    while (next2 != &mSoundList.mNode) {
        nw::ut::internal::LinkListNode* linkListNode3 = next2;
        next2 = next2->mNext;
        ((nw::snd::internal::BasicSound*)((u8*)linkListNode3 + -0xFC))->update();
    }
    sortPriorityList(false);
}

bool nw::snd::SoundArchivePlayer::initialize(S_00409DE4* param)
{
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo2;
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo;
    s32 v9;
    s32 v10;
    nw::snd::SoundArchive* soundArchive = param->unk0;
    s32 v = param->unk14;
    sead::IDisposer* iDisposer = param->unk10;
    f32 x = param->unk4;
    sead::IDisposer* iDisposer2 = param->unk8;
    s32 v2 = param->unkC;
    f32 x2 = param->unk20;
    if (nw::snd::isSoundSystemInitialized()) {
        if (v != 0) {
            void* p = nn::os::getDeviceMemoryAddress();
            s32 v3 = (s32)((u8*)p + nn::os::getDeviceMemorySize());
            if ((u32)p > (u32)iDisposer || (u32)(s32)((u8*)iDisposer + v) > (u32)v3) goto L2E;
        }
        (f32&)soundArchivePlayerInfo2.mSequenceSoundCount = x2;
        if (setupMram(soundArchive, iDisposer2, v2, soundArchivePlayerInfo2.mSequenceSoundCount)) {
            s32 streamChannelCount = 0;
            if (soundArchive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo)) streamChannelCount = soundArchivePlayerInfo.mStreamChannelCount;
            if ((u32)(streamChannelCount * 0xA000) <= (u32)v) {
                s32 streamChannelCount2 = 0;
                if (soundArchive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo2)) streamChannelCount2 = soundArchivePlayerInfo2.mStreamChannelCount;
                mStreamBufferPool.initialize(iDisposer, v, streamChannelCount2);
                mSequenceTrackAllocator = &mMmlSequenceTrackAllocator;
                v9 = 1;
                (f32&)mSoundDataManager = x;
                goto L3F;
            }
        }
    }
L2E:;
    v9 = 0;
L3F:;
    if (param->unk18) {
        v10 = param->unk0->readSoundArchivePlayerInfo(&soundArchivePlayerInfo2);
        if (v10 == 0) return v10;
        s32 v12 = (u32)param->unk1C / (u32)soundArchivePlayerInfo2.mStreamSoundCount;
        nw::ut::internal::LinkListNode* next = mStreamSoundInstanceManager.mFreeList.mNode.mNext;
        sead::IDisposer* iDisposer3 = param->unk18;
        while (next != &mStreamSoundInstanceManager.mFreeList.mNode) {
            sead::IDisposer* iDisposer4 = iDisposer3;
            iDisposer3 = (sead::IDisposer*)((u8*)iDisposer3 + v12);
            field<s32>(next, 0x2B3C) = (s32)iDisposer4;
            field<s32>(next, 0x2B40) = v12;
            next = next->mNext;
        }
    }
    v10 = v9;
    return v10;
}

nw::snd::SoundPlayer* SoundMgr::getBgmSoundPlayer()
{
    return ((nw::snd::SoundArchivePlayer&)*mPlayer).getSoundPlayer(0x4000000);
}

nw::snd::SoundPlayer* nw::snd::SoundArchivePlayer::getSoundPlayer(u32 playerId)
{
    return &mSoundPlayers[(playerId & 0xFFFFFF)];
}

void nw::snd::SoundArchivePlayer::update()
{
    s32 b620[384];
    for (s32 i = 0; mSoundPlayerCount > (u32)i; i++) {
        mSoundPlayers[(i & 0xFFFFFF)].update();
    }
    if (mSequenceSoundInstanceManager.mPriorityList.mCount >= 2) {
        __aeabi_vec_ctor_nocookie_nodtor(b620, (void*)&nw::snd::constructSequenceSoundList, 0xC, 128);
        while ((s32)mSequenceSoundInstanceManager.mPriorityList.mCount != 0) {
            nw::ut::internal::LinkListNode* next = mSequenceSoundInstanceManager.mPriorityList.mNode.mNext;
            mSequenceSoundInstanceManager.mPriorityList.eraseNode(next);
            s32 v6 = usat<7>(field<u8>(next, -0x5B) + field<s32>(next, -0xA4));
            nw::ut::internal::LinkListImpl* linkListImpl = (nw::ut::internal::LinkListImpl*)((s32)b620 + v6 * 0xC);
            linkListImpl->insert(&linkListImpl->mNode, next);
        }
        for (s32 j = 0; j < 128; j++) {
            s32 v9 = j * 3;
            if (field<s32>(b620, v9 * 4) != 0) {
                nw::ut::internal::LinkListImpl* linkListImpl2 = (nw::ut::internal::LinkListImpl*)((s32)b620 + (v9 << 2));
                do {
                    nw::ut::internal::LinkListNode* next2 = linkListImpl2->mNode.mNext;
                    linkListImpl2->eraseNode(next2);
                    mSequenceSoundInstanceManager.mPriorityList.insert(&mSequenceSoundInstanceManager.mPriorityList.mNode, next2);
                } while (field<s32>(b620, v9 * 4) != 0);
            }
        }
    }
    if (mWaveSoundInstanceManager.mPriorityList.mCount >= 2) {
        __aeabi_vec_ctor_nocookie_nodtor(b620, (void*)&nw::snd::constructWaveSoundList, 0xC, 128);
        while ((s32)mWaveSoundInstanceManager.mPriorityList.mCount != 0) {
            nw::ut::internal::LinkListNode* next3 = mWaveSoundInstanceManager.mPriorityList.mNode.mNext;
            mWaveSoundInstanceManager.mPriorityList.eraseNode(next3);
            s32 v17 = usat<7>(field<u8>(next3, -0x5B) + field<s32>(next3, -0xA4));
            nw::ut::internal::LinkListImpl* linkListImpl3 = (nw::ut::internal::LinkListImpl*)((s32)b620 + v17 * 0xC);
            linkListImpl3->insert(&linkListImpl3->mNode, next3);
        }
        for (s32 k = 0; k < 128; k++) {
            s32 v20 = k * 3;
            if (field<s32>(b620, v20 * 4) != 0) {
                nw::ut::internal::LinkListImpl* linkListImpl4 = (nw::ut::internal::LinkListImpl*)((s32)b620 + (v20 << 2));
                do {
                    nw::ut::internal::LinkListNode* next4 = linkListImpl4->mNode.mNext;
                    linkListImpl4->eraseNode(next4);
                    mWaveSoundInstanceManager.mPriorityList.insert(&mWaveSoundInstanceManager.mPriorityList.mNode, next4);
                } while (field<s32>(b620, v20 * 4) != 0);
            }
        }
    }
    if (mStreamSoundInstanceManager.mPriorityList.mCount >= 2) {
        __aeabi_vec_ctor_nocookie_nodtor(b620, (void*)&nw::snd::constructStreamSoundList, 0xC, 128);
        while ((s32)mStreamSoundInstanceManager.mPriorityList.mCount != 0) {
            nw::ut::internal::LinkListNode* next5 = mStreamSoundInstanceManager.mPriorityList.mNode.mNext;
            mStreamSoundInstanceManager.mPriorityList.eraseNode(next5);
            s32 v28 = usat<7>(field<u8>(next5, -0x5B) + field<s32>(next5, -0xA4));
            nw::ut::internal::LinkListImpl* linkListImpl5 = (nw::ut::internal::LinkListImpl*)((s32)b620 + v28 * 0xC);
            linkListImpl5->insert(&linkListImpl5->mNode, next5);
        }
        for (s32 m = 0; m < 128; m++) {
            s32 v31 = m * 3;
            if (field<s32>(b620, v31 * 4) != 0) {
                nw::ut::internal::LinkListImpl* linkListImpl6 = (nw::ut::internal::LinkListImpl*)((s32)b620 + (v31 << 2));
                do {
                    nw::ut::internal::LinkListNode* next6 = linkListImpl6->mNode.mNext;
                    linkListImpl6->eraseNode(next6);
                    mStreamSoundInstanceManager.mPriorityList.insert(&mStreamSoundInstanceManager.mPriorityList.mNode, next6);
                } while (field<s32>(b620, v31 * 4) != 0);
            }
        }
    }
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    instance->recvCommandReply();
    instance->flushCommand(false);
}

void nw::snd::SoundArchivePlayer::finalize()
{
    mSoundArchive = NULL;
    mSequenceTrackAllocator = NULL;
    for (s32 v = 0; mSoundPlayerCount > (u32)v; v++) {
        mSoundPlayers[v].stopAllSound(0);
    }
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    instance->waitCommandReply(instance->flushCommand(true));
    void* setupBufferAddress = mSetupBufferAddress;
    mSoundPlayerCount = 0;
    mSoundPlayers = NULL;
    if (setupBufferAddress) {
        void* buffer = mSequenceSoundInstanceManager.mBuffer;
        s32 i = 0;
        s32 v7 = (u32)(s32)((join(0x2D02D02D, 0) + (s64)((u64)(u32)mSequenceSoundInstanceManager.mBufferSize * (u32)0x2D02D02D)) >> 32) >> 7;
        if (v7 != 0) {
            do {
                vcall<void>(buffer, 0x4);
                i++;
                buffer = (u8*)buffer + 0x2D8;
            } while ((u32)v7 > (u32)i);
        }
        mSequenceSoundInstanceManager.mFreeList.eraseRange(mSequenceSoundInstanceManager.mFreeList.mNode.mNext, &mSequenceSoundInstanceManager.mFreeList.mNode);
        mSequenceSoundInstanceManager.mPriorityList.eraseRange(mSequenceSoundInstanceManager.mPriorityList.mNode.mNext, &mSequenceSoundInstanceManager.mPriorityList.mNode);
        void* buffer2 = mSequenceSoundLoaderManager.mBuffer;
        s32 j = 0;
        s32 v14 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xF0F0F0F1 * (u32)mSequenceSoundLoaderManager.mBufferSize)) >> 32) >> 7;
        if (v14 != 0) {
            do {
                (((nw::snd::internal::Task*)(nw::snd::internal::Task*)buffer2))->nw::snd::internal::Task::~Task();
                j++;
                buffer2 = (u8*)buffer2 + 0x88;
            } while ((u32)v14 > (u32)j);
        }
        mSequenceSoundLoaderManager.mFreeList.eraseRange(mSequenceSoundLoaderManager.mFreeList.mNode.mNext, &mSequenceSoundLoaderManager.mFreeList.mNode);
        nw::snd::internal::driver::SoundThread::getInstance()->unregisterPlayerCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&mSequenceSoundLoaderManager);
        mMmlSequenceTrackAllocator.destroy(mSetupBufferAddress, mSetupBufferSize);
        void* buffer3 = mWaveSoundInstanceManager.mBuffer;
        s32 k = 0;
        s32 v21 = (u32)(s32)((join((s32)(s32)0x8767AB5F, 0) + (s64)((u64)(u32)mWaveSoundInstanceManager.mBufferSize * (u32)(s32)(s32)0x8767AB5F)) >> 32) >> 8;
        if (v21 != 0) {
            do {
                vcall<void>(buffer3, 0x4);
                k++;
                buffer3 = (u8*)buffer3 + 0x1E4;
            } while ((u32)v21 > (u32)k);
        }
        mWaveSoundInstanceManager.mFreeList.eraseRange(mWaveSoundInstanceManager.mFreeList.mNode.mNext, &mWaveSoundInstanceManager.mFreeList.mNode);
        mWaveSoundInstanceManager.mPriorityList.eraseRange(mWaveSoundInstanceManager.mPriorityList.mNode.mNext, &mWaveSoundInstanceManager.mPriorityList.mNode);
        void* buffer4 = mWaveSoundLoaderManager.mBuffer;
        s32 m = 0;
        s32 v28 = (u32)(s32)((join((s32)(s32)0xD79435E5, 0) + (s64)((u64)(u32)mWaveSoundLoaderManager.mBufferSize * (u32)(s32)(s32)0xD79435E5)) >> 32) >> 6;
        if (v28 != 0) {
            do {
                (((nw::snd::internal::Task*)(nw::snd::internal::Task*)buffer4))->nw::snd::internal::Task::~Task();
                m++;
                buffer4 = (u8*)buffer4 + 0x4C;
            } while ((u32)v28 > (u32)m);
        }
        mWaveSoundLoaderManager.mFreeList.eraseRange(mWaveSoundLoaderManager.mFreeList.mNode.mNext, &mWaveSoundLoaderManager.mFreeList.mNode);
        nw::snd::internal::driver::SoundThread::getInstance()->unregisterPlayerCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&mWaveSoundLoaderManager);
        mStreamBufferPool.finalize();
        void* buffer5 = mStreamSoundInstanceManager.mBuffer;
        s32 n = 0;
        s32 v35 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xB942C24F * (u32)mStreamSoundInstanceManager.mBufferSize)) >> 32) >> 0xD;
        if (v35 != 0) {
            do {
                vcall<void>(buffer5, 0x4);
                n++;
                buffer5 = (u8*)buffer5 + 0x2C38;
            } while ((u32)v35 > (u32)n);
        }
        mStreamSoundInstanceManager.mFreeList.eraseRange(mStreamSoundInstanceManager.mFreeList.mNode.mNext, &mStreamSoundInstanceManager.mFreeList.mNode);
        mStreamSoundInstanceManager.mPriorityList.eraseRange(mStreamSoundInstanceManager.mPriorityList.mNode.mNext, &mStreamSoundInstanceManager.mPriorityList.mNode);
        mSetupBufferAddress = NULL;
        mSetupBufferSize = 0;
    }
}

void nw::snd::internal::BasicSound::update()
{
    s32 b48[10];
    nw::snd::internal::DriverCommandManager* instance7;
    nw::snd::internal::Command* command4;
    u32 updateCounter;
    nw::snd::internal::driver::BasicSoundPlayer* basicSoundPlayer = getBasicSoundPlayer();
    if (basicSoundPlayer->unk10 == 0) {
        if (isPrepared()) {
            if (mAutoStopFlag) {
                s32 autoStopCounter = mAutoStopCounter;
                if (autoStopCounter != 0) {
                    mAutoStopCounter = autoStopCounter - 1;
                } else {
                    u8 pauseState = mPauseState;
                    if (pauseState == 0 || pauseState == 3) {
                        finalize();
                        return;
                    }
                }
            }
            s32 v2 = 0;
            if (!mStartedFlag) {
                if (!mStartFlag || !isPrepared()) return;
                v2 = 1;
                mPlayerState = 1;
            } else if (mPlayerState != 1) {
                goto L53;
            }
            updateCounter = mUpdateCounter;
            if ((s32)updateCounter != -1) mUpdateCounter = (s32)updateCounter + 1;
            if (mPauseState != 2) {
                u32 playingCounter = mPlayingCounter;
                if ((s32)playingCounter != -1) mPlayingCounter = (s32)playingCounter + 1;
            }
        L53:;
            if (mPlayerAvailableFlag) {
                nw::snd::internal::driver::BasicSoundPlayer* basicSoundPlayer7 = getBasicSoundPlayer();
                if (basicSoundPlayer7->mIsFinished) goto L5D;
            }
            u8 pauseState2 = mPauseState;
            if (pauseState2 != 0) {
                if (pauseState2 == 1) {
                    s32 counter = mPauseFadeVolume.mCounter;
                    if (counter >= mPauseFadeVolume.mFrames) goto L7A;
                    mPauseFadeVolume.mCounter = counter + 1;
                    goto L7A;
                }
                if (pauseState2 != 3) goto L7A;
                s32 counter2 = mPauseFadeVolume.mCounter;
                if (counter2 < mPauseFadeVolume.mFrames) mPauseFadeVolume.mCounter = counter2 + 1;
            }
            updateMoveValue();
        L7A:;
            void* argUpdateCallback = mAmbientInfo.mArgUpdateCallback;
            if (argUpdateCallback) vcall<void>(argUpdateCallback, 0x8, (s32)mAmbientInfo.mArg, (s32)this);
            if (mAmbientInfo.mParamUpdateCallback) {
                field<f32>(b48, 0x0) = 1.0f;
                field<f32>(b48, 0x4) = 1.0f;
                field<f32>(b48, 0x8) = 0.0f;
                field<f32>(b48, 0xC) = 0.0f;
                field<f32>(b48, 0x10) = 0.0f;
                field<f32>(b48, 0x14) = 0.0f;
                field<f32>(b48, 0x18) = 0.0f;
                field<s32>(b48, 0x1C) = 0;
                field<s32>(b48, 0x20) = 0;
                field<s32>(b48, 0x24) = 0;
                if ((s32)mUpdateCounter != 0) {
                    field<s32>(b48, 0x0) = bits(mAmbientParam.mVolume);
                    field<s32>(b48, 0x4) = bits(mAmbientParam.mPitch);
                    field<s32>(b48, 0x8) = bits(mAmbientParam.mPan);
                    field<s32>(b48, 0xC) = bits(mAmbientParam.mSurroundPan);
                    field<s32>(b48, 0x10) = bits(mAmbientParam.mFxSend);
                    field<s32>(b48, 0x14) = bits(mAmbientParam.mLowPassFilterFrequency);
                    field<s32>(b48, 0x18) = bits(mAmbientParam.mBiquadFilterValue);
                    field<s32>(b48, 0x1C) = mAmbientParam.mBiquadFilterType;
                    field<s32>(b48, 0x20) = mAmbientParam.mPriority;
                    field<s32>(b48, 0x24) = mAmbientParam.mUserData;
                }
                void* paramUpdateCallback = mAmbientInfo.mParamUpdateCallback;
                vcall<void>(paramUpdateCallback, 0x8, (s32)mAmbientInfo.mArg, mSoundId, (s32)b48);
                mAmbientParam.mVolume = field<f32>(b48, 0x0);
                mAmbientParam.mPitch = field<f32>(b48, 0x4);
                mAmbientParam.mPan = field<f32>(b48, 0x8);
                mAmbientParam.mSurroundPan = field<f32>(b48, 0xC);
                mAmbientParam.mFxSend = field<f32>(b48, 0x10);
                mAmbientParam.mLowPassFilterFrequency = field<f32>(b48, 0x14);
                mAmbientParam.mBiquadFilterValue = field<f32>(b48, 0x18);
                mAmbientParam.mBiquadFilterType = field<s32>(b48, 0x1C);
                mAmbientParam.mPriority = field<s32>(b48, 0x20);
                mAmbientParam.mUserData = field<s32>(b48, 0x24);
            }
            nw::snd::SoundActor* soundActor = mSoundActor;
            if (soundActor) {
                f32 volume = soundActor->mVolume;
                f32 pitch = soundActor->mPitch;
                mActorPan = soundActor->mPan;
                mActorVolume = volume;
                mActorPitch = pitch;
            }
            updateParam();
            if (mFadeOutFlag && mFadeVolume.mFrames <= mFadeVolume.mCounter) {
                mFadeOutFlag = false;
                goto L5D;
            }
            nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
            if (v2 != 0) {
                nw::snd::internal::Command* command = instance->allocCommand(6);
                command->mEndIndex = instance->mWriteIndex;
                command->mId = cDriverCommandId_PlayerStart;
                field<s32>(command, 0x10) = (s32)getBasicSoundPlayer();
                instance->pushCommand(command);
                mStartedFlag = true;
                mStartFlag = false;
            }
            u8 pauseState3 = mPauseState;
            if (pauseState3 == 1) {
                if (mPauseFadeVolume.mCounter >= mPauseFadeVolume.mFrames) {
                    nw::snd::internal::Command* command2 = instance->allocCommand(6);
                    command2->mEndIndex = instance->mWriteIndex;
                    command2->mId = cDriverCommandId_PlayerPause;
                    field<s32>(command2, 0x10) = (s32)getBasicSoundPlayer();
                    field<u8>(command2, 0x14) = 1;
                    instance->pushCommand(command2);
                    mPauseState = 2;
                }
            } else if (pauseState3 == 3 && mPauseFadeVolume.mCounter >= mPauseFadeVolume.mFrames) {
                mPauseState = 0;
            }
            if (mUnpauseFlag) {
                nw::snd::internal::Command* command3 = instance->allocCommand(6);
                command3->mEndIndex = instance->mWriteIndex;
                command3->mId = cDriverCommandId_PlayerPause;
                field<s32>(command3, 0x10) = (s32)getBasicSoundPlayer();
                field<u8>(command3, 0x14) = 0;
                instance->pushCommand(command3);
                mUnpauseFlag = false;
            }
            u8 muteState = mMuteState;
            if (muteState == 1) {
                if (mMuteFadeVolume.mCounter >= mMuteFadeVolume.mFrames) mMuteState = 2;
                return;
            }
            if (muteState == 3 && mMuteFadeVolume.mCounter >= mMuteFadeVolume.mFrames) mMuteState = 0;
        }
        return;
    }
    instance7 = nw::snd::internal::DriverCommandManager::getInstance();
    command4 = instance7->allocCommand(5);
    command4->mEndIndex = instance7->mWriteIndex;
    command4->mId = cDriverCommandId_PlayerClearResourceFlag;
    field<s32>(command4, 0x10) = (s32)getBasicSoundPlayer();
    instance7->pushCommand(command4);
L5D:;
    finalize();
}

void nw::snd::internal::driver::SoundThread::unregisterPlayerCallback(nw::snd::internal::driver::SoundThreadPlayerCallback* callback)
{
    mLock.enter();
    mPlayerCallbackList.erase(&callback->mPlayerCallbackLink);
    mLock.leave();
}

void nw::snd::internal::driver::StreamBufferPool::initialize(void* buffer, u32 size, s32 blockCount)
{
    if (blockCount == 0) return;
    mBufferSize = size;
    mBlockCount = blockCount;
    mBuffer = buffer;
    mAllocFlags = 0;
    mBlockSize = size / (u32)blockCount & ~0x1F;
    mAllocCount = 0;
}

void nw::snd::internal::driver::StreamBufferPool::finalize()
{
    mBuffer = NULL;
    mBufferSize = 0;
    mBlockSize = 0;
    mBlockCount = 0;
}

void nw::snd::internal::driver::MmlSequenceTrackAllocator::destroy(void* buffer, u32 size)
{
    mTrackPool.destroyImpl(buffer, size);
}

void sead::AudioPlayer::vf10()
{

}

void sead::AudioPlayer::setUp(nw::snd::SoundArchive* archive, s32 streamBufferSize, s32 streamCacheSizePerSound, s32 userParamSizePerSound, sead::Heap* heap)
{
    S_00409DE4 b48;
    u32 requiredMemSize = ((nw::snd::SoundArchivePlayer&)*this).getRequiredMemSize(archive, userParamSizePerSound);
    mSetupBuffer = operator new[](requiredMemSize, heap, 32);
    if (streamBufferSize == 0) {
        mStreamBuffer = NULL;
    } else {
        mStreamBuffer = operator new[](streamBufferSize, heap, 32);
        if (streamCacheSizePerSound != 0) {
            u32 requiredStreamCacheSize = ((nw::snd::SoundArchivePlayer&)*this).getRequiredStreamCacheSize(archive, streamCacheSizePerSound + 0x1F & ~0x1F);
            mStreamCacheSize = requiredStreamCacheSize;
            mStreamCacheBuffer = operator new[](requiredStreamCacheSize, heap, 32);
        }
    }
    b48.unk4 = 0.0f;
    b48.unk8 = NULL;
    b48.unkC = 0;
    b48.unk14 = 0;
    b48.unk10 = NULL;
    b48.unk18 = NULL;
    b48.unk1C = 0;
    b48.unk0 = archive;
    b48.unk20 = 0.0f;
    b48.unk4 = flt((s32)mDataMgr);
    b48.unk8 = (sead::IDisposer*)mSetupBuffer;
    b48.unkC = requiredMemSize;
    b48.unk10 = (sead::IDisposer*)mStreamBuffer;
    b48.unk14 = streamBufferSize;
    b48.unk18 = (sead::IDisposer*)mStreamCacheBuffer;
    b48.unk1C = mStreamCacheSize;
    b48.unk20 = flt(userParamSizePerSound);
    ((nw::snd::SoundArchivePlayer&)*this).initialize(&b48);
    mRequiredBufferSize = requiredMemSize;
    mStreamBufferSize = streamBufferSize;
}

void sead::AudioPlayer::update()
{
    AudioPlayer::calc();
}

void sead::AudioPlayer::calc()
{
    if (!nw::snd::isSoundSystemInitialized()) return;
    if (!mUsesLock) {
        ((nw::snd::SoundArchivePlayer&)*this).update();
        return;
    }
    mCriticalSection.lock();
    ((nw::snd::SoundArchivePlayer&)*this).update();
    mCriticalSection.unlock();
}

void sead::AudioPlayer::finalize()
{
    if (!((nw::snd::SoundArchivePlayer&)*this).isAvailable()) return;
    u32 v = nw::snd::SoundArchivePlayer::mSoundPlayerCount;
    if ((s32)v != 0) {
        for (s32 i = 0; v > (u32)i; i++) {
            (((nw::snd::SoundArchivePlayer&)*this).getSoundPlayer(i + 0x4000000))->stopAllSound(0);
        }
    }
    mDataMgr->setDataHeap(NULL);
    sead::AudioDataHeap* dataHeap = mDataHeap;
    if (dataHeap) {
        vcall<void>(dataHeap, 0x4);
        mDataHeap = NULL;
    }
    ((nw::snd::SoundArchivePlayer&)*this).finalize();
    ((nw::snd::SoundArchivePlayer&)*this).finalize();
    void* streamBuffer = mStreamBuffer;
    if (streamBuffer) {
        deleteArray(streamBuffer);
        mStreamBuffer = NULL;
    }
    void* setupBuffer = mSetupBuffer;
    if (setupBuffer) {
        deleteArray(setupBuffer);
        mSetupBuffer = NULL;
    }
    mDataMgr->close();
}

void sead::AudioPlayer::pauseAll(s32 fadeFrames)
{
    u32 v = nw::snd::SoundArchivePlayer::mSoundPlayerCount;
    if ((s32)v != 0) {
        for (s32 i = 0; v > (u32)i; i++) {
            (((nw::snd::SoundArchivePlayer&)*this).getSoundPlayer(i + 0x4000000))->pauseAllSound(true, fadeFrames);
        }
        mIsPaused = true;
    }
}

sead::AudioPlayer::~AudioPlayer()
{
    void* setupBuffer = mSetupBuffer;
    unk11C = (s32)data_006F5720;
    if (setupBuffer) {
        deleteArray(setupBuffer);
        mSetupBuffer = NULL;
    }
    void* streamBuffer = mStreamBuffer;
    if (streamBuffer) {
        deleteArray(streamBuffer);
        mStreamBuffer = NULL;
    }
    void* streamCacheBuffer = mStreamCacheBuffer;
    if (streamCacheBuffer) {
        deleteArray(streamCacheBuffer);
        mStreamCacheBuffer = NULL;
    }
    sead::AudioDataHeap* dataHeap = mDataHeap;
    if (dataHeap) {
        vcall<void>(dataHeap, 0x4);
        mDataHeap = NULL;
    }
    sead::AudioDataMgr* dataMgr = mDataMgr;
    if (dataMgr) {
        vcall<void>(dataMgr, 0x4);
        mDataMgr = NULL;
    }
}

void sead::AudioDataHeap::setArchive(sead::AudioDataMgr* dataMgr, nw::snd::SoundArchive* archive)
{
    mDataMgr = dataMgr;
    mArchive = archive;
}

void sead::AudioDataMgr::setDataHeap(sead::AudioDataHeap* heap)
{
    mDataHeap = heap;
    if (!heap) return;
    nw::snd::SoundArchive* soundArchive = getArchive();
    if (!soundArchive) return;
    mDataHeap->setArchive(this, soundArchive);
}

void sead::AudioDataMgr::close()
{
    if (mIsInitialized) {
        finalize();
        mIsInitialized = false;
    }
    sead::AudioArchive* archive = mArchive;
    if (archive) {
        vcall<void>(archive, 0xC);
        mArchive = NULL;
    }
    void* buffer = mBuffer;
    if (buffer) {
        deleteArray(buffer);
        mBuffer = NULL;
    }
}

bool nw::snd::SoundArchivePlayer::isAvailable()
{
    s32 soundArchive = (s32)mSoundArchive;
    if (soundArchive != 0) {
        soundArchive = ((nw::snd::SoundArchive*)soundArchive)->isAvailable();
        if (soundArchive != 0) soundArchive = 1;
    }
    return soundArchive;
}

u32 nw::snd::SoundArchivePlayer::getRequiredMemSize(nw::snd::SoundArchive* archive, s32 userParamSizePerSound)
{
    nw::snd::PlayerInfo playerInfo;
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo;
    u32 playerCount = archive->getPlayerCount();
    s32 v = (s32)((playerCount * 7 + (playerCount << 4)) * 4) + 0x1F & ~0x1F;
    for (s32 i = 0; (u32)i < playerCount; i++) {
        playerInfo.mPlayableSoundCount = 0;
        playerInfo.mHeapSize = 0;
        if (archive->readPlayerInfo(i | 0x4000000, &playerInfo)) {
            u32 heapSize = playerInfo.mHeapSize;
            if ((s32)heapSize != 0) v = playerInfo.mPlayableSoundCount * ((s32)((s32)heapSize + 0x1F & ~0x1F) + 64) + v;
        }
    }
    if (archive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo)) {
        s32 sequenceSoundCount = soundArchivePlayerInfo.mSequenceSoundCount;
        s32 sequenceTrackCount = soundArchivePlayerInfo.mSequenceTrackCount;
        v = ((sequenceTrackCount * 7 + (sequenceTrackCount << 5)) * 8 + 0x1F & ~0x1F) + ((soundArchivePlayerInfo.mStreamSoundCount * 0x2C38 + 0x1F & ~0x1F) + ((sequenceSoundCount * 0x88 + 0x1F & ~0x1F) + ((soundArchivePlayerInfo.mSequenceSoundCount * 0x2D8 + 0x1F & ~0x1F) + v) + (soundArchivePlayerInfo.mWaveSoundCount * 0x1E4 + 0x1F & ~0x1F) + (soundArchivePlayerInfo.mWaveSoundCount * 0x4C + 0x1F & ~0x1F)));
    }
    if (userParamSizePerSound != 0) v = (userParamSizePerSound + 3 & ~3) * (soundArchivePlayerInfo.mStreamSoundCount + (soundArchivePlayerInfo.mWaveSoundCount + soundArchivePlayerInfo.mSequenceSoundCount)) + v;
    return v;
}

u32 nw::snd::SoundArchivePlayer::getRequiredStreamCacheSize(nw::snd::SoundArchive* archive, s32 sizePerSound)
{
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo;
    s32 streamSoundCount = 0;
    if (archive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo)) streamSoundCount = soundArchivePlayerInfo.mStreamSoundCount;
    return streamSoundCount * sizePerSound;
}
