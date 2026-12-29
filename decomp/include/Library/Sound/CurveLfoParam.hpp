#pragma once

#include "Sound/LfoCurve.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class CurveLfoParam; } } }

// 0x10 bytes, as far as is known
class nw::snd::internal::CurveLfoParam
{
public:
    f32 mDepth; // 0
    f32 mSpeed; // 4
    u32 mDelay; // 8
    u8 mRange; // C
    LfoCurve mCurve; // D
    u8 mPhase; // E
    u8 unkF[0x1];
};
