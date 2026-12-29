#include "Scene/SimpleFader.hpp"
#include "Types.hpp"

void SimpleFader::setFrames(s32 fadeOut, s32 wait, s32 fadeIn)
{
    mFadeOutFrames = fadeOut;
    mWaitFrames = wait;
    mFadeInFrames = fadeIn;
}

void SimpleFader::resetFrames()
{
    mFadeOutFrames = 0x1E;
    mWaitFrames = 2;
    mFadeInFrames = 0x1E;
}
