#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class AdshrCurve; } } }

// 0x5 bytes, as far as is known
class nw::snd::internal::AdshrCurve
{
public:
    u8 mAttack; // 0
    u8 mDecay; // 1
    u8 mSustain; // 2
    u8 mHold; // 3
    u8 mRelease; // 4
};
