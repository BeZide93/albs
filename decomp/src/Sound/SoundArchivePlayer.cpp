#include "Sound/SoundPlayer.hpp"

#include "Layout/BinaryBlockHeader.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/Sound/ExternalSoundPlayer.hpp"
#include "Library/SoundArchiveFileStream.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/DriverCommandId.hpp"
#include "Sound/LoadItemInfo.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/MmlParser.hpp"
#include "Sound/MmlSequenceTrackAllocator.hpp"
#include "Sound/PlayerHeap.hpp"
#include "Sound/SequenceNoteOnCallback.hpp"
#include "Sound/SequenceSound.hpp"
#include "Sound/SequenceSoundLoader.hpp"
#include "Sound/SequenceSoundPlayerUpdate.hpp"
#include "Sound/SoundActor.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveFileReader.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Sound/SoundArchiveFilesHook.hpp"
#include "Sound/SoundArchiveInfoTables.hpp"
#include "Sound/SoundArchiveLoader.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundArchiveSoundInfo.hpp"
#include "Sound/SoundDataManager.hpp"
#include "Sound/SoundInfoRecord.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundTask.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "Sound/SoundUtil.hpp"
#include "Sound/StartInfo.hpp"
#include "Sound/StreamBufferPool.hpp"
#include "Sound/StreamSound.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "Sound/WaveSound.hpp"
#include "Sound/WaveSoundLoader.hpp"
#include "Sound/WaveSoundPlayerUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void func_00408920();
void func_0040FA70();
extern u8 data_006F0774[];
extern u8 data_006F086C[];
extern s32 data_0071649C;
extern nw::snd::internal::DriverCommandManager sDriverCommandManager;

nw::snd::SoundArchivePlayer::SoundArchivePlayer()
{
    mSoundArchive = NULL;
    mSequenceCallback.mSoundArchivePlayer = this;
    mSequenceUserProcCallback = NULL;
    mSequenceUserProcCallbackArg = NULL;
    mSoundPlayerCount = 0;
    mSoundPlayers = NULL;
    mSequenceSoundInstanceManager.mBuffer = NULL;
    mSequenceSoundInstanceManager.mBufferSize = 0;
    mSequenceSoundInstanceManager.mPriorityList.mCount = 0;
    mSequenceSoundInstanceManager.mPriorityList.mNode.mNext = &mSequenceSoundInstanceManager.mPriorityList.mNode;
    mSequenceSoundInstanceManager.mPriorityList.mNode.mPrev = &mSequenceSoundInstanceManager.mPriorityList.mNode;
    mSequenceSoundInstanceManager.mFreeList.mCount = 0;
    mSequenceSoundInstanceManager.mFreeList.mNode.mNext = &mSequenceSoundInstanceManager.mFreeList.mNode;
    mSequenceSoundLoaderManager.mPlayerCallbackLink.mNext = NULL;
    mSequenceSoundInstanceManager.mFreeList.mNode.mPrev = &mSequenceSoundInstanceManager.mFreeList.mNode;
    mSequenceSoundLoaderManager.mPlayerCallbackLink.mPrev = NULL;
    mSequenceSoundLoaderManager.mBuffer = NULL;
    mSequenceSoundLoaderManager.mBufferSize = 0;
    mSequenceSoundLoaderManager.mFreeList.mCount = 0;
    mSequenceSoundLoaderManager.mFreeList.mNode.mNext = &mSequenceSoundLoaderManager.mFreeList.mNode;
    mSequenceSoundLoaderManager.mFreeList.mNode.mPrev = &mSequenceSoundLoaderManager.mFreeList.mNode;
    mSequenceSoundLoaderManager.mUsedList.mCount = 0;
    mSequenceSoundLoaderManager.mUsedList.mNode.mNext = &mSequenceSoundLoaderManager.mUsedList.mNode;
    mWaveSoundInstanceManager.mBuffer = NULL;
    mSequenceSoundLoaderManager.mUsedList.mNode.mPrev = &mSequenceSoundLoaderManager.mUsedList.mNode;
    mWaveSoundInstanceManager.mBufferSize = 0;
    mWaveSoundInstanceManager.mPriorityList.mCount = 0;
    mWaveSoundInstanceManager.mPriorityList.mNode.mNext = &mWaveSoundInstanceManager.mPriorityList.mNode;
    mWaveSoundInstanceManager.mPriorityList.mNode.mPrev = &mWaveSoundInstanceManager.mPriorityList.mNode;
    mWaveSoundInstanceManager.mFreeList.mCount = 0;
    mWaveSoundInstanceManager.mFreeList.mNode.mNext = &mWaveSoundInstanceManager.mFreeList.mNode;
    mWaveSoundLoaderManager.mPlayerCallbackLink.mNext = NULL;
    mWaveSoundInstanceManager.mFreeList.mNode.mPrev = &mWaveSoundInstanceManager.mFreeList.mNode;
    mWaveSoundLoaderManager.mPlayerCallbackLink.mPrev = NULL;
    mWaveSoundLoaderManager.mBuffer = NULL;
    mWaveSoundLoaderManager.mBufferSize = 0;
    mWaveSoundLoaderManager.mFreeList.mCount = 0;
    mWaveSoundLoaderManager.mFreeList.mNode.mNext = &mWaveSoundLoaderManager.mFreeList.mNode;
    mWaveSoundLoaderManager.mFreeList.mNode.mPrev = &mWaveSoundLoaderManager.mFreeList.mNode;
    mWaveSoundLoaderManager.mUsedList.mCount = 0;
    mWaveSoundLoaderManager.mUsedList.mNode.mNext = &mWaveSoundLoaderManager.mUsedList.mNode;
    mStreamSoundInstanceManager.mBuffer = NULL;
    mWaveSoundLoaderManager.mUsedList.mNode.mPrev = &mWaveSoundLoaderManager.mUsedList.mNode;
    mStreamSoundInstanceManager.mBufferSize = 0;
    mStreamSoundInstanceManager.mPriorityList.mCount = 0;
    mStreamSoundInstanceManager.mPriorityList.mNode.mNext = &mStreamSoundInstanceManager.mPriorityList.mNode;
    mStreamSoundInstanceManager.mPriorityList.mNode.mPrev = &mStreamSoundInstanceManager.mPriorityList.mNode;
    mStreamSoundInstanceManager.mFreeList.mCount = 0;
    mStreamSoundInstanceManager.mFreeList.mNode.mNext = &mStreamSoundInstanceManager.mFreeList.mNode;
    mSequenceTrackAllocator = NULL;
    mStreamSoundInstanceManager.mFreeList.mNode.mPrev = &mStreamSoundInstanceManager.mFreeList.mNode;
    mMmlSequenceTrackAllocator.mParser = &mMmlParser;
    mMmlSequenceTrackAllocator.mTrackPool.mNext = NULL;
    mSetupBufferAddress = NULL;
    mSetupBufferSize = 0;
    mSoundUserParamSize = 0;
    mSoundDataManager = NULL;
    mSoundArchiveFilesHook = NULL;
}

void nw::ut::internal::LinkListImpl::erase(nw::ut::internal::LinkListNode* node)
{
    nw::ut::internal::LinkListNode* next = node->mNext;
    nw::ut::internal::LinkListNode* prev = node->mPrev;
    next->mPrev = prev;
    prev->mNext = next;
    mCount = (s32)mCount - 1;
    node->mNext = NULL;
    node->mPrev = NULL;
}

void nw::snd::SoundPlayer::sortPriorityList(nw::snd::internal::BasicSound* sound)
{
    mPriorityList.erase(&sound->mSoundPlayerPriorityLink);
    insertPriorityList(sound);
}

void nw::snd::SoundPlayer::insertPriorityList(nw::snd::internal::BasicSound* sound)
{
    nw::ut::internal::LinkListNode* next = mPriorityList.mNode.mNext;
    if (next != &mPriorityList.mNode) {
        bool isFirstComeBased = mIsFirstComeBased;
        s32 priority = sound->mPriority + sound->mAmbientParam.mPriority;
        do {
            s32 other = (s32)((u8*)next + -0x104);
            if (!isFirstComeBased) {
                u8 v3 = field<u8>(other, 0x99);
                s32 v4 = field<s32>(other, 0x50);
                s32 v5 = priority;
                s32 v6 = 0x7F;
                s32 v7 = 0x7F;
                if (v5 <= v6) {
                    v7 = priority;
                    v5 = priority;
                    v6 = 0;
                }
                s32 ownPriority = v5 >= v6 ? v7 : 0;
                s32 otherPriority = v4 + v3;
                if (otherPriority > 0x7F) {
                    otherPriority = 0x7F;
                } else if (otherPriority < 0) {
                    otherPriority = 0;
                }
                if (ownPriority < otherPriority) break;
            } else {
                u8 v10 = field<u8>(other, 0x99);
                s32 v11 = field<s32>(other, 0x50);
                s32 v12 = priority;
                s32 v13 = 0x7F;
                s32 v14 = 0x7F;
                if (v12 <= v13) {
                    v14 = priority;
                    v12 = priority;
                    v13 = 0;
                }
                s32 ownPriority2 = v12 >= v13 ? v14 : 0;
                s32 otherPriority2 = v11 + v10;
                if (otherPriority2 > 0x7F) {
                    otherPriority2 = 0x7F;
                } else if (otherPriority2 < 0) {
                    otherPriority2 = 0;
                }
                if (ownPriority2 <= otherPriority2) break;
            }
            next = next->mNext;
        } while (next != &mPriorityList.mNode);
    }
    mPriorityList.insert(next, &sound->mSoundPlayerPriorityLink);
}

void nw::snd::internal::BasicSound::detachGeneralHandle()
{
    mGeneralHandle->detachSound();
}

void nw::snd::SoundHandle::detachSound()
{
    nw::snd::internal::BasicSound* sound = mSound;
    if (sound) {
        if (sound->mGeneralHandle == this) sound->mGeneralHandle = NULL;
        nw::snd::internal::BasicSound* sound2 = mSound;
        if (sound2->mTempGeneralHandle == this) sound2->mTempGeneralHandle = NULL;
        if (mSound) mSound = NULL;
    }
}

void nw::snd::SoundHandle::attachSound(nw::snd::internal::BasicSound* sound)
{
    mSound = sound;
    if (sound->isAttachedGeneralHandle()) mSound->detachGeneralHandle();
    mSound->mGeneralHandle = this;
}

void nw::snd::SoundHandle::attachSoundAsTempHandle(nw::snd::internal::BasicSound* sound)
{
    mSound = sound;
    if (sound->isAttachedTempGeneralHandle()) mSound->detachTempGeneralHandle();
    mSound->mTempGeneralHandle = this;
}

void nw::snd::SoundPlayer::stopAllSound(s32 fadeFrames)
{
    nw::ut::internal::LinkListNode* next = mSoundList.mNode.mNext;
    while (next != &mSoundList.mNode) {
        nw::ut::internal::LinkListNode* linkListNode = next;
        next = next->mNext;
        ((nw::snd::internal::BasicSound*)((u8*)linkListNode + -0xFC))->stop(fadeFrames);
    }
}

void nw::snd::SoundPlayer::pauseAllSound(bool flag, s32 fadeFrames)
{
    nw::ut::internal::LinkListNode* next = mSoundList.mNode.mNext;
    while (next != &mSoundList.mNode) {
        nw::ut::internal::LinkListNode* linkListNode = next;
        next = next->mNext;
        ((nw::snd::internal::BasicSound*)((u8*)linkListNode + -0xFC))->pause(flag, fadeFrames);
    }
}

void nw::snd::SoundPlayer::setBiquadFilter(s32 type, f32 value)
{
    mBiquadFilterType = type;
    mBiquadFilterValue = value;
}

bool nw::snd::SoundPlayer::appendSound(nw::snd::internal::BasicSound* sound)
{
    s32 lowest;
    s32 startPriority = usat<7>(sound->mPriority + sound->mAmbientParam.mPriority);
    if (mPlayableSoundCount != 0) {
        while (mPlayableSoundCount <= (s32)mSoundList.mCount) {
            lowest = (s32)((u8*)mPriorityList.mNode.mNext + -0x104);
            if (lowest == 0) return lowest;
            s32 lowestPriority = field<u8>(lowest, 0x99) + field<s32>(lowest, 0x50);
            if (!mIsFirstComeBased) {
                if (startPriority < usat<7>(lowestPriority)) goto L1E;
            } else if (startPriority <= usat<7>(lowestPriority)) {
                goto L1E;
            }
            vcall<void>(lowest, 0x10);
        }
        ((nw::ut::internal::LinkListImpl*)this)->insert(&mSoundList.mNode, &sound->mSoundPlayerPlayLink);
        insertPriorityList(sound);
        sound->mSoundPlayer = this;
        return true;
    }
L1E:;
    lowest = 0;
    return lowest;
}

bool nw::snd::SoundPlayer::canPlaySound(s32 startPriority)
{
    s32 playableSoundCount = mPlayableSoundCount;
    if (playableSoundCount != 0) {
        if (playableSoundCount <= (s32)mSoundList.mCount) {
            s32 lowest = (s32)((u8*)mPriorityList.mNode.mNext + -0x104);
            if (lowest == 0) return false;
            s32 lowestPriority = field<u8>(lowest, 0x99) + field<s32>(lowest, 0x50);
            if (!mIsFirstComeBased) {
                if (usat<7>(lowestPriority) > startPriority) return false;
            } else if (startPriority <= usat<7>(lowestPriority)) {
                return false;
            }
        }
        return true;
    }
    return false;
}

void nw::snd::SoundPlayer::setPlayableSoundCount(s32 count)
{
    s32 playableSoundLimit = mPlayableSoundLimit;
    if (playableSoundLimit < count) {
        count = playableSoundLimit;
    } else if (count < 0) {
        count = 0;
    }
    mPlayableSoundCount = count;
    while ((s32)mSoundList.mCount > mPlayableSoundCount) {
        nw::ut::internal::LinkListNode* next = mPriorityList.mNode.mNext;
        vcall<void>(((u8*)next + -0x104), 0x10);
    }
}

void nw::snd::SoundPlayer::freePlayerHeap(nw::snd::internal::PlayerHeap* heap)
{
    if (heap->mState == 2) {
        mFreeHeapList.insert(&mFreeHeapList.mNode, &heap->mSoundPlayerLink);
        return;
    }
    mBusyHeapList.insert(&mBusyHeapList.mNode, &heap->mSoundPlayerLink);
}

nw::snd::internal::PlayerHeap* nw::snd::SoundPlayer::allocPlayerHeap()
{
    if ((s32)mFreeHeapList.mCount == 0) return NULL;
    nw::ut::internal::LinkListNode* next = mFreeHeapList.mNode.mNext;
    mFreeHeapList.eraseNode(next);
    return (nw::snd::internal::PlayerHeap*)((u8*)next + -0x1C);
}

void nw::snd::SoundPlayer::appendPlayerHeap(nw::snd::internal::PlayerHeap* heap)
{
    heap->mSoundPlayer = this;
    mFreeHeapList.insert(&mFreeHeapList.mNode, &heap->mSoundPlayerLink);
    mPlayerHeapCount++;
}

