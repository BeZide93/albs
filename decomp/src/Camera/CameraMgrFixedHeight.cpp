#include "Camera/CameraMgr.hpp"
#include "Types.hpp"

void CameraMgr::ignoreFixedHeight()
{
    bool lastIgnoresFixedHeight = mLastIgnoresFixedHeight;
    s32 v = 1;
    mIgnoresFixedHeight = v;
    if (lastIgnoresFixedHeight == 1) v = 0;
    mIsFixedHeightChanged = v;
}

void CameraMgr::setAddDistance(f32 distance)
{
    f32 lastAddDistance = mLastAddDistance;
    mAddDistance = distance;
    mIsAddDistanceChanged = lastAddDistance != distance ? 1 : 0;
}
