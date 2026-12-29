#include "Sound/Channel.hpp"
#include "Sound/EnvGenerator.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Sound/WaveInfo.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::Channel::start(nw::snd::internal::WaveInfo* waveInfo, s32 length, s32 startOffset)
{
    mLength = length;
    for (s32 i = 0; i < 4; i++) {
        mLfos[i].reset();
    }
    mEnvelope.reset(cSilenceDecibels);
    mSweepCounter = 0;
    mVoice->setFormat(waveInfo);
    appendWaveBuffer(waveInfo, startOffset);
    mVoice->setPanMode(mPanMode);
    mVoice->setPanCurve(mPanCurve);
    mVoice->setInterpolationType(mInterpolationType);
    mVoice->start();
    mIsActive = true;
}
