#include "Sound/AudioSystemArgModules.hpp"

#include "Sound/AudioSystemArg.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void sead::AudioSystemArg::addModule(void* module)
{
    mModules.mStartEnd.insertFront((sead::ListNode*)((u8*)module + mModulesOffset));
    mModules.mCount++;
}