nw::snd::SoundPlayer::SoundPlayer()
{
    mSoundList.mNode.mNext = &mSoundList.mNode;
    mSoundList.mCount = 0;
    mSoundList.mNode.mPrev = &mSoundList.mNode;
    mPriorityList.mCount = 0;
    mPriorityList.mNode.mNext = &mPriorityList.mNode;
    mPriorityList.mNode.mPrev = &mPriorityList.mNode;
    mFreeHeapList.mCount = 0;
    mFreeHeapList.mNode.mNext = &mFreeHeapList.mNode;
    mFreeHeapList.mNode.mPrev = &mFreeHeapList.mNode;
    mBusyHeapList.mCount = 0;
    mBusyHeapList.mNode.mNext = &mBusyHeapList.mNode;
    mBusyHeapList.mNode.mPrev = &mBusyHeapList.mNode;
    mPlayerHeapCount = 0;
    mPlayableSoundLimit = 0x7FFFFFFF;
    mPlayableSoundCount = 1;
    mVolume = 1.0f;
    mLowPassFilterFrequency = 0.0f;
    mBiquadFilterType = -1;
    mBiquadFilterValue = 0.0f;
    mMainSend = 0.0f;
    mIsFirstComeBased = false;
    mFxSend[0] = 0.0f;
    mFxSend[1] = 0.0f;
}

// Divides the buffer between the wave sounds and their loaders.
bool nw::snd::SoundArchivePlayer::setupWaveSound(s32 count, void** buffer, void* bufferEnd)
{
    void* sound;
    void* buffer2 = *buffer;
    if (((s32)buffer2 & 0x1F) == 0) {
        s32 soundBufferSize = count * 0x1E4 + 0x1F & ~0x1F;
        s32 soundBufferEnd = (s32)((u8*)buffer2 + soundBufferSize);
        if (soundBufferEnd - (s32)bufferEnd <= 0) {
            void* p = buffer2;
            s32 i = 0;
            s32 soundCount = (u32)(s32)((join((s32)(s32)0x8767AB5F, 0) + (s64)((u64)(u32)soundBufferSize * (u32)(s32)(s32)0x8767AB5F)) >> 32) >> 8;
            s32 v4 = soundCount;
            s32 v5 = 0;
            if ((u32)v4 > (u32)v5) {
                do {
                    void* p2 = buffer2;
                    if (!p2) {
                        sound = NULL;
                    } else {
                        new (p2) nw::snd::internal::WaveSound(&mWaveSoundInstanceManager);
                        sound = p2;
                    }
                    mWaveSoundInstanceManager.mFreeList.insert(&mWaveSoundInstanceManager.mFreeList.mNode, (nw::ut::internal::LinkListNode*)((u8*)sound + 0xF4));
                    i++;
                    v4 = i;
                    v5 = soundCount;
                    buffer2 = (u8*)buffer2 + 0x1E4;
                } while ((u32)v4 < (u32)v5);
            }
            mWaveSoundInstanceManager.mBuffer = p;
            mWaveSoundInstanceManager.mBufferSize = soundBufferSize;
            *buffer = (void*)soundBufferEnd;
            s32 loaderBufferSize = count * 0x4C + 0x1F & ~0x1F;
            if (soundBufferEnd + loaderBufferSize - (s32)bufferEnd <= 0) {
                s32 loaderAddress = soundBufferEnd;
                s32 j = 0;
                s32 loaderCount = (u32)(s32)((join((s32)(s32)0xD79435E5, 0) + (s64)((u64)(u32)loaderBufferSize * (u32)(s32)(s32)0xD79435E5)) >> 32) >> 6;
                s32 v12 = loaderCount;
                s32 v13 = 0;
                if ((u32)v12 > (u32)v13) {
                    do {
                        nw::snd::internal::Task* task = (nw::snd::internal::Task*)loaderAddress;
                        if (task) {
                            new (task) nw::snd::internal::driver::WaveSoundLoader();
                            field<s32>(task, 0x28) = -1;
                            field<s32>(task, 0x2C) = 0;
                            nw::snd::internal::Task* task2 = task;
                            field<s32>(task, 0x34) = 0;
                            field<s32>(task, 0x38) = 0;
                            task = task2;
                            field<s32>(task2, 0x44) = 0;
                            field<s32>(task2, 0x48) = 0;
                        }
                        mWaveSoundLoaderManager.mFreeList.insert(&mWaveSoundLoaderManager.mFreeList.mNode, (nw::ut::internal::LinkListNode*)((u8*)task + 0x44));
                        j++;
                        v12 = j;
                        v13 = loaderCount;
                        loaderAddress += 0x4C;
                    } while ((u32)v12 < (u32)v13);
                }
                mWaveSoundLoaderManager.mBuffer = (void*)soundBufferEnd;
                mWaveSoundLoaderManager.mBufferSize = loaderBufferSize;
                *buffer = (void*)(soundBufferEnd + loaderBufferSize);
                nw::ut::internal::LinkListNode* next = mWaveSoundInstanceManager.mFreeList.mNode.mNext;
                while (next != &mWaveSoundInstanceManager.mFreeList.mNode) {
                    field<s32>(next, 0xD0) = (s32)&mWaveSoundLoaderManager;
                    next = next->mNext;
                }
                nw::snd::internal::driver::SoundThread::getInstance()->registerPlayerCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&mWaveSoundLoaderManager);
                return true;
            }
        }
    }
    return false;
}

// Makes the sound players in the buffer, and for each as many heaps as it can play sounds.
bool nw::snd::SoundArchivePlayer::setupSoundPlayer(nw::snd::SoundArchive* archive, void** buffer, void* bufferEnd)
{
    nw::snd::PlayerInfo playerInfo;
    void* newPlayer;
    void* newHeap;
    if (((s32)*buffer & 0x1F) == 0) {
        u32 playerCount_ = archive->getPlayerCount();
        void* buffer2 = *buffer;
        s32 playerBufferEnd = (s32)((u8*)buffer2 + ((s32)((playerCount_ * 7 + (playerCount_ << 4)) * 4) + 0x1F & ~0x1F));
        if (playerBufferEnd - (s32)bufferEnd <= 0) {
            *buffer = (void*)playerBufferEnd;
            mSoundPlayerCount = playerCount_;
            s32 i = 0;
            mSoundPlayers = (nw::snd::SoundPlayer*)buffer2;
            if ((s32)playerCount_ != 0) {
                do {
                    if (!buffer2) {
                        newPlayer = NULL;
                    } else {
                        new (buffer2) nw::snd::SoundPlayer();
                        newPlayer = buffer2;
                    }
                    playerInfo.mPlayableSoundCount = 0;
                    void* player = newPlayer;
                    playerInfo.mHeapSize = 0;
                    if (archive->readPlayerInfo(i | 0x4000000, &playerInfo)) {
                        ((nw::snd::SoundPlayer*)player)->setPlayableSoundCount(playerInfo.mPlayableSoundCount);
                        if ((s32)playerInfo.mHeapSize != 0) {
                            s32 playableSoundCount = playerInfo.mPlayableSoundCount;
                            for (s32 j = 0; playableSoundCount > j; j++) {
                                void* buffer3 = *buffer;
                                u32 heapSize = playerInfo.mHeapSize;
                                if (((s32)buffer3 & 0x1F) != 0) return false;
                                s32 heapObjectEnd = (s32)((u8*)buffer3 + 0x43) & ~0x1F;
                                if (heapObjectEnd - (s32)bufferEnd > 0) return false;
                                *buffer = (void*)heapObjectEnd;
                                if (!buffer3) {
                                    newHeap = NULL;
                                } else {
                                    new (buffer3) nw::snd::internal::PlayerHeap();
                                    newHeap = buffer3;
                                }
                                void* heapBuffer = (void*)((s32)((u8*)*buffer + 0x1F) & ~0x1F);
                                s32 heapBufferEnd = (s32)((u8*)heapBuffer + heapSize + 0x1F) & ~0x1F;
                                *buffer = heapBuffer;
                                if (heapBufferEnd - (s32)bufferEnd > 0) return false;
                                *buffer = (void*)heapBufferEnd;
                                s32 isCreated = ((nw::snd::internal::PlayerHeap*)newHeap)->create(heapBuffer, heapSize);
                                if (isCreated == 0) return false;
                                void* heap = newHeap;
                                if (!heap) return false;
                                ((nw::snd::SoundPlayer*)player)->appendPlayerHeap((nw::snd::internal::PlayerHeap*)heap);
                                playableSoundCount = playerInfo.mPlayableSoundCount;
                            }
                            field<s32>(player, 0x34) = playableSoundCount;
                        }
                    }
                    i++;
                    buffer2 = (u8*)buffer2 + 0x5C;
                } while ((u32)i < playerCount_);
            }
            return true;
        }
    }
    return false;
}

s32 nw::snd::SoundArchivePlayer::setupSound(nw::snd::SoundHandle* handle, u32 soundId, bool isHeld, nw::snd::StartInfo* startInfo)
{
    return (u8)setupSoundImpl(handle, soundId, NULL, NULL, isHeld, startInfo);
}

// Divides the buffer between the sequence sounds and their loaders.
bool nw::snd::SoundArchivePlayer::setupSequenceSound(s32 count, void** buffer, void* bufferEnd)
{
    void* p3;
    void* buffer2 = *buffer;
    if (((s32)buffer2 & 0x1F) == 0) {
        s32 soundBufferSize = count * 0x2D8 + 0x1F & ~0x1F;
        s32 soundBufferEnd = (s32)((u8*)buffer2 + soundBufferSize);
        if (soundBufferEnd - (s32)bufferEnd <= 0) {
            s32 i = 0;
            void* p = buffer2;
            s32 soundCount = (u32)(s32)((join(0x2D02D02D, 0) + (s64)((u64)(u32)soundBufferSize * (u32)0x2D02D02D)) >> 32) >> 7;
            s32 v4 = soundCount;
            s32 v5 = 0;
            if ((u32)v4 > (u32)v5) {
                do {
                    void* p2 = buffer2;
                    if (!p2) {
                        p3 = NULL;
                    } else {
                        new (p2) nw::snd::internal::SequenceSound(&mSequenceSoundInstanceManager);
                        p3 = p2;
                    }
                    mSequenceSoundInstanceManager.mFreeList.insert(&mSequenceSoundInstanceManager.mFreeList.mNode, (nw::ut::internal::LinkListNode*)((u8*)p3 + 0xF4));
                    i++;
                    v4 = i;
                    v5 = soundCount;
                    buffer2 = (u8*)buffer2 + 0x2D8;
                } while ((u32)v4 < (u32)v5);
            }
            s32 loaderAddress = soundBufferEnd;
            mSequenceSoundInstanceManager.mBuffer = p;
            mSequenceSoundInstanceManager.mBufferSize = soundBufferSize;
            *buffer = (void*)soundBufferEnd;
            s32 loaderBufferSize = count * 0x88 + 0x1F & ~0x1F;
            if (soundBufferEnd + loaderBufferSize - (s32)bufferEnd <= 0) {
                s32 j = 0;
                s32 loaderBuffer = loaderAddress;
                s32 loaderCount = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xF0F0F0F1 * (u32)loaderBufferSize)) >> 32) >> 7;
                s32 v13 = loaderCount;
                s32 v14 = 0;
                if ((u32)v13 > (u32)v14) {
                    do {
                        nw::snd::internal::Task* task = (nw::snd::internal::Task*)loaderAddress;
                        if (task) {
                            new (task) nw::snd::internal::driver::SequenceSoundLoader();
                            field<s32>(task, 0x28) = -1;
                            field<s32>(task, 0x2C) = 0;
                            __aeabi_vec_ctor_nocookie_nodtor((u8*)task + 0x30, (void*)&func_0040FA70, 8, 4);
                            nw::snd::internal::Task* task2 = task;
                            field<s32>(task, 0x50) = 0;
                            field<s32>(task, 0x54) = 0;
                            field<s32>(task, 0x64) = 0;
                            field<u8>(task, 0x74) = 0;
                            field<s32>(task, 0x58) = 0;
                            field<s32>(task, 0x68) = 0;
                            field<u8>(task, 0x75) = 0;
                            field<s32>(task, 0x5C) = 0;
                            field<s32>(task, 0x6C) = 0;
                            field<u8>(task, 0x76) = 0;
                            field<s32>(task, 0x60) = 0;
                            field<s32>(task, 0x70) = 0;
                            field<u8>(task, 0x77) = 0;
                            field<s32>(task2, 0x80) = 0;
                            task = task2;
                            field<s32>(task2, 0x84) = 0;
                        }
                        mSequenceSoundLoaderManager.mFreeList.insert(&mSequenceSoundLoaderManager.mFreeList.mNode, (nw::ut::internal::LinkListNode*)((u8*)task + 0x80));
                        j++;
                        v13 = j;
                        v14 = loaderCount;
                        loaderAddress += 0x88;
                    } while ((u32)v13 < (u32)v14);
                }
                mSequenceSoundLoaderManager.mBuffer = (void*)loaderBuffer;
                mSequenceSoundLoaderManager.mBufferSize = loaderBufferSize;
                *buffer = (void*)(soundBufferEnd + loaderBufferSize);
                nw::ut::internal::LinkListNode* next = mSequenceSoundInstanceManager.mFreeList.mNode.mNext;
                while (next != &mSequenceSoundInstanceManager.mFreeList.mNode) {
                    field<s32>(next, 0x1A4) = (s32)&mSequenceSoundLoaderManager;
                    next = next->mNext;
                }
                nw::snd::internal::driver::SoundThread::getInstance()->registerPlayerCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&mSequenceSoundLoaderManager);
                return true;
            }
        }
    }
    return false;
}

