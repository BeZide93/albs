#include "Field/CourseInfoSetFlag.hpp"

#include "Field/CourseInfoKinStaFound.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// A flag that is written to the save file.
void CourseInfo::setSavedFlag(s32 num, bool isOn)
{
    u32* flags = &mSavedFlags[((u32)num >> 5)];
    u32 oldFlags = *flags;
    s32 mask = lsl(1, num & 0x1F);
    *flags = isOn ? (s32)(mask | oldFlags) : (s32)(oldFlags & ~mask);
}

// A flag that belongs to the current stage.
void CourseInfo::setStageFlag(s32 num, bool isOn)
{
    s32 flags = (s32)((u8*)mStageInfo + ((u32)num >> 5) * 4 + 0x1C);
    s32 oldFlags = field<s32>(flags, 0x0);
    s32 mask = lsl(1, num & 0x1F);
    field<s32>(flags, 0x0) = isOn ? mask | oldFlags : oldFlags & ~mask;
}
