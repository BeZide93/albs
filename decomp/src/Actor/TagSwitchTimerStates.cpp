#include "Actor/TagSwitchTimer.hpp"
#include "Types.hpp"

void TagSwitchTimer::executeCount()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        setFlag(1, true);
        mIsDead = true;
    }
}