// If the sound's data is not loaded and its player has a heap, a task loads it first.
s32 nw::snd::SoundArchivePlayer::prepareWaveSoundImpl(nw::snd::internal::WaveSound* sound, nw::snd::SoundInfo* soundInfo, nw::snd::WaveSoundInfo* waveSoundInfo, s32 startOffsetType, s32 startOffset, nw::snd::StartInfoWaveSound* externalInfo)
{
    nw::snd::internal::driver::WaveSoundLoaderArg loaderArg;
    s32 waveSoundItem[2];
    nw::snd::internal::driver::WaveSoundStartInfo driverStartInfo;
    s32 result;
    s32 driverOffsetType;
    s32 hookWaveSoundData;
    void* waveSoundData;
    s32 hookWaveArchiveData;
    s32 v = 0;
    void* waveFile = (void*)v;
    s32 v2 = startOffset;
    s32 playerHeapCount = sound->mSoundPlayer->mPlayerHeapCount;
    if (playerHeapCount != 0) playerHeapCount = 1;
    s32 hasPlayerHeap = playerHeapCount;
    if (mSoundArchiveFilesHook) {
        const char* itemLabel = mSoundArchive->getItemLabel(sound->mSoundId);
        if (itemLabel) {
            nw::snd::SoundArchiveFilesHook* soundArchiveFilesHook = mSoundArchiveFilesHook;
            if (!soundArchiveFilesHook->mIsEnabled) {
                hookWaveSoundData = 0;
            } else {
                hookWaveSoundData = vcall<s32>(soundArchiveFilesHook, 0x10, (s32)itemLabel, (s32)"wsd", (s32)"bxwsd");
            }
            waveSoundData = (void*)hookWaveSoundData;
            nw::snd::SoundArchiveFilesHook* soundArchiveFilesHook2 = mSoundArchiveFilesHook;
            if (!soundArchiveFilesHook2->mIsEnabled) {
                hookWaveArchiveData = 0;
            } else {
                hookWaveArchiveData = vcall<s32>(soundArchiveFilesHook2, 0x10, (s32)itemLabel, (s32)"wsd", (s32)"bxwar");
            }
            void* waveArchiveData = (void*)hookWaveArchiveData;
            if (waveSoundData && waveArchiveData) {
                nw::snd::internal::WaveArchiveFileReader waveArchiveReader(waveArchiveData, false);
                waveFile = waveArchiveReader.getWaveFile(waveSoundInfo->mIndex);
                if (waveFile) goto L49;
            }
        }
    }
    waveSoundData = mSoundDataManager->getFileAddress(soundInfo->mFileId);
L49:;
    ((nw::snd::internal::LoadItemInfo*)waveSoundItem)->mItemId = sound->mSoundId;
    ((nw::snd::internal::LoadItemInfo*)waveSoundItem)->mAddress = waveSoundData;
    if (!waveSoundData) {
        if (hasPlayerHeap == 0) {
            result = 7;
            return result;
        }
    } else {
        if (waveFile) goto L69;
        if (externalInfo) {
            waveFile = externalInfo->mWaveFile;
        } else {
            nw::snd::SoundDataManager* soundDataManager = mSoundDataManager;
            waveFile = nw::snd::internal::findWaveSoundWaveFile(waveSoundData, waveSoundInfo->mIndex, mSoundArchive, soundDataManager ? &soundDataManager->mSoundArchiveLoader : NULL);
        }
        if (waveFile) goto L69;
        if (hasPlayerHeap == 0) {
            result = 8;
            return result;
        }
    }
    v = 1;
L69:;
    if (startOffsetType == 0) {
        driverOffsetType = 1;
    } else if (startOffsetType != 1 && startOffsetType == 2) {
        driverOffsetType = 0;
    } else {
        driverOffsetType = 0;
        v2 = driverOffsetType;
    }
    u32 index = waveSoundInfo->mIndex;
    driverStartInfo.mStartOffsetType = driverOffsetType;
    driverStartInfo.mIndex = index;
    driverStartInfo.mStartOffset = v2;
    if (v == 0) {
        sound->prepare(waveSoundData, waveFile, &driverStartInfo, externalInfo ? externalInfo->mWaveType : 0);
    } else {
        nw::snd::SoundPlayer* soundPlayer = sound->mSoundPlayer;
        nw::snd::SoundDataManager* soundDataManager2 = mSoundDataManager;
        loaderArg.mSoundArchive = mSoundArchive;
        loaderArg.mSoundDataManager = soundDataManager2;
        loaderArg.mWaveSoundFile = ((nw::snd::internal::LoadItemInfo*)waveSoundItem);
        loaderArg.mSoundPlayer = soundPlayer;
        sound->registerDataLoadTask(&loaderArg, &driverStartInfo);
    }
    sound->setChannelPriority(waveSoundInfo->mChannelPriority, waveSoundInfo->mIsReleasePriorityFix);
    result = 0;
    return result;
}

// Picks a sound object of the right type, throwing out one of lower priority if none is free, and prepares it to play.
s32 nw::snd::SoundArchivePlayer::setupSoundImpl(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::internal::AmbientInfo* ambientInfo, nw::snd::SoundActor* actor, bool holdFlag, nw::snd::StartInfo* startInfo)
{
    nw::snd::SoundInfo soundInfo;
    s32 loopInfo[5];
    s32 typeInfo[17];
    nw::snd::internal::BasicSound* sound;
    nw::snd::internal::AmbientInfo* ambientInfo2;
    nw::ut::internal::LinkListNode* linkListNode;
    s32 v14;
    s32 v27;
    s32 streamAmbientPriority;
    s32 streamPriority;
    nw::ut::internal::LinkListNode* next4;
    nw::snd::internal::AmbientInfo* ambientInfo3;
    s32 v30;
    s32 result;
    nw::snd::SoundArchive* soundArchive = mSoundArchive;
    if (!soundArchive || !soundArchive->isAvailable()) return 0xB;
    if (handle->mSound) handle->detachSound();
    bool v2 = mSoundArchive->readSoundInfo(soundId, &soundInfo);
    if (v2) {
        s32 startOffsetType = 0;
        s32 startOffset = 0;
        u32 playerId = soundInfo.mPlayerId;
        nw::snd::StartInfoSequenceSound* startInfoSequenceSound = NULL;
        field<s32>(loopInfo, 0xC) = soundInfo.mPlayerPriority;
        s32 actorPlayerId = soundInfo.mActorPlayerId;
        field<s32>(typeInfo, 0x40) = (s32)startInfoSequenceSound;
        s32 actorPlayerId_ = actorPlayerId;
        field<s32>(typeInfo, 0x0) = (s32)startInfoSequenceSound;
        if (startInfo) {
            u32 enableFlags = startInfo->mEnableFlags;
            if ((s32)(enableFlags & 1) != 0) {
                startOffsetType = startInfo->mStartOffsetType;
                startOffset = startInfo->mStartOffset;
            }
            if ((s32)(enableFlags & 4) != 0) field<s32>(loopInfo, 0xC) = startInfo->mPlayerPriority;
            if ((s32)(enableFlags & 2) != 0) playerId = startInfo->mPlayerId;
            if ((s32)(enableFlags & 8) != 0) actorPlayerId_ = startInfo->mActorPlayerId;
            if ((s32)(enableFlags & 16) != 0) startInfoSequenceSound = &startInfo->mSequenceSoundInfo;
            if ((s32)(enableFlags & 32) != 0) field<s32>(typeInfo, 0x40) = (s32)&startInfo->mStreamFilePath;
            if ((s32)(enableFlags & 64) != 0) field<s32>(typeInfo, 0x0) = (s32)&startInfo->mWaveFile;
        }
        s32 priority = field<s32>(loopInfo, 0xC);
        s32 ambientPriority_ = 0;
        if (holdFlag) priority--;
        if (ambientInfo) ambientPriority_ = nw::snd::internal::BasicSound::getAmbientPriority(ambientInfo, soundId);
        field<s32>(typeInfo, 0x10) = priority + ambientPriority_;
        s32 startPriority = usat<7>(priority + ambientPriority_);
        nw::snd::internal::ExternalSoundPlayer* externalSoundPlayer = NULL;
        if (actor) {
            s32 v10 = actorPlayerId_;
            if ((u32)v10 < 4) {
                nw::snd::internal::ExternalSoundPlayer* externalSoundPlayer2 = &actor->mActorPlayers[v10];
                externalSoundPlayer = externalSoundPlayer2;
                if (externalSoundPlayer2) goto L55;
            }
            return 0xE;
        }
    L55:;
        nw::snd::SoundPlayer* soundPlayer = &mSoundPlayers[(playerId & 0xFFFFFF)];
        field<s32>(typeInfo, 0xC) = (s32)soundPlayer;
        bool v11 = soundPlayer->canPlaySound(startPriority);
        if (!v11 || (externalSoundPlayer && !externalSoundPlayer->canPlaySound(startPriority))) return 1;
        nw::snd::internal::BasicSound* basicSound = NULL;
        field<s32>(loopInfo, 0x4) = (s32)basicSound;
        nw::snd::internal::BasicSound* basicSound2 = basicSound;
        s32 soundType = mSoundArchive->getSoundType(soundId);
        if (soundType == 1) {
            field<s32>(typeInfo, 0x4) = priority;
            s32 sequenceAmbientPriority = ambientPriority_;
            field<s32>(loopInfo, 0x10) = soundId;
            s32 v13 = field<s32>(typeInfo, 0x10);
            field<s32>(loopInfo, 0x0) = (s32)ambientInfo;
            for (;;) {
                if ((s32)mSequenceSoundInstanceManager.mFreeList.mCount != 0) {
                    nw::ut::internal::LinkListNode* next = mSequenceSoundInstanceManager.mFreeList.mNode.mNext;
                    sound = (nw::snd::internal::BasicSound*)((u8*)next + -0xF4);
                    mSequenceSoundInstanceManager.mFreeList.eraseNode(next);
                    if (!sound) continue;
                    break;
                }
                if ((s32)mSequenceSoundInstanceManager.mPriorityList.mCount != 0) {
                    nw::snd::internal::BasicSound* basicSound4 = (nw::snd::internal::BasicSound*)((u8*)mSequenceSoundInstanceManager.mPriorityList.mNode.mNext + -0xF4);
                    linkListNode = &basicSound4->mPriorityLink;
                    v14 = 0xF4;
                    if ((u32)(s32)linkListNode != (u32)v14) {
                        linkListNode = (nw::ut::internal::LinkListNode*)usat<7>(basicSound4->mAmbientParam.mPriority + basicSound4->mPriority);
                        v14 = usat<7>(v13);
                        if ((s32)linkListNode <= v14) {
                            basicSound4->stop(0);
                            continue;
                        }
                    }
                    sound = NULL;
                    goto LBB;
                }
                sound = NULL;
            LB2:;
                if (!sound) return 0xD;
                sound->mSoundId = field<s32>(loopInfo, 0x10);
                ambientInfo2 = (nw::snd::internal::AmbientInfo*)field<s32>(loopInfo, 0x0);
                linkListNode = (nw::ut::internal::LinkListNode*)ambientInfo2;
                v14 = 0;
                if ((u32)(s32)linkListNode != (u32)v14) sound->setAmbientInfo(ambientInfo2);
            LBB:;
                basicSound = sound;
                if (!basicSound) return 0xD;
                goto L166;
            }
            sound->initialize();
            sound->setPriority(field<s32>(typeInfo, 0x4), sequenceAmbientPriority);
            nw::ut::internal::LinkListNode* next2 = mSequenceSoundInstanceManager.mPriorityList.mNode.mNext;
            while (next2 != &mSequenceSoundInstanceManager.mPriorityList.mNode) {
                s32 otherSequencePriority = 0x7F;
                s32 v22 = field<u8>(next2, -0x5B) + field<s32>(next2, -0xA4);
                if (v22 <= 0x7F) otherSequencePriority = v22 >= 0 ? v22 : 0;
                if (otherSequencePriority > usat<7>(v13)) break;
                next2 = next2->mNext;
            }
            mSequenceSoundInstanceManager.mPriorityList.insert(next2, &sound->mPriorityLink);
            goto LB2;
        }
        if (soundType != 2) {
            if (soundType != 3) return 3;
            field<s32>(typeInfo, 0x4) = ambientPriority_;
            field<s32>(typeInfo, 0x8) = priority;
            s32 v43 = usat<7>(field<s32>(typeInfo, 0x10));
            for (;;) {
                if ((s32)mWaveSoundInstanceManager.mFreeList.mCount != 0) {
                    nw::ut::internal::LinkListNode* next6 = mWaveSoundInstanceManager.mFreeList.mNode.mNext;
                    sound = (nw::snd::internal::BasicSound*)((u8*)next6 + -0xF4);
                    mWaveSoundInstanceManager.mFreeList.eraseNode(next6);
                    if (!sound) continue;
                    break;
                }
                if ((s32)mWaveSoundInstanceManager.mPriorityList.mCount != 0) {
                    nw::ut::internal::LinkListNode* next5 = mWaveSoundInstanceManager.mPriorityList.mNode.mNext;
                    if ((u32)(s32)next5 == (u32)0xF4 || usat<7>(field<u8>(next5, -0x5B) + field<s32>(next5, -0xA4)) > v43) {
                        sound = NULL;
                        goto L163;
                    }
                    ((nw::snd::internal::BasicSound*)((u8*)next5 + -0xF4))->stop(0);
                    continue;
                }
                sound = NULL;
            L15A:;
                if (!sound) return 0xD;
                sound->mSoundId = soundId;
                if (ambientInfo) sound->setAmbientInfo(ambientInfo);
            L163:;
                field<s32>(loopInfo, 0x4) = (s32)sound;
                if (!sound) return 0xD;
                goto L166;
            }
            sound->initialize();
            sound->setPriority(field<s32>(typeInfo, 0x8), field<s32>(typeInfo, 0x4));
            nw::ut::internal::LinkListNode* next7 = mWaveSoundInstanceManager.mPriorityList.mNode.mNext;
            while (next7 != &mWaveSoundInstanceManager.mPriorityList.mNode) {
                s32 otherWavePriority = 0x7F;
                s32 v51 = field<u8>(next7, -0x5B) + field<s32>(next7, -0xA4);
                if (v51 <= 0x7F) otherWavePriority = v51 >= 0 ? v51 : 0;
                if (otherWavePriority > v43) break;
                next7 = next7->mNext;
            }
            mWaveSoundInstanceManager.mPriorityList.insert(next7, &sound->mPriorityLink);
            goto L15A;
        }
        v27 = field<s32>(typeInfo, 0x10);
        streamAmbientPriority = ambientPriority_;
        field<s32>(typeInfo, 0x4) = soundId;
        streamPriority = priority;
        for (;;) {
            if ((s32)mStreamSoundInstanceManager.mFreeList.mCount != 0) {
                nw::ut::internal::LinkListNode* next3 = mStreamSoundInstanceManager.mFreeList.mNode.mNext;
                sound = (nw::snd::internal::BasicSound*)((u8*)next3 + -0xF4);
                mStreamSoundInstanceManager.mFreeList.eraseNode(next3);
                if (!sound) continue;
                break;
            }
            if ((s32)mStreamSoundInstanceManager.mPriorityList.mCount != 0) {
                nw::snd::internal::BasicSound* basicSound5 = (nw::snd::internal::BasicSound*)((u8*)mStreamSoundInstanceManager.mPriorityList.mNode.mNext + -0xF4);
                ambientInfo3 = (nw::snd::internal::AmbientInfo*)&basicSound5->mPriorityLink;
                v30 = 0xF4;
                if ((u32)(s32)ambientInfo3 != (u32)v30) {
                    ambientInfo3 = (nw::snd::internal::AmbientInfo*)usat<7>(basicSound5->mPriority + basicSound5->mAmbientParam.mPriority);
                    v30 = usat<7>(v27);
                    if ((s32)ambientInfo3 <= v30) {
                        basicSound5->stop(0);
                        continue;
                    }
                }
                sound = NULL;
                goto L10E;
            }
            sound = NULL;
        L105:;
            if (!sound) return 0xD;
            sound->mSoundId = field<s32>(typeInfo, 0x4);
            ambientInfo3 = ambientInfo;
            v30 = 0;
            if ((u32)(s32)ambientInfo3 != (u32)v30) sound->setAmbientInfo(ambientInfo);
        L10E:;
            basicSound2 = sound;
            if (!basicSound2) return 0xD;
            goto L166;
        }
        sound->initialize();
        sound->setPriority(streamPriority, streamAmbientPriority);
        next4 = mStreamSoundInstanceManager.mPriorityList.mNode.mNext;
        while (next4 != &mStreamSoundInstanceManager.mPriorityList.mNode) {
            s32 otherStreamPriority = 0x7F;
            s32 v38 = field<u8>(next4, -0x5B) + field<s32>(next4, -0xA4);
            if (v38 <= 0x7F) otherStreamPriority = v38 >= 0 ? v38 : 0;
            if (otherStreamPriority > usat<7>(v27)) break;
            next4 = next4->mNext;
        }
        mStreamSoundInstanceManager.mPriorityList.insert(next4, &sound->mPriorityLink);
        goto L105;
        return 0xD;
    L166:;
        bool v56 = ((nw::snd::SoundPlayer*)field<s32>(typeInfo, 0xC))->appendSound(sound);
        if (v56) {
            sound->setFrontBypass(soundInfo.mIsFrontBypass);
            if (startInfo && (s32)(startInfo->mEnableFlags & 0x100) != 0) sound->mStopCallback = startInfo->mStopCallback;
            nw::snd::SoundArchiveFilesHook* soundArchiveFilesHook = mSoundArchiveFilesHook;
            s32 isHookOff = 0;
            if (soundArchiveFilesHook && soundArchiveFilesHook->mIsEnabled) {
                const char* itemLabel = mSoundArchive->getItemLabel(soundId);
                nw::snd::SoundArchiveFilesHook* soundArchiveFilesHook2 = mSoundArchiveFilesHook;
                if (!soundArchiveFilesHook2->mIsEnabled || vcall<s32>(soundArchiveFilesHook2, 0x8, (s32)itemLabel) == 0) {
                    isHookOff = 1;
                    mSoundArchive->mParametersHook->mIsEnabled = false;
                    mSoundArchiveFilesHook->mIsEnabled = false;
                }
            }
            s32 soundType3 = mSoundArchive->getSoundType(soundId);
            if (soundType3 == 1) {
                field<s32>(typeInfo, 0x0) = 0;
                field<u8>(typeInfo, 0x18) = 0;
                field<s32>(typeInfo, 0x14) = 0;
                field<u8>(typeInfo, 0x19) = 0;
                field<s32>(typeInfo, 0x10) = -1;
                field<s32>(typeInfo, 0x4) = -1;
                field<s32>(typeInfo, 0x8) = -1;
                field<s32>(typeInfo, 0xC) = -1;
                bool v61 = mSoundArchive->readSequenceSoundInfo(soundId, (nw::snd::SequenceSoundInfo*)typeInfo);
                if (!v61) {
                    basicSound->finalize();
                    if (isHookOff == 0) return 3;
                    goto L1F8;
                }
                if (startInfoSequenceSound) {
                    u32 bankId0 = startInfoSequenceSound->mBankIds[0];
                    if ((s32)bankId0 != -1) field<s32>(typeInfo, 0x4) = bankId0;
                    u32 bankId1 = startInfoSequenceSound->mBankIds[1];
                    if ((s32)bankId1 != -1) field<s32>(typeInfo, 0x8) = bankId1;
                    u32 bankId2 = startInfoSequenceSound->mBankIds[2];
                    if ((s32)bankId2 != -1) field<s32>(typeInfo, 0xC) = bankId2;
                    u32 bankIds4 = startInfoSequenceSound->mBankIds[3];
                    if ((s32)bankIds4 != -1) field<s32>(typeInfo, 0x10) = bankIds4;
                }
                result = (u8)prepareSequenceSoundImpl((nw::snd::internal::SequenceSound*)basicSound, &soundInfo, (nw::snd::SequenceSoundInfo*)typeInfo, startOffsetType, startOffset, startInfoSequenceSound);
                if (result != 0) {
                    basicSound->finalize();
                    if (isHookOff == 0) return result;
                    goto L1EB;
                }
            } else if (soundType3 == 2) {
                field<u16>(typeInfo, 0x0) = 0;
                field<u16>(typeInfo, 0x2) = 0;
                __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)typeInfo + 4), (void*)&func_00408920, 0xD, 4);
                field<f32>(typeInfo, 0x38) = 1.0f;
                field<u8>(typeInfo, 0x3C) = 0x7F;
                field<u8>(typeInfo, 0x3F) = 0;
                field<u16>(typeInfo, 0x3D) = 0;
                bool v70 = mSoundArchive->readStreamSoundInfo(soundId, (nw::snd::StreamSoundInfo*)typeInfo);
                if (!v70) {
                    basicSound2->finalize();
                    if (isHookOff != 0) goto L1F8;
                    return 3;
                }
                field<u8>(loopInfo, 0x0) = 0;
                u8 v74 = field<u8>(typeInfo, 0x3F);
                nw::snd::StreamSoundInfo2* streamSoundInfo2 = NULL;
                field<s32>(loopInfo, 0x4) = 0;
                field<s32>(loopInfo, 0x8) = 0;
                if (v74 == 2) {
                    bool v75 = mSoundArchive->readStreamSoundInfo2(soundId, (nw::snd::StreamSoundInfo2*)loopInfo);
                    if (!v75) {
                        basicSound2->finalize();
                        if (isHookOff != 0) goto L1F8;
                        return 3;
                    }
                    streamSoundInfo2 = (nw::snd::StreamSoundInfo2*)loopInfo;
                }
                result = (u8)prepareStreamSoundImpl((nw::snd::internal::StreamSound*)basicSound2, &soundInfo, (nw::snd::StreamSoundInfo*)typeInfo, streamSoundInfo2, startOffsetType, startOffset, (void*)field<s32>(typeInfo, 0x40));
                if (result != 0) {
                    basicSound2->finalize();
                    if (isHookOff == 0) return result;
                    goto L1EB;
                }
            } else {
                if (soundType3 != 3) {
                    sound->finalize();
                    if (isHookOff == 0) return 3;
                    goto L1F8;
                }
                field<u8>(typeInfo, 0xC) = 0;
                field<s32>(typeInfo, 0x8) = 0;
                field<u8>(typeInfo, 0xD) = 0;
                bool v82 = mSoundArchive->readWaveSoundInfo(soundId, (nw::snd::WaveSoundInfo*)((s32)typeInfo + 4));
                if (!v82) {
                    vcall<void>(field<s32>(loopInfo, 0x4), 0x10);
                    if (isHookOff != 0) goto L1F8;
                    return 3;
                }
                result = (u8)prepareWaveSoundImpl((nw::snd::internal::WaveSound*)field<s32>(loopInfo, 0x4), &soundInfo, (nw::snd::WaveSoundInfo*)((s32)typeInfo + 4), startOffsetType, startOffset, (nw::snd::StartInfoWaveSound*)field<s32>(typeInfo, 0x0));
                if (result != 0) {
                    vcall<void>(field<s32>(loopInfo, 0x4), 0x10);
                    if (isHookOff != 0) goto L1EB;
                    return result;
                }
            }
            if (isHookOff != 0) {
                mSoundArchive->mParametersHook->mIsEnabled = true;
                mSoundArchiveFilesHook->mIsEnabled = true;
            }
            sound->setInitialVolume((f32)soundInfo.mVolume * 0.007874016f);
            sound->setPanMode(soundInfo.mPanMode);
            sound->setPanCurve(soundInfo.mPanCurve);
            if (externalSoundPlayer && !externalSoundPlayer->appendSound(sound)) goto L29E;
            if (actor) sound->mSoundActor = actor;
            if (holdFlag) sound->setPlayerPriority(field<s32>(loopInfo, 0xC));
            handle->attachSound(sound);
            return 0;
        L1EB:;
            mSoundArchive->mParametersHook->mIsEnabled = true;
            mSoundArchiveFilesHook->mIsEnabled = true;
            return result;
        L1F8:;
            mSoundArchive->mParametersHook->mIsEnabled = true;
            mSoundArchiveFilesHook->mIsEnabled = true;
            return 3;
        }
    L29E:;
        sound->finalize();
        return 0xFF;
    }
    return 3;
}

