#include "Field/CourseInfoKinStaFound.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// A flag that lasts until the course is left.
void CourseInfo::setCourseFlag(s32 num, bool isOn)
{
    u32* flags = &mCourseFlags[((u32)num >> 5)];
    u32 oldFlags = *flags;
    s32 mask = lsl(1, num & 0x1F);
    *flags = isOn ? (s32)(mask | oldFlags) : (s32)(oldFlags & ~mask);
}
