#include "Sound/LoadItemInfo.hpp"

#include "Sound/LfoCurve.hpp"
#include "Types.hpp"

nw::snd::internal::LoadItemInfo::LoadItemInfo()
{
    mItemId = -1;
    mAddress = NULL;
}

void nw::snd::internal::CurveLfo::initializeParam()
{
    mDepth = 0.0f;
    mSpeed = 6.25f;
    mDelay = 0;
    mRange = 1;
    mCurve = cLfoCurve_Sine;
    mPhase = 0;
}

nw::snd::internal::CurveLfo::CurveLfo()
{
    initializeParam();
}