s32 nw::snd::SoundArchivePlayer::prepareStreamSoundImpl(nw::snd::internal::StreamSound* sound, nw::snd::SoundInfo* soundInfo, nw::snd::StreamSoundInfo* streamSoundInfo, nw::snd::StreamSoundInfo2* streamSoundInfo2, s32 startOffsetType, s32 startOffset, void* externalInfo)
{
    s32 bbc[34];
    s32 driverOffsetType;
    nw::snd::internal::ArchiveFileStream* fileStream;
    const char* externalPath;
    void* p3;
    s32 result;
    s32 driverStreamType;
    u8 streamType = streamSoundInfo->mStreamType;
    if (streamType == 1) {
        driverStreamType = 0;
    } else {
        if (streamType != 2) {
            result = 0xFF;
            return result;
        }
        driverStreamType = 1;
    }
    s32 v3 = (s32)((u8*)streamSoundInfo + 0x4);
    s32 v4 = (s32)((u8*)streamSoundInfo + 0x6);
    field<s32>(bbc, 0x34) = (s32)((u8*)streamSoundInfo + 0x7);
    s32 v5 = driverStreamType;
    field<s32>(bbc, 0x38) = (s32)bbc + 3;
    s32 v6 = (s32)bbc;
    field<s32>(bbc, 0x3C) = (s32)((u8*)streamSoundInfo + 0xE);
    field<s32>(bbc, 0x40) = v6 + 0xA;
    field<s32>(bbc, 0x44) = (s32)((u8*)streamSoundInfo + 0x8);
    field<s32>(bbc, 0x48) = v6 + 4;
    field<s32>(bbc, 0x4C) = (s32)((u8*)streamSoundInfo + 0x9);
    field<s32>(bbc, 0x50) = v6 + 5;
    field<s32>(bbc, 0x60) = v6 + 7;
    field<s32>(bbc, 0x6C) = (s32)((u8*)streamSoundInfo + 0xD);
    field<s32>(bbc, 0x70) = v6 + 9;
    s32 v7 = (s32)((u8*)streamSoundInfo + 0x10);
    field<s32>(bbc, 0x54) = (s32)((u8*)streamSoundInfo + 0xA);
    s32 v8 = v6 + 6;
    s32 v9 = v6 + 8;
    s32 v10 = v6 + 0xB;
    s32 i = 4;
    s32 v11 = (s32)((u8*)streamSoundInfo + 0x5);
    s32 v12 = (s32)bbc + 1;
    s32 v13 = (s32)bbc + 2;
    s32 v14 = (s32)((u8*)streamSoundInfo + 0xB);
    s32 v15 = (s32)((u8*)streamSoundInfo + 0xC);
    s32 v16 = (s32)((u8*)streamSoundInfo + 0xF);
    field<s32>(bbc, 0x80) = v6 + 0xC;
    do {
        i--;
        field<u8>(v6, 0x0) = field<u8>(v3, 0x0);
        u8 v17 = field<u8>(v11, 0x0);
        v6 += 0xD;
        v11 += 0xD;
        field<u8>(v12, 0x0) = v17;
        v12 += 0xD;
        field<u8>(v13, 0x0) = field<u8>(v4, 0x0);
        v13 += 0xD;
        field<u8>(field<s32>(bbc, 0x38), 0x0) = field<u8>(field<s32>(bbc, 0x34), 0x0);
        field<u8>(field<s32>(bbc, 0x40), 0x0) = field<u8>(field<s32>(bbc, 0x3C), 0x0);
        v3 += 0xD;
        field<u8>(field<s32>(bbc, 0x48), 0x0) = field<u8>(field<s32>(bbc, 0x44), 0x0);
        field<u8>(field<s32>(bbc, 0x50), 0x0) = field<u8>(field<s32>(bbc, 0x4C), 0x0);
        v4 += 0xD;
        field<u8>(v8, 0x0) = field<u8>(field<s32>(bbc, 0x54), 0x0);
        field<s32>(bbc, 0x34) += 0xD;
        field<u8>(field<s32>(bbc, 0x60), 0x0) = field<u8>(v14, 0x0);
        field<s32>(bbc, 0x38) += 0xD;
        field<u8>(v9, 0x0) = field<u8>(v15, 0x0);
        field<s32>(bbc, 0x3C) += 0xD;
        field<s32>(bbc, 0x40) += 0xD;
        u8 v18 = field<u8>(field<s32>(bbc, 0x6C), 0x0);
        field<s32>(bbc, 0x44) += 0xD;
        field<s32>(bbc, 0x48) += 0xD;
        field<u8>(field<s32>(bbc, 0x70), 0x0) = v18;
        s32 v19 = field<s32>(bbc, 0x50);
        field<s32>(bbc, 0x4C) += 0xD;
        u8 v20 = field<u8>(v16, 0x0);
        field<s32>(bbc, 0x50) = v19 + 0xD;
        field<s32>(bbc, 0x54) += 0xD;
        v8 += 0xD;
        v14 += 0xD;
        field<s32>(bbc, 0x60) += 0xD;
        field<u8>(v10, 0x0) = v20;
        v10 += 0xD;
        u8 v21 = field<u8>(v7, 0x0);
        v7 += 0xD;
        v15 += 0xD;
        field<s32>(bbc, 0x6C) += 0xD;
        v9 += 0xD;
        v16 += 0xD;
        field<s32>(bbc, 0x70) += 0xD;
        field<u8>(field<s32>(bbc, 0x80), 0x0) = v21;
        field<s32>(bbc, 0x80) += 0xD;
    } while (i != 0);
    u32 loopEndFrame = -1;
    bool isLoop = false;
    u32 loopStartFrame = isLoop;
    if (streamSoundInfo2) {
        isLoop = streamSoundInfo2->mIsLoop;
        if (isLoop) {
            loopStartFrame = streamSoundInfo2->mLoopStartFrame;
            loopEndFrame = streamSoundInfo2->mLoopEndFrame;
        }
    }
    s32 v22 = isLoop;
    u32 v23 = loopStartFrame;
    u32 v24 = loopEndFrame;
    u8 v25 = streamSoundInfo->mMainSend;
    sound->setup(&mStreamBufferPool, streamSoundInfo->mAllocChannelCount, streamSoundInfo->mAllocTrackFlags, streamSoundInfo->mPitch, bbc, v5, v22, v23, v24, v25, &streamSoundInfo->mFxSend[0]);
    if (startOffsetType == 0) {
        driverOffsetType = 1;
    } else if (startOffsetType != 1 && startOffsetType == 2) {
        driverOffsetType = 0;
    } else {
        driverOffsetType = 0;
        startOffset = driverOffsetType;
    }
    nw::snd::SoundArchiveFilesHook* soundArchiveFilesHook = mSoundArchiveFilesHook;
    if (soundArchiveFilesHook) {
        const char* p = mSoundArchive->getItemLabel(sound->mSoundId);
        if (soundArchiveFilesHook->mIsEnabled) {
            fileStream = (nw::snd::internal::ArchiveFileStream*)vcall<s32>(soundArchiveFilesHook, 0xC, (s32)((u8*)sound + 0x2A2C), 0x200, (s32)p, (s32)"bxstm", v5, v22, v23, v24, v25, (s32)streamSoundInfo->mFxSend);
            if (fileStream) goto L111;
        }
    }
    externalPath = externalInfo ? (const char*)field<s32>(externalInfo, 0x0) : NULL;
    p3 = (void*)field<s32>(sound, 0x2C30);
    if (p3) {
        s32 v30 = field<s32>(sound, 0x2C34);
        if (v30 != 0) {
            fileStream = mSoundArchive->openFileStream(soundInfo->mFileId, (u8*)sound + 0x2A2C, 0x200, p3, v30, externalPath, 0);
            goto L111;
        }
    }
    fileStream = mSoundArchive->openFileStream(soundInfo->mFileId, (u8*)sound + 0x2A2C, 0x200, NULL, 0, externalPath, 0);
L111:;
    sound->prepare(driverOffsetType, startOffset, fileStream);
    sound->setInitialVolume((f32)soundInfo->mVolume * 0.007874016f);
    sound->setPanMode(soundInfo->mPanMode);
    sound->setPanCurve(soundInfo->mPanCurve);
    result = 0;
    return result;
}

