#include "Layout/AnimLayoutTrack.hpp"

#include "Layout/Material.hpp"
#include "Raw.hpp"
#include "Types.hpp"

AnimLayoutTrack::AnimLayoutTrack()
{
    ((nw::lyt::AnimResource*)this)->initialize();
    mFrame = 0.0f;
    mPrevFrame = 0.0f;
    mRate = 1.0f;
    mEndFrame = 0.0f;
    mLoopCount = 0;
    mIsLoop = false;
    field<f32>(this, 0x30) = -3.40282347e38f;
    mIsChanged = true;
    mIsPlaying = false;
}
