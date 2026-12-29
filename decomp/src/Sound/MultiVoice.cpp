#include "Library/SndVoiceAlloc.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Library/SndVoicePlayPosition.hpp"
#include "Library/SndVoiceState.hpp"
#include "Raw.hpp"
#include "Sound/MultiVoiceManagerAlloc.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::MultiVoice::free()
{
    if (mIsActive) {
        for (s32 i = 0; mVoiceNum > i; i++) {
            nn::snd::Voice* voice = mVoices[i];
            if (voice) {
                nn::snd::freeVoice(voice);
                mVoices[i] = NULL;
            }
        }
        mVoiceNum = 0;
        nw::snd::internal::driver::MultiVoiceManager::getInstance()->free(this);
        mIsActive = false;
    }
}

void nw::snd::internal::driver::MultiVoice::stop()
{
    if (mIsStarted) {
        for (s32 i = 0; mVoiceNum > i; i++) {
            nn::snd::Voice* voice = mVoices[i];
            if (voice) voice->setState(cSndVoiceState_Stop);
        }
        mIsStarted = false;
    }
    mIsPausing = false;
    mIsPaused = false;
    mIsStarting = false;
}

bool nw::snd::internal::driver::MultiVoice::alloc(s32 voiceNum, s32 priority, s32 callback, s32 callbackArg)
{
    s32 r7;
    nn::snd::Voice* voice;
    if (voiceNum > 2) r7 = 2;
    if (voiceNum <= 2) r7 = voiceNum < 1 ? 1 : voiceNum;
    mIsInitializing = true;
    mVoiceNum = 0;
    mIsAllocFailed = false;
    if (r7 == 1) {
        voice = nn::snd::allocVoice(usat<15>(priority), (s32)&nw::snd::internal::driver::MultiVoice::singleVoiceCallback, this);
        if (!voice) return (s32)voice;
        mVoices[0] = voice;
        mVoiceNum = 1;
    } else {
        s32 i = 0;
        if (r7 > 0) {
            for (;;) {
                nn::snd::Voice* newVoice = nn::snd::allocVoice(usat<15>(priority), (s32)&nw::snd::internal::driver::MultiVoice::voiceCallback, this);
                if (!newVoice) {
                    s32 isDropped = nw::snd::internal::driver::MultiVoiceManager::getInstance()->dropLowestPriorityVoice(usat<15>(priority));
                    if (isDropped != 0) continue;
                    mIsAllocFailed = true;
                }
                mVoices[i] = newVoice;
                i++;
                mVoiceNum++;
                if (i >= r7) break;
            }
        }
        if (mIsAllocFailed) {
            for (s32 j = 0; mVoiceNum > j; j++) {
                nn::snd::Voice* allocatedVoice = mVoices[j];
                if (allocatedVoice) nn::snd::freeVoice(allocatedVoice);
            }
            voice = NULL;
            return (s32)voice;
        }
    }
    mIsInitializing = false;
    mSyncFlags = 0;
    mIsPaused = false;
    mIsPausing = false;
    mIsStarted = false;
    mLastWaveBuffer = NULL;
    mVolume = 1.0f;
    mLowPassFreq = 1.0f;
    mBiquadFilterType = 0;
    mBiquadFilterValue = 0.0f;
    mPan = 0.0f;
    mSurroundPan = 0.0f;
    mMainSend = 1.0f;
    mCallback = callback;
    mCallbackArg = callbackArg;
    mFxSends[0] = 0.0f;
    mFxSends[1] = 0.0f;
    mPitch = 1.0f;
    mPanMode = 0;
    mPanCurve = 0;
    mIsActive = true;
    return true;
}

void nw::snd::internal::driver::MultiVoice::pause(bool isPaused)
{
    if (mIsPaused != isPaused) {
        u16 syncFlags = mSyncFlags;
        mIsPaused = isPaused;
        mSyncFlags = syncFlags | 2;
    }
}

void nw::snd::internal::driver::MultiVoice::start()
{
    u16 syncFlags = mSyncFlags;
    mIsStarting = true;
    mIsPaused = false;
    mSyncFlags = syncFlags | 1;
}

void nw::snd::internal::driver::MultiVoice::setPan(f32 pan)
{
    if (mPan != pan) {
        u16 syncFlags = mSyncFlags;
        mPan = pan;
        mSyncFlags = syncFlags | 8;
    }
}
