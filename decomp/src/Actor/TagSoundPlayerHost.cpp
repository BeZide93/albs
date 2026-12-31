#include "Actor/TagSoundPlayer.hpp"
#include "System/SafeString.hpp"

sead::SafeString* TagSoundPlayer::getEventPlayerName()
{
    return &mName;
}
