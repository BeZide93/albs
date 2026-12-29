#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class StreamTrackInfo; } } } }

// 0xd bytes, as far as is known
class nw::snd::internal::driver::StreamTrackInfo
{
public:
    u8 mVolume; // 0
    u8 mPan; // 1
    u8 mSurroundPan; // 2
    u8 mSurroundMode; // 3
    u8 mMainSend; // 4
    u8 mFxSends[2]; // 5
    u8 mLowPassFreq; // 7
    s8 mBiquadFilterType; // 8
    u8 mBiquadFilterValue; // 9
    u8 mChannelCount; // A
    u8 mChannelIndices[2]; // B
};
