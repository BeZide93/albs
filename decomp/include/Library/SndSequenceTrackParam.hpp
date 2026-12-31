#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class MoveValue; } } }

// 0x10 bytes, as far as is known
class nw::snd::internal::MoveValue
{
public:
    MoveValue(); // 0067F924
    void setTarget(s32 frames, f32 target); // 0067F8D4
    f32 getValue(); // 00111EA8

    f32 mOrigin; // 0
    f32 mTarget; // 4
    s32 mFrames; // 8
    s32 mCounter; // C
};
