#include "Sound/SndObjUpdate.hpp"

#include "Sound/BasicSound.hpp"
#include "Sound/Fader.hpp"
#include "Sound/SndObjState.hpp"
#include "Types.hpp"

void SndObj::setFrontBypass(bool isBypassed)
{
    nw::snd::internal::BasicSound* sound = mHandle->mSound;
    if (!sound) return;
    sound->setFrontBypass(isBypassed);
}

void SndObj::applyFxSendA(f32 send)
{
    nw::snd::internal::BasicSound* sound = mHandle->mSound;
    if (!sound) return;
    sound->setFxSend(0, send);
}

void SndObj::setSurroundPan(s32 frames, f32 surroundPan)
{
    s32 v = frames;
    mSurroundPan = surroundPan;
    bool v2 = mHandle->isAttachedSound();
    if (!v2) return;
    s32 ptrNum = mParamFaders.mPtrNum;
    if (v < 0) v = 0;
    ((u32)ptrNum > 1 ? mParamFaders.unsafeAt(1) : NULL)->set(v, surroundPan);
}

void SndObj::scaleVolume(f32 scale)
{
    f32 x = mVolume * scale;
    if (!mIsStarted) {
        mVolume = x;
        return;
    }
    mAppliedVolume = x;
    mHandle->setVolume(0, x);
}
