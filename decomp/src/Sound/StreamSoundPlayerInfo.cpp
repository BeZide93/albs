#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/MultiVoiceManagerAlloc.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "Sound/StreamSoundInfo.hpp"
#include "Sound/StreamSoundPlayer.hpp"
#include "Types.hpp"

s32 nw::snd::internal::driver::MultiVoiceManager::getVoiceNum()
{
    nw::snd::internal::driver::SoundThread::getInstance()->mLock.enter();
    nw::ut::internal::LinkListNode* node = mPriorityList.mNode.mNext;
    s32 voiceNum = 0;
    while (node != &mPriorityList.mNode) {
        s32 channelNum = field<s32>(node, -0x50);
        node = node->mNext;
        voiceNum += channelNum;
    }
    nw::snd::internal::driver::SoundThread::getInstance()->mLock.leave();
    return voiceNum;
}

bool nw::snd::internal::driver::StreamSoundPlayer::readStreamDataInfo(nw::snd::StreamDataInfo* info)
{
    nw::snd::internal::driver::SoundThread::getInstance()->mLock.enter();
    if (!mIsPrepared) {
        nw::snd::internal::driver::SoundThread::getInstance()->mLock.leave();
        return false;
    }
    info->mIsLoop = mDataInfo.mIsLoop;
    info->mSampleRate = mDataInfo.mSampleRate;
    info->mLoopStart = mDataInfo.mLoopStart;
    info->mLoopEnd = mDataInfo.mSampleCount;
    nw::snd::internal::driver::SoundThread::getInstance()->mLock.leave();
    return true;
}

s32 nw::snd::internal::driver::StreamSoundPlayer::getPlaySamplePosition()
{
    nw::snd::internal::driver::SoundThread::getInstance()->mLock.enter();
    if (!mIsActive || !mTracks[0].mIsActive) {
        nw::snd::internal::driver::SoundThread::getInstance()->mLock.leave();
        return -1;
    }
    if (!mIsPrepared) {
        nw::snd::internal::driver::SoundThread::getInstance()->mLock.leave();
        return 0;
    }
    s32 playSamplePosition = mPlaySamplePosition;
    nw::snd::internal::driver::SoundThread::getInstance()->mLock.leave();
    return playSamplePosition;
}
