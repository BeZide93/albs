#include "Sound/StreamTrackData.hpp"

#include "Raw.hpp"
#include "Types.hpp"

nw::snd::internal::driver::StreamTrackParam::StreamTrackParam()
{
    mVolume = 0;
    mPan = 0;
    mSurroundPan = 0;
    mSurroundMode = 0;
    mMainSend = 0x7F;
    mLowPassFreq = 64;
    mBiquadFilterType = 0;
    mBiquadFilterValue = 0;
    mChannelCount = 0;
    __aeabi_memset((void*)mChannelIndices, 2, -1);
    field<u16>(this, 0x5) = 0;
}
