#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class MoveValueS8; } } }

// 0x6 bytes, as far as is known
class nw::snd::internal::MoveValueS8
{
public:
    s8 mOrigin; // 0
    s8 mTarget; // 1
    s16 mFrames; // 2
    s16 mCounter; // 4
};
