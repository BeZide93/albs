#include "Sound/EventSLink.hpp"

#include "Actor/EventPlayerFunctions.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/EventSLinkStart.hpp"
#include "Sound/SoundEventState.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceFactory.hpp"
#include "Sound/SystemSLink.hpp"
#include "Sound/UserInstanceSLink.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

xlink::UserResourceNodeSLink::UserResourceNodeSLink(const char* name, sead::Heap* heap, xlink::SystemSLink* system)
{
    mListNode.mPrev = NULL;
    mUserName = name;
    mListNode.mNext = NULL;
    mUsers.mStartEnd.mNext = &mUsers.mStartEnd;
    mUsers.mCount = 0;
    mUsersOffset = -1;
    mUsers.mStartEnd.mPrev = &mUsers.mStartEnd;
    mHeap = heap;
    mResource = new (heap, 4) xlink::UserResourceSLink(this, system);
    mConditionNames[0] = NULL;
    mConditionNames[1] = NULL;
    mUsersOffset = 0;
}

void xlink::EventSLink::free(bool isStopping)
{
    if (isStopping && mLocator.isHold()) mSoundHandle.stop(0);
    SoundSource* soundSource = mSoundSource;
    if (soundSource) {
        SoundSourceFactory* host = mUser->mHost;
        host->release(soundSource);
        mSoundSource = NULL;
    }
    mUser = NULL;
    mState = cSoundEventState_Free;
}

SoundEventState xlink::EventSLink::calc()
{
    s32 callbackArg[5];
    SoundEventState state = mState;
    if (state == cSoundEventState_Delayed) {
        if (mDelay <= 0) mState = start();
        mDelay--;
    } else {
        if (state == cSoundEventState_Prepared) {
            if (mSoundHandle.isAttachedSound()) {
                updatePosition();
                if (mSoundHandle.isAttachedSound()) {
                    nw::snd::internal::BasicSound* sound = mSoundHandle.mSound;
                    f32 volume = mVolume;
                    if (sound) sound->moveVolume(0, volume);
                    nw::snd::internal::BasicSound* sound2 = mSoundHandle.mSound;
                    f32 pitch = mPitch;
                    if (sound2) sound2->mExtPitch = pitch;
                    nw::snd::internal::BasicSound* sound3 = mSoundHandle.mSound;
                    f32 lowPassFilter = mLowPassFilter;
                    if (sound3) sound3->mLowPassFilterFrequency = lowPassFilter;
                }
                mState = cSoundEventState_Playing;
                goto L60;
            }
        } else {
            if (state != cSoundEventState_Playing) goto L60;
            if (mIsHeld > 0) {
                SoundSource* soundSource = mSoundSource;
                soundSource->holdSound(&mSoundHandle, mLocator.mSoundId, NULL);
                updatePosition();
                if (mSoundHandle.isAttachedSound()) {
                    nw::snd::internal::BasicSound* sound4 = mSoundHandle.mSound;
                    f32 volume2 = mVolume;
                    if (sound4) sound4->moveVolume(0, volume2);
                    nw::snd::internal::BasicSound* sound5 = mSoundHandle.mSound;
                    f32 pitch2 = mPitch;
                    if (sound5) sound5->mExtPitch = pitch2;
                    nw::snd::internal::BasicSound* sound6 = mSoundHandle.mSound;
                    f32 lowPassFilter2 = mLowPassFilter;
                    if (sound6) sound6->mLowPassFilterFrequency = lowPassFilter2;
                }
                mIsHeld--;
                goto L60;
            }
            if (mSoundHandle.isAttachedSound()) {
                if (!mLocator.isFollow()) goto L60;
                updatePosition();
                goto L60;
            }
        }
        mState = cSoundEventState_Ended;
    }
L60:;
    field<s32>(callbackArg, 0x0) = 0;
    field<s32>(callbackArg, 0x4) = 0;
    field<s32>(callbackArg, 0x8) = 0;
    field<s32>(callbackArg, 0xC) = 0;
    xlink::UserInstanceSLink* user = mUser;
    S_00110EE8_24* callback = user->mSystem->mCallback;
    if (callback) {
        field<s32>(callbackArg, 0x0) = (s32)&mLocator;
        field<s32>(callbackArg, 0x4) = (s32)user;
        field<s32>(callbackArg, 0x8) = (s32)&mSoundHandle;
        field<s32>(callbackArg, 0xC) = (s32)this;
        vcall<void>(callback, 0x8, (s32)callbackArg);
    }
    return mState;
}
