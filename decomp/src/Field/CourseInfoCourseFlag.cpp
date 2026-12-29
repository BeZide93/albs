#include "Field/CourseInfoKinStaFound.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool CourseInfo::isCourseFlagOn(s32 num)
{
    s32 isOn = mCourseFlags[((u32)num >> 5)] & lsl(1, num & 0x1F);
    if (isOn != 0) isOn = 1;
    return isOn;
}
