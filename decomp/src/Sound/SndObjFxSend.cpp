#include "Sound/SndObjFxSend.hpp"

#include "Raw.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/Fader.hpp"
#include "Sound/SequenceSound.hpp"
#include "Sound/SequenceSoundHandleDetach.hpp"
#include "Sound/SndObjState.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void SndObj::setFxSendB(s32 frames, f32 send)
{
    s32 v = frames;
    mFxSendB = send;
    bool v2 = mHandle->isAttachedSound();
    if (!v2) return;
    s32 ptrNum = mParamFaders.mPtrNum;
    if (v < 0) v = 0;
    ((u32)ptrNum > 4 ? mParamFaders.unsafeAt(4) : NULL)->set(v, send);
}

void SndObj::addPan(f32 pan)
{
    mPan += pan;
    bool v = mHandle->isAttachedSound();
    if (!v) return;
    (mParamFaders.at(0))->set(0, mPan);
}

void SndObj::applyFxSendB(f32 send)
{
    nw::snd::internal::BasicSound* sound = mHandle->mSound;
    if (!sound) return;
    sound->setFxSend(1, send);
}

void SndObj::setFxSendA(s32 frames, f32 send)
{
    s32 v = frames;
    mFxSendA = send;
    bool v2 = mHandle->isAttachedSound();
    if (!v2) return;
    s32 ptrNum = mParamFaders.mPtrNum;
    if (v < 0) v = 0;
    ((u32)ptrNum > 3 ? mParamFaders.unsafeAt(3) : NULL)->set(v, send);
}

void SndObj::setTempoRatio(f32 ratio)
{
    s32 b18[1];
    mTempoRatio = ratio;
    if (mHandle->isAttachedSound()) {
        new (b18) nw::snd::SequenceSoundHandle(mHandle);
        nw::snd::internal::SequenceSound* sequenceSound = (nw::snd::internal::SequenceSound*)field<s32>(b18, 0x0);
        if (sequenceSound) sequenceSound->setTempoRatio(ratio);
        ((nw::snd::SequenceSoundHandle*)b18)->detachSound();
    }
}
