#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/AreaDropBase.hpp"
#include "System/SafeString.hpp"

sead::SafeString* AreaDropBase::getEventPlayerName()
{
    return &sEmptyString;
}
