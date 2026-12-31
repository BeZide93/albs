#include "Sound/ReverbParamDsp.hpp"

#include "Library/SndFxReverb.hpp"

sead::ReverbParamDsp::ReverbParamDsp()
{
    ((nn::snd::FxReverbParam*)&mParam)->initialize();
}

// The times are in milliseconds.
void nn::snd::FxReverbParam::initialize()
{
    mEarlyReflectionTime = 0x3C;
    mFusedTime = 0xFA0;
    mPreDelayTime = 0x64;
    mColoration = 0.5f;
    mDamping = 0.4f;
    mEarlyGain = 0.6f;
    mFusedGain = 0.4f;
    mUsesHighPassDamping = false;
    mFilterSize = &sDefaultFxReverbFilterSize;
}