// If data is not loaded and the sound's player has a heap, a task loads it first.
s32 nw::snd::SoundArchivePlayer::prepareSequenceSoundImpl(nw::snd::internal::SequenceSound* sound, nw::snd::SoundInfo* soundInfo, nw::snd::SequenceSoundInfo* sequenceSoundInfo, s32 startOffsetType, s32 startOffset, nw::snd::StartInfoSequenceSound* externalInfo)
{
    s32 sequenceReader[4];
    s32 banks[8];
    s32 files[10];
    s32* b90 = &files[4];
    s32 waveArchives[9];
    u32 sequenceOffset;
    s32 isLoadIndividual[1];
    u32 allocTrackFlags;
    s32 sequenceItem[2];
    nw::snd::internal::driver::SequenceSoundStartInfo driverStartInfo;
    s32 result;
    s32 hookBankFile;
    s32 waveArchiveFile;
    u32 bankIds;
    s32 driverOffsetType;
    void* p = NULL;
    if (mSoundArchiveFilesHook) {
        const char* itemLabel = mSoundArchive->getItemLabel(sound->mSoundId);
        if (itemLabel) {
            nw::snd::SoundArchiveFilesHook* soundArchiveFilesHook = mSoundArchiveFilesHook;
            s32 v = 0;
            if (soundArchiveFilesHook->mIsEnabled) {
                field<s32>(sequenceReader, 0x0) = v;
                v = vcall<s32>(soundArchiveFilesHook, 0x10, (s32)itemLabel, (s32)"seq", (s32)"bxseq");
            }
            p = (void*)v;
        }
    }
    sequenceOffset = sequenceSoundInfo->mStartOffset;
    allocTrackFlags = sequenceSoundInfo->mAllocTrackFlags;
    if (!p) {
        p = mSoundDataManager->getFileAddress(soundInfo->mFileId);
        if (externalInfo) {
            void* sequenceFile = externalInfo->mSequenceFile;
            if (sequenceFile) p = sequenceFile;
            new (sequenceReader) nw::snd::internal::SequenceSoundFileReader(p);
            const char* startLabel = externalInfo->mStartLabel;
            if (startLabel) {
                if (!((nw::snd::internal::SequenceSoundFileReader*)sequenceReader)->getOffsetByLabel(startLabel, &sequenceOffset)) {
                    result = 0xF;
                    return result;
                }
                sequenceOffset = nw::snd::internal::driver::MmlParser::parseAllocTrack((void*)field<s32>(sequenceReader, 0x4), sequenceOffset, &allocTrackFlags);
            }
        }
    }
    s32 playerHeapCount = sound->mSoundPlayer->mPlayerHeapCount;
    if (playerHeapCount != 0) playerHeapCount = 1;
    field<s32>(sequenceReader, 0xC) = playerHeapCount;
    field<s32>(b90, 0x4) = 0;
    ((nw::snd::internal::LoadItemInfo*)sequenceItem)->mItemId = -1;
    ((nw::snd::internal::LoadItemInfo*)sequenceItem)->mAddress = NULL;
    __aeabi_vec_ctor_nocookie_nodtor(banks, (void*)&func_0040FA70, 8, 4);
    __aeabi_vec_ctor_nocookie_nodtor(waveArchives, (void*)&func_0040FA70, 8, 4);
    ((nw::snd::internal::LoadItemInfo*)sequenceItem)->mItemId = sound->mSoundId;
    ((nw::snd::internal::LoadItemInfo*)sequenceItem)->mAddress = p;
    if (!p) {
        if (field<s32>(sequenceReader, 0xC) == 0) {
            result = 5;
            return result;
        }
        field<s32>(b90, 0x4) = 1;
    }
    if (mSoundArchiveFilesHook) {
        const char* itemLabel2_ = mSoundArchive->getItemLabel(sound->mSoundId);
        if (itemLabel2_) {
            for (s32 i = 0; (u32)i < 4; i++) {
                if ((s32)sequenceSoundInfo->mBankIds[i] != -1) {
                    bool isEnabled = mSoundArchiveFilesHook->mIsEnabled;
                    if (!isEnabled) {
                        mSoundArchive->mParametersHook->mIsEnabled = true;
                        mSoundArchiveFilesHook->mIsEnabled = true;
                    }
                    nw::snd::SoundArchiveFilesHook* soundArchiveFilesHook2 = mSoundArchiveFilesHook;
                    if (!soundArchiveFilesHook2->mIsEnabled) {
                        hookBankFile = 0;
                    } else {
                        field<s32>(sequenceReader, 0x0) = i;
                        hookBankFile = vcall<s32>(soundArchiveFilesHook2, 0x10, (s32)itemLabel2_, (s32)"seq", (s32)"bxbnk");
                    }
                    s32 bankFile = hookBankFile;
                    nw::snd::SoundArchiveFilesHook* soundArchiveFilesHook3 = mSoundArchiveFilesHook;
                    if (!soundArchiveFilesHook3->mIsEnabled) {
                        waveArchiveFile = 0;
                    } else {
                        field<s32>(sequenceReader, 0x0) = i;
                        waveArchiveFile = vcall<s32>(soundArchiveFilesHook3, 0x10, (s32)itemLabel2_, (s32)"seq", (s32)"bxwar");
                    }
                    if (!isEnabled) {
                        mSoundArchive->mParametersHook->mIsEnabled = false;
                        mSoundArchiveFilesHook->mIsEnabled = false;
                    }
                    if (bankFile == 0 || waveArchiveFile == 0) {
                        field<s32>(banks, i * 8 + 0x4) = 0;
                        field<s32>(waveArchives, i * 8 + 0x4) = 0;
                    } else {
                        field<s32>(banks, i * 8 + 0x4) = bankFile;
                        field<s32>(waveArchives, i * 8 + 0x4) = waveArchiveFile;
                        field<u8>(isLoadIndividual, i) = 0;
                    }
                }
            }
        }
    }
    if (!externalInfo) {
        field<s32>(banks, 0x0) = sequenceSoundInfo->mBankIds[0];
        field<s32>(banks, 0x8) = sequenceSoundInfo->mBankIds[1];
        field<s32>(banks, 0x10) = sequenceSoundInfo->mBankIds[2];
        bankIds = sequenceSoundInfo->mBankIds[3];
    } else {
        field<s32>(banks, 0x0) = externalInfo->mBankIds[0];
        field<s32>(banks, 0x8) = externalInfo->mBankIds[1];
        field<s32>(banks, 0x10) = externalInfo->mBankIds[2];
        bankIds = externalInfo->mBankIds[3];
    }
    field<s32>(banks, 0x18) = bankIds;
    for (s32 j = 0; (u32)j < 4; j++) {
        if (!mSoundArchiveFilesHook || field<s32>(banks, j * 8 + 0x4) == 0 || field<s32>(waveArchives, j * 8 + 0x4) == 0) {
            s32 bank = (s32)banks + (j << 3);
            field<s32>(b90, 0x0) = -1;
            if (mSoundArchive->readBankInfo(field<s32>(bank, 0x0), b90)) {
                void* p6 = mSoundDataManager->getFileAddress(field<s32>(b90, 0x0));
                field<s32>(bank, 0x4) = (s32)p6;
                if (!p6) {
                    if (field<s32>(sequenceReader, 0xC) != 0) {
                        field<s32>(b90, 0x4) = 1;
                        break;
                    }
                } else {
                    s32 soundDataManager = (s32)mSoundDataManager;
                    if (soundDataManager != 0) soundDataManager += 0xC;
                    field<s32>(sequenceReader, 0x0) = soundDataManager;
                    switch (nw::snd::internal::findBankWaveArchive((nw::snd::internal::LoadItemInfo*)((s32)waveArchives + (j << 3)), (bool*)((s32)isLoadIndividual + j), p6, mSoundArchive, (nw::snd::internal::SoundArchiveLoader*)field<s32>(sequenceReader, 0x0)) + 2) {
                    case 0:
                        return 0x12;
                    case 1:
                        if (field<s32>(sequenceReader, 0xC) == 0) return 8;
                        break;
                    case 2: case 3:
                        goto L100;
                    case 4:
                        if (field<s32>(sequenceReader, 0xC) == 0) goto L100;
                        break;
                    default:
                        return 0xFF;
                    }
                    field<s32>(b90, 0x4) = 1;
                }
            }
        }
    L100:;
    }
    u8 channelPriority = sequenceSoundInfo->mChannelPriority;
    void* sequenceUserProcCallback = mSequenceUserProcCallback;
    void* sequenceUserProcCallbackArg = mSequenceUserProcCallbackArg;
    field<s32>(sequenceReader, 0x4) = sequenceSoundInfo->mIsReleasePriorityFix;
    field<s32>(sequenceReader, 0x0) = channelPriority;
    field<s32>(sequenceReader, 0x8) = (s32)sequenceUserProcCallback;
    field<s32>(sequenceReader, 0xC) = (s32)sequenceUserProcCallbackArg;
    sound->setup(mSequenceTrackAllocator, allocTrackFlags, &mSequenceCallback, field<s32>(sequenceReader, 0x0), field<s32>(sequenceReader, 0x4), (void*)field<s32>(sequenceReader, 0x8), (void*)field<s32>(sequenceReader, 0xC));
    if (startOffsetType == 0) {
        driverOffsetType = 1;
    } else {
        driverOffsetType = 0;
        if (startOffsetType != 1) startOffset = 0;
    }
    s32 isLoadNeeded = field<s32>(b90, 0x4);
    driverStartInfo.mStartOffsetType = driverOffsetType;
    s32 sequenceOffset2 = sequenceOffset;
    driverStartInfo.mStartOffset = startOffset;
    driverStartInfo.mSequenceOffset = sequenceOffset2;
    if (isLoadNeeded == 0) {
        s32 v20 = field<s32>(banks, 0x4);
        field<s32>(files, 0x0) = (s32)p;
        field<s32>(files, 0x4) = v20;
        field<s32>(b90, 0x4) = field<s32>(waveArchives, 0x4);
        field<u8>(b90, 0x14) = field<u8>(isLoadIndividual, 0x0);
        field<s32>(files, 0x8) = field<s32>(banks, 0xC);
        field<s32>(b90, 0x8) = field<s32>(waveArchives, 0xC);
        field<u8>(b90, 0x15) = field<u8>(isLoadIndividual, 0x1);
        field<s32>(files, 0xC) = field<s32>(banks, 0x14);
        field<s32>(b90, 0xC) = field<s32>(waveArchives, 0x14);
        field<u8>(b90, 0x16) = field<u8>(isLoadIndividual, 0x2);
        field<s32>(b90, 0x0) = field<s32>(banks, 0x1C);
        field<s32>(b90, 0x10) = field<s32>(waveArchives, 0x1C);
        field<u8>(b90, 0x17) = field<u8>(isLoadIndividual, 0x3);
        sound->prepare((nw::snd::internal::driver::SequenceSoundFileSet*)files, &driverStartInfo);
    } else {
        nw::snd::SoundPlayer* soundPlayer = sound->mSoundPlayer;
        field<s32>(sequenceReader, 0x0) = (s32)banks;
        field<s32>(sequenceReader, 0x4) = (s32)soundPlayer;
        new (files) nw::snd::internal::driver::SequenceSoundLoaderArg(mSoundArchive, mSoundDataManager, ((nw::snd::internal::LoadItemInfo*)sequenceItem), (nw::snd::internal::LoadItemInfo*)field<s32>(sequenceReader, 0x0), (nw::snd::SoundPlayer*)field<s32>(sequenceReader, 0x4));
        sound->registerDataLoadTask((nw::snd::internal::driver::SequenceSoundLoaderArg*)files, &driverStartInfo);
    }
    return 0;
}

bool nw::snd::SoundArchivePlayer::setupUserParamForBasicSound(void** buffer, void* bufferEnd, u32 userParamSize)
{
    s32 result;
    void* buffer2 = *buffer;
    if (((s32)buffer2 & 0x1F) == 0) {
        s32 alignedParamSize = (s32)userParamSize + 3 & ~3;
        nw::ut::internal::LinkListNode* next = mWaveSoundInstanceManager.mFreeList.mNode.mNext;
        while (next != &mWaveSoundInstanceManager.mFreeList.mNode) {
            field<s32>(next, -0xC) = (s32)buffer2;
            field<s32>(next, -0x8) = alignedParamSize;
            next = next->mNext;
            buffer2 = (u8*)buffer2 + alignedParamSize;
        }
        nw::ut::internal::LinkListNode* next2 = mSequenceSoundInstanceManager.mFreeList.mNode.mNext;
        while (next2 != &mSequenceSoundInstanceManager.mFreeList.mNode) {
            field<s32>(next2, -0xC) = (s32)buffer2;
            field<s32>(next2, -0x8) = alignedParamSize;
            next2 = next2->mNext;
            buffer2 = (u8*)buffer2 + alignedParamSize;
        }
        nw::ut::internal::LinkListNode* next3 = mStreamSoundInstanceManager.mFreeList.mNode.mNext;
        while (next3 != &mStreamSoundInstanceManager.mFreeList.mNode) {
            field<s32>(next3, -0xC) = (s32)buffer2;
            field<s32>(next3, -0x8) = alignedParamSize;
            next3 = next3->mNext;
            buffer2 = (u8*)buffer2 + alignedParamSize;
        }
        mSoundUserParamSize = alignedParamSize;
        if ((s32)((u8*)buffer2 + -(s32)bufferEnd) <= 0) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}

bool nw::snd::SoundArchivePlayer::setupMram(nw::snd::SoundArchive* archive, void* buffer, u32 size, u32 userParamSize)
{
    void* buffers[5];
    nw::snd::SoundArchivePlayerInfo playerInfo;
    nw::snd::internal::StreamSound* streamSound2;
    if (((s32)buffer & 0x1F) == 0) {
        buffers[0] = buffer;
        bool isOk = setupSoundPlayer(archive, (void**)buffers, (u8*)buffer + size);
        if (isOk) {
            if (archive->readSoundArchivePlayerInfo(&playerInfo)) {
                isOk = setupSequenceSound(playerInfo.mSequenceSoundCount, (void**)buffers, (u8*)buffer + size);
                if (!isOk) return isOk;
                isOk = setupWaveSound(playerInfo.mWaveSoundCount, (void**)buffers, (u8*)buffer + size);
                if (!isOk) return isOk;
                s32 streamSoundAddress = (s32)buffers[0];
                s32 streamSoundCount = playerInfo.mStreamSoundCount;
                if ((streamSoundAddress & 0x1F) != 0) return false;
                s32 streamSoundBufferSize = streamSoundCount * 0x2C38 + 0x1F & ~0x1F;
                buffers[2] = (void*)(streamSoundAddress + streamSoundBufferSize);
                if ((s32)(streamSoundAddress + streamSoundBufferSize - (s32)((u8*)buffer + size)) > 0) return false;
                s32 streamSoundBuffer = streamSoundAddress;
                s32 i = 0;
                s32 soundCount = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xB942C24F * (u32)streamSoundBufferSize)) >> 32) >> 0xD;
                s32 v9 = soundCount;
                s32 v10 = 0;
                if ((u32)v9 > (u32)v10) {
                    do {
                        nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)streamSoundAddress;
                        if (!streamSound) {
                            streamSound2 = NULL;
                        } else {
                            new (streamSound) nw::snd::internal::StreamSound(&mStreamSoundInstanceManager);
                            streamSound2 = streamSound;
                        }
                        mStreamSoundInstanceManager.mFreeList.insert(&mStreamSoundInstanceManager.mFreeList.mNode, &streamSound2->mPriorityLink);
                        i++;
                        v9 = i;
                        v10 = soundCount;
                        streamSoundAddress += 0x2C38;
                    } while ((u32)v9 < (u32)v10);
                }
                mStreamSoundInstanceManager.mBuffer = (void*)streamSoundBuffer;
                mStreamSoundInstanceManager.mBufferSize = streamSoundBufferSize;
                void* buffers3 = buffers[2];
                s32 sequenceTrackCount = playerInfo.mSequenceTrackCount;
                buffers[0] = buffers3;
                if (((s32)buffers3 & 0x1F) != 0) return false;
                s32 trackBufferSize = (sequenceTrackCount * 7 + (sequenceTrackCount << 5)) * 8 + 0x1F & ~0x1F;
                if ((s32)(s32)((u8*)buffers3 + trackBufferSize - (s32)buffer - size) > 0) return false;
                mMmlSequenceTrackAllocator.create(buffers3, trackBufferSize);
                buffers[0] = (u8*)buffers3 + trackBufferSize;
            }
            if ((s32)userParamSize != 0) {
                isOk = setupUserParamForBasicSound((void**)buffers, (u8*)buffer + size, userParamSize);
                if (!isOk) return isOk;
            }
            mSoundArchive = archive;
            mSetupBufferAddress = buffer;
            mSetupBufferSize = size;
            isOk = true;
        }
        return isOk;
    }
    return false;
}

