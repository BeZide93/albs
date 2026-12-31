#include "Sound/StreamSoundParts.hpp"

#include "Library/LinkListConstructors.hpp"
#include "Library/SndSequenceTrackParam.hpp"
#include "Library/SoundArchiveFileStream.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/BasicSoundPlayer.hpp"
#include "Sound/DriverCommandId.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundTask.hpp"
#include "Sound/StreamDataLoadTask.hpp"
#include "Sound/StreamSound.hpp"
#include "Sound/StreamSoundHandleDetach.hpp"
#include "Sound/TaskManager.hpp"
#include "Sound/TaskState.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 sTaskManagerGuard;
extern nw::snd::internal::TaskManager sTaskManager;

void nw::snd::internal::StreamSound::detachTempSpecialHandle()
{
    mTempSpecialHandle->detachSound();
}

void nw::snd::internal::StreamSound::initialize()
{
    nw::snd::internal::driver::BasicSoundPlayer* basicSoundPlayer6 = getBasicSoundPlayer();
    nw::snd::internal::DriverCommandManager* driverCommandManager = nw::snd::internal::DriverCommandManager::getInstance();
    if (!basicSoundPlayer6->mFinalizedEvent.tryWait()) {
        driverCommandManager->flushCommand(true);
        basicSoundPlayer6->mFinalizedEvent.wait();
    }
    nw::snd::internal::BasicSound::initialize();
    mLoader.initialize();
    s32 trackIndex = 0;
    mTempSpecialHandle = NULL;
    do {
        nw::snd::internal::MoveValue* moveValue = &mTrackVolumes[trackIndex];
        moveValue->mCounter = 0;
        moveValue->mOrigin = 0.0f;
        moveValue->mTarget = 0.0f;
        trackIndex++;
        moveValue->mFrames = 1;
        moveValue->mTarget = 1.0f;
    } while (trackIndex < 4);
    mIsInitialized = true;
}

void nw::snd::internal::StreamSound::setTrackPan(s32 trackMask, f32 pan)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(7);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_StreamTrackPan;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    command->unk14 = trackMask;
    command->unk18 = pan;
    instance->pushCommand(command);
}

void nw::snd::internal::StreamSound::updateParam()
{
    f32 target;
    nw::snd::internal::BasicSound::updateParam();
    nw::snd::internal::DriverCommandManager* driverCommandManager = nw::snd::internal::DriverCommandManager::getInstance();
    s32 i = 0;
    s32 allocTrackFlags = mAllocTrackFlags;
    do {
        if ((allocTrackFlags & 1) != 0) {
            nw::snd::internal::Command* command = driverCommandManager->allocCommand(7);
            command->mEndIndex = driverCommandManager->mWriteIndex;
            command->mId = cDriverCommandId_StreamTrackVolume;
            field<s32>(command, 0x10) = (s32)&mPlayer;
            nw::snd::internal::MoveValue* moveValue = &mTrackVolumes[i];
            command->unk14 = lsl(1, i);
            s32 counter = moveValue->mCounter;
            s32 frames = moveValue->mFrames;
            if (counter >= frames) {
                target = moveValue->mTarget;
            } else {
                f32 origin = moveValue->mOrigin;
                target = (moveValue->mTarget - origin) * (f32)counter / (f32)frames + origin;
            }
            command->unk18 = target;
            driverCommandManager->pushCommand(command);
        }
        i++;
        allocTrackFlags = (u32)allocTrackFlags >> 1;
    } while ((u32)i < 4);
}

void nw::snd::internal::StreamSound::setTrackVolume(s32 trackMask, s32 frames, f32 volume)
{
    f32 target;
    s32 i = 0;
    s32 v = i;
    s32 trackBits = mAllocTrackFlags & trackMask;
    if (volume < 0.0f) volume = 0.0f;
    while (trackMask != 0) {
        if ((trackBits & 1) != 0) {
            nw::snd::internal::MoveValue* moveValue = &mTrackVolumes[i];
            s32 counter = moveValue->mCounter;
            s32 frames2 = moveValue->mFrames;
            if (frames2 <= counter) {
                target = moveValue->mTarget;
            } else {
                f32 origin = moveValue->mOrigin;
                target = (moveValue->mTarget - origin) * (f32)counter / (f32)frames2 + origin;
            }
            moveValue->mOrigin = target;
            moveValue->mTarget = volume;
            moveValue->mFrames = frames;
            moveValue->mCounter = v;
        }
        i++;
        trackBits = (u32)trackBits >> 1;
        if ((u32)i >= 4) break;
    }
}

