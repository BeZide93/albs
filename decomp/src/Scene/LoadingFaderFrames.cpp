#include "Scene/LoadingFaderFrames.hpp"

#include "Scene/LoadingFader.hpp"
#include "Types.hpp"

void LoadingFader::setFrames(s32 fadeOut, s32 wait, s32 fadeIn)
{
    mFadeOutFrames = fadeOut;
    mWaitFrames = wait;
    mFadeInFrames = fadeIn;
}

void LoadingFader::resetFrames()
{
    mFadeOutFrames = 0x28;
    mWaitFrames = 0x78;
    mFadeInFrames = 0x1E;
}
