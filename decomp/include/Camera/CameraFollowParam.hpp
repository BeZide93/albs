#pragma once

#include "Types.hpp"

// How the camera follows what it looks at: the part of the way that it goes each time, and the least and the most in one step.
// 0xc bytes, as far as is known
class CameraFollowParam
{
public:
    f32 mRate; // 0
    f32 mMinStep; // 4
    f32 mMaxStep; // 8
};
