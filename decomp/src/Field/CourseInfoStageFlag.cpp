#include "Field/CourseInfoKinStaFound.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool CourseInfo::isStageFlagOn(s32 num)
{
    s32 isOn = field<s32>(mStageInfo, ((u32)num >> 5) * 4 + 0x1C) & lsl(1, num & 0x1F);
    if (isOn != 0) isOn = 1;
    return isOn;
}
