#pragma once

#include "Actor/ActorParam.hpp"
#include "Types.hpp"

// What a course remembers while the player is in it: which units of the mass actors are gone and how high the water of the two groups of switches stands.
// 0x34 bytes, as far as is known
class CourseWork
{
public:
    MassRemovedFlags mHammerStopFlags; // 0
    MassRemovedFlags mPotFlags; // C
    MassRemovedFlags mRupeeFlags; // 18
    MassRemovedFlags mTreeFlags; // 24
    s16 mWaterLevels[2]; // 30
};
