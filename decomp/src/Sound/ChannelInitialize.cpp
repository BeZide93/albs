#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/Channel.hpp"
#include "Sound/EnvGenerator.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::Channel::initialize(s32 callback, s32 callbackArg)
{
    mNext = NULL;
    mCallback = callback;
    mCallbackArg = callbackArg;
    mIsPaused = false;
    mIsAutoSweep = true;
    mIsReleasePriorityFix = false;
    mIgnoresNoteOff = false;
    mIsLoop = false;
    mLoopStartFrame = 0;
    mLength = 0;
    mKey = 0x3C;
    mOriginalKey = 0x3C;
    mInitVolume = 1.0f;
    mInitPan = 0.0f;
    mInitSurroundPan = 0.0f;
    mTune = 1.0f;
    mCent = 0.0f;
    mCentPitch = 1.0f;
    mUserVolume = 1.0f;
    mUserPitch = 0.0f;
    mUserPitchRatio = 1.0f;
    mUserPan = 0.0f;
    mUserSurroundPan = 0.0f;
    mUserLowPassFreq = 0.0f;
    mBiquadFilterType = 0;
    mBiquadFilterValue = 0.0f;
    mUserMainSend = 0.0f;
    mUserFxSends[0] = 0.0f;
    mUserFxSends[1] = 0.0f;
    mSilenceVolumeFrom = 0xFF;
    mSilenceVolumeTo = 0xFF;
    mSilenceFrames = 0;
    mSilenceCounter = 0;
    mSweepPitch = 0.0f;
    mSweepLength = 0;
    mSweepCounter = 0;
    mEnvelope.initialize(cSilenceDecibels);
    s32 i = 0;
    do {
        mLfos[i].initializeParam();
        s32 lfoTargetSlot = (s32)((u8*)this + i);
        i++;
        field<u8>(lfoTargetSlot, 0x12C) = 0;
    } while (i < 4);
    mPanMode = 0;
    mPanCurve = 0;
    mKeyGroup = 0;
    u8 interpolationType = sHardwareManager.mInterpolationType;
    s32 interpolation = 0;
    if (interpolationType == 0) {
        interpolation = 2;
    } else if (interpolationType == 1) {
        interpolation = 1;
    }
    mInterpolationType = interpolation;
}
