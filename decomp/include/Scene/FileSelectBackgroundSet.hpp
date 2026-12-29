#pragma once

#include "Types.hpp"

class StageLocation;

// The places to show behind the file selection once an event flag is set.
// 0xc bytes, as far as is known
class FileSelectBackgroundSet
{
public:
    StageLocation* mLocations; // 0
    s32 mLocationNum; // 4
    s32 mEventFlag; // 8
};
