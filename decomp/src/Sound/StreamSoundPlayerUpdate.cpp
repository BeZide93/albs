#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Sound/StreamDataLoadTask.hpp"
#include "Sound/StreamSoundPlayer.hpp"
#include "Sound/TaskManager.hpp"
#include "Types.hpp"

extern u16 sNextStreamAssignNumber;

void nw::snd::internal::driver::StreamSoundPlayer::update()
{
    nw::snd::internal::driver::StreamSoundLoader* loader = mLoader;
    nw::ut::internal::LinkListNode* next = loader->mLoadTasks.mNode.mNext;
    while (next != &loader->mLoadTasks.mNode) {
        u8 taskState = field<u8>(next, -0x34);
        void* task = (u8*)next + -0x48;
        next = next->mNext;
        if (taskState != 3) break;
        loader->mLoadTasks.erase((nw::ut::internal::LinkListNode*)((u8*)task + 0x48));
        if (task) {
            vcall<void>(task, 0x0);
            loader->mLoadTaskPool.freeImpl(task);
        }
    }
    if (mIsStarted) {
        u32 channelCount = mChannelCount;
        s32 i = 0;
        if ((s32)channelCount != 0) {
            while (mChannels[i].mVoice) {
                i++;
                if (channelCount <= (u32)i) goto L2C;
            }
            stop();
            mIsFinished = true;
            return;
        }
    L2C:;
        for (s32 j = 0; mTrackCount > (u32)j; j++) {
            updateVoiceParams(&mTracks[j]);
        }
    }
    if (mIsWaitingForLoad) {
        nw::snd::internal::driver::StreamSoundLoader* loader2 = mLoader;
        if (loader2->mIsLoadFinished || (s32)loader2->mLoadTasks.mCount == 0) {
            mIsWaitingForLoad = false;
            s32 shouldPause = 0;
            bool areVoicesPaused = mAreVoicesPaused;
            if (mIsPaused) shouldPause = 1;
            if (areVoicesPaused != shouldPause) {
                for (s32 k = 0; mChannelCount > (u32)k; k++) {
                    nw::snd::internal::driver::MultiVoice* voice = mChannels[k].mVoice;
                    if (voice) voice->pause(shouldPause);
                }
                mAreVoicesPaused = shouldPause;
            }
        }
    }
    if (mIsLoadDelayed) mIsLoadDelayed = false;
}

bool nw::snd::internal::driver::StreamSoundPlayer::prepare(nw::snd::internal::driver::StreamSoundLoader* loader, u8 startOffsetType, s32 startOffset)
{
    if (!mIsSetUp || !loader) return false;
    mLoader = loader;
    mStartOffsetType = startOffsetType;
    mStartOffset = startOffset;
    mIsLoadDelayed = false;
    mIsActive = true;
    u16 assignNumber = sNextStreamAssignNumber;
    mAssignNumber = assignNumber;
    sNextStreamAssignNumber = assignNumber + 1;
    loader->mPlayer = this;
    loader->mDataInfo = &mDataInfo;
    loader->mStreamType = mStreamType;
    loader->mChannelCount = mChannelCount;
    loader->mIsLoop = mIsLoop;
    loader->mLoopStart = mLoopStart;
    loader->mLoopEnd = mLoopEnd;
    loader->mAssignNumber = mAssignNumber;
    loader->mPitch = mInitialPitch;
    loader->mMainSend = mInitialMainSend;
    loader->mFxSends[0] = mInitialFxSends[0];
    loader->mFxSends[1] = mInitialFxSends[1];
    loader->mHeaderStream = loader->mFileStream;
    loader->mRegionIndex = 0;
    loader->mHeaderLoadTask.mLoader = loader;
    loader->mHeaderLoadTask.mId = (s32)loader;
    nw::snd::internal::TaskManager::getInstance()->appendTask(&loader->mHeaderLoadTask, 1);
    return true;
}
