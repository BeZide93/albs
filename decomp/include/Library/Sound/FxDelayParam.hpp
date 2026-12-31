#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class FxDelayParam; } }

// 0x10 bytes, as far as is known
class nw::snd::FxDelayParam
{
public:
    u32 mDelayTime; // 0
    f32 mFeedbackGain; // 4
    f32 mDamping; // 8
    bool mIsSurround; // C
    u8 unkD[0x3];
};
