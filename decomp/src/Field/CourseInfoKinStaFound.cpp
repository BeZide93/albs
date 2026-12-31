#include "Field/CourseInfoKinStaFound.hpp"

#include "Raw.hpp"
#include "Types.hpp"

bool CourseInfo::isKinStaFound(s32 kinSta)
{
    s32 isFound;
    if (kinSta > 0) {
        s32* nums = mKinStaNums;
        if (nums) {
            isFound = mKinStaFlags[((u32)kinSta >> 5)] & lsl(1, kinSta & 0x1F);
            if (isFound == 0) return isFound;
        }
    }
    isFound = 1;
    return isFound;
}
