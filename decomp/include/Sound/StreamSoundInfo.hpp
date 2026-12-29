#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class StreamDataInfo; } }

// 0x10 bytes, as far as is known
class nw::snd::StreamDataInfo
{
public:
    bool mIsLoop; // 0
    u8 unk1[0x3];
    s32 mSampleRate; // 4
    u32 mLoopStart; // 8
    u32 mLoopEnd; // C
};