nw::snd::SoundArchivePlayer::~SoundArchivePlayer()
{

}

void nw::snd::internal::BasicSound::setPriority(u8 priority, s32 ambientPriority)
{
    mAmbientParam.mPriority = ambientPriority;
    mPriority = priority;
}

void nw::snd::internal::BasicSound::setAmbientInfo(nw::snd::internal::AmbientInfo* ambientInfo)
{
    void* argAllocatorCallback = ambientInfo->mArgAllocatorCallback;
    nn::fnd::DateTimeParameters* dateTimeParameters = (nn::fnd::DateTimeParameters*)vcall<s32>(argAllocatorCallback, 0x8, ambientInfo->mArgSize);
    if (dateTimeParameters) {
        memcpy(dateTimeParameters, ambientInfo->mArg, ambientInfo->mArgSize);
        void* paramUpdateCallback = ambientInfo->mParamUpdateCallback;
        void* argUpdateCallback = ambientInfo->mArgUpdateCallback;
        void* argAllocatorCallback2 = ambientInfo->mArgAllocatorCallback;
        mAmbientInfo.mArgSize = ambientInfo->mArgSize;
        mAmbientInfo.mParamUpdateCallback = paramUpdateCallback;
        mAmbientInfo.mArgUpdateCallback = argUpdateCallback;
        mAmbientInfo.mArgAllocatorCallback = argAllocatorCallback2;
        mAmbientInfo.mArg = dateTimeParameters;
    }
}

void nw::snd::internal::BasicSound::detachSoundActor()
{
    mSoundActor = NULL;
}

void nw::snd::internal::BasicSound::setInitialVolume(f32 volume)
{
    if (volume < 0.0f) volume = 0.0f;
    mInitialVolume = volume;
}

void nw::snd::internal::BasicSound::setPlayerPriority(u8 priority)
{
    nw::snd::SoundPlayer* soundPlayer = mSoundPlayer;
    mPriority = priority;
    if (soundPlayer) soundPlayer->sortPriorityList(this);
    onUpdatePlayerPriority();
}

s32 nw::snd::internal::BasicSound::getAmbientPriority(nw::snd::internal::AmbientInfo* ambientInfo, u32 soundId)
{
    void* paramUpdateCallback = ambientInfo->mParamUpdateCallback;
    if (!paramUpdateCallback) return (s32)paramUpdateCallback;
    return vcall<s32>(paramUpdateCallback, 0xC, (s32)ambientInfo->mArg, soundId, (s32)ambientInfo);
}

bool nw::snd::internal::BasicSound::isAttachedGeneralHandle()
{
    s32 generalHandle = (s32)mGeneralHandle;
    if (generalHandle != 0) generalHandle = 1;
    return generalHandle;
}

void nw::snd::internal::StreamSound::setup(nw::snd::internal::driver::StreamBufferPool* bufferPool, s32 allocChannelCount, u16 allocTrackFlags, f32 pitch, void* trackInfos, u8 streamType, bool isLoop, u32 loopStartFrame, u32 loopEndFrame, u8 mainSend, u8* fxSend)
{
    mAllocTrackFlags = allocTrackFlags;
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(0x19);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_StreamSetup;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    command->unk14 = (s32)bufferPool;
    command->unk18 = flt(allocChannelCount);
    field<u16>(command, 0x1C) = allocTrackFlags;
    memcpy((u8*)command + 0x1E, trackInfos, 0x34);
    field<u8>(command, 0x52) = streamType;
    field<u8>(command, 0x53) = isLoop;
    field<f32>(command, 0x5C) = pitch;
    field<s32>(command, 0x54) = loopStartFrame;
    field<s32>(command, 0x58) = loopEndFrame;
    field<u8>(command, 0x60) = mainSend;
    field<u8>(command, 0x61) = *fxSend;
    field<u8>(command, 0x62) = fxSend[1];
    instance->pushCommand(command);
}

void nw::snd::internal::StreamSound::prepare(s32 startOffsetType, s32 startOffset, void* fileStream)
{
    mLoader.mFileStream = (nw::snd::internal::ArchiveFileStream*)fileStream;
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(8);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_StreamPrepare;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    command->unk14 = (s32)&mLoader;
    command->unk18 = flt(startOffsetType);
    command->unk1C = flt(startOffset);
    instance->pushCommand(command);
}

void nw::snd::internal::SequenceSound::registerDataLoadTask(nw::snd::internal::driver::SequenceSoundLoaderArg* loaderArg, nw::snd::internal::driver::SequenceSoundStartInfo* startInfo)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(0x15);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_SequenceLoad;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    copy<3>(&command->unk14, startInfo);
    command->unk20 = flt((s32)loaderArg->mSoundArchive);
    command->unk24 = flt((s32)loaderArg->mSoundDataManager);
    command->unk28 = flt((s32)loaderArg->mSoundPlayer);
    copy<2>(&command->unk2C, loaderArg->mSequenceFile);
    copy<2>(&command->unk34, loaderArg->mBankFiles[0]);
    copy<2>(&command->unk3C, loaderArg->mBankFiles[1]);
    copy<2>(&command->unk44, loaderArg->mBankFiles[2]);
    copy<2>((u8*)command + 0x4C, loaderArg->mBankFiles[3]);
    instance->pushCommand(command);
}

void nw::snd::internal::SequenceSound::setup(nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator, u32 allocTracks, nw::snd::internal::SequenceNoteOnCallback* callback, u8 channelPriority, bool isReleasePriorityFix, void* userProcCallback, void* userProcCallbackArg)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(0xB);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_SequenceSetup;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    command->unk14 = (s32)trackAllocator;
    command->unk18 = flt(allocTracks);
    command->unk1C = flt((s32)callback);
    field<u8>(command, 0x20) = channelPriority;
    field<u8>(command, 0x21) = isReleasePriorityFix;
    command->unk24 = flt((s32)userProcCallback);
    command->unk28 = flt((s32)userProcCallbackArg);
    instance->pushCommand(command);
}

void nw::snd::internal::SequenceSound::prepare(nw::snd::internal::driver::SequenceSoundFileSet* files, nw::snd::internal::driver::SequenceSoundStartInfo* startInfo)
{
    s32 r8;
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(16);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_SequencePrepare;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    f32 bankFiles = flt((s32)files->mBankFiles[0]);
    f32 bankFiles2 = flt((s32)files->mBankFiles[1]);
    f32 bankFiles3 = flt((s32)files->mBankFiles[2]);
    f32 bankFiles4 = flt((s32)files->mBankFiles[3]);
    f32 waveArchiveFiles = flt((s32)files->mWaveArchiveFiles[0]);
    f32 waveArchiveFiles2 = flt((s32)files->mWaveArchiveFiles[1]);
    f32 waveArchiveFiles3 = flt((s32)files->mWaveArchiveFiles[2]);
    f32 waveArchiveFiles4 = flt((s32)files->mWaveArchiveFiles[3]);
    s32 v2 = files->mIsLoadIndividual[3] << 0x18;
    f32 sequenceOffset = flt(startInfo->mSequenceOffset);
    s32 v3 = ((((((r8 & ~0xFF | 0) & ~0xFF00 | 0 & 0xFF00) & ~0xFF0000 | 0 & 0xFF0000 | 0) & ~0xFF | files->mIsLoadIndividual[0]) & ~0xFF00 | files->mIsLoadIndividual[1] << 8 & 0xFF00) & ~0xFF0000 | files->mIsLoadIndividual[2] << 16 & 0xFF0000) & 0xFFFFFF;
    (f32&)command->unk14 = flt((s32)files->mSequenceFile);
    command->unk18 = bankFiles;
    command->unk1C = bankFiles2;
    command->unk20 = bankFiles3;
    command->unk24 = bankFiles4;
    command->unk28 = waveArchiveFiles;
    command->unk2C = waveArchiveFiles2;
    command->unk30 = waveArchiveFiles3;
    command->unk34 = waveArchiveFiles4;
    command->unk38 = v3 | v2;
    (f32&)command->unk3C = sequenceOffset;
    instance->pushCommand(command);
    s32 startOffset = startInfo->mStartOffset;
    if (startOffset > 0) {
        mStartOffsetType = startInfo->mStartOffsetType;
        mStartOffset = startOffset;
        mHasStartOffset = true;
    }
    mIsPrepareCalled = true;
}

bool nw::snd::internal::ExternalSoundPlayer::appendSound(nw::snd::internal::BasicSound* sound)
{
    s32 victim;
    s32 startPriority = usat<7>(sound->mPriority + sound->mAmbientParam.mPriority);
    if (mPlayableSoundCount != 0) {
        while ((s32)mSoundList.mCount >= mPlayableSoundCount) {
            nw::ut::internal::LinkListNode* next = mSoundList.mNode.mNext;
            s32 lowestPriority = 128;
            s32 lowest = 0;
            for (;;) {
                nw::ut::internal::LinkListNode* linkListNode = next;
                if (linkListNode == &mSoundList.mNode) break;
                s32 priority = usat<7>(field<s32>(next, -0xBC) + field<u8>(next, -0x73));
                s32 lastLowestPriority = lowestPriority;
                if (lastLowestPriority > priority) lowest = (s32)((u8*)next + -0x10C);
                next = next->mNext;
                if (lastLowestPriority > priority) lowestPriority = priority;
            }
            victim = lowest;
            if (victim == 0) return victim;
            if (startPriority < usat<7>(field<u8>(victim, 0x99) + field<s32>(victim, 0x50))) goto L25;
            vcall<void>(victim, 0x10);
        }
        ((nw::ut::internal::LinkListImpl*)this)->insert(&mSoundList.mNode, &sound->mExternalSoundPlayerLink);
        sound->mExternalSoundPlayer = this;
        return true;
    }
L25:;
    victim = 0;
    return victim;
}

bool nw::snd::internal::ExternalSoundPlayer::canPlaySound(s32 startPriority)
{
    nw::snd::internal::BasicSound* lowestPrioritySound;
    s32 playableSoundCount = mPlayableSoundCount;
    if (playableSoundCount != 0) {
        if (playableSoundCount <= (s32)mSoundList.mCount) {
            lowestPrioritySound = getLowestPrioritySound();
            if (!lowestPrioritySound) return (s32)lowestPrioritySound;
            if (usat<7>(lowestPrioritySound->mAmbientParam.mPriority + lowestPrioritySound->mPriority) > startPriority) goto L11;
        }
        return true;
    }
L11:;
    lowestPrioritySound = NULL;
    return (s32)lowestPrioritySound;
}

nw::snd::internal::BasicSound* nw::snd::internal::ExternalSoundPlayer::getLowestPrioritySound()
{
    nw::ut::internal::LinkListNode* next = mSoundList.mNode.mNext;
    s32 lowestPriority = 128;
    s32 lowest = 0;
    while (next != &mSoundList.mNode) {
        s32 priority = usat<7>(field<s32>(next, -0xBC) + field<u8>(next, -0x73));
        s32 lastLowestPriority = lowestPriority;
        if (lastLowestPriority > priority) lowest = (s32)((u8*)next + -0x10C);
        next = next->mNext;
        if (lastLowestPriority > priority) lowestPriority = priority;
    }
    return (nw::snd::internal::BasicSound*)lowest;
}

void nw::snd::internal::ExternalSoundPlayer::finalize(nw::snd::SoundActor* actor)
{
    nw::ut::internal::LinkListNode* next = mSoundList.mNode.mNext;
    while (next != &mSoundList.mNode) {
        nw::snd::internal::BasicSound* basicSound = (nw::snd::internal::BasicSound*)((u8*)next + -0x10C);
        nw::ut::internal::LinkListNode* linkListNode = next;
        next = next->mNext;
        basicSound->detachSoundActor();
        ((nw::ut::internal::LinkListImpl*)this)->erase(linkListNode);
        ((nw::snd::internal::BasicSound*)((u8*)linkListNode + -0x10C))->detachExternalSoundPlayer();
    }
}

nw::snd::internal::WaveSoundFileReader::WaveSoundFileReader(void* file)
{
    mFile = NULL;
    mInfoBlock = NULL;
    if (field<s32>(file, 0x0) == 0x44535743 && (u32)(field<s32>(file, 0x8) + (s32)(s32)0xFF000000) <= 0x100) {
        mFile = file;
        void* infoBlock = nw::snd::internal::WaveSoundFileReader::getInfoBlock((nw::ut::BinaryFileHeader*)file);
        if (infoBlock) mInfoBlock = (u8*)infoBlock + 0x8;
    }
}

// If the memory for commands is full, sends off what is there and waits for the sound thread to be done with it.
nw::snd::internal::Command* nw::snd::internal::DriverCommandManager::allocCommand(s32 wordCount)
{
    s32 reply;
    s32 reply2;
    s32 newWriteIndex;
    u32* commandMemory2;
    void* commandMemory = tryAllocMemory(wordCount);
    if (!commandMemory) {
        while (mReplyQueue.tryPop(&reply)) {
            s32 command = reply;
            mFinishedTag = field<s32>(command, 0x8);
            if (command != 0) {
                for (;;) {
                    s32 next = field<s32>(command, 0x0);
                    if (next == 0) break;
                    command = next;
                }
                s32 endIndex = field<s32>(command, 0xC);
                mReadIndex = endIndex;
                mIsMemoryFull = false;
                if ((s32)mWriteIndex == endIndex) {
                    mReadIndex = 0;
                    mWriteIndex = 0;
                }
            }
        }
        commandMemory = tryAllocMemory(wordCount);
        if (!commandMemory) {
            for (;;) {
                s32 tag = flushCommand(true);
                do {
                    s32 command2 = mReplyQueue.pop();
                    reply2 = command2;
                    mFinishedTag = field<s32>(command2, 0x8);
                    if (reply2 != 0) {
                        for (;;) {
                            s32 next2 = field<s32>(command2, 0x0);
                            if (next2 == 0) break;
                            command2 = next2;
                        }
                        s32 endIndex2 = field<s32>(command2, 0xC);
                        mReadIndex = endIndex2;
                        mIsMemoryFull = false;
                        if ((s32)mWriteIndex == endIndex2) {
                            mReadIndex = 0;
                            mWriteIndex = 0;
                        }
                    }
                } while (field<s32>(reply2, 0x8) != tag);
                commandMemory = NULL;
                if (!mIsMemoryFull) {
                    u32 writeIndex = mWriteIndex;
                    u32 readIndex = mReadIndex;
                    if (readIndex <= writeIndex) {
                        newWriteIndex = writeIndex + wordCount;
                        if (mCommandMemoryWordCount < (u32)newWriteIndex) {
                            if (readIndex < (u32)wordCount) goto L56;
                            mWriteIndex = wordCount;
                            commandMemory = mCommandMemory;
                            goto L50;
                        }
                    } else {
                        newWriteIndex = writeIndex + wordCount;
                        if ((u32)newWriteIndex > readIndex) goto L56;
                    }
                    commandMemory2 = mCommandMemory;
                    mWriteIndex = newWriteIndex;
                    commandMemory = &commandMemory2[writeIndex];
                L50:;
                    if (!commandMemory) continue;
                    if ((s32)mWriteIndex == (s32)mReadIndex) mIsMemoryFull = true;
                L56:;
                    if (commandMemory) break;
                }
            }
        }
    }
    return (nw::snd::internal::Command*)commandMemory;
}

