#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorProfile;

// 0x24 bytes, as far as is known
class ActorCircle
{
public:
    ActorCircle* mNextFree; // 0
    ActorProfile* mProfile; // 4
    sead::Vector3f mCenter; // 8
    f32 mRadius; // 14
    f32 mRadiusSquared; // 18
    s32 mFramesLeft; // 1C
    s32 mDelay; // 20
};
