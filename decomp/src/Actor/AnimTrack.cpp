#include "Actor/Object/MapSagesPlace.hpp"
#include "Types.hpp"

AnimTrack::AnimTrack()
{
    mResource = NULL;
    mAnim = -1;
    mFrame = 0.0f;
    mPrevFrame = 0.0f;
    mSpeed = 1.0f;
    mEndFrame = 0.0f;
    mLoopNum = 0;
    mIsLoop = false;
    mSlotIndex = -1;
    mIsNew = false;
    mIsFrameSet = true;
}