nw::snd::internal::DriverCommandManager* nw::snd::internal::DriverCommandManager::getInstance()
{
    if ((data_0071649C & 1) == 0 && __cxa_guard_acquire((s32*)&data_0071649C) != 0) new ((void*)&sDriverCommandManager) nw::snd::internal::DriverCommandManager();
    return &sDriverCommandManager;
}

void nw::snd::internal::BasicSound::setPanMode(u8 panMode)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(6);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_PlayerPanMode;
    field<s32>(command, 0x10) = (s32)getBasicSoundPlayer();
    field<u8>(command, 0x14) = panMode;
    instance->pushCommand(command);
}

s32 nw::snd::internal::DriverCommandManager::pushCommand(nw::snd::internal::Command* command)
{
    nw::snd::internal::Command* commandListEnd = mCommandListEnd;
    if (!commandListEnd) {
        mCommandListBegin = command;
    } else {
        commandListEnd->mNext = command;
    }
    mCommandListEnd = command;
    command->mNext = NULL;
    return mCommandTag;
}

void* nw::snd::internal::DriverCommandManager::tryAllocMemory(s32 wordCount)
{
    u32* p;
    u32* commandMemory = NULL;
    if (mIsMemoryFull) {
        p = NULL;
    } else {
        u32 writeIndex = mWriteIndex;
        u32 readIndex = mReadIndex;
        if (readIndex <= writeIndex) {
            if (mCommandMemoryWordCount < writeIndex + wordCount) {
                if (readIndex < (u32)wordCount) goto L1E;
                mWriteIndex = wordCount;
                commandMemory = mCommandMemory;
            } else {
                u32* commandMemory2 = mCommandMemory;
                mWriteIndex = writeIndex + wordCount;
                commandMemory = &commandMemory2[writeIndex];
            }
        } else {
            if (wordCount + writeIndex > readIndex) goto L1E;
            u32* commandMemory3 = mCommandMemory;
            mWriteIndex = wordCount + writeIndex;
            commandMemory = &commandMemory3[writeIndex];
        }
        if (commandMemory && (s32)mWriteIndex == (s32)readIndex) mIsMemoryFull = true;
    L1E:;
        p = commandMemory;
    }
    return p;
}

void nw::snd::internal::driver::SoundThread::registerPlayerCallback(nw::snd::internal::driver::SoundThreadPlayerCallback* callback)
{
    mLock.enter();
    mPlayerCallbackList.insert(&mPlayerCallbackList.mNode, &callback->mPlayerCallbackLink);
    mLock.leave();
}

nw::snd::internal::driver::SequenceSoundLoaderArg::SequenceSoundLoaderArg(nw::snd::SoundArchive* soundArchive, nw::snd::SoundDataManager* soundDataManager, nw::snd::internal::LoadItemInfo* sequenceFile, nw::snd::internal::LoadItemInfo* bankFiles, nw::snd::SoundPlayer* soundPlayer)
{
    mSoundArchive = soundArchive;
    mSoundDataManager = soundDataManager;
    mSequenceFile = sequenceFile;
    mSoundPlayer = soundPlayer;
    mBankFiles[1] = (nw::snd::internal::LoadItemInfo*)((u8*)bankFiles + 0x8);
    mBankFiles[0] = bankFiles;
    mBankFiles[2] = (nw::snd::internal::LoadItemInfo*)((u8*)bankFiles + 0x10);
    mBankFiles[3] = (nw::snd::internal::LoadItemInfo*)((u8*)bankFiles + 0x18);
}

s32 nw::snd::internal::driver::MmlParser::parseAllocTrack(void* sequenceData, s32 offset, u32* outTrackFlags)
{
    s32 v = offset;
    s32 v2 = (s32)((u8*)sequenceData + v);
    if (field<u8>(sequenceData, v) != 0xFE) {
        *outTrackFlags = 1;
    } else {
        v += 3;
        *outTrackFlags = field<u8>(v2, 0x2) | field<u8>(v2, 0x1) << 8 | 1;
    }
    return v;
}

void nw::snd::internal::driver::MmlSequenceTrackAllocator::create(void* buffer, u32 size)
{
    mTrackPool.createImpl(buffer, size, 0x138);
}

void nw::snd::internal::WaveSound::registerDataLoadTask(nw::snd::internal::driver::WaveSoundLoaderArg* loaderArg, nw::snd::internal::driver::WaveSoundStartInfo* startInfo)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(0xE);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_WaveSoundLoad;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    copy<3>(&command->unk14, startInfo);
    command->unk24 = flt((s32)loaderArg->mSoundDataManager);
    command->unk20 = flt((s32)loaderArg->mSoundArchive);
    command->unk28 = flt((s32)loaderArg->mSoundPlayer);
    copy<2>(&command->unk2C, loaderArg->mWaveSoundFile);
    command->unk34 = flt(startInfo->mIndex);
    instance->pushCommand(command);
}

void nw::snd::internal::WaveSound::setChannelPriority(u8 priority, bool isReleasePriorityFix)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(6);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_WaveSoundChannelPriority;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    field<u8>(command, 0x14) = priority;
    field<u8>(command, 0x15) = isReleasePriorityFix;
    instance->pushCommand(command);
}

void nw::snd::internal::WaveSound::prepare(void* waveSoundFile, void* waveFile, nw::snd::internal::driver::WaveSoundStartInfo* startInfo, u8 waveType)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(0xB);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_WaveSoundPrepare;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    copy<3>(&command->unk14, startInfo);
    command->unk20 = flt((s32)waveSoundFile);
    command->unk24 = flt((s32)waveFile);
    field<u8>(command, 0x28) = waveType;
    instance->pushCommand(command);
    mIsPrepared = true;
}

bool nw::snd::SoundArchive::readStreamSoundInfo(u32 soundId, nw::snd::StreamSoundInfo* info)
{
    s32 v5;
    s32 v2 = mFileReader->readStreamSoundInfo(soundId, info);
    if (v2 != 0) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook) {
            if (parametersHook->mIsEnabled) parametersHook->readStreamSoundInfo(soundId, info);
            v5 = 1;
            return v5;
        }
    }
    v5 = v2;
    return v5;
}

bool nw::snd::SoundArchive::readSequenceSoundInfo(u32 soundId, nw::snd::SequenceSoundInfo* info)
{
    s32 v5;
    s32 v2 = mFileReader->readSequenceSoundInfo(soundId, info);
    if (v2 != 0) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook) {
            if (parametersHook->mIsEnabled) parametersHook->readSequenceSoundInfo(soundId, info);
            v5 = 1;
            return v5;
        }
    }
    v5 = v2;
    return v5;
}

bool nw::snd::SoundArchive::readWaveSoundInfo(u32 soundId, nw::snd::WaveSoundInfo* info)
{
    s32 v5;
    s32 v2 = mFileReader->readWaveSoundInfo(soundId, info);
    if (v2 != 0) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook) {
            if (parametersHook->mIsEnabled) parametersHook->readWaveSoundInfo(soundId, info);
            v5 = 1;
            return v5;
        }
    }
    v5 = v2;
    return v5;
}

bool nw::snd::SoundArchive::readSoundGroupInfo(u32 groupId, void* info)
{
    s32 v5;
    s32 v2 = mFileReader->readSoundGroupInfo(groupId, info);
    if (v2 != 0) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook) {
            if (parametersHook->mIsEnabled) parametersHook->readSoundGroupInfo(groupId, info);
            v5 = 1;
            return v5;
        }
    }
    v5 = v2;
    return v5;
}

bool nw::snd::SoundArchive::readSoundArchivePlayerInfo(nw::snd::SoundArchivePlayerInfo* info)
{
    s32 v5;
    s32 v2 = mFileReader->readSoundArchivePlayerInfo(info);
    if (v2 != 0) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook) {
            if (parametersHook->mIsEnabled) parametersHook->readSoundArchivePlayerInfo(info);
            v5 = 1;
            return v5;
        }
    }
    v5 = v2;
    return v5;
}

bool nw::snd::SoundArchive::readStreamSoundInfo2(u32 soundId, nw::snd::StreamSoundInfo2* info)
{
    s32 v5;
    s32 v2 = mFileReader->readStreamSoundInfo2(soundId, info);
    if (v2 != 0) {
        nw::snd::SoundArchiveParametersHook* parametersHook = mParametersHook;
        if (parametersHook) {
            if (parametersHook->mIsEnabled) parametersHook->readStreamSoundInfo2(soundId, info);
            v5 = 1;
            return v5;
        }
    }
    v5 = v2;
    return v5;
}

void* nw::snd::SoundDataManager::getFileAddress(u32 fileId)
{
    return getFileAddressImpl(fileId);
}

void* nw::snd::internal::WaveSoundFileReader::getInfoBlock(nw::ut::BinaryFileHeader* file)
{
    u16 blockCount = file->mBlockCount;
    s32 block = 0;
    s32 blockIndex = block;
    if (blockCount > 0) {
        while (field<u16>(file, blockIndex * 12 + 0x14) != 0x6800) {
            blockIndex++;
            if (blockCount <= blockIndex) return (void*)block;
        }
        s32 entryWord = blockIndex * 3;
        if ((s32)((u8*)file + entryWord * 4 + 0x14) != 0) {
            s32 blockOffset = field<s32>(file, entryWord * 4 + 0x18);
            if (blockOffset != 0) block = (s32)((u8*)file + blockOffset);
        }
    }
    return (void*)block;
}

void* nw::snd::internal::SoundArchiveInfoBlock::getWaveArchiveInfo(u32 waveArchiveId)
{
    if (5 == (s32)(waveArchiveId >> 0x18)) {
        s32 v = (s32)((u8*)this + mWaveArchiveInfoTableOffset);
        if ((u32)field<s32>(v, 0x0) > (waveArchiveId & 0xFFFFFF)) return (void*)(v + field<s32>(v, (waveArchiveId & 0xFFFFFF) * 8 + 0x8));
    }
    return NULL;
}

void* nw::snd::internal::SoundArchiveInfoBlock::getSoundArchivePlayerInfo()
{
    return (u8*)this + mSoundArchivePlayerInfoOffset;
}

u8 nw::snd::internal::WaveSoundInfoRecord::getChannelPriority()
{
    u32 b8;
    s32 v;
    if (mOptions.getValue(&b8, 0)) {
        v = (u8)b8;
    } else {
        v = 64;
    }
    return v;
}

s32 nw::snd::internal::WaveSoundInfoRecord::isReleasePriorityFix()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 0);
    if (value != 0) value = b8 << 16 >> 0x18;
    return value;
}

void* nw::snd::internal::StreamSoundInfoRecord::getSendValue()
{
    return (u8*)this + mSendValueOffset;
}

void* nw::snd::internal::StreamSoundInfoRecord::getTrackInfoTable()
{
    return field<u16>(this, 0x4) - 0x100 == 1 ? (u8*)this + mTrackInfoTableOffset : NULL;
}

void* nw::snd::internal::StreamSoundInfoRecord::getExtension()
{
    s32 extensionOffset = mExtensionOffset;
    return extensionOffset != -1 && field<u16>(this, 0x18) - 0x2000 == 0x210 ? (u8*)this + extensionOffset : NULL;
}

s32 nw::snd::internal::WaveArchiveInfoRecord::getWaveCount()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 1);
    if (value != 0) value = b8;
    return value;
}

void nw::snd::internal::SequenceSoundInfoRecord::getBankIds(u32* outBankIds)
{
    s32 v = (s32)((u8*)this + mBankIdTableOffset);
    if (field<s32>(v, 0x0) != 0) {
        *outBankIds = field<s32>(v, 0x4);
    } else {
        *outBankIds = -1;
    }
    if ((u32)field<s32>(v, 0x0) > 1) {
        outBankIds[1] = field<s32>(v, 0x8);
    } else {
        outBankIds[1] = -1;
    }
    if ((u32)field<s32>(v, 0x0) > 2) {
        outBankIds[2] = field<s32>(v, 0xC);
    } else {
        outBankIds[2] = -1;
    }
    if ((u32)field<s32>(v, 0x0) > 3) {
        outBankIds[3] = field<s32>(v, 0x10);
    } else {
        outBankIds[3] = -1;
    }
}

s32 nw::snd::internal::SequenceSoundInfoRecord::getStartOffset()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 0);
    if (value != 0) value = b8;
    return value;
}

s32 nw::snd::internal::SequenceSoundInfoRecord::getChannelPriority()
{
    u32 b8;
    s32 v;
    if (mOptions.getValue(&b8, 1)) {
        v = (u8)b8;
    } else {
        v = 64;
    }
    return v;
}

bool nw::snd::internal::SequenceSoundInfoRecord::isReleasePriorityFix()
{
    u32 b8;
    s32 v2;
    if (mOptions.getValue(&b8, 1)) {
        s32 v = b8 << 16;
        v2 = (u32)v >> 0x18;
        if (v2 == 0) return v2;
    }
    v2 = 1;
    return v2;
}

s32 nw::snd::internal::OldStreamSoundInfoRecord::getLoopEndFrame()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 2);
    if (value != 0) value = b8;
    return value;
}

s32 nw::snd::internal::OldStreamSoundInfoRecord::getLoopStartFrame()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 1);
    if (value != 0) value = b8;
    return value;
}

s32 nw::snd::internal::OldStreamSoundInfoRecord::getStreamType()
{
    u32 b8;
    s32 v;
    if (mOptions.getValue(&b8, 0)) {
        v = (u8)b8;
    } else {
        v = 1;
    }
    return v;
}

void* nw::snd::internal::OldStreamSoundInfoRecord::getTrackInfoTable()
{
    return field<u16>(this, 0x4) - 0x100 == 1 ? (u8*)this + mTrackInfoTableOffset : NULL;
}

bool nw::snd::internal::OldStreamSoundInfoRecord::isLoop()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 0);
    if (value != 0) {
        value = b8 << 16 >> 0x18;
        if (value != 1) value = 0;
    }
    return value;
}

nw::snd::internal::WaveSoundInfoRecord* nw::snd::internal::SoundInfoRecord::getWaveSoundInfo()
{
    return (nw::snd::internal::WaveSoundInfoRecord*)((u8*)this + mInfoOffset);
}

nw::snd::internal::StreamSoundInfoRecord* nw::snd::internal::SoundInfoRecord::getStreamSoundInfo()
{
    return (nw::snd::internal::StreamSoundInfoRecord*)((u8*)this + mInfoOffset);
}

nw::snd::internal::SequenceSoundInfoRecord* nw::snd::internal::SoundInfoRecord::getSequenceSoundInfo()
{
    return (nw::snd::internal::SequenceSoundInfoRecord*)((u8*)this + mInfoOffset);
}

nw::snd::internal::OldStreamSoundInfoRecord* nw::snd::internal::SoundInfoRecord::getOldStreamSoundInfo()
{
    return (nw::snd::internal::OldStreamSoundInfoRecord*)((u8*)this + mInfoOffset);
}

void* nw::snd::internal::SequenceSoundFileReader::getDataBlock(nw::ut::BinaryFileHeader* file)
{
    u16 blockCount = file->mBlockCount;
    s32 block = 0;
    s32 blockIndex = block;
    if (blockCount > 0) {
        while (field<u16>(file, blockIndex * 12 + 0x14) != 0x5000) {
            blockIndex++;
            if (blockCount <= blockIndex) return (void*)block;
        }
        s32 entryWord = blockIndex * 3;
        if ((s32)((u8*)file + entryWord * 4 + 0x14) != 0) {
            s32 blockOffset = field<s32>(file, entryWord * 4 + 0x18);
            if (blockOffset != 0) block = (s32)((u8*)file + blockOffset);
        }
    }
    return (void*)block;
}

