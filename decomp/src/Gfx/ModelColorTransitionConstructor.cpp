#include "Gfx/ModelColorTransition.hpp"
#include "Raw.hpp"
#include "Types.hpp"

ModelColorTransition::ModelColorTransition()
{
    mColor = 0;
    mNextColor = -1;
    mIsDefault = true;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    field<s32>(this, 0x10) = -1;
}
