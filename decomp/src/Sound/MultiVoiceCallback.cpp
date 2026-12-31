#include "Library/SndVoiceImpl.hpp"
#include "Library/SndVoicePlayPosition.hpp"
#include "Library/SndVoiceState.hpp"
#include "Sound/MultiVoiceManagerAlloc.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::MultiVoice::setSurroundPreprocessed(bool isPreprocessed)
{
    for (s32 i = 0; mVoiceNum > i; i++) {
        nn::snd::Voice* voice = mVoices[i];
        if (voice) voice->setSurroundPreprocessed(isPreprocessed);
    }
}

void nw::snd::internal::driver::MultiVoice::singleVoiceCallback(s32 voice, nw::snd::internal::driver::MultiVoice* multiVoice)
{
    multiVoice->mVoices[0] = NULL;
    multiVoice->mIsPaused = false;
    multiVoice->mIsStarting = false;
    multiVoice->mVoiceNum = 0;
    nw::snd::internal::driver::MultiVoiceManager::getInstance()->free(multiVoice);
    s32 callback = multiVoice->mCallback;
    multiVoice->mIsActive = false;
    if (callback == 0) return;
    ((void (*)(s32, s32, s32))callback)((s32)multiVoice, 3, multiVoice->mCallbackArg);
}

void nw::snd::internal::driver::MultiVoice::voiceCallback(s32 voice, nw::snd::internal::driver::MultiVoice* multiVoice)
{
    if (!multiVoice->mIsInitializing) {
        for (s32 i = 0; multiVoice->mVoiceNum > i; i++) {
            nn::snd::Voice* otherVoice = multiVoice->mVoices[i];
            if (otherVoice) {
                if ((u32)(s32)otherVoice != (u32)voice) {
                    otherVoice->setState(cSndVoiceState_Stop);
                    nn::snd::freeVoice(otherVoice);
                }
                multiVoice->mVoices[i] = NULL;
            }
        }
    } else {
        multiVoice->mIsAllocFailed = true;
        s32 voiceNum = multiVoice->mVoiceNum;
        s32 j = 0;
        if (voiceNum > 0) {
            while ((u32)(s32)multiVoice->mVoices[j] != (u32)voice) {
                j++;
                if (voiceNum <= j) goto L2A;
            }
            multiVoice->mVoices[j] = NULL;
            return;
        }
    }
L2A:;
    multiVoice->mIsPaused = false;
    multiVoice->mIsStarting = false;
    multiVoice->mVoiceNum = 0;
    nw::snd::internal::driver::MultiVoiceManager::getInstance()->free(multiVoice);
    s32 callback = multiVoice->mCallback;
    multiVoice->mIsActive = false;
    if (callback != 0) ((void (*)(s32, s32, s32))callback)((s32)multiVoice, 3, multiVoice->mCallbackArg);
}
