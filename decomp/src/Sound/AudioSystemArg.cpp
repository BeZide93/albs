#include "Sound/AudioSystemArg.hpp"
#include "Types.hpp"

sead::AudioSystemArg::AudioSystemArg()
{
    mRenderer = NULL;
    unk8 = NULL;
    mPlayer = NULL;
    mResourceLoader = NULL;
    mModules.mStartEnd.mNext = &mModules.mStartEnd;
    mModules.mCount = 0;
    mModules.mStartEnd.mPrev = &mModules.mStartEnd;
    mModulesOffset = 4;
}
