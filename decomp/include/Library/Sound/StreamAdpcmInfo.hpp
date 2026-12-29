#pragma once

#include "Library/SndDspInterfaceVoice.hpp"
#include "Sound/MultiVoiceWaveBuffer.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class StreamAdpcmInfo; } } } }

// 0x2c bytes, as far as is known
class nw::snd::internal::driver::StreamAdpcmInfo
{
public:
    nn::snd::AdpcmParam mParam; // 0
    nn::snd::AdpcmContext mContext; // 20
    nn::snd::AdpcmContext mLoopContext; // 26
};
