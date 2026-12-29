#include "Gfx/MaterialHookList.hpp"

MaterialHookList::MaterialHookList()
{
    mHooks.mStartEnd.mNext = &mHooks.mStartEnd;
    mHooks.mCount = 0;
    mHooks.mStartEnd.mPrev = &mHooks.mStartEnd;
    mIsEnabled = true;
}
