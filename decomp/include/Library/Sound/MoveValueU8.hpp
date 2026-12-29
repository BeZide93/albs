#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class MoveValueU8; } } }

// 0x6 bytes, as far as is known
class nw::snd::internal::MoveValueU8
{
public:
    u8 mOrigin; // 0
    u8 mTarget; // 1
    s16 mFrames; // 2
    s16 mCounter; // 4
};
