#include "Actor/TagSwitchSoundPlayer.hpp"
#include "System/SafeString.hpp"

sead::SafeString* TagSwitchSoundPlayer::getEventPlayerName()
{
    return &mName;
}