void nw::snd::internal::StreamSound::updateMoveValue()
{
    s32 trackBits1;
    s32 counter2;
    s32 trackBits2;
    s32 counter3;
    nw::snd::internal::BasicSound::updateMoveValue();
    u16 allocTrackFlags = mAllocTrackFlags;
    if ((allocTrackFlags & 1) == 0) {
        trackBits1 = allocTrackFlags >> 1;
        if ((trackBits1 & 1) == 0) {
            trackBits2 = (u32)trackBits1 >> 1;
            if ((trackBits2 & 1) == 0) goto L22;
            goto L1B;
        }
    } else {
        s32 counter = mTrackVolumes[0].mCounter;
        if (mTrackVolumes[0].mFrames > counter) {
            mTrackVolumes[0].mCounter = counter + 1;
            trackBits1 = allocTrackFlags >> 1;
            if ((trackBits1 & 1) == 0) {
                trackBits2 = (u32)trackBits1 >> 1;
                if ((trackBits2 & 1) == 0) goto L22;
                goto L1B;
            }
        } else {
            trackBits1 = allocTrackFlags >> 1;
            if ((trackBits1 & 1) == 0) {
                trackBits2 = (u32)trackBits1 >> 1;
                if ((trackBits2 & 1) == 0) goto L22;
                goto L1B;
            }
        }
    }
    counter2 = mTrackVolumes[1].mCounter;
    if (mTrackVolumes[1].mFrames > counter2) {
        mTrackVolumes[1].mCounter = counter2 + 1;
        trackBits2 = (u32)trackBits1 >> 1;
        if ((trackBits2 & 1) == 0) goto L22;
    } else {
        trackBits2 = (u32)trackBits1 >> 1;
        if ((trackBits2 & 1) == 0) goto L22;
    }
L1B:;
    counter3 = mTrackVolumes[2].mCounter;
    if (mTrackVolumes[2].mFrames > counter3) mTrackVolumes[2].mCounter = counter3 + 1;
L22:;
    if ((s32)((u32)(trackBits2 << 0x1E) >> 0x1F) != 0) {
        s32 counter4 = mTrackVolumes[3].mCounter;
        if (mTrackVolumes[3].mFrames > counter4) mTrackVolumes[3].mCounter = counter4 + 1;
    }
}

void nw::snd::internal::StreamSound::setTrackSurroundPan(s32 trackMask, f32 surroundPan)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(7);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_StreamTrackSurroundPan;
    field<s32>(command, 0x10) = (s32)&mPlayer;
    command->unk14 = trackMask;
    command->unk18 = surroundPan;
    instance->pushCommand(command);
}

void nw::snd::internal::StreamSound::onUpdatePlayerPriority()
{
    nw::snd::internal::StreamSoundInstanceManager* manager = mManager;
    s32 priority = mPriority + mAmbientParam.mPriority;
    if (priority > 0x7F) {
        priority = 0x7F;
    } else if (priority < 0) {
        priority = 0;
    }
    manager->mPriorityList.erase(&mPriorityLink);
    nw::ut::internal::LinkListNode* next = manager->mPriorityList.mNode.mNext;
    while (next != &manager->mPriorityList.mNode) {
        s32 otherPriority = field<s32>(next, -0xA4) + field<u8>(next, -0x5B);
        if (otherPriority > 0x7F) {
            otherPriority = 0x7F;
        } else if (otherPriority < 0) {
            otherPriority = 0;
        }
        if (otherPriority > priority) break;
        next = next->mNext;
    }
    manager->mPriorityList.insert(next, &mPriorityLink);
}

nw::snd::internal::driver::BasicSoundPlayer* nw::snd::internal::StreamSound::getBasicSoundPlayer()
{
    return &mPlayer;
}

bool nw::snd::internal::StreamSound::isAttachedTempSpecialHandle()
{
    s32 tempSpecialHandle = (s32)mTempSpecialHandle;
    if (tempSpecialHandle != 0) tempSpecialHandle = 1;
    return tempSpecialHandle;
}

void nw::snd::internal::StreamSound::finalize()
{
    if (!mIsInitialized) return;
    mIsInitialized = false;
    mLoader.cancelRequest();
    nw::snd::internal::BasicSound::finalize();
    nw::snd::internal::StreamSoundInstanceManager* manager = mManager;
    manager->mPriorityList.erase(&mPriorityLink);
    finalize();
    manager->mFreeList.insert(&manager->mFreeList.mNode, &mPriorityLink);
}

nw::snd::internal::StreamSound::StreamSound(nw::snd::internal::StreamSoundInstanceManager* manager)
{
    mManager = manager;
    mIsInitialized = false;
    field<s32>(this, 0x2C30) = 0;
    field<s32>(this, 0x2C34) = 0;
}

nw::snd::internal::StreamSound::~StreamSound()
{
}

void nw::snd::internal::TaskManager::appendTask(nw::snd::internal::Task* task, s32 priority)
{
    mLock.enter();
    task->mFinishedEvent.clearSignal();
    task->mState = cTaskState_Appended;
    nw::ut::internal::LinkListImpl* linkListImpl = (nw::ut::internal::LinkListImpl*)((u8*)this + priority * 12);
    linkListImpl->insert(&linkListImpl->mNode, &task->mLink);
    mQueue.tryPush(0);
    mLock.leave();
}

