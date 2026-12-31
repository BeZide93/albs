#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// 0x14 bytes, as far as is known
class ActorCircleArg
{
public:
    u16 mFrameNum; // 0
    u16 mDelay; // 2
    sead::Vector3f mCenter; // 4
    f32 mRadius; // 10
};
