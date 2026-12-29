#include "Field/MapAnim.hpp"

#include "Types.hpp"

MapAnim::MapAnim()
{
    mAnim = NULL;
    mFrame = 0.0f;
    mPrevFrame = 0.0f;
    mSpeed = 1.0f;
    mEndFrame = 0.0f;
    mLoopNum = 0;
    mIsLoop = false;
}