void nw::snd::internal::TaskManager::executeTasks()
{
    for (;;) {
        mLock.enter();
        nw::snd::internal::Task* task = getNextTask(2, true);
        if (!task) {
            task = getNextTask(1, true);
            if (!task) {
                nw::snd::internal::Task* nextTask3 = getNextTask(0, true);
                if (!nextTask3) break;
                task = nextTask3;
                mLock.leave();
                goto L24;
            }
        }
        mLock.leave();
    L24:;
        mCurrentTask = task;
        task->execute();
        task->mState = cTaskState_Done;
        task->mFinishedEvent.signal();
        mCurrentTask = NULL;
    }
    mLock.leave();
}

nw::snd::internal::TaskManager* nw::snd::internal::TaskManager::getInstance()
{
    if ((sTaskManagerGuard & 1) == 0 && __cxa_guard_acquire(&sTaskManagerGuard) != 0) {
        __aeabi_vec_ctor_nocookie_nodtor((void*)&sTaskManager, (void*)&nw::snd::internal::constructTaskList, 0xC, 3);
        sTaskManager.mCurrentTask = NULL;
        sTaskManager.mIsWaitCanceled = false;
        sTaskManager.mLock.mLock = 0;
        sTaskManager.mLock.mOwner = 0;
        sTaskManager.mLock.mLockCount = -1;
        sTaskManager.mQueue.mItemSemaphore.mCount = 0;
        sTaskManager.mQueue.mItemSemaphore.mWaitingNum = 0;
        sTaskManager.mQueue.mRoomSemaphore.mCount = 0;
        sTaskManager.mQueue.mRoomSemaphore.mWaitingNum = 0;
        sTaskManager.mQueue.mLock.mLock = 0;
        sTaskManager.mQueue.mLock.mOwner = 0;
        sTaskManager.mQueue.mLock.mLockCount = -1;
        sTaskManager.mQueue.mWaitingPopNum = 0;
        sTaskManager.mQueue.mWaitingPushNum = 0;
    }
    return &sTaskManager;
}

nw::snd::internal::Task* nw::snd::internal::TaskManager::getNextTask(s32 priority, bool isRemoved)
{
    mLock.enter();
    s32 listOffset = priority * 3;
    if (field<s32>(this, listOffset * 4) == 0) {
        mLock.leave();
        return NULL;
    }
    nw::ut::internal::LinkListImpl* linkListImpl = (nw::ut::internal::LinkListImpl*)((u8*)this + listOffset * 4);
    nw::ut::internal::LinkListNode* next = linkListImpl->mNode.mNext;
    if (isRemoved) linkListImpl->eraseNode(next);
    mLock.leave();
    return (nw::snd::internal::Task*)((u8*)next + -0x4);
}

void nw::snd::internal::TaskManager::cancelTaskById(u32 id)
{
    cancelTaskByIdImpl(id);
}

void nw::snd::internal::driver::StreamSoundLoader::initialize()
{
    waitFinalize();
    mLoadingBlockIndex = 0;
    mLastBlockIndex = -1;
    mLoopStartBlockIndex = 0;
    mLoopStartFilePosition = 0;
    mLoopStartBlockOffset = 0;
    mIsLoopJumped = false;
    mIsLoadFinished = false;
    mSampleFormat = 3;
    mRegionCallback = NULL;
    mRegionCallbackArg = NULL;
}

void nw::snd::internal::driver::StreamSoundLoader::waitFinalize()
{
    mHeaderLoadTask.mFinishedEvent.wait();

    nw::ut::internal::LinkListNode* node = mLoadTasks.mNode.mNext;
    while (node != &mLoadTasks.mNode) {
        nw::snd::internal::driver::StreamDataLoadTask* task = (nw::snd::internal::driver::StreamDataLoadTask*)((u8*)node - 0x48);
        node = node->mNext;
        task->mFinishedEvent.wait();
        mLoadTasks.erase(&task->mLoaderLink);
        if (task) {
            task->~StreamDataLoadTask();
            mLoadTaskPool.freeImpl(task);
        }
    }

    if (mFileStream) {
        mFileStream->close();
        mFileStream = NULL;
    }
}

void nw::snd::internal::driver::StreamSoundLoader::cancelRequest()
{
    nw::snd::internal::TaskManager::getInstance()->cancelTaskById((s32)this);
}

nw::snd::internal::driver::StreamSoundLoader::StreamSoundLoader()
{
    mHeaderStream = NULL;
    mFileStream = NULL;
    mLoadTasks.mNode.mNext = &mLoadTasks.mNode;
    mLoadTasks.mCount = 0;
    mLoadTasks.mNode.mPrev = &mLoadTasks.mNode;
    mLoadTaskPool.mNext = NULL;
    mLoadTaskPool.createImpl((void*)mDataLoadTasks, 0xA00, 0x50);
}

nw::snd::internal::driver::StreamSoundLoader::~StreamSoundLoader()
{
    waitFinalize();
    mLoadTaskPool.destroyImpl((void*)mDataLoadTasks, sizeof(mDataLoadTasks));
}

bool nw::snd::internal::StreamSound::isPrepared()
{
    return mPlayerAvailableFlag ? mPlayer.mIsPrepared : 0;
}
