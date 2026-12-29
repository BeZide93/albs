#include "Library/SndVoicePlayPosition.hpp"

#include "Types.hpp"

s32 nn::snd::Voice::getPlayPosition()
{
    return mImpl->getPlayPosition();
}

s32 nn::snd::VoiceImpl::getPlayPosition()
{
    return mPlayPosition;
}