void* nw::snd::internal::SequenceSoundFileReader::getLabelBlock(nw::ut::BinaryFileHeader* file)
{
    u16 blockCount = file->mBlockCount;
    s32 block = 0;
    s32 blockIndex = block;
    if (blockCount > 0) {
        while (field<u16>(file, blockIndex * 12 + 0x14) != 0x5001) {
            blockIndex++;
            if (blockCount <= blockIndex) return (void*)block;
        }
        s32 entryWord = blockIndex * 3;
        if ((s32)((u8*)file + entryWord * 4 + 0x14) != 0) {
            s32 blockOffset = field<s32>(file, entryWord * 4 + 0x18);
            if (blockOffset != 0) block = (s32)((u8*)file + blockOffset);
        }
    }
    return (void*)block;
}

bool nw::snd::internal::SequenceSoundFileReader::getOffsetByLabel(const char* label, u32* outOffset)
{
    return mLabels->getOffset(label, outOffset);
}

bool nw::snd::internal::SoundArchiveFileReader::readWaveSoundInfo(u32 soundId, nw::snd::WaveSoundInfo* info)
{
    s32 soundInfo = (s32)mInfoBlock->getSoundInfo(soundId);
    nw::snd::internal::SoundInfoRecord* soundInfoRecord = (nw::snd::internal::SoundInfoRecord*)soundInfo;
    if (soundInfoRecord) {
        if (((nw::snd::internal::SoundInfoRecord*)soundInfo)->getSoundType() != 3) {
            soundInfo = 0;
        } else {
            nw::snd::internal::WaveSoundInfoRecord* waveSoundInfo = soundInfoRecord->getWaveSoundInfo();
            info->mIndex = waveSoundInfo->unk0;
            info->mAllocTrackCount = waveSoundInfo->unk4;
            info->mChannelPriority = waveSoundInfo->getChannelPriority();
            s32 v = waveSoundInfo->isReleasePriorityFix();
            if (v != 0) v = 1;
            info->mIsReleasePriorityFix = v;
            soundInfo = 1;
        }
    }
    return soundInfo;
}

bool nw::snd::internal::SoundArchiveFileReader::readSoundGroupInfo(u32 groupId, void* info)
{
    s32 soundGroupInfo = (s32)mInfoBlock->getSoundGroupInfo(groupId);
    if (soundGroupInfo != 0) {
        field<s32>(info, 0x0) = field<s32>(soundGroupInfo, 0x0);
        field<s32>(info, 0x4) = field<s32>(soundGroupInfo, 0x4);
        field<s32>(info, 0x8) = soundGroupInfo + field<s32>(soundGroupInfo, 0xC);
        soundGroupInfo = 1;
    }
    return soundGroupInfo;
}

// Archives older than version 2.3.1.0 have no sends and no filters in a stream's tracks: they get the defaults.
bool nw::snd::internal::SoundArchiveFileReader::readStreamSoundInfo(u32 soundId, nw::snd::StreamSoundInfo* info)
{
    void* trackInfoTable;
    s32 k;
    s32 trackRecord;
    s32 soundInfo = (s32)mInfoBlock->getSoundInfo(soundId);
    nw::snd::internal::SoundInfoRecord* soundInfoRecord = (nw::snd::internal::SoundInfoRecord*)soundInfo;
    if (soundInfoRecord) {
        s32 soundType = ((nw::snd::internal::SoundInfoRecord*)soundInfo)->getSoundType();
        if (soundType != 2) {
            soundInfo = 0;
        } else {
            if (mVersion < 0x2030100) {
                nw::snd::internal::OldStreamSoundInfoRecord* oldStreamSoundInfo = soundInfoRecord->getOldStreamSoundInfo();
                info->mAllocTrackFlags = oldStreamSoundInfo->mAllocTrackFlags;
                info->mAllocChannelCount = oldStreamSoundInfo->mAllocChannelCount;
                info->mStreamType = oldStreamSoundInfo->getStreamType();
                info->mPitch = 1.0f;
                info->mMainSend = 0x7F;
                info->mFxSend[0] = 0;
                info->mFxSend[1] = 0;
                trackInfoTable = oldStreamSoundInfo->getTrackInfoTable();
            } else {
                nw::snd::internal::StreamSoundInfoRecord* streamSoundInfo = soundInfoRecord->getStreamSoundInfo();
                info->mAllocTrackFlags = streamSoundInfo->mAllocTrackFlags;
                info->mAllocChannelCount = streamSoundInfo->mAllocChannelCount;
                void* extension = streamSoundInfo->getExtension();
                info->mStreamType = extension ? (u8)field<s32>(extension, 0x0) : 1;
                info->mPitch = streamSoundInfo->mPitch;
                void* sendValue = streamSoundInfo->getSendValue();
                s32 sendValues = field<s32>(sendValue, 0x0);
                info->mMainSend = sendValues;
                info->mFxSend[0] = (u32)(sendValues << 16) >> 0x18;
                info->mFxSend[1] = (u32)(sendValues << 8) >> 0x18;
                trackInfoTable = streamSoundInfo->getTrackInfoTable();
            }
            void* trackTable = trackInfoTable;
            if (trackTable) {
                s32 trackCount = field<s32>(trackTable, 0x0);
                s32 i = 0;
                while ((u32)i < (u32)trackCount) {
                    s32 trackInfo = (s32)((u8*)info + i * 13 + 0x4);
                    if ((u32)i < (u32)field<s32>(trackTable, 0x0)) {
                        s32 trackEntry = (s32)((u8*)trackTable + i * 8);
                        if (field<u16>(trackEntry, 0x4) == 0x220E) {
                            trackRecord = (s32)((u8*)trackTable + field<s32>(trackEntry, 0x8));
                            goto L42;
                        }
                    }
                    trackRecord = 0;
                L42:;
                    field<u8>(trackInfo, 0x0) = field<u8>(trackRecord, 0x0);
                    field<u8>(trackInfo, 0x1) = field<u8>(trackRecord, 0x1);
                    field<u8>(trackInfo, 0x2) = field<u8>(trackRecord, 0x2);
                    field<u8>(trackInfo, 0x3) = field<u8>(trackRecord, 0x3);
                    field<u8>(trackInfo, 0xA) = field<s32>(field<s32>(trackRecord, 0x8), trackRecord);
                    if (mVersion < 0x2030100) {
                        field<u8>(trackInfo, 0x4) = 0x7F;
                        field<u8>(trackInfo, 0x5) = 0;
                        field<u8>(trackInfo, 0x6) = 0;
                    } else {
                        field<u8>(trackInfo, 0x4) = field<u8>(trackRecord, field<s32>(trackRecord, 0x10));
                        s32 j = 0;
                        do {
                            s32 v6 = trackInfo + j;
                            s32 v7 = field<s32>(trackRecord, 0x10) + trackRecord + j;
                            j++;
                            field<u8>(v6, 0x5) = field<u8>(v7, 0x1);
                        } while ((u32)j < 2);
                    }
                    if (mVersion < 0x2030100) {
                        field<u8>(trackInfo, 0x7) = 64;
                        field<u8>(trackInfo, 0x8) = 0;
                        field<u8>(trackInfo, 0x9) = 0;
                    } else {
                        field<u8>(trackInfo, 0x7) = field<u8>(trackRecord, 0x14);
                        field<u8>(trackInfo, 0x8) = field<u8>(trackRecord, 0x15);
                        field<u8>(trackInfo, 0x9) = field<u8>(trackRecord, 0x16);
                    }
                    s32 channelCount = field<u8>(trackInfo, 0xA);
                    if (channelCount > 2) {
                        channelCount = 2;
                        k = 0;
                    } else {
                        k = 0;
                        if (channelCount == 0) goto L95;
                    }
                    do {
                        s32 v9 = trackInfo + k;
                        s32 v10 = field<s32>(trackRecord, 0x8) + trackRecord + k;
                        k++;
                        field<u8>(v9, 0xB) = field<u8>(v10, 0x4);
                    } while ((u32)channelCount > (u32)k);
                L95:;
                    i++;
                    if ((u32)i >= 4) break;
                }
            }
            soundInfo = 1;
        }
    }
    return soundInfo;
}

bool nw::snd::internal::SoundArchiveFileReader::readWaveArchiveInfo(u32 waveArchiveId, nw::snd::WaveArchiveInfo* info)
{
    s32 waveArchiveInfo = (s32)mInfoBlock->getWaveArchiveInfo(waveArchiveId);
    nw::snd::internal::WaveArchiveInfoRecord* waveArchiveInfoRecord = (nw::snd::internal::WaveArchiveInfoRecord*)waveArchiveInfo;
    if (waveArchiveInfoRecord) {
        info->mFileId = waveArchiveInfoRecord->mFileId;
        info->mWaveCount = waveArchiveInfoRecord->getWaveCount();
        info->mIsLoadIndividual = waveArchiveInfoRecord->mIsLoadIndividual;
        waveArchiveInfo = 1;
    }
    return waveArchiveInfo;
}

bool nw::snd::internal::SoundArchiveFileReader::readStreamSoundInfo2(u32 soundId, nw::snd::StreamSoundInfo2* info)
{
    // Where newer archives have the loop
    struct Extension {
        u32 mFlags;
        u32 mLoopStartFrame;
        u32 mLoopEndFrame;
    };

    nw::snd::internal::SoundInfoRecord* soundInfo = mInfoBlock->getSoundInfo(soundId);
    if (!soundInfo) return false;
    if (soundInfo->getSoundType() != 2) return false;

    if (mVersion < 0x02030100) {
        nw::snd::internal::OldStreamSoundInfoRecord* streamInfo = soundInfo->getOldStreamSoundInfo();
        info->mIsLoop = streamInfo->isLoop();
        info->mLoopStartFrame = streamInfo->getLoopStartFrame();
        info->mLoopEndFrame = streamInfo->getLoopEndFrame();
    } else {
        const Extension* extension = (const Extension*)soundInfo->getStreamSoundInfo()->getExtension();
        if (!extension) return false;
        info->mIsLoop = (extension->mFlags >> 8 & 0xFF) == 1;
        info->mLoopStartFrame = extension->mLoopStartFrame;
        info->mLoopEndFrame = extension->mLoopEndFrame;
    }
    return true;
}

void* nw::snd::SoundArchive::getWaveArchiveIdTable(u32 itemId)
{
    return mFileReader->getWaveArchiveIdTable(itemId);
}

// A wave sound has no table of its own: it takes the one of the sound group that its number lies in.
void* nw::snd::internal::SoundArchiveFileReader::getWaveArchiveIdTable(u32 itemId)
{
    void* waveGroupInfo;
    void* record;
    s32 tableOffset;
    if ((s32)(itemId >> 0x18) != 1) {
        if ((s32)(itemId >> 0x18) == 2) {
            void* groupInfo = mInfoBlock->getSoundGroupInfo(itemId);
            record = field<u16>(groupInfo, 0x10) == 0x2205 ? (u8*)groupInfo + field<s32>(groupInfo, 0x14) : NULL;
            tableOffset = field<s32>(record, 0x4);
        } else {
            if ((s32)(itemId >> 0x18) != 3) return NULL;
            record = mInfoBlock->getBankInfo(itemId);
            tableOffset = field<s32>(record, 0x8);
        }
        return (u8*)record + tableOffset;
    }
    s32 soundType = mInfoBlock->getSoundInfo(itemId)->getSoundType();
    if (soundType == 3) {
        s32 i = 0;
        for (;;) {
            void* soundGroupInfoTable = mInfoBlock->getSoundGroupInfoTable();
            if ((u32)field<s32>(soundGroupInfoTable, 0x0) <= (u32)i) return NULL;
            waveGroupInfo = mInfoBlock->getSoundGroupInfo(i | 0x2000000);
            if ((u32)field<s32>(waveGroupInfo, 0x0) <= itemId && itemId <= (u32)field<s32>(waveGroupInfo, 0x4)) break;
            i++;
        }
        s32 waveRecord = (s32)(field<u16>(waveGroupInfo, 0x10) == 0x2205 ? (u8*)waveGroupInfo + field<s32>(waveGroupInfo, 0x14) : NULL);
        return (void*)(waveRecord + field<s32>(waveRecord, 0x4));
    }
    return NULL;
}

bool nw::snd::internal::SoundArchiveFileReader::readSequenceSoundInfo(u32 soundId, nw::snd::SequenceSoundInfo* info)
{
    nw::snd::internal::SoundInfoRecord* soundInfo = mInfoBlock->getSoundInfo(soundId);
    if (!soundInfo) return false;
    if (soundInfo->getSoundType() != 1) return false;

    nw::snd::internal::SequenceSoundInfoRecord* sequenceInfo = soundInfo->getSequenceSoundInfo();
    info->mStartOffset = sequenceInfo->getStartOffset();
    info->mAllocTrackFlags = sequenceInfo->mAllocTrackFlags;
    info->mChannelPriority = sequenceInfo->getChannelPriority();
    info->mIsReleasePriorityFix = sequenceInfo->isReleasePriorityFix();
    sequenceInfo->getBankIds(info->mBankIds);
    return true;
}

bool nw::snd::internal::SoundArchiveFileReader::readSoundArchivePlayerInfo(nw::snd::SoundArchivePlayerInfo* info)
{
    s32 soundArchivePlayerInfo = (s32)mInfoBlock->getSoundArchivePlayerInfo();
    if (soundArchivePlayerInfo != 0) {
        info->mSequenceSoundCount = field<u16>(soundArchivePlayerInfo, 0x0);
        info->mSequenceTrackCount = field<u16>(soundArchivePlayerInfo, 0x2);
        info->mStreamSoundCount = field<u16>(soundArchivePlayerInfo, 0x4);
        info->mStreamTrackCount = field<u16>(soundArchivePlayerInfo, 0x6);
        info->mStreamChannelCount = field<u16>(soundArchivePlayerInfo, 0x8);
        info->mWaveSoundCount = field<u16>(soundArchivePlayerInfo, 0xA);
        info->mWaveTrackCount = field<u16>(soundArchivePlayerInfo, 0xC);
        soundArchivePlayerInfo = 1;
    }
    return soundArchivePlayerInfo;
}

bool nw::snd::internal::BitFlag::getValue(u32* outValue, s32 bit)
{
    s32 bitsLeft;
    s32 i;
    u32 flags;
L0_0:;
    s32 isSet = 0;
    s32 valueIndex = isSet;
    s32 v3 = isSet;
    if (bit == -1) goto L5_1;
    goto L7;
L5_1:;
    valueIndex = v3;
    goto L15;
L7:;
    flags = mFlags;
    i = 0;
    bitsLeft = bit + 1;
    if ((s32)(flags & lsl(1, i)) == 0) goto L10;
LD:;
    valueIndex++;
    if (i == bit) goto LF_1;
    goto L10;
LF_1:;
    isSet = 1;
L10:;
    bitsLeft--;
    i++;
    if (bitsLeft != 0) goto LB_100;
    goto L13;
LB_100:;
    if ((s32)(flags & lsl(1, i)) == 0) goto L10;
    goto LD;
L13:;
    if (isSet == 0) goto L1C;
L15:;
    if (valueIndex == 0) goto L1C;
    goto L17;
L1C:;
    return false;
L17:;
    *outValue = field<s32>(this, valueIndex * 4);
    return true;
}
