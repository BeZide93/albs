#include "Sound/SndObjHandle.hpp"

#include "Sound/BasicSound.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "Types.hpp"

void SndObj::attachHandle(SoundHandle* handle)
{
    SoundHandle* owner = mOwner;
    if (owner) owner->detach();
    if (!mIsWaiting) {
        bool v3 = mHandle->isAttachedSound();
        if (!v3) {
            mOwner = (SoundHandle*)v3;
            return;
        }
    }
    mOwner = handle;
}

void SndObj::applySurroundPan(f32 surroundPan)
{
    nw::snd::internal::BasicSound* sound = mHandle->mSound;
    if (!sound) return;
    sound->setSurroundPan(surroundPan);
}

void SndObj::detachHandle(SoundHandle* handle)
{
    if (mOwner == handle) mOwner = NULL;
}

// A held sound goes on for so many frames without being held.
void SndObj::extendHold(s32 frames)
{
    if ((mIsWaiting || mHandle->isAttachedSound()) && mIsHeld && frames > 0) {
        nw::snd::internal::BasicSound* sound = mHandle->mSound;
        if (sound) sound->setAutoStopCounter(frames);
    }
}
