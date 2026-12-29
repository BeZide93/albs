#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class Sound3DInfoRecord; } } }

// 0xc bytes, as far as is known
class nw::snd::internal::Sound3DInfoRecord
{
public:
    s32 mFlags; // 0
    f32 mDecayRatio; // 4
    u8 mDecayCurve; // 8
    u8 mDopplerFactor; // 9
    u8 unkA[0x2];
};
